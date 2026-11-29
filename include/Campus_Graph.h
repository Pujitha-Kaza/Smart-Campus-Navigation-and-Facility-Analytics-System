#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H

#include <string>
#include <vector>
#include <istream>
#include <ostream>

using namespace std;

class CampusGraph {
  private:
    std::vector<std::string> buildings;
    std::vector<std::vector<int>> adjacency;
    int findBuilding(const std::string& name) const;
	std::string normalize(const std::string& text) const;
	std::string trim(const std::string& text) const;

  public:
    CampusGraph();
	bool loadBuildings(const std::string& filename);
	bool loadConnections(const std::string& filename);
    void displayGraph(std::ostream& output) const;
    void displayStatistics(std::ostream& output) const;
	void bfsReachability(std::istream& input, std::ostream& output) const;
	
	void shortestPath(std::istream& input, std::ostream& output) const;
	void connectivityReport(std::ostream& output) const;
	const std::vector<std::string>& getBuildings() const;
};

#endif
