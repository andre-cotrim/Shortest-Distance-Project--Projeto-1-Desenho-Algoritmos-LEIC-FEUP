/*
// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#include <limits.h>
#include <list>
#include "global.h"
#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"
#include "global.h"


template <class T>
bool relax(Edge<T> *edge) { // d[u] + w(u,v) < d[v]
    return edge->getOrig()->getDist() + edge->getWeight() < edge->getDest()->getDist();
}

template<class T>
void dijkstra(Graph<T> * g, const int &origin, const int &dest) {
    MutablePriorityQueue<Vertex<T>> q;

    for (Vertex<T> *v : g->getVertexSet()) {
        v->setDist(INF);
        v->setPath(nullptr);
        v->setVisited(false);
        v->setProcessing(false);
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

template <class T>
std::vector<T> getPath(Graph<T> * g, const int &origin, const int &dest) {

    std::list<T> res;
    dijkstra(g,origin, dest);
    Vertex<T> *vertex = g->findVertex(dest);

    while (vertex != g->findVertex(origin)){
        res.push_front(vertex->getInfo());
        vertex = vertex->getPath()->getOrig();
    }

    res.push_front(vertex->getInfo());

    return std::vector<T>(res.begin(), res.end());
}
*/




