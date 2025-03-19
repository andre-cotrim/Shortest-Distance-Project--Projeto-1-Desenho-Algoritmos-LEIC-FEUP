//
// Created by Manuel Pedro on 18/03/2025.
//
#include <iostream>
#include "../data_structures/Graph.h"
#include "global.h"

template<class T>
bool driving(Graph<T> * g, const int &origin, const int &dest){
    int countedje = 0;
    for (auto v : g->getVertexSet()) {
        for (auto e : v->getAdj()) countedje++;
    }
    std::cout << "edges count" << countedje << std::endl;
    for (auto v : g->getVertexSet()) {
        for (auto e : v->getAdj()) {
            std::cout << e->getIsWalk()  << '-';
            if (e->getIsWalk()) {

                g->removeBidirectionalEdge(e->getOrig()->getInfo(), e->getDest()->getInfo());
            }
        }
    }
    countedje = 0;
    for (auto v : g->getVertexSet()) {
        for (auto e : v->getAdj()) countedje++;
    }
    std::cout << "edges count" << countedje << std::endl;
    dijkstra(g, origin, dest);
    Vertex<T> * seeing = g->findVertex(dest);
    if (seeing == nullptr) std::cout << "not valid end" << std::endl;
    else {
        std::cout << "seeing is valid" << std::endl;
        std::cout << seeing->getInfo() << '-';
        for (int i = 0; i < 2; i++) {
            std::cout << seeing->getInfo() << '-';
            if (seeing->getPath() == nullptr)std::cout << "no pad forward";
            else seeing = seeing->getPath()->getOrig();
        }
    }
    return true;
}


int main() {
    Graph<int>* myGraph = new Graph<int>;
    std::string vertexFiles = "../graph_data/Locations.csv";
    std::string edgesFile = "../graph_data/Distances.csv";
    parse(myGraph, vertexFiles, edgesFile);
    driving(myGraph, 577, 374);
}