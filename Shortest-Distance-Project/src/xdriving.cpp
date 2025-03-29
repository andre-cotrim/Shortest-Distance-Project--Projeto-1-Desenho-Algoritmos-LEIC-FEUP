//
// Created by Manuel Pedro on 18/03/2025.
//
#include <iostream>
#include <stack>
#include "../data_structures/Graph.h"
#include "global.h"
#include "parse.h"
#include "terminal.h"
/*
template<class T>
bool driving(Graph<T> * g, const T& origin, const T& dest){
    list<Edge<T> *> res;
    Vertex<T> *nodeRes;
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
    getPath(g,origin,dest,res);
    for (Edge<T> *edge : res) {
        nodeRes= edge->getOrig();
        nodeRes->setShouldBeAvoided(true);
        cout << nodeRes->getInfo() << ",";
    }
    cout<< dest<< "(" << time <<")" << endl;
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

    list<Edge<T> *> res;
    int time = dijkstraIncludeVertex(g,origin,include,dest,true,res); // ta mal

    cout << "Source:" << origin << endl;
    cout << "Destination:"<<dest<< endl;

    cout<<"RestrictDrivingRoute:";
    if (res.empty()) {
        cout << "none" << endl;
        return false;
    }
    for (Edge<T> *edge : res) {
        cout << edge->getOrig()->getInfo() <<",";
    }
    cout << res.back()->getDest()->getInfo();
    cout<< "(" << time <<")" << endl;
    g->resetShouldBeAvoided();
}*/
//main function
int main(int argc, char* argv[]) {

    if (argc != 5) {
        std::cerr << "Uso incorreto. O formato correto é:\n";
        std::cerr << argv[0] << " <tipo> <arquivo_vertices> <arquivo_arestas>\n";
        return 1;
    }

    cout << argv[1] << endl;
    string type = argv[1];
    if (type=="independent") {
        type ="1";
    }else if (type=="restricted") {
        type="2";
    }else if (type == "environment-friendly") {
        type="3";
    }else {
        cout<< "wrong routePlaning" << endl;
        return 1;
    }

    Graph<int> myGraph;
    std::string vertexFiles = "../graph_data/"+string(argv[2]);
    std::string edgesFile = "../graph_data/"+string(argv[3]);
    string inputFile = argv[4];
    parse(&myGraph, vertexFiles, edgesFile);
    terminal(&myGraph, type, inputFile);
}