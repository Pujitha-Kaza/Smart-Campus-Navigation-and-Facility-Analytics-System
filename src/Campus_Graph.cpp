#include "Campus_Graph.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <algorithm>
#include <cctype>

using namespace std;

CampusGraph::CampusGraph() {}

string CampusGraph::trim(const string& text) const {
	string result = text;
	while (!result.empty() && isspace(result.front())) {
		result.erase(result.begin());
	}
	while (!result.empty() && isspace(result.back())) {
		result.pop_back();
	}
	return result;
}

string CampusGraph::normalize(const string& text) const {
	string result = trim(text);
	if (!result.empty() && result.back() == '\r') { // remove carriage return
		result.pop_back();
	}
	while (!result.empty() && isspace(result.front())) { // remove front
		result.erase(result.begin());
	}
	while (!result.empty() && isspace(result.back())) { // remove back
		result.pop_back();
	}
	for (size_t i = 0; i < result.length(); i++) { // lowercase the input
		result[i] = tolower(result[i]);
	}
	return result;
}

int CampusGraph::findBuilding(const string& name) const { // building search
  string target = normalize(name);
  for (size_t i = 0; i < buildings.size(); i++) {
    if (normalize(buildings[i]) == target) {
      return i;
    }
  }
  return -1;
}

bool CampusGraph::loadBuildings(const string& filename) { // loads all buildings from building.txt
	ifstream input(filename);
	if (!input) {
		cerr << "Error: could not open " << filename << endl;
		return false;
	}
	string line;
	int accepted = 0;
	int rejected = 0;
	int lineNumber = 0;
	while (getline(input, line)) {
		lineNumber++;
		line = trim(line);
		if (line.empty() || line[0] == '#') {
			continue;
		}
		if (findBuilding(line) != -1) {
			cout << "Rejected: " << line << " is a duplicate building." << endl;
			rejected++
			continue;
		}
		buildings.push_back(line);
		adjacency.push_back(vector<int>());
		accepted++;
	}
	cout << count << " building(s) loaded." << endl;
	cout << rejected << " record(s) have been rejected." << endl;
	return true;
}
 
bool CampusGraph::loadConnections(const string& filename) { // loads connections from connections.txt
	ifstream input(filename);
	if (!input) {
		cerr << "Error: could not open " << filename << endl;
		return false;
	}
	string line;
	int accepted = 0;
	int rejected = 0;
	int lineNumber = 0;
	while (getline(input, line)) {
		lineNumber++;
		line = trim(line);
		if (line.empty() || line[0] == '#') {
			continue;
		}
		size_t divider = line.find('|');
		if (divider == string::npos) {
			cout << "Rejected: " << line << " has a missing '|'." << endl;
			rejected++;
			continue;
		}
		string buildingA = trim(line.substr(0, divider));
		string buildingB = trim(line.substr(divider + 1));
		int indexA = findBuilding(buildingA);
		int indexB = findBuilding(buildingB);
		if (indexA == -1 || indexB == -1) { // if unknown building is found
			cout << "Rejected: " << line << " is an unknown building." << endl;
			rejected++;
			continue;
		}
		if (indexA == indexB) { // if both buildings are the same thing
			cout << "Rejected: " << line << " are both the same thing." << endl;
			rejected++;
			continue;
		}
		bool duplicate = false;
		for (int neighbor : adjacency[indexA]) { // if building connection is duplicated or reversed
			if (neighbor == indexB) {
				duplicate = true;
				break;
			}
		}
		if (duplicate) {
			cout << "Rejected: " << line << " has another duplicate/it's a reversed connection." << endl;
			rejected++;
			continue;
		}
		adjacency[indexA].push_back(indexB);
		adjacency[indexB].push_back(indexA);
		accepted++;
	}
	cout << loaded << " connection(s) loaded." << endl;
	cout << rejected << " record(s) have been rejected." << endl;
	return true;
}

void CampusGraph::displayGraph(std::ostream& output) const { // displays graph
	if (buildings.empty()) {
		output << "No buildings in campus graph." << endl;
		return;
	}
	output << "\nCampus Graph\n";
	for (size_t i = 0; i < buildings.size(); i++) {
		output << buildings[i] << ": ";
		if (adjacency[i].empty()) {
			output << "(no connections)";
		}
		else {
			for (size_t j = 0; j < adjacency[i].size(); j++) {
				output << buildings[adjacency[i][j]];
				if (j < adjacency[i].size() - 1) {
					output << ", ";
				}
			}
		}
		output << endl;
	}
}

void CampusGraph::displayStatistics(std::ostream& output) const { // displays graph stats
	int totalConnections = 0;
	for (size_t i = 0; i < adjacency.size(); i++) {
		totalConnections += adjacency[i].size();
	}
	totalConnections /= 2;
	output << "\nGraph Statistics\n";
	output << "Total Buildings: " << buildings.size() << endl;
	output << "Total Connections: " << totalConnections << endl;
	output << "\nDegrees\n";
	for (size_t i = 0; i < buildings.size(); i++) {
		output << buildings[i] << ": " << adjacency[i].size() << endl;
	}
}

void CampusGraph::bfsReachability(std::istream& input, std::ostream& output) const { // BFS reachability implementation
	string startBuilding;
	output << "Enter starting building: ";
	getline(input, startBuilding);
	int start = findBuilding(startBuilding);
	if (start == -1) {
		output << "Building not found." << endl;
		return;
	}
	vector<bool> visited(buildings.size(), false);
	vector<int> distance(buildings.size(), -1);
	queue<int> q;
	visited[start] = true;
	distance[start] = 0;
	q.push(start);
	int reachableCount = 0;
	output << "\nReachable Buildings\n";
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		reachableCount++;
		output << buildings[current] << " (" << distance[current] << ")" << endl;
		for (int neighbor : adjacency[current]) {
			if (!visited[neighbor]) {
				visited[neighbor] = true;
				distance[neighbor] = distance[current] + 1;
				q.push(neighbor);
			}
		}
	}
	output << "\nReachable: " << reachableCount << " of " << buildings.size() << endl;
}

void CampusGraph::shortestPath(std::istream& input, std::ostream& output) const{ // uses BFS to find the shortest path
	string startBuilding;
	string endBuilding;
	
	output << "Enter starting building: ";
	getline(input, startBuilding);
	output << "Enter destination building: ";
	getline(input, endBuilding);
	
	int start = findBuilding(startBuilding);
	int end = findBuilding(endBuilding);
	if (start == -1) {
		output << "Unknown building: " << startBuilding << endl;
		return;
	}
	if (end == -1) {
		output << "Unknown building: " << endBuilding << endl;
		return;
	}
	if (start == end) {
		output << "\nPath:\n";
		output << buildings[start] << endl;
		output << "Connections: 0\n";
		return;
	}
	vector<bool> visited(buildings.size(), false);
	vector<int> parent(buildings.size(), -1);
	queue<int> q;
	visited[start] = true;
	q.push(start);
	bool found = false;
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		if (current == end) {
			found = true;
			break;
		}
		for (int neighbor : adjacency[current]) {
			if (!visited[neighbor]) {
				visited[neighbor] = true;
				parent[neighbor] = current;
				q.push(neighbor);
			}
		}
	}
	if (!found) {
		output << "No path exists" << endl;
		return;
	}
	vector<int> path;
	int current = end;
	while (current != -1) {
		path.push_back(current);
		current = parent[current];
	}
	reverse(path.begin(), path.end());
	output << "\nShortest Path\n";
	for (int vertex : path) {
		output << buildings[vertex] << endl;
	}
	output << "\nConnections: " << path.size() - 1 << endl;
}

void CampusGraph::connectivityReport(std::ostream& output) const { // display total buildings, total connections, every building tied for highest degree, isolated buildings (or None), and the number of connected components
	if (buildings.empty()) {
		output << "\nConnectivity Report\n";
		output << "Total Buildings: 0\n";
		output << "Total Connections: 0\n";
		return;
	}
	int totalConnections = 0;
	for (size_t i = 0; i < adjacency.size(); i++) {
		totalConnections += adjacency[i].size();
	}
	totalConnections /= 2;
	output << "\nConnectivity Report\n";
	output << "Total Buildings: " << buildings.size() << endl;
	output << "Total Connections: " << totalConnections << endl;
	
	size_t highestDegree = 0;
	for (size_t i = 0; i < adjacency.size(); i++) {
		if (adjacency[i].size() > highestDegree) {
			highestDegree = adjacency[i].size();
		}
	}
	output << "\nHighest Degree Building(s): ";
	for (size_t i = 0; i < adjacency.size(); i++) {
		if (adjacency[i].size() == highestDegree) {
			output << buildings[i] << " (" << highestDegree << ")" << endl;
		}
	}
	output << "\nIsolated Buildings: ";
	bool foundIsolated = false;
	for (size_t i = 0; i < adjacency.size(); i++) {
		if (adjacency[i].empty()) {
			output << buildings[i] << endl;
			foundIsolated = true;
		}
	}
	if (!foundIsolated) {
		output << "None" << endl;
	}
	vector<bool> visited(buildings.size(), false);
	int components = 0;
	for (size_t i = 0; i < buildings.size(); i++) {
		if (!visited[i]) {
			components++;
			queue<int> q;
			visited[i] = true;
			q.push(i);
			while (!q.empty()) {
				int current = q.front();
				q.pop();
				for (int neighbor : adjacency[current]) {
					if (!visited[neighbor]) {
						visited[neighbor] = true;
						q.push(neighbor);
					}
				}
			}
		}
	}
	output << "\nConnected Components: " << components << endl;
}
const std::vector<std::string>& CampusGraph::getBuildings() const {
	return buildings;
}
