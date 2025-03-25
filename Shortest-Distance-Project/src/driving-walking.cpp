// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#include <climits>
#include <list>
#include <vector>
#include "global.h"
#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"

using namespace std;

// template<class T>
// struct parkingVertex {
//     Vertex<T>* vertex;
//     double drivingDistance;
//     double walkingDistance;
// };

template<class T>
void drivingWalking(Graph<T>* g, const T& orig, const T& dest, const double& maxWalk) {

    list<parkingVertex<T>> parkingVertices;

    for(Vertex<T>* v : g->getVertices()) {
        if(v->getIsParking()) {
            parkingVertices.push_back({v, 0, 0});
        }
    }

    T originInfo = orig->getInfo();

    // Dijkstra that starts at orig and only traverses driving edges
    specificEdgeTypeDijkstra(g, orig, false);

    // need to save this
    // AGORA QUERO GUARDAR ISTO

    for(parkingVertex<T>& v : parkingVertices) {
        v.drivingDistance = v.vertex->getDist();
    }

    // Djikstra that starts at dest and only traverses walking edges
    // This gives us the possible solution, since all edges are bidirectional
    specificEdgeTypeDijkstra(g, dest, true);

    for(parkingVertex<T>& v : parkingVertices) {
        v.walkingDistance = v.vertex->getDist();
    }

    parkingVertex<T>* bestParking = nullptr;

    for(const parkingVertex<T>& v : parkingVertices) {
        if(v.walkingDistance > maxWalk) {
            continue;
        }
        else if(bestParking == nullptr || relaxParking(v, bestParking)) {
            bestParking = &v;
        }
    }

    if(bestParking == nullptr) {
        // THEN THERE IS NO OTHER BEST PARK AND WE MUST DO THE OTHER ALGO
        // WE MUST RESET THE AVOIDS
        g->resetShouldBeAvoided();
        // after this, i want to see the one

        // calculate the first and second to first ways

        specificEdgeTypeDijkstra(g, orig, false);

        list<Edge<T> *> path = getPath(g, orig->getInfo, bestParking);

        specificEdgeTypeDijkstra(g, dest, true);

        list<Edge<T> *> path2 = getPath(g, dest->getInfo(), bestParking);

    }

    else {
        // calculate the djikstra dn get that vertex

        specificEdgeTypeDijkstra(g, orig, false);

        list<Edge<T> *> path = getPath(g, orig->getInfo, bestParking);

        specificEdgeTypeDijkstra(g, dest, true);

        list<Edge<T> *> path2 = getPath(g, dest->getInfo(), bestParking);

        path.splice(path.end(), path2);

    }

    // need to check this with what was saved before

    // Now i will want to do 2 getPaths(), where in the last dijkstra with the negative nodes
    // i want to get the inverse Path (reverse Edge)

    // Now i should search to get the dists
}

// bestPath will be the kth path found until now (2nd best path that does not interfere with the best path (1st))
//
template<class T>
void yenAlgorithm(Graph<T>* g, list<Edge<T> *> paths, parkingVertex<T>* bestParking, const double& maxWalk) {

    // So i will want to avoid the curr edge and perform a djikstra
    // then change the bestParking vertex if there is a better solution :)

    parkingVertex<T>* currParking = bestParking;

    for(Edge<T> *path : paths) {

        path->setShouldBeAvoided(true);

        // CALL FOR THE DJIKSTRA METHOD THAT WILL ALREADY GET THE BEST PARKING VERTEX AND WILL RETURN IT

        if(relaxParking(currParking, bestParking)) {
            bestParking = currParking;
        }

        path->setShouldBeAvoided(false);
    }

}

/// TESTS ///
// #include <gtest/gtest.h>
// #include <chrono>
//
// TEST(TP3_Ex4, test_dijkstra) {
//     Graph<int> myGraph;
//
//     for(int i = 1; i <= 7; i++)
//         myGraph.addVertex(i);
//
//     myGraph.addEdge(1, 2, 2);
//     myGraph.addEdge(1, 4, 7);
//     myGraph.addEdge(2, 4, 3);
//     myGraph.addEdge(2, 5, 5);
//     myGraph.addEdge(3, 1, 2);
//     myGraph.addEdge(3, 6, 5);
//     myGraph.addEdge(4, 3, 1);
//     myGraph.addEdge(4, 5, 1);
//     myGraph.addEdge(4, 6, 6);
//     myGraph.addEdge(4, 7, 4);
//     myGraph.addEdge(5, 7, 2);
//     myGraph.addEdge(6, 4, 3);
//     myGraph.addEdge(7, 6, 4);
//
//     environmentalDijkstra(&myGraph, 3);
//     checkAllPaths(myGraph, "1<-3|2<-1|3<-|4<-2|5<-4|6<-3|7<-5|");
//
//     environmentalDijkstra(&myGraph, 1);
//     checkAllPaths(myGraph, "1<-|2<-1|3<-4|4<-2|5<-4|6<-4|7<-5|");
//     checkSinglePath(getPath(&myGraph, 1, 7), "1 2 4 5 7 ");
//
//     environmentalDijkstra(&myGraph,5);
//     checkSinglePath(getPath(&myGraph, 5, 6), "5 7 6 ");
//
//     environmentalDijkstra(&myGraph, 7);
//     checkSinglePath(getPath(&myGraph, 7, 1), "7 6 4 3 1 ");
// }