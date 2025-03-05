#include <fstream>
#include <sstream>
#include "../data_structures/Graph.h"
#include <string>
#include <iostream>
#include <algorithm>

using namespace std;

int main() {

    Graph<int> g;

    ifstream input("../graph_data/Locations.csv");

    string line;

    while(getline(input, line)) {

        stringstream ss(line);

        string token;

        vector<string> tokens;

        while(getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        g.addVertex(tokens[0], stoi(tokens[1]), tokens[2], tokens[3] == "1");

    }

    input = ifstream("../graph_data/Distance.csv");

    while(getline(input, line)) {

        stringstream ss(line);

        string token;

        vector<string> tokens;

        while(getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        g.addEdge(tokens[0], tokens[1], stoi(tokens[2]), stoi(tokens[3]));

    }


}