#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H

#include <string>
#include <vector>
#include <queue>
using namespace std;

class CampusGraph {
private:
    struct Building {
        string name;
        vector<int> neighbors; // Indices of neighboring buildings
    };

    vector<Building> buildings;

    int findBuilding(string name) const;
    string normalizeName(string name) const;

public:
    void loadBuildings(string filename);
    void loadConnections(string filename);

    void displayGraph() const;
    void displayStats() const;

    void findReachable(string startName) const;
    void findShortestPath(string startName, string destinationName) const;

    void displayConnectivityReport() const;
};

#endif
