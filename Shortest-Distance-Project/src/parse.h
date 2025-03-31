//
// Created by Miguel Souto on 20/03/2025.
//

#ifndef PARSE_H
#define PARSE_H

#include <fstream>
#include <sstream>
#include "../data_structures/Graph.h"
#include <string>
#include <iostream>
#include <algorithm>

using namespace std;
template<class T>

/**
 * @brief Parses vertex and edge data from CSV files and populates the graph.
 *
 * This function reads two files: one for vertices and another for edges.
 * It extracts necessary information and adds vertices and edges to the graph.
 *
 * @tparam T The type of the graph vertices.
 * @param g Pointer to the graph object where the data will be stored.
 * @param vertexFiles Path to the CSV file containing vertex data.
 * @param edgesFile Path to the CSV file containing edge data.
 * @return `true` if the files were successfully parsed and data added to the graph, `false` otherwise.
 *
 * Time complexity: O(V + E)
 */
bool parse(Graph<T>* g, std::string vertexFiles, std::string edgesFile) {
    ifstream input(vertexFiles);
    if (!input.is_open()) return false;
    string line;
    getline(input, line);
    while(getline(input, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        g->addVertex(tokens[0], stoi(tokens[1]), tokens[2], tokens[3] == "1");
    }

    input.close();

    input = ifstream(edgesFile);
    if (!input.is_open()) return false;
    getline(input, line);
    while(getline(input, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while(getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        //check if there is a vertex with which of the codes
        if (g->getVertex(tokens[0]) == nullptr && g->getVertex(tokens[1]) == nullptr) return false;
        //for the driving edges

        double drivingWeight;
        double walkingWeight;

        if (tokens[2] == "X") {
            drivingWeight = INF;
        }
        else {
            drivingWeight = stod(tokens[2]);
        }
        //for the walking edges
        if (tokens[3] == "X") {
            walkingWeight = INF;
        }
        else {
            walkingWeight = stod(tokens[3]);
        }

        g->addBidirectionalEdge(g->getVertex(tokens[0])->getInfo(), g->getVertex(tokens[1])->getInfo(), drivingWeight, walkingWeight, false);
    }

    input.close();
    return true;
}

#endif //PARSE_H
