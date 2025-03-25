//
// Created by Manuel Pedro on 18/03/2025.
//
#include <iostream>
#include "../data_structures/Graph.h"
#include "global.h"
#include "parse.h"
#include "terminal.h"

template<class T>
bool driving(Graph<T> * g, const T& origin, const T& dest){

    /*for (Vertex<T>* v : g->getVertexSet()) {
       cout << v->getInfo() << " " << v->getPath() << " " << v->getDrivingDist() << endl;
    }*/


    specificEdgeTypeDijkstra(g, origin, false);
    cout << "Source:" << origin << endl;
    cout << "Destination:"<<dest<< endl;

    Vertex<T> *node=g->findVertex(dest);
    int time= node->getDist();
    cout<<"Best Driving Route:";
    while (node->getInfo()!=origin) {
        cout << node->getInfo() << " ";
        node = node->getPath()->getOrig();
    }
    cout <<"("<< time <<")"<< endl;
    //se for none o fim, nao ha path
    //meter numa stack e inverter
}

//main function
int main() {
    Graph<int> myGraph;
    std::string vertexFiles = "../graph_data/testingLocations.csv";
    std::string edgesFile = "../graph_data/testingDistances.csv";
    parse(&myGraph, vertexFiles, edgesFile);
    terminal(&myGraph);
}