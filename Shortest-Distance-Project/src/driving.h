//
// Created by Manuel Pedro on 27/03/2025.
//

#ifndef DRIVING_H
#define DRIVING_H

#include <iostream>
#include <stack>
#include "../data_structures/Graph.h"
#include "global.h"

/**
 * @brief Finds the best driving route from origin to destination using Dijkstra's algorithm.
 *
 * Only made for the problem where only driving is going to be used
 * This function calculates the shortest path based on driving distance, prints the route, and marks the visited vertices.
 * If no route is found, it prints "none".
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph.
 * @param origin The starting vertex.
 * @param dest The destination vertex.
 * @return `true` if a route is found, `false` otherwise.
 *
 * O((V + E) log V)
 */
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

/**
 * @brief Finds an alternative driving route after avoiding previously used vertices using a class variable called ShouldBeAvoided.
 *
 * This function recalculates the shortest path using Dijkstra’s algorithm while avoiding vertices from the previous route.
 * If no alternative route is found, it prints "none".
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph.
 * @param origin The starting vertex.
 * @param dest The destination vertex.
 * @return `true` if an alternative route is found, `false` otherwise.
 *
 * O((V + E) log V)
 */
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

/**
 * @brief Finds a restricted driving route that includes a specific intermediate vertex.
 *
 * This function calculates a route that must pass through a given vertex and prints the path.
 * If no route is found, it prints "none".
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph.
 * @param origin The starting vertex.
 * @param include The mandatory vertex to pass through.
 * @param dest The destination vertex.
 * @return `true` if a route is found, `false` otherwise.
 *
 * Time complexity: O((V + E) log V)
 */
template <class T>
bool drivingRestricted(Graph<T> * g, const T &origin, const T &include, const T &dest) {
    list<Edge<T> *> res;
    int time = dijkstraIncludeVertex(g,origin,include,dest,true,res);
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
    return true;
}


#endif //DRIVING_H
