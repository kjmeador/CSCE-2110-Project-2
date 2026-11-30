// DepartmentTree.h
// Defines the university department hierarchy.

#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>
#include <queue>
using namespace std;

class DepartmentTree {
private:
    struct Department {
        string name;
        Department* parent;
        vector<Department*> children;
    };

    Department* root;

    // Finds a department by name.
    Department* findDepartment(string name) const;

    // Normalizes names for comparison.
    string normalizeName(string name) const;

    // Displays the hierarchy recursively.
    void displayHierarchy(Department* department, int depth) const;

    // Performs preorder traversal.
    void preorderTraversal(Department* department) const;

    // Performs postorder traversal.
    void postorderTraversal(Department* department) const;

    // Frees dynamically allocated nodes.
    void deleteTree(Department* department);

    // Counts all departments.
    int countDepartments(Department* department) const;

    // Counts leaf departments.
    int countLeaves(Department* department) const;

    // Calculates tree height.
    int calculateHeight(Department* department) const;

public:
    DepartmentTree();
    ~DepartmentTree();

    // Loads departments from a file.
    void loadDepartments(string filename);

    // Adds a department under an existing parent.
    bool addDepartment(string name, string parentName);

    // Searches for a department.
    void searchDepartment(string name) const;

    // Displays the department hierarchy.
    void displayHierarchy() const;

    // Displays preorder traversal.
    void preorderTraversal() const;

    // Displays postorder traversal.
    void postorderTraversal() const;

    // Displays level-order traversal.
    void levelOrderTraversal() const;

    // Displays department statistics.
    void displayStatistics() const;
};

#endif
