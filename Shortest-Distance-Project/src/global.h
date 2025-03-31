//
// Created by Manuel Pedro on 18/03/2025.
//
#ifndef GLOBAL_H
#define GLOBAL_H

#include <fstream>
#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"
#include <list>
#include <vector>


/**
 * @brief Represents a parking vertex in a pathfinding algorithm.
 *
 * @tparam T The type of the vertex data.
 *
 * @details This structure stores information about a parking vertex, including:
 * - A pointer to the actual graph vertex (`vertex`).
 * - The driving distance (`drivingDistance`).
 * - The walking distance (`walkingDistance`).
 * - The path taken while driving (`drivingPath`).
 * - The path taken while walking (`walkingPath`).
 *
 * It is used in shortest path algorithms to track parking options and their associated travel distances.
 */
template<class T>
struct parkingVertex {
    Vertex<T>* vertex;
    double drivingDistance;
    double walkingDistance;
    std::list<Edge<T> *> drivingPath;
    std::list<Edge<T> *> walkingPath;
    parkingVertex(Vertex<T>* v, double dDistance, double wDistance, std::list<Edge<T> *> dPath, std::list<Edge<T> *> wPath):vertex(v), drivingDistance(dDistance), walkingDistance(wDistance), drivingPath(dPath), walkingPath(wPath){}
};

/**
 * @brief Compares two parking vertices to determine if the current one offers a shorter total distance.
 *
 * @tparam T The type of the vertex data.
 * @param curr Pointer to the current parking vertex being evaluated.
 * @param best Pointer to the best parking vertex found so far.
 * @return true If the total travel distance (driving + walking) of `curr` is shorter than `best`.
 * @return false Otherwise.
 *
 * Time complexity: O(1)
 */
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
 *
 * Time complexity: O(1)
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
 *
 * Time complexity: O((V + E) log V)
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

/**
 * @brief Finds the best parking vertex based on driving and walking distances.
 *
 * @tparam T The type of the vertex data.
 * @param g Pointer to the graph containing the vertices and edges.
 * @param origin The starting location (vehicle's starting point).
 * @param end The final destination location.
 * @param maxWalk The maximum walking distance allowed after parking.
 * @return parkingVertex<T>* Pointer to the best parking vertex, or nullptr if no valid parking is found.
 *
 * @details This function performs a specialized Dijkstra's algorithm twice:
 * - First, it calculates the shortest **driving distance** from `origin` to all parking nodes.
 * - Then, it calculates the shortest **walking distance** from each parking node to `end`.
 * It selects the **best parking vertex** based on the sum of driving and walking distances, ensuring the walking distance does not exceed `maxWalk`.
 *
 * Time complexity: O((V + E) log V)
 */
template<class T>
parkingVertex<T>* specificEdgeTypeParkingDijkstra(Graph<T> * g, const T& origin, const T& end, const double& maxWalk) {
    g->reset();
    std::vector<parkingVertex<T>*> parkingVertices;
    Vertex<T> * orig = g->findVertex(origin);
    Vertex<T> * dest = g->findVertex(end);
    if(!orig || !dest) return nullptr;
    for(Vertex<T>* v : g->getVertexSet()){
        if(v->getIsParking() && !v->getShouldBeAvoided()) {
            parkingVertices.push_back(new parkingVertex<T> (v, INF, INF, {}, {}));
        }
    }
    specificEdgeTypeDijkstra(g, origin, false);
    for(parkingVertex<T>* v : parkingVertices) {
        dest = g->findVertex(v->vertex->getInfo());
        v->drivingDistance = v->vertex->getDist();
        while (dest != g->findVertex(origin) && dest->getPath() != nullptr) {
            v->drivingPath.push_front(dest->getPath());
            dest = dest->getPath()->getOrig();
        }
    }

    g->reset();
    specificEdgeTypeDijkstra(g, end, true);
    dest = g->findVertex(end);
    for(parkingVertex<T>* v : parkingVertices) {
        dest = g->findVertex(v->vertex->getInfo());
        v->walkingDistance = v->vertex->getDist();
        while (dest != g->findVertex(end)) {
            v->walkingPath.push_front(dest->getPath());
            dest = dest->getPath()->getOrig();
        }
    }

    parkingVertex<T>* bestParking = nullptr;
    for(parkingVertex<T>* v : parkingVertices) {
        if (maxWalk > v->walkingDistance) {
            if (bestParking == nullptr){
                bestParking = v;
            }
            else if (relaxParking(v, bestParking)) {
                bestParking = v;
            }
        }
    }

    for (parkingVertex<T>* v : parkingVertices) {
        if (v != bestParking) {
            delete v;
        }
    }
    return bestParking;
}

/**
 * @brief Gets the vertex information of a path.
 *
 * @tparam T The type of the vertex identifiers.
 * @param path The list of edges that make up the path.
 * @param pathInfo The list of vertex ids of the path.
 *
 * Time complexity: O(V)
 */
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

/**
 * @brief Gets the path between two vertices.
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph.
 * @param origin The starting vertex.
 * @param dest The destination vertex.
 * @param path The list of edges that make up the path.
 *
 * Time complexity: O(V)
 */
template <class T>
void getPath(Graph<T> * g, const T &origin, const T &dest, std::list<Edge<T> *>& path) {

    Vertex<T> *vertex = g->findVertex(dest);
    Vertex<T> * orig = g->findVertex(origin);
    if(!orig || !vertex) {
        return;
    }
    while (vertex != orig){
        path.push_front(vertex->getPath());
        if (vertex->getPath() == nullptr) return;
        vertex = vertex->getPath()->getOrig();
    }
}

/**
 * @brief Runs Dijkstra's algorithm including a specific vertex.
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph.
 * @param origin The starting vertex.
 * @param include The vertex to be included in the path.
 * @param dest The destination vertex.
 * @param isOnlyDriving If true, considers only driving distances.
 * @param path The list of edges that make up the path.
 * @return The total distance of the path.
 *
 * Time complexity: O((V + E) log V)
 */
template <class T>
int dijkstraIncludeVertex(Graph<T> * g, const T &origin, const T &include, const T &dest, bool isOnlyDriving, std::list<Edge<T> *>& path) {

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

        specificEdgeTypeDijkstra(g, include, !isOnlyDriving);

        getPath(g, include, dest, path2);

        path.splice(path.end(), path1);

        path.splice(path.end(), path2);
        time +=g->findVertex(dest)->getDist();
        return time;
    }
}
#endif //GLOBAL_H
