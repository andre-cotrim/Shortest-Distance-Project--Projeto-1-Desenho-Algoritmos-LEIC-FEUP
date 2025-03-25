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
#include "global.h"

using namespace std;
template<class T>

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
