// B4. Map - Patient ID to Profile Lookup
// CerebraCare Context: Store patient profiles in std::map and support insert, update, erase, and traversal.
// Concepts: std::map, insert_or_assign, structured bindings
// Target Complexity: O(log N) lookup

#include <iostream>
#include <map>
#include <string>

struct Profile {
    std::string name;
    std::string note;
};

int main() {
    std::map<int, Profile> db;
    db[102] = {"Noah", "Large buttons"};
    db.insert_or_assign(101, Profile{"Lina", "Audio guide"});
    db[102].note = "Large buttons + Reduced anim";
    for (const auto& [id, p] : db) {
        std::cout << id << ": " << p.name << " (" << p.note << ")\n";
    }
    return 0;
}
