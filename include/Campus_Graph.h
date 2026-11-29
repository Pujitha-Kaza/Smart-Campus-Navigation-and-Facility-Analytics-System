#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H

#include <string>
#include <vector>
#include <istream>
#include <ostream>

using namespace std;

class CampusGraph {
  private:
    vector<string> buildings;
    vector<vector<int>> adjacency;
    int findBuilding(const string& name) const;
	string normalize(const string& text) const;
	string trim(const string& text) const;

  public:
    CampusGraph();
	bool loadBuildings(const string& filename);
	bool loadConnections(const string& filename);
    void displayGraph(std::ostream&) const;
    void displayStatistics(std::ostream&) const;
	void bfsReachability(std::istream&, std::ostream&) const;
	
	void shortestPath(std::istream& input, std::ostream& output) const;
	void connectivityReport(std::ostream& output) const;
};

#endif
