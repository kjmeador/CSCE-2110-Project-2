# CAMPUS RESOURCE EXPLORATION SYSTEM
## Project 2 – Final

### PURPOSE

This program allows users to explore campus facilities, buildings, connections, and department organization.

It provides facility searching and reporting, campus navigation using graph algorithms, and department management using a general tree.

### DATA STRUCTURES

**1. Custom Hash Table**

Stores facilities using facility IDs as keys. Uses a custom hash function and separate chaining to handle collisions.

Supports facility insertion, searching, and collision tracking.

**2. Campus Graph**

Represents buildings and their connections using an adjacency list.

Uses Breadth-First Search (BFS) to find reachable buildings, determine shortest paths, and analyze graph connectivity.

**3. Department Tree**

Represents the university's department hierarchy using a general tree.

Supports adding, searching, displaying, preorder traversal, postorder traversal, level-order traversal, and department statistics.

**4. Facility Database**

Stores facility records and supports searching by ID, name, and category.

Generates category reports showing facility counts and percentages.

### PROJECT STRUCTURE

Project2/
    
    include/
        CampusGraph.h
        DepartmentTree.h
        Facility.h
        FacilityDatabase.h
        HashTable.h

    src/
        main.cpp
        CampusGraph.cpp
        DepartmentTree.cpp
        Facility.cpp
        FacilityDatabase.cpp
        HashTable.cpp

    data/
        buildings.txt
        connections.txt
        facilities.txt
        departments.txt

    testdata/
        (testing input files)

    README.md
    CONTRIBUTIONS.md
    DESIGN.md
    TEST_RESULTS.md
    .gitignore

### COMPILATION

Open a terminal in the Project2 folder and run:

    g++ -std=c++14 -Wall -Wextra -I include src/main.cpp src/Facility.cpp src/HashTable.cpp src/FacilityDatabase.cpp src/CampusGraph.cpp src/DepartmentTree.cpp -o campus

### RUNNING

**Windows PowerShell:**

    .\camp
