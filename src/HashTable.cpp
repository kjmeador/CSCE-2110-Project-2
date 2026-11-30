#include "../include/HashTable.h"
#include <cctype>
using namespace std;

HashTable::HashTable() {
    table.resize(INITIAL_CAPACITY);
    entries = 0;
    collisions = 0;
}

// Normalize IDs by trimming whitespace and converting to uppercase.
string HashTable::normalizeID(string id) const {
    size_t start = id.find_first_not_of(" \t\n\r\f\v");

    if (start == string::npos) {
        return "";
    }

    size_t end = id.find_last_not_of(" \t\n\r\f\v");
    id = id.substr(start, end - start + 1);

    for (size_t i = 0; i < id.length(); i++) {
        id[i] = toupper(static_cast<unsigned char>(id[i]));
    }

    return id;
}

// Hash function using a polynomial hash calculation.
int HashTable::hashFunction(string id) const {
    id = normalizeID(id);

    unsigned long long hash = 0;

    for (size_t i = 0; i < id.length(); i++) {
        hash = (hash * 31 + static_cast<unsigned char>(id[i])) % table.size();
    }

    return static_cast<int>(hash);
}

// Inserts a Facility object into the hash table using separate chaining.
bool HashTable::insert(Facility facility) {
    string id = normalizeID(facility.getId());
    int index = hashFunction(id);

    // Check for duplicate IDs.
    for (size_t i = 0; i < table[index].size(); i++) {
        if (table[index][i].getId() == id) {
            return false;
        }
    }

    // Count a collision when an accepted insertion uses an occupied bucket.
    if (!table[index].empty()) {
        collisions++;
    }

    Facility normalizedFacility(
        id,
        facility.getName(),
        facility.getBuilding(),
        facility.getCategory()
    );

    table[index].push_back(normalizedFacility);
    entries++;

    return true;
}

// Searches for a Facility object by its ID.
const Facility* HashTable::search(string id) const {
    id = normalizeID(id);
    int index = hashFunction(id);

    for (size_t i = 0; i < table[index].size(); i++) {
        if (table[index][i].getId() == id) {
            return &table[index][i];
        }
    }

    return nullptr;
}

// Returns the hash table capacity.
int HashTable::getCapacity() const {
    return static_cast<int>(table.size());
}

// Returns the number of entries in the hash table.
int HashTable::getEntries() const {
    return entries;
}

// Returns the number of collisions in the hash table.
int HashTable::getCollisions() const {
    return collisions;
}
