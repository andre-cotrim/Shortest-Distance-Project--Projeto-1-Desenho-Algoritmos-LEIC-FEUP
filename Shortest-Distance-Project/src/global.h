//
// Created by Manuel Pedro on 18/03/2025.
//
#ifndef GLOBAL_H
#define GLOBAL_H

#include <fstream>
#include <sstream>
#include "../data_structures/Graph.h"
#include <string>
#include <iostream>
#include <algorithm>
#include <list>
using namespace std;


template <class T>
bool relax(Edge<T> *edge) { // d[u] + w(u,v) < d[v]
    return edge->getOrig()->getDist() + edge->getWeight() < edge->getDest()->getDist();
}

template<class T>
bool dijkstra(Graph<T> * g, const int &origin, const int &dest) {
    MutablePriorityQueue<Vertex<T>> q;
    for (Vertex<T> *v : g->getVertexSet()) {
        v->setDist(INF);
        v->setPath(nullptr);
        v->setVisited(false);
        v->setProcessing(false);
        q.insert(v);
    }
    Vertex<T> *vertex = g->findVertex(origin);
    vertex->setDist(0);
    q.decreaseKey(vertex);
    while (!q.empty()){
        vertex = q.extractMin();
        if (vertex->getInfo()==dest) {
            return true;
        }
        vertex->setVisited(true);
        for (Edge<T> *edge : vertex->getAdj()) {
            Vertex<T> *dest = edge->getDest();
            if (!dest->isVisited() && relax(edge)) {
                dest->setDist(edge->getWeight() + vertex->getDist());
                dest->setPath(edge);
                q.decreaseKey(dest);
            }
        }
    }
    return false;
}

template <class T>
std::vector<T> getPath(Graph<T> * g, const int &origin, const int &dest) {

    list<T> res;
    dijkstra(g,origin, dest);
    Vertex<T> *vertex = g->findVertex(dest);

    while (vertex != g->findVertex(origin)){
        res.push_front(vertex->getInfo());
        vertex = vertex->getPath()->getOrig();
    }

    res.push_front(vertex->getInfo());

    return std::vector<T>(res.begin(), res.end());
}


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
        if (tokens[2] != "X") g->addEdge(g->getVertex(tokens[0])->getInfo(), g->getVertex(tokens[1])->getInfo(), stod(tokens[2]), false);
        //for the walking edges
        if (tokens[3] != "X") g->addEdge(g->getVertex(tokens[0])->getInfo(), g->getVertex(tokens[1])->getInfo(), stod(tokens[3]), true);
    }
    input.close();
    return true;
}

#endif //GLOBAL_H
