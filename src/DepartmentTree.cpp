#include "../include/DepartmentTree.h"

#include <iostream>
#include <fstream>
#include <cctype>
#include <queue>

using namespace std;

DepartmentTree::DepartmentTree() {
    root = nullptr;
}

DepartmentTree::~DepartmentTree() {
    deleteTree(root);
}

// Normalizes department names for comparison.
string DepartmentTree::normalizeName(string name) const {
    size_t start = name.find_first_not_of(" \t\r\n\f\v");

    if (start == string::npos) {
        return "";
    }

    size_t end = name.find_last_not_of(" \t\r\n\f\v");
    name = name.substr(start, end - start + 1);

    for (size_t i = 0; i < name.length(); i++) {
        name[i] = tolower(static_cast<unsigned char>(name[i]));
    }

    return name;
}

// Finds a department by name.
DepartmentTree::Department* DepartmentTree::findDepartment(string name) const {
    if (root == nullptr) {
        return nullptr;
    }

    if (normalizeName(root->name) == normalizeName(name)) {
        return root;
    }

    vector<Department*> stack;
    stack.push_back(root);

    while (!stack.empty()) {
        Department* current = stack.back();
        stack.pop_back();

        if (normalizeName(current->name) == normalizeName(name)) {
            return current;
        }

        for (size_t i = 0; i < current->children.size(); i++) {
            stack.push_back(current->children[i]);
        }
    }

    return nullptr;
}

// Adds a department under an existing parent.
bool DepartmentTree::addDepartment(string name, string parentName) {
    size_t start = name.find_first_not_of(" \t\r\n\f\v");

    if (start == string::npos) {
        return false;
    }

    size_t end = name.find_last_not_of(" \t\r\n\f\v");
    name = name.substr(start, end - start + 1);

    if (normalizeName(name) == "" ||
        findDepartment(name) != nullptr) {
        return false;
    }

    if (root == nullptr) {
        if (normalizeName(parentName) != "none") {
            return false;
        }

        root = new Department;
        root->name = name;
        root->parent = nullptr;

        return true;
    }

    Department* parent = findDepartment(parentName);

    if (parent == nullptr) {
        return false;
    }

    Department* newDepartment = new Department;

    newDepartment->name = name;
    newDepartment->parent = parent;

    parent->children.push_back(newDepartment);

    return true;
}

// Loads departments from a file.
void DepartmentTree::loadDepartments(string filename) {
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

        size_t start = line.find_first_not_of(" \t\r\n\f\v");

        if (start == string::npos) {
            continue;
        }

        if (line[start] == '#') {
            continue;
        }

        size_t separator = line.find('|');

        if (separator == string::npos ||
            line.find('|', separator + 1) != string::npos) {
            cout << "Warning: " << filename << " line " << lineNumber
                 << ": invalid department format." << endl;
            rejected++;
            continue;
        }

        string name = line.substr(0, separator);
        string parent = line.substr(separator + 1);

        if (addDepartment(name, parent)) {
            accepted++;
        }
        else {
            cout << "Warning: " << filename << " line " << lineNumber
                 << ": invalid department or parent." << endl;
            rejected++;
        }
    }

    cout << filename << " - Accepted: " << accepted
         << " | Rejected: " << rejected << endl;

    file.close();
}

// Searches for a department and displays its information.
void DepartmentTree::searchDepartment(string name) const {
    Department* department = findDepartment(name);

    if (department == nullptr) {
        cout << "Department not found." << endl;
        return;
    }

    cout << "Department found: " << department->name << endl;

    if (department->parent != nullptr) {
        cout << "Parent: " << department->parent->name << endl;
    }
    else {
        cout << "Parent: None (Root)" << endl;
    }

    cout << "Direct children: ";

    if (department->children.empty()) {
        cout << "None";
    }
    else {
        for (size_t i = 0; i < department->children.size(); i++) {
            cout << department->children[i]->name;

            if (i < department->children.size() - 1) {
                cout << ", ";
            }
        }
    }

    cout << endl;
    cout << "Direct child count: "
         << department->children.size() << endl;
}

// Displays the hierarchy recursively.
void DepartmentTree::displayHierarchy(Department* department, int depth) const {
    if (department == nullptr) {
        return;
    }

    for (int i = 0; i < depth; i++) {
        cout << "    ";
    }

    cout << department->name << endl;

    for (size_t i = 0; i < department->children.size(); i++) {
        displayHierarchy(department->children[i], depth + 1);
    }
}

// Displays the department hierarchy.
void DepartmentTree::displayHierarchy() const {
    cout << "\nDepartment Hierarchy\n";

    if (root == nullptr) {
        cout << "No departments loaded." << endl;
        return;
    }

    displayHierarchy(root, 0);
}

// Performs preorder traversal.
void DepartmentTree::preorderTraversal(Department* department) const {
    if (department == nullptr) {
        return;
    }

    cout << department->name << endl;

    for (size_t i = 0; i < department->children.size(); i++) {
        preorderTraversal(department->children[i]);
    }
}

// Displays preorder traversal.
void DepartmentTree::preorderTraversal() const {
    cout << "\nPreorder Traversal\n";

    if (root == nullptr) {
        cout << "No departments loaded." << endl;
        return;
    }

    preorderTraversal(root);
}

// Performs postorder traversal.
void DepartmentTree::postorderTraversal(Department* department) const {
    if (department == nullptr) {
        return;
    }

    for (size_t i = 0; i < department->children.size(); i++) {
        postorderTraversal(department->children[i]);
    }

    cout << department->name << endl;
}

// Displays postorder traversal.
void DepartmentTree::postorderTraversal() const {
    cout << "\nPostorder Traversal\n";

    if (root == nullptr) {
        cout << "No departments loaded." << endl;
        return;
    }

    postorderTraversal(root);
}

// Displays level-order traversal using a queue.
void DepartmentTree::levelOrderTraversal() const {
    cout << "\nLevel-Order Traversal\n";

    if (root == nullptr) {
        cout << "No departments loaded." << endl;
        return;
    }

    queue<Department*> q;
    q.push(root);

    while (!q.empty()) {
        Department* current = q.front();
        q.pop();

        cout << current->name << endl;

        for (size_t i = 0; i < current->children.size(); i++) {
            q.push(current->children[i]);
        }
    }
}

// Counts all departments in the tree.
int DepartmentTree::countDepartments(Department* department) const {
    if (department == nullptr) {
        return 0;
    }

    int count = 1;

    for (size_t i = 0; i < department->children.size(); i++) {
        count += countDepartments(department->children[i]);
    }

    return count;
}

// Counts leaf departments.
int DepartmentTree::countLeaves(Department* department) const {
    if (department == nullptr) {
        return 0;
    }

    if (department->children.empty()) {
        return 1;
    }

    int leaves = 0;

    for (size_t i = 0; i < department->children.size(); i++) {
        leaves += countLeaves(department->children[i]);
    }

    return leaves;
}

// Calculates tree height.
int DepartmentTree::calculateHeight(Department* department) const {
    if (department == nullptr) {
        return -1;
    }

    if (department->children.empty()) {
        return 0;
    }

    int maxHeight = -1;

    for (size_t i = 0; i < department->children.size(); i++) {
        int childHeight = calculateHeight(department->children[i]);

        if (childHeight > maxHeight) {
            maxHeight = childHeight;
        }
    }

    return maxHeight + 1;
}

// Displays department statistics.
void DepartmentTree::displayStatistics() const {
    cout << "\nDepartment Statistics\n";

    if (root == nullptr) {
        cout << "Total departments: 0" << endl;
        cout << "Leaf departments: 0" << endl;
        cout << "Tree height: N/A" << endl;
        return;
    }

    cout << "Total departments: "
         << countDepartments(root) << endl;

    cout << "Leaf departments: "
         << countLeaves(root) << endl;

    cout << "Tree height: "
         << calculateHeight(root) << endl;
}

// Frees dynamically allocated nodes.
void DepartmentTree::deleteTree(Department* department) {
    if (department == nullptr) {
        return;
    }

    for (size_t i = 0; i < department->children.size(); i++) {
        deleteTree(department->children[i]);
    }

    delete department;
}
