#include "Campus_Graph.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <algorithm>
#include <cctype>

using namespace std;

CampusGraph::CampusGraph() {}

string CampusGraph::normalize(const string& text) const {
	string result = text;
	if (!result.empty() && result.back() == '\r') { // remove carriage return
		result.pop_back();
	}
	while (!result.empty() && isspace(result.front())) { // remove front
		result.erase(result.begin());
	}
	while (!result.empty() && isspace(result.back())) { // remove back
		result.pop_back();
	}
	for (int i = 0; i < result.length(); i++) { // lowercase the input
		result[i] = tolower(result[i]);
	}
	return result;
}

int CampusGraph::findBuilding(const string& name) const { // building search
  string target = normalize(name);
  for (int i = 0; i < buildings.size(); i++) {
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
	int count = 0;
	while (getline(input, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (line.empty()) {
			continue;
		}
		
		buildings.push_back(line);
		adjacency.push_back(vector<int>());
		count++;
	}
	cout << count << " building(s) loaded." << endl;
	return true;
}
 
bool CampusGraph::loadConnections(const string& filename) { // loads connections from connections.txt
	ifstream input(filename);
	if (!input) {
		cerr << "Error: could not open " << filename << endl;
		return false;
	}
	string line;
	int loaded = 0;
	int rejected = 0;
	while (getline(input, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (line.empty() || line[0] == '#') {
			continue;
		}
		size_t divider = line.find('|');
		if (divider == string::npos) {
			rejected++;
			continue;
		}
		string buildingA = line.substr(0, divider);
		string buildingB = line.substr(divider + 1);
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
			cout << "Rejected: " << line << " has another duplicate." << endl;
			rejected++;
			continue;
		}
		adjacency[indexA].push_back(indexB);
		adjacency[indexB].push_back(indexA);
		loaded++;
	}
	cout << loaded << " connection(s) loaded." << endl;
	cout << rejected << " record(s) have been rejected." << endl;
	return true;
}

void CampusGraph::displayGraph() const { // displays graph
	if (buildings.empty()) {
		cout << "No buildings in campus graph." << endl;
		return;
	}
	cout << "\nCampus Graph\n";
	for (int i = 0; i < buildings.size(); i++) {
		cout << buildings[i] << ": ";
		if (adjacency[i].empty()) {
			cout << "(no connections)";
		}
		else {
			for (int j = 0; j < adjacency[i].size(); j++) {
				cout << buildings[adjacency[i][j]];
				if (j < adjacency[i].size() - 1) {
					cout << ", ";
				}
			}
		}
		cout << endl;
	}
}

void CampusGraph::displayStatistics() const { // displays graph stats
	int totalConnections = 0;
	for (int i = 0; i < adjacency.size(); i++) {
		totalConnections += adjacency[i].size();
	}
	totalConnections /= 2;
	cout << "\nGraph Statistics\n";
	cout << "Total Buildings: " << buildings.size() << endl;
	cout << "Total Connections: " << totalConnections << endl;
	cout << "\nDegrees\n";
	for (int i = 0; i < buildings.size(); i++) {
		cout << buildings[i] << ": " << adjacency[i].size() << endl;
	}
}

void CampusGraph::bfsReachability() const { // BFS reachability implementation
	string startBuilding;
	cout << "Enter starting building: ";
	getline(cin, startBuilding);
	int start = findBuilding(startBuilding);
	if (start == -1) {
		cout << "Building not found." << endl;
		return;
	}
	vector<bool> visited(buildings.size(), false);
	vector<int> distance(buildings.size(), -1);
	queue<int> q;
	visited[start] = true;
	distance[start] = 0;
	q.push(start);
	int reachableCount = 0;
	cout << "\nReachable Buildings\n";
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		reachableCount++;
		cout << buildings[current] << "( " << distance[current] << ")" << endl;
		for (int neighbor : adjacency[current]) {
			if (!visited[neighbor]) {
				visited[neighbor] = true;
				distance[neighbor] = distance[current] + 1;
				q.push(neighbor);
			}
		}
	}
	cout << "\nReachable: " << reachableCount << " of " << buildings.size() << endl;
}

void CampusGraph::shortestPath() const{ // uses BFS to find the shortest path
	string startBuilding;
	string endBuilding;
	
	cout << "Enter starting building: ";
	getline(cin, startBuilding);
	cout << "Enter destination building: ";
	getline(cin, endBuilding);
	
	int start = findBuilding(startBuilding);
	int end = findBuilding(endBuilding);
	if (start == -1) {
		cout << "Unknown building: " << startBuilding << endl;
		return;
	}
	if (end == -1) {
		cout << "Unknown building: " << endBuilding << endl;
		return;
	if (start == end) {
		cout << "\nPath:\n";
		cout << buildings[start] << endl;
		cout << "Connection: 0\n";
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
		cout << "No path exists" << endl;
		return;
	}
	vector<int> path;
	int current = end;
	while (current != -1) {
		path.push_back(current);
		current = parent[current];
	}
	reverse(path.begin(), path.end());
	cout << "\nShortest Path\n";
	for (int vertex : path) {
		cout << buildings[vertex] << endl;
	}
	cout << "\nConnections: " << path.size() - 1 << endl;
}

void CampusGraph::connectivityReport() const { // display total buildings, total connections, every building tied for highest degree, isolated buildings (or None), and the number of connected components
	if (buildings.empty()) {
		cout << "\nConnectivity Report\n";
		cout << "Total Buildings: 0\n";
		cout << "Total Connections: 0\n";
		return;
	}
	int totalConnections = 0;
	for (size_t i = 0; i < adjacency.size(); i++) {
		totalConnections += adjacency[i].size();
	}
	totalConnections /= 2;
	cout << "\nConnectivity Report\n";
	cout << "Total Buildings: " << buildings.size() << endl;
	cout << "Total Connections: " << totalConnections << endl;
	
	size_t highestDegree = 0;
	for (size_t i = 0; i < adjacency.size(); i++) {
		if (adjacency[i].size() > highestDegree) {
			highestDegree = adjacency[i].size();
		}
	}
	cout << "\nHighest Degree Building(s):";
	for (size_t i = 0; i < adjacency.size(); i++) {
		if (adjacency[i].size() == highestDegree) {
			cout << buildings[i] << " (" << highestDegree << ")" << endl;
		}
	}
	cout << "\nIsolated Buildings:";
	bool foundIsolated = false;
	for (size_t i = 0; i < adjacency.size(); i++) {
		if (adjacency[i].empty()) {
			cout << buildings[i] << endl;
			foundIsolated = true;
		}
	}
	if (!foundIsolated) {
		cout << "None" << endl;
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
				q.pop;
				for (int neighbor : adjacency[current]) {
					if (!visited[neighbor]) {
						visited[neighbor] = true;
						q.push(neighbor);
					}
				}
			}
		}
	}
	cout << "\nConnected Components: " << components << endl;
}
