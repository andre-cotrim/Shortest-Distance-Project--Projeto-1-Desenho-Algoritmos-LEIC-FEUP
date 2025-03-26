//
// Created by Manuel Pedro on 18/03/2025.
//
#include <iostream>
#include <stack>
#include "../data_structures/Graph.h"
#include "global.h"
#include "parse.h"
#include "terminal.h"

template<class T>
bool driving(Graph<T> * g, const T& origin, const T& dest){
    stack<int> res;
    int nodeStack;
    specificEdgeTypeDijkstra(g, origin, false);
    cout << "Source:" << origin << endl;
    cout << "Destination:"<<dest<< endl;

    cout<<"Best Driving Route:";
    Vertex<T> *node=g->findVertex(dest);
    if (node->getDist()==INF) {
        cout << "none" << endl;
        return false;
    }
    int time= node->getDist();
    while (node->getInfo()!=origin) {
        res.push( node->getInfo());
        node = node->getPath()->getOrig();
    }
    cout << origin<<",";
    while (res.size()>1) {
        nodeStack = res.top();
        cout << nodeStack << ",";
        res.pop();
        g->findVertex(nodeStack)->setShouldBeAvoided(true);
    }
    cout << res.top();
    cout<< "(" << time <<")" << endl;
    alternativeRoute(g,origin,dest);
    return true;
}

template <class T>
bool alternativeRoute(Graph<T> * g, const T& origin, const T& dest) {
    stack<int> res;
    int nodeStack;
    specificEdgeTypeDijkstra(g, origin, false);
    cout<<"Alternative Driving Route:";
    Vertex<T> *node=g->findVertex(dest);
    if (node->getDist()==INF) {
        cout << "none" << endl;
        return false;
    }
    int time= node->getDist();
    while (node->getInfo()!=origin) {
        res.push(node->getInfo());
        node = node->getPath()->getOrig();
    }
    cout << origin<<",";
    while (res.size()>1) {
        nodeStack = res.top();
        cout << nodeStack << ",";
        res.pop();
    }

    cout << res.top();
    cout<< "(" << time <<")" << endl;
    g->resetShouldBeAvoided();
    return true;
}

template <class T>
bool drivingRestricted(Graph<T> * g, const T &origin, const T &include, const T &dest) {
    int nodeStack;
    list<Edge<T>> res;
    res = dijkstraIncludeVertex(g,origin,include,dest,true);//miguel
    cout << "Source:" << origin << endl;
    cout << "Destination:"<<dest<< endl;
    Vertex<T> *node=g->findVertex(dest);

    cout<<"RestrictDrivingRoute:";
    if (node->getDist()==INF) {
        cout << "none" << endl;
        return false;
    }
    int time= node->getDist();
    while (node->getInfo()!=origin) {
        res.push( node->getInfo());
        node = node->getPath()->getOrig();
    }
    cout << origin<<",";
    while (res.size()>1) {
        nodeStack = res.top();
        cout << nodeStack << ",";
        res.pop();
        g->findVertex(nodeStack)->setShouldBeAvoided(true);
    }
    cout << res.top();
    cout<< "(" << time <<")" << endl;
    g->resetShouldBeAvoided();
}
//main function
int main() {
    Graph<int> myGraph;
    std::string vertexFiles = "../graph_data/testingLocations.csv";
    std::string edgesFile = "../graph_data/testingDistances.csv";
    parse(&myGraph, vertexFiles, edgesFile);
    terminal(&myGraph);
}