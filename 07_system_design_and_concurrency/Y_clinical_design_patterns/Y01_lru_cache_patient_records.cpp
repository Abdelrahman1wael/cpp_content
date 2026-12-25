// Y01. LRU Cache - Fast Hot-Patient Profile Cache
// CerebraCare Context: Cache the K most recently accessed Cerebral Palsy patient
//   records in O(1) time using std::list (recency order) + std::unordered_map.
// Concepts: Doubly-linked list splice, hash map iterator lookup, capacity eviction
// Complexity: O(1) average get() and put(), O(K) space.

#include <iostream>
#include <list>
#include <string>
#include <unordered_map>
#include <utility>

class PatientLRUCache {
private:
    size_t capacity;
    std::list<std::pair<int, std::string>> items;
    std::unordered_map<int, decltype(items)::iterator> index;

public:
    explicit PatientLRUCache(size_t cap) : capacity(cap) {}

    std::string get(int patientId) {
        auto it = index.find(patientId);
        if (it == index.end()) return "MISS";
        items.splice(items.begin(), items, it->second);
        return it->second->second;
    }

    void put(int patientId, const std::string& summary) {
        auto it = index.find(patientId);
        if (it != index.end()) {
            it->second->second = summary;
            items.splice(items.begin(), items, it->second);
            return;
        }
        if (items.size() == capacity) {
            int evictId = items.back().first;
            index.erase(evictId);
            items.pop_back();
        }
        items.emplace_front(patientId, summary);
        index[patientId] = items.begin();
    }
};

int main() {
    PatientLRUCache cache(2);
    cache.put(101, "Maya (GMFCS-II)");
    cache.put(102, "Omar (GMFCS-III)");
    std::cout << "Fetch 101: " << cache.get(101) << "\n";
    cache.put(103, "Nour (GMFCS-I)"); // Evicts 102
    std::cout << "Fetch 102: " << cache.get(102) << "\n";
    std::cout << "Fetch 103: " << cache.get(103) << "\n";
    return 0;
}
