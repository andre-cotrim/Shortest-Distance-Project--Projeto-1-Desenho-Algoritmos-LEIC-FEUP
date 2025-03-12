// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#include <limits.h>

#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"

using namespace std;

template <class T>
bool relax(Edge<T> *edge) { // d[u] + w(u,v) < d[v]
    return edge->getOrig()->getDist() + edge->getWeight() < edge->getDest()->getDist();
}

template <class T>
void dijkstra(Graph<T> * g, const int &origin) {
    MutablePriorityQueue<Vertex<T>> q;
    for (Vertex<T> *v : g->getVertexSet()) {
        v->setDist(INT_MAX);
        v->setPath(nullptr);
        v->setVisited(false);
        v->setProcessing(false);
    }
    Vertex<T> *vertex = g->findVertex(origin);
    if (!vertex) return;
    q.insert(vertex);
    vertex->setDist(0);
    vertex->setProcessing(true);
    while (!q.empty()){
        vertex = q.extractMin();
        vertex->setVisited(true);
        for (Edge<T> *edge : vertex->getAdj()) {
            Vertex<T> *dest = edge->getDest();
            if (!dest->isVisited() && relax(edge)) {
                dest->setDist(edge->getWeight()+vertex->getDist());
                dest->setPath(edge);
                if (dest->isProcessing()==true) {
                    q.decreaseKey(dest);
                }else {
                    q.insert(dest);
                    dest->setProcessing(true);
                }
            }
        }
    }
}

template <class T>
static std::vector<T> getPath(Graph<T> * g, const int &origin, const int &dest) {
    std::vector<T> res;
    dijkstra(g,origin);
    Vertex<T> *vertex = g->findVertex(dest);
    while (vertex!=g->findVertex(origin)){
        res.push_back(vertex->getInfo());
        vertex = vertex->getPath()->getOrig();
    }
    res.push_back(vertex->getInfo());
    reverse(res.begin(),res.end());
    return res;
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

/*TEST(TP3_Ex4, test_dijkstra) {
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

    dijkstra(&myGraph, 3);
    checkAllPaths(myGraph, "1<-3|2<-1|3<-|4<-2|5<-4|6<-3|7<-5|");

    dijkstra(&myGraph, 1);
    checkAllPaths(myGraph, "1<-|2<-1|3<-4|4<-2|5<-4|6<-4|7<-5|");
    checkSinglePath(getPath(&myGraph, 1, 7), "1 2 4 5 7 ");

    dijkstra(&myGraph,5);
    checkSinglePath(getPath(&myGraph, 5, 6), "5 7 6 ");

    dijkstra(&myGraph, 7);
    checkSinglePath(getPath(&myGraph, 7, 1), "7 6 4 3 1 ");
}*/