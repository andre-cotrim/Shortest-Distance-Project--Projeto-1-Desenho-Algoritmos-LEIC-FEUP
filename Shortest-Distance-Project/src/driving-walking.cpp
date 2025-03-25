// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#include <climits>
#include <list>
#include <vector>
#include "global.h"
#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"

using namespace std;

struct parkingVertex {
    Vertex<T>* vertex;
    double drivingDistance;
    double walkingDistance;
};

template<class T>
void drivingWalking(Graph<T>* g, const T& orig, const T& dest, const double& maxWalk) {

    list<Vertex<T> *> parkingVertices;

    for(Vertex<T>* v : g->getVertices()) {
        if(v->getIsParking()) {
            parkingVertices.push_back(v);
        }
    }

    T originInfo = orig->getInfo();

    // Djikstra that starts at orig and only traverses driving edges
    specificEdgeTypeDijkstra(g, orig, false);

    // need to save this
    // AGORA QUERO GUARDAR ISTO

    list<vector<Edge<T> * >> drivingRes;

    for(Vertex<T>* v : parkingVertices) {
        drivingRes.push_back(getPath(g, originInfo, v->getInfo()));
    }

    // Djikstra that starts at dest and only traverses walking edges
    // This gives us the possible solution, since all edges are bidirectional
    specificEdgeTypeDijkstra(g, dest, true);

    list<vector<Edge<T> * >> walkingRes;

    for(Vertex<T>* v : parkingVertices) {
        walkingRes.push_back(getPath(g, originInfo, v->getInfo()));
    }

    for(auto parkingIt = parkingVertices.begin(), walkingIt = walkingRes.begin(), drivingIt = drivingRes.begin();
        parkingIt != parkingVertices.end(), walkingIt != walkingRes.end(), drivingIt != drivingRes.end();
        parkingIt++, walkingIt++, drivingIt++) {

        if(walkingIt[walkingRes.size() - 1]->getDest()->getDist() > maxWalk) {
            continue;
        }
        else {

        }

    }

    // need to check this with what was saved before

    // Now i will want to do 2 getPaths(), where in the last dijkstra with the negative nodes
    // i want to get the inverse Path (reverse Edge)

    // Now i should search to get the dists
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