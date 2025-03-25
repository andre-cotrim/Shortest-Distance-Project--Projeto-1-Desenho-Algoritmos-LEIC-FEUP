#include <fstream>
#include <sstream>
#include "../data_structures/Graph.h"
#include <string>
#include <iostream>
#include <algorithm>
#include "global.h"
#include "parse.h"

using namespace std;
// template<class T>
// bool parse(Graph<T>* g, std::string vertexFiles, std::string edgesFile) {
//     ifstream input(vertexFiles);
//     if (!input.is_open()) return false;
//     string line;
//     getline(input, line);
//     while(getline(input, line)) {
//         stringstream ss(line);
//         string token;
//         vector<string> tokens;
//         while(getline(ss, token, ',')) {
//             tokens.push_back(token);
//         }
//
//         g->addVertex(tokens[0], stoi(tokens[1]), tokens[2], tokens[3] == "1");
//     }
//     input.close();

// template<class T>
// bool parse(Graph<T>* g, std::string vertexFiles, std::string edgesFile) {
//     ifstream input(vertexFiles);
//     if (!input.is_open()) return false;
//     string line;
//     getline(input, line);
//     while(getline(input, line)) {
//         stringstream ss(line);
//         string token;
//         vector<string> tokens;
//         while(getline(ss, token, ',')) {
//             tokens.push_back(token);
//         }
//
//         g->addVertex(tokens[0], stoi(tokens[1]), tokens[2], tokens[3] == "1");
//     }
//     input.close();
//
//     input = ifstream(edgesFile);
//     if (!input.is_open()) return false;
//     getline(input, line);
//     while(getline(input, line)) {
//         stringstream ss(line);
//         string token;
//         vector<string> tokens;
//         while(getline(ss, token, ',')) {
//             tokens.push_back(token);
//         }
//         //check if there is a vertex with which of the codes
//         if (g->getVertex(tokens[0]) == nullptr && g->getVertex(tokens[1]) == nullptr) return false;
//         //for the driving edges
//         if (tokens[2] != "X") g->addBidirectionalEdge(g->getVertex(tokens[0])->getInfo(), g->getVertex(tokens[1])->getInfo(), stod(tokens[2]), false, false);
//         //for the walking edges
//         if (tokens[3] != "X") g->addBidirectionalEdge(g->getVertex(tokens[0])->getInfo(), g->getVertex(tokens[1])->getInfo(), stod(tokens[3]), true, false);
//     }
//     input.close();
//     return true;
// }

// TESTS
#include <gtest/gtest.h>
#include <chrono>

TEST(GraphLoadingTest, TestParsing) {
    Graph<int> myGraph;
    std::string vertexFiles = "../graph_data/Locations.csv";
    std::string edgesFile = "../graph_data/Distances.csv";

    EXPECT_TRUE(parse(&myGraph, vertexFiles, edgesFile));  // Expect the graph to load successfully
}