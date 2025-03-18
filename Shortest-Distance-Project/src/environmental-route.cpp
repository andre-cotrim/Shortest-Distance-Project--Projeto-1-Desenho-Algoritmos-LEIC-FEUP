// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#include <limits.h>
#include <list>

#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"

template <class T>
void eliminateUntilParkingBFS(Graph<T> * g, const int &origin, const bool &eliminateWalkingEdges);

template <class T>
void eliminateBiggerWalks(Graph<T> * g, const int &origin, const double &maxWalkDist);

using namespace std;
template <class T>
void environmentalDijkstra(Graph<T> * g, const int &origin, const int& dest) {

    // from start node i wanna erase the walking edges
    eliminateUntilParkingBFS(g, origin, true);

    // from end node i wanna erase the driving edges
    eliminateUntilParkingBFS(g, dest, false);

    g->reset();

    MutablePriorityQueue<Vertex<T>> q;

    for (Vertex<T> *v : g->getVertexSet()) {
        q.insert(v);
    }

    Vertex<T> *vertex = g->findVertex(origin);

    if (!vertex) return;
    vertex->setDist(0);
    q.decreaseKey(vertex);

    while (!q.empty()){
        vertex = q.extractMin();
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
}

// this method will eliminate the walking edges from origin
// until all Parking Spots, in a BFS manner if
// eliminateWalkingEdges is true,
// if false, then it will eliminate the driving
template <class T>
void eliminateUntilParkingBFS(Graph<T> * g, const int &origin, const bool &eliminateWalkingEdges) {

    g->reset();

    queue<Vertex<T>*> q;

    Vertex<T> *vertex = g->findVertex(origin);

    if (!vertex) return;

    q.push(vertex);

    vertex->setVisited(true);

    list<Edge<T> *> wantErased;

    while (!q.empty()){
        vertex = q.front();
        q.pop();

        if(vertex->isParking()) {
            continue;
        }

        vector<Edge<T>*> edges = vertex->getAdj();

        for (Edge<T> *edge : edges) {

            Vertex<T> *dest = edge->getDest();

            if (!dest->isVisited() && eliminateWalkingEdges == edge->isWalk()) {
                wantErased.push_back(edge);
                dest->setVisited(true);
                q.push(dest);
            }
        }
    }

    for(Edge<T> *edge : wantErased) {
        g->removeBidirectionalEdge(edge);
    }
}

// I will do a disjkstra from the point orig, where i will delete all the walks (edges) where WalkDist > maxWalkDist
template <class T>
void eliminateBiggerWalks(Graph<T> * g, const int &origin, const double &maxWalkDist) {

    g->reset();

    // FIRST WE DO A DJIKSTRA

    MutablePriorityQueue<Vertex<T>> q;

    for (Vertex<T> *v : g->getVertexSet()) {
        q.insert(v);
    }

    Vertex<T> *vertex = g->findVertex(origin);

    if (!vertex) return;
    vertex->setDist(0);
    q.decreaseKey(vertex);

    while (!q.empty()){
        vertex = q.extractMin();
        vertex->setVisited(true);

        for (Edge<T> *edge : vertex->getAdj()) {

            Vertex<T> *dest = edge->getDest();

            if (!dest->isVisited() && relax(edge) && edge->isWalk()) {
                dest->setDist(edge->getWeight() + vertex->getDist());
                dest->setPath(edge);
                q.decreaseKey(dest);
            }
        }
    }

    list<Edge<T> *> wantErased;

    queue<Vertex<T>*> que;

    g->resetVisited();

    vertex = g->findVertex(origin);

    if(!vertex) return;

    que.push(vertex);

    while (!que.empty()){
        vertex = que.front();
        que.pop();

        vector<Edge<T>*> edges = vertex->getAdj();

        for (Edge<T> *edge : edges) {

            Vertex<T> *dest = edge->getDest();

            if (!dest->isVisited()) {

                dest->setVisited(true);
                que.push(dest);

                if(dest->getDist() > maxWalkDist) {
                    wantErased.push_back(edge);
                }
            }
        }
    }

}

template <class T>
static std::vector<T> getPath(Graph<T> * g, const int &origin, const int &dest) {

    std::list<T> res;
    dijkstra(g,origin);
    Vertex<T> *vertex = g->findVertex(dest);

    while (vertex != g->findVertex(origin)){
        res.push_front(vertex->getInfo());
        vertex = vertex->getPath()->getOrig();
    }

    res.push_front(vertex->getInfo());

    return std::vector<T>(res.begin(), res.end());
}

/// TESTS ///
#include <gtest/gtest.h>
#include <chrono>

template <class T>
 static void checkAllPaths(Graph<T> &g, std::string expected) {
    std::stringstream ss;
    std::vector<Vertex<T> *> vs = g.getVertexSet();
    for(unsigned int i = 0; i < vs.size(); i++) {
        ss << vs[i]->getInfo() << "<-";
        if ( vs[i]->getPath() != nullptr ) {
            ss << vs[i]->getPath()->getOrig()->getInfo();
        }
        ss << "|";
    }
    EXPECT_EQ(expected, ss.str());
}


static void checkSinglePath(std::vector<int> path, std::string expected) {
    std::stringstream ss;
    for(unsigned int i = 0; i < path.size(); i++) {
        ss << path[i] << " ";
    }
    EXPECT_EQ(expected, ss.str());
}

TEST(TP3_Ex4, test_dijkstra) {
    Graph<int> myGraph;

    for(int i = 1; i <= 7; i++)
        myGraph.addVertex(i);

    myGraph.addEdge(1, 2, 2);
    myGraph.addEdge(1, 4, 7);
    myGraph.addEdge(2, 4, 3);
    myGraph.addEdge(2, 5, 5);
    myGraph.addEdge(3, 1, 2);
    myGraph.addEdge(3, 6, 5);
    myGraph.addEdge(4, 3, 1);
    myGraph.addEdge(4, 5, 1);
    myGraph.addEdge(4, 6, 6);
    myGraph.addEdge(4, 7, 4);
    myGraph.addEdge(5, 7, 2);
    myGraph.addEdge(6, 4, 3);
    myGraph.addEdge(7, 6, 4);

    environmentalDijkstra(&myGraph, 3);
    checkAllPaths(myGraph, "1<-3|2<-1|3<-|4<-2|5<-4|6<-3|7<-5|");

    environmentalDijkstra(&myGraph, 1);
    checkAllPaths(myGraph, "1<-|2<-1|3<-4|4<-2|5<-4|6<-4|7<-5|");
    checkSinglePath(getPath(&myGraph, 1, 7), "1 2 4 5 7 ");

    environmentalDijkstra(&myGraph,5);
    checkSinglePath(getPath(&myGraph, 5, 6), "5 7 6 ");

    environmentalDijkstra(&myGraph, 7);
    checkSinglePath(getPath(&myGraph, 7, 1), "7 6 4 3 1 ");
}