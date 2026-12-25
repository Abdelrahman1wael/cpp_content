// ============================================================================
// 01_02. Deep Dive: Smart Pointers (unique_ptr, shared_ptr, weak_ptr) & RAII
// ============================================================================
//
// LEARNING STRUCTURE: 2 LEVELS | 6 PHASES | SYSTEMS-LEVEL C++17 GUIDE
//
//   LEVEL 1 — Ownership Semantics, Arrays, Custom Deleters & Control Blocks
//     Phase 1: Why Raw `new`/`delete` Leaks & Double-Free Pitfalls
//     Phase 2: `std::unique_ptr` (Exclusive, `unique_ptr<T[]>`, Custom Deleters)
//     Phase 3: `std::shared_ptr` Control Block (`make_shared` vs `new`) & Aliasing Ctor
//
//   LEVEL 2 — Reference Cycles, `weak_ptr` Cache & `enable_shared_from_this`
//     Phase 4: Breaking Parent <-> Child Cycles with `std::weak_ptr` & `lock()`
//     Phase 5: `std::enable_shared_from_this` & Self-Evicting `WeakObjectCache`
//     Phase 6: Step-by-Step Comment-Traced Lifecycle & Assertion Self-Tests
//
// TARGET COMPLEXITY:
//   - make_unique / make_shared / move : O(1) time
//   - Control block ref-count updates  : O(1) atomic increment/decrement
//   - WeakObjectCache::getOrCreate()   : O(1) average hash lookup
// ============================================================================

#include <cassert>       // assert()
#include <iostream>      // std::cout
#include <memory>        // unique_ptr, shared_ptr, weak_ptr, enable_shared_from_this
#include <string>        // std::string
#include <unordered_map> // std::unordered_map
#include <utility>       // std::move
#include <vector>        // std::vector

// ============================================================================
// LEVEL 1 — UNIQUE OWNERSHIP, CUSTOM DELETERS & ALIASING CONSTRUCTOR
// ============================================================================
//
// CRITICAL PITFALLS WITH SMART POINTERS:
//   1. NEVER create two separate `shared_ptr`s from the SAME raw pointer:
//        int* raw = new int(5);
//        std::shared_ptr<int> p1(raw);
//        std::shared_ptr<int> p2(raw); // BUG! Two control blocks -> DOUBLE FREE!
//      Always copy `p1` (`auto p2 = p1;`) or use `std::make_shared`.
//   2. NEVER call `shared_from_this()` inside a constructor (the control block
//      doesn't exist yet -> throws `std::bad_weak_ptr`!).
//   3. `std::unique_ptr<int[]> arr = std::make_unique<int[]>(5);` uses `delete[]`
//      automatically (though `std::vector<int>` is usually preferred).
//
// ALIASING CONSTRUCTOR:
//   `std::shared_ptr<Sub>(ownerPtr, &ownerPtr->subField)`
//   Points to `subField`, but shares ownership of `ownerPtr`'s control block so
//   `ownerPtr` stays alive as long as the aliased `shared_ptr<Sub>` exists!
// ============================================================================

struct CustomHandle {
    int id;
    bool* closedFlag;
};

struct HandleDeleter {
    void operator()(CustomHandle* h) const {
        if (h) {
            if (h->closedFlag) *h->closedFlag = true;
            delete h;
        }
    }
};

struct SharedConfig {
    std::string name;
    int maxRetries;
    SharedConfig(std::string n, int r) : name(std::move(n)), maxRetries(r) {}
};

struct WorkerNode {
    int id;
    std::string label;
    std::shared_ptr<SharedConfig> config;
};

// ============================================================================
// LEVEL 2 — BREAKING CYCLES (`weak_ptr`), `enable_shared_from_this` & CACHE
// ============================================================================

struct TreeNode : public std::enable_shared_from_this<TreeNode> {
    std::string name;
    std::vector<std::shared_ptr<TreeNode>> children;
    std::weak_ptr<TreeNode> parent; // Non-owning! Prevents reference cycle!

    explicit TreeNode(std::string n) : name(std::move(n)) {}

    void addChild(const std::shared_ptr<TreeNode>& child) {
        child->parent = weak_from_this();
        children.push_back(child);
    }

    std::string parentNameOrRoot() const {
        if (auto p = parent.lock()) return p->name;
        return "<ROOT>";
    }
};

// Self-Evicting Cache using `std::weak_ptr`:
//   - If an object is still in use by at least one caller, `lock()` returns it!
//   - Once all callers drop their `shared_ptr`, the object is freed automatically
//     and the next lookup creates a fresh one.
class WeakConfigCache {
private:
    std::unordered_map<std::string, std::weak_ptr<SharedConfig>> cache;

public:
    std::shared_ptr<SharedConfig> getOrCreate(const std::string& key, int defaultRetries) {
        auto it = cache.find(key);
        if (it != cache.end()) {
            if (auto existing = it->second.lock()) {
                return existing; // Cache HIT!
            }
        }
        auto created = std::make_shared<SharedConfig>(key, defaultRetries);
        cache[key] = created;
        return created; // Cache MISS -> created & tracked weakly
    }
};

std::unique_ptr<WorkerNode> reassignWorkerConfig(
    std::unique_ptr<WorkerNode> worker,
    std::shared_ptr<SharedConfig> newCfg) {
    if (worker) worker->config = std::move(newCfg);
    return worker;
}

// ============================================================================
// PHASE 6: COMPLETE STEP-BY-STEP COMMENT-TRACED EXAMPLE & SELF-TESTS
// ============================================================================
//
// TRACE 1 — `shared_ptr` Aliasing Constructor:
//   1. `auto cfg = std::make_shared<SharedConfig>("FastPreset", 2);` (strong = 1)
//   2. `std::shared_ptr<int> retriesAlias(cfg, &cfg->maxRetries);`
//      - `retriesAlias` points to `int` (`cfg->maxRetries`), NOT `SharedConfig`!
//      - Yet `cfg.use_count()` becomes `2` (shares `cfg`'s control block!).
//   3. `cfg.reset();` -> `retriesAlias.use_count()` is STILL `1`, keeping `SharedConfig`
//      alive so `*retriesAlias == 2` remains 100% valid!
//   4. `retriesAlias.reset();` -> `use_count()` hits `0` -> `SharedConfig` freed!
//
// TRACE 2 — `WeakConfigCache`:
//   1. `auto a = cache.getOrCreate("Net", 3);` -> MISS, creates obj #1 (strong=1).
//   2. `auto b = cache.getOrCreate("Net", 9);` -> HIT! Returns same obj #1 (`a == b`, retries=3).
//   3. `a.reset(); b.reset();` -> strong=0 -> obj #1 destroyed!
//   4. `auto c = cache.getOrCreate("Net", 9);` -> `lock()` is null -> MISS, creates obj #2 (retries=9)!
// ============================================================================

int main() {
    std::cout << "=== 01_02: Deep Smart Pointers & RAII (2 Levels) ===\n";

    // 1. unique_ptr<T[]> array & custom deleter
    auto arr = std::make_unique<int[]>(3);
    arr[0] = 10; arr[1] = 20; arr[2] = 30;
    assert(arr[1] == 20);

    bool wasClosed = false;
    {
        std::unique_ptr<CustomHandle, HandleDeleter> handle(new CustomHandle{7, &wasClosed});
        assert(handle->id == 7 && !wasClosed);
    }
    assert(wasClosed == true);

    // 2. Aliasing constructor test
    auto cfg = std::make_shared<SharedConfig>("FastPreset", 2);
    std::shared_ptr<int> retriesAlias(cfg, &cfg->maxRetries);
    assert(cfg.use_count() == 2 && *retriesAlias == 2);
    cfg.reset();
    assert(retriesAlias.use_count() == 1 && *retriesAlias == 2);

    // 3. WeakConfigCache hit/evict/recreate test
    WeakConfigCache cache;
    auto a = cache.getOrCreate("Net", 3);
    auto b = cache.getOrCreate("Net", 9);
    assert(a == b && b->maxRetries == 3);
    a.reset();
    b.reset();
    auto c = cache.getOrCreate("Net", 9);
    assert(c->maxRetries == 9);

    // 4. Cycle-free Parent <-> Child weak_ptr test
    auto root = std::make_shared<TreeNode>("Root");
    auto leaf = std::make_shared<TreeNode>("Leaf");
    root->addChild(leaf);
    assert(root.use_count() == 1 && leaf->parentNameOrRoot() == "Root");

    std::weak_ptr<TreeNode> weakRoot = root;
    leaf.reset();
    root.reset();
    assert(weakRoot.expired() == true);

    std::cout << "All systems-level smart-pointer assertions passed!\n";
    return 0;
}
