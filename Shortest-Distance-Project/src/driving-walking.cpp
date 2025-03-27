// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#include <climits>
#include <list>
#include <vector>
#include "global.h"
#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"

bool isOnlyDriving = false;

using namespace std;

// template<class T>
// struct parkingVertex {
//     Vertex<T>* vertex;
//     double drivingDistance;
//     double walkingDistance;
// };

template<class T>
void notFoundBestPath(Graph<T>* g, const T& orig, const T& dest, list<Edge<T> *>& bestPath, list<Edge<T> *> secondBestPath, const double& maxWalk);

template<class T>
void drivingWalking(Graph<T>* g, const T& orig, const T& dest, const double& maxWalk) {

    parkingVertex<T>* bestParking;

    specificEdgeTypeParkingDijkstra(g, orig, dest, maxWalk, bestParking);

    // If, then i wanna get this value and return it
    // i wanna get this path

    list<T> bestPath;

    if(bestParking != nullptr) {
        // THIS IS THE BEST PATH, WE WANT TO DISPLAY IT

        list<Edge<T> *> paths;

        dijkstraIncludeVertex(g, orig, bestParking->vertex->getInfo(), dest, isOnlyDriving, paths);

        getPathVerticesInfo(paths, bestPath);

        // NOW I HAVE THE BEST PATH IN A LIST<T>

    }
    else {

        // CHANGE NAMES
        list<Edge<T> *> bestEdgePath;

        list<Edge<T> *> secondBestEdgePath;

        // CALL FOR FOUND BEST PATH
        notFoundBestPath(g, orig, dest, bestEdgePath, secondBestEdgePath, maxWalk);

        getPathVerticesInfo(bestEdgePath, bestPath);

        list<Edge<T> *> secondBestPath;

        getPathVerticesInfo(secondBestEdgePath, secondBestPath);

        // Now we need to decide what to do with this

    }

    // need to check this with what was saved before

    // Now i will want to do 2 getPaths(), where in the last dijkstra with the negative nodes
    // i want to get the inverse Path (reverse Edge)

    // Now i should search to get the dists
}

// bestPath will be the kth path found until now (2nd best path that does not interfere with the best path (1st))
//

template<class T>
void yenAlgorithm(Graph<T>* g, const list<Edge<T> *>& bestPath, list<Edge<T> *>& secondBestPath ,const double& maxWalk, parkingVertex<T>* bestParking) {

    // So i will want to avoid the curr edge and perform a djikstra
    // then change the bestParking vertex if there is a better solution :)

    g->reset();

    if(bestPath.empty()) {
        return;
    }

    parkingVertex<T>* currParking = bestParking;

    secondBestPath = bestPath;

    Vertex<T> * origInfo = bestPath.front()->getOrig()->getInfo();

    Vertex<T> * destInfo = bestPath.back()->getDest()->getInfo();

    if(!origInfo || !destInfo) {
        return;
    }

    for(Edge<T> *path : bestPath) {

        path->setShouldBeAvoided(true);

        // CALL FOR THE DJIKSTRA METHOD THAT WILL ALREADY GET THE BEST PARKING VERTEX AND WILL RETURN IT
        // I WILL HAVE TO CALL IT WITH THE CURRPARKING

        specificEdgeTypeParkingDijkstra(g, origInfo, destInfo, maxWalk, currParking);

        if(relaxParking(currParking, bestParking)) {
            bestParking = currParking;
            getPath(g, origInfo, destInfo, secondBestPath);
        }

        path->setShouldBeAvoided(false);
    }

}

template<class T>
void notFoundBestPath(Graph<T>* g, const T& orig, const T& dest, list<Edge<T> *>& bestPath, list<Edge<T> *> secondBestPath, const double& maxWalk) {
    // every node and edge will be set to false
    g->resetShouldBeAvoided(false);

    parkingVertex<T> bestParking;

    specificEdgeTypeParkingDijkstra(g, orig, dest, maxWalk, &bestParking);

    getPath(g, orig, dest, bestPath);

    // Now that we have the best that goes against the rules,
    // we need the second best
    // time to call for yenAlgorithm()

    // NEED TO CHANGE THIS, ITS WRONG
    yenAlgorithm(g, bestPath , secondBestPath, maxWalk, bestParking);

    // AT THE END OF THIS I WILL KNOW THE BEST PARKING
    // SO I WILL ONLY NEED TO RECALL FOR THE GET PATH METHOD
    // I WANNA USE THE DJIKSTRA FOR THAT PARKING SO THAT I CAN THEN GET THE PATH

    specificEdgeTypeParkingDijkstra(g, orig, dest, maxWalk, bestParking);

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