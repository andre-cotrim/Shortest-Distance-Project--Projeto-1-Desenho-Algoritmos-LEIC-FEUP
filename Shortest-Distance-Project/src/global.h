//
// Created by Manuel Pedro on 18/03/2025.
//
#ifndef GLOBAL_H
#define GLOBAL_H

#include <fstream>
#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"
#include <list>

// TESTS

// template <class T>
// static void checkAllPaths(Graph<T> &g, std::string expected);
//
// template <class T>
// static void checkSinglePath(std::vector<T> path, std::string expected);

template<class T>
struct parkingVertex {
    Vertex<T>* vertex;
    double drivingDistance;
    double walkingDistance;
};

template<class T>
struct drivingWalkingRes {
    parkingVertex<T>* parkingVertex;
    std::list<T> drivingPath;
    std::list<T> walkingPath;
};

template <class T>
bool relaxParking(const parkingVertex<T>* curr, const parkingVertex<T>* best) {
    return curr->drivingDistance + curr->walkingDistance < best->drivingDistance + best->walkingDistance;
}

/**
 * @brief Checks if an edge can be relaxed during Dijkstra's algorithm.
 *
 * Relaxation is performed if the distance to the destination vertex can be minimized
 * by passing through the origin vertex via the given edge.
 *
 * @tparam T The type of the vertex identifiers.
 * @param edge Pointer to the edge being checked for relaxation.
 * @return True if the edge should be relaxed, otherwise false.
 */
template <class T>
bool relax(Edge<T> *edge) { // d[u] + w(u,v) < d[v]
    return edge->getOrig()->getDist() + edge->getWeight() < edge->getDest()->getDist();
}

/**
 * @brief Runs Dijkstra's algorithm on the graph, considering a specific edge type.
 *
 * This function finds the shortest path from the origin vertex, considering either
 * driving or walking distances, depending on the value of `currSeeingWalking`.
 * It also avoids edges and vertices marked to be avoided.
 * O(V (E + V)(log(V)) )
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph on which Dijkstra's algorithm is executed.
 * @param origin The starting vertex for the shortest path computation.
 * @param currSeeingWalking If true, the algorithm considers walking distances; otherwise, it considers driving distances.
 */
template<class T>
void specificEdgeTypeDijkstra(Graph<T> * g, const T &origin, const bool& currSeeingWalking) {
    g->reset();
    g->setCurrSeeingWalking(currSeeingWalking);
    MutablePriorityQueue<Vertex<T> > q;
    Vertex<T> *vertex = g->findVertex(origin);
    if (!vertex) return;
    vertex->setDist(0);
    for (Vertex<T> *v : g->getVertexSet()) {
        q.insert(v);
    }
    while (!q.empty()){
        vertex = q.extractMin();
        vertex->setVisited(true);

        for (Edge<T> *edge : vertex->getAdj()) {
            Vertex<T> *dest = edge->getDest();

            if (!edge->getShouldBeAvoided() && !dest->getShouldBeAvoided() && !dest->isVisited() && relax(edge)) {
                dest->setDist(edge->getWeight() + vertex->getDist());
                dest->setPath(edge);
                q.decreaseKey(dest);
            }
        }
    }
}

// This method will find the best parking spot, and will call on the previous djikstra method
template<class T>
void specificEdgeTypeParkingDijkstra(Graph<T> * g, const T &origin, const T& end, const double& maxWalk, parkingVertex<T>* bestParking) {

    g->reset();

    std::list<parkingVertex<T>*> parkingVertices;

    Vertex<T> * orig = g->findVertex(origin);

    Vertex<T> * dest = g->findVertex(end);

    if(!orig || !dest) return;

    for(Vertex<T>* v : g->getVertices()) {
        if(v->getIsParking()) {
            parkingVertices.push_back(parkingVertex<T>(v, INF, INF));
        }
    }

    T originInfo = orig->getInfo();

    // Dijkstra that starts at orig and only traverses driving edges
    specificEdgeTypeDijkstra(g, orig, false);

    // need to save this
    // AGORA QUERO GUARDAR ISTO

    for(parkingVertex<T>* v : parkingVertices) {
        v->drivingDistance = v->vertex->getDist();
    }

    g->reset();

    // Djikstra that starts at dest and only traverses walking edges
    // This gives us the possible solution, since all edges are bidirectional
    specificEdgeTypeDijkstra(g, dest, true);

    for(parkingVertex<T>* v : parkingVertices) {
        v->walkingDistance = v->vertex->getDist();
    }

    for(const parkingVertex<T>* v : parkingVertices) {
        if(v->walkingDistance > maxWalk) {
            continue;
        }
        else if(bestParking == nullptr || relaxParking(&v, bestParking)) {
            bestParking = &v;
        }
    }

}

template<class T>
void getPathVerticesInfo(std::list<Edge<T> *>& path, std::list<T>& pathInfo) {

    if(path.empty()) {
        return;
    }

    pathInfo.push_back(path.front()->getOrig()->getInfo());

    for(Edge<T> *e : path) {
        pathInfo.push_back(e->getDest()->getInfo());
    }
}

template <class T>
void getPath(Graph<T> * g, const T &origin, const T &dest, std::list<Edge<T> *>& path) {

    Vertex<T> *vertex = g->findVertex(dest);
    Vertex<T> * orig = g->findVertex(origin);
    if(!orig || !vertex) {
        return;
    }
    while (vertex != orig){
        path.push_front(vertex->getPath());
        vertex = vertex->getPath()->getOrig();
    }

    // res.push_front(vertex->getInfo());
}

// STILL NEED TO FIX SOME BUGS RELATED TO THE EDGES ORDER
// HAD TO USE THIS OPPOSITE / WEIRD ORDER SO THAT IN THE END THE EDGES ARE ORDERED
template <class T>
int dijkstraIncludeVertex(Graph<T> * g, const T &origin, const T &include, const T &dest, bool isOnlyDriving, std::list<Edge<T> *>& path) {
    // no include
    // ISTO ESTA MAL NAO PODE SER ASSIM
    // PODE GERAR ERROS
    if (include==0) {
        specificEdgeTypeDijkstra(g, origin, false);
        getPath(g, origin, dest, path);
        return g->findVertex(dest)->getDist();
    }
    else{
        g->reset();

        std::list<Edge<T> *> path1;
        specificEdgeTypeDijkstra(g, origin, false);

        getPath(g, origin, include, path1);

        int time= g->findVertex(include)->getDist();
        g->reset();

        std::list<Edge<T> *> path2;

        // IF ITS DRIVING ROUTE, THEN IT WILL GO FOR DRIVING
        // IF ITS NON DRIVING ROUTE (SO WALK), IT WILL GO FOR WALK

        specificEdgeTypeDijkstra(g, include, !isOnlyDriving);

        getPath(g, include, dest, path2);

        path.splice(path.end(), path1);

        path.splice(path.end(), path2);
        time +=g->findVertex(dest)->getDist();
        return time;
    }
}
#endif //GLOBAL_H
