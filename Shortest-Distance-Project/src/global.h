//
// Created by Manuel Pedro on 18/03/2025.
//
#ifndef GLOBAL_H
#define GLOBAL_H

#include <fstream>
#include <sstream>
#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"
#include <string>
#include <iostream>
#include <algorithm>
#include <list>

template <class T>
bool relax(Edge<T> *edge);

template <class T>
void specificEdgeTypeDijkstra(Graph<T> * g, const int &origin, const bool& isWalk);

template <class T>
static std::vector<T> getPath(Graph<T> * g, const int &origin, const int &dest);

template<class T>
bool parse(Graph<T>* g, std::string vertexFiles, std::string edgesFile);

// TESTS

template <class T>
static void checkAllPaths(Graph<T> &g, std::string expected);

template <class T>
static void checkSinglePath(std::vector<T> path, std::string expected);

#endif //GLOBAL_H
