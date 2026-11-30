#include "../include/FacilityDatabase.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

// Normalize IDs by trimming whitespace and converting to uppercase.
string FacilityDatabase::normalizeID(string id) const {
    size_t start = id.find_first_not_of(" \t\r\n\f\v");

    if (start == string::npos) {
        return "";
    }

    size_t end = id.find_last_not_of(" \t\r\n\f\v");
    id = id.substr(start, end - start + 1);

    for (size_t i = 0; i < id.length(); i++) {
        id[i] = toupper(static_cast<unsigned char>(id[i]));
    }

    return id;
}

// Checks whether an ID follows the F### format.
bool FacilityDatabase::isValidID(string id) const {
    id = normalizeID(id);

    if (id.length() != 4 || id[0] != 'F') {
        return false;
    }

    for (int i = 1; i < 4; i++) {
        if (!isdigit(static_cast<unsigned char>(id[i]))) {
            return false;
        }
    }

    return true;
}

// Loads facilities from a file and validates their data.
void FacilityDatabase::loadFacilities(string filename, const CampusGraph& graph) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << endl;
        cout << "Accepted: 0 | Rejected: 0" << endl;
        return;
    }

    string line;
    int lineNumber = 0;
    int accepted = 0;
    int rejected = 0;

    while (getline(file, line)) {
        lineNumber++;

        size_t startLine = line.find_first_not_of(" \t\r\n\f\v");

        if (startLine == string::npos) {
            continue;
        }

        if (line[startLine] == '#') {
            continue;
        }

        string fields[4];
        stringstream ss(line);
        string field;
        int fieldCount = 0;

        while (getline(ss, field, '|') && fieldCount < 4) {
            size_t start = field.find_first_not_of(" \t\r\n\f\v");

            if (start == string::npos) {
                field = "";
            }
            else {
                size_t end = field.find_last_not_of(" \t\r\n\f\v");
                field = field.substr(start, end - start + 1);
            }

            fields[fieldCount] = field;
            fieldCount++;
        }

        if (fieldCount != 4 || getline(ss, field, '|')) {
            cout << "Warning: " << filename << " line " << lineNumber
                 << ": expected four fields." << endl;
            rejected++;
            continue;
        }

        string id = normalizeID(fields[0]);
        string name = fields[1];
        string building = fields[2];
        string category = fields[3];

        if (!isValidID(id) || name.empty() ||
            building.empty() || category.empty()) {
            cout << "Warning: " << filename << " line " << lineNumber
                 << ": invalid facility data." << endl;
            rejected++;
            continue;
        }

        string originalBuilding;

        if (!graph.getBuildingName(building, originalBuilding)) {
            cout << "Warning: " << filename << " line " << lineNumber
                 << ": building does not exist." << endl;
            rejected++;
            continue;
        }

        Facility facility(id, name, originalBuilding, category);

        if (!table.insert(facility)) {
            cout << "Warning: " << filename << " line " << lineNumber
                 << ": duplicate facility ID." << endl;
            rejected++;
            continue;
        }

        facilities.push_back(facility);
        accepted++;
    }

    cout << filename << " - Accepted: " << accepted
         << " | Rejected: " << rejected << endl;

    cout << "Hash Table Capacity: " << table.getCapacity() << endl;
    cout << "Hash Table Entries: " << table.getEntries() << endl;
    cout << "Hash Table Collisions: " << table.getCollisions() << endl;

    file.close();
}

// Displays every facility in file insertion order.
void FacilityDatabase::displayFacilities() const {
    cout << "\nAll Facilities\n";

    if (facilities.empty()) {
        cout << "No facilities loaded." << endl;
        return;
    }

    for (size_t i = 0; i < facilities.size(); i++) {
        cout << "ID: " << facilities[i].getId()
             << " | Name: " << facilities[i].getName()
             << " | Building: " << facilities[i].getBuilding()
             << " | Category: " << facilities[i].getCategory()
             << endl;
    }
}

// Searches for a facility by ID.
void FacilityDatabase::searchFacility(string id) const {
    id = normalizeID(id);

    if (!isValidID(id)) {
        cout << "Invalid facility ID. Use F followed by three digits." << endl;
        return;
    }

    const Facility* facility = table.search(id);

    if (facility == nullptr) {
        cout << "Facility not found." << endl;
        return;
    }

    cout << "\nFacility Found\n";
    cout << "ID: " << facility->getId() << endl;
    cout << "Name: " << facility->getName() << endl;
    cout << "Building: " << facility->getBuilding() << endl;
    cout << "Category: " << facility->getCategory() << endl;
}

// Searches for facilities by name (case-insensitive).
void FacilityDatabase::searchByName(string name) const {
    // Normalize the search term.
    size_t start = name.find_first_not_of(" \t\r\n\f\v");

    if (start == string::npos) {
        cout << "Search name cannot be empty." << endl;
        return;
    }

    size_t end = name.find_last_not_of(" \t\r\n\f\v");
    name = name.substr(start, end - start + 1);

    for (size_t i = 0; i < name.length(); i++) {
        name[i] = tolower(static_cast<unsigned char>(name[i]));
    }

    bool found = false;

    cout << "\nName Search Results\n";

    for (size_t i = 0; i < facilities.size(); i++) {
        string facilityName = facilities[i].getName();

        for (size_t j = 0; j < facilityName.length(); j++) {
            facilityName[j] = tolower(static_cast<unsigned char>(facilityName[j]));
        }

        if (facilityName == name) {
            cout << "ID: " << facilities[i].getId()
                 << " | Name: " << facilities[i].getName()
                 << " | Building: " << facilities[i].getBuilding()
                 << " | Category: " << facilities[i].getCategory()
                 << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "No facilities found with that name." << endl;
    }
}

// Searches for facilities by category (case-insensitive).
void FacilityDatabase::searchByCategory(string category) const {
    size_t start = category.find_first_not_of(" \t\r\n\f\v");

    if (start == string::npos) {
        cout << "Search category cannot be empty." << endl;
        return;
    }

    size_t end = category.find_last_not_of(" \t\r\n\f\v");
    category = category.substr(start, end - start + 1);

    for (size_t i = 0; i < category.length(); i++) {
        category[i] = tolower(static_cast<unsigned char>(category[i]));
    }

    bool found = false;

    cout << "\nCategory Search Results\n";

    for (size_t i = 0; i < facilities.size(); i++) {
        string facilityCategory = facilities[i].getCategory();

        for (size_t j = 0; j < facilityCategory.length(); j++) {
            facilityCategory[j] = tolower(static_cast<unsigned char>(facilityCategory[j]));
        }

        if (facilityCategory == category) {
            cout << "ID: " << facilities[i].getId()
                 << " | Name: " << facilities[i].getName()
                 << " | Building: " << facilities[i].getBuilding()
                 << " | Category: " << facilities[i].getCategory()
                 << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "No facilities found in that category." << endl;
    }
}

// Displays a report grouping facilities by category.
void FacilityDatabase::displayCategoryReport() const {
    cout << "\nFacility Category Report\n";

    if (facilities.empty()) {
        cout << "No facilities loaded." << endl;
        return;
    }

    vector<string> categories;
    vector<int> counts;

    // Group categories without changing their original spelling or order.
    for (size_t i = 0; i < facilities.size(); i++) {
        string category = facilities[i].getCategory();
        string normalizedCategory = category;

        for (size_t j = 0; j < normalizedCategory.length(); j++) {
            normalizedCategory[j] =
                tolower(static_cast<unsigned char>(normalizedCategory[j]));
        }

        bool found = false;

        for (size_t j = 0; j < categories.size(); j++) {
            string existingCategory = categories[j];

            for (size_t k = 0; k < existingCategory.length(); k++) {
                existingCategory[k] =
                    tolower(static_cast<unsigned char>(existingCategory[k]));
            }

            if (existingCategory == normalizedCategory) {
                counts[j]++;
                found = true;
                break;
            }
        }

        if (!found) {
            categories.push_back(category);
            counts.push_back(1);
        }
    }

    int total = facilities.size();

    cout << "Total facilities: " << total << endl;

    for (size_t i = 0; i < categories.size(); i++) {
        double percentage = (counts[i] * 100.0) / total;

        cout << categories[i] << ": " << counts[i]
             << " (" << percentage << "%)" << endl;
    }
}

// Returns the hash table capacity.
int FacilityDatabase::getCapacity() const {
    return table.getCapacity();
}

// Returns the number of entries in the hash table.
int FacilityDatabase::getEntries() const {
    return table.getEntries();
}

// Returns the number of collisions in the hash table.
int FacilityDatabase::getCollisions() const {
    return table.getCollisions();
}
