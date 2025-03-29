//
// Created by Miguel Souto on 29/03/2025.
//

#ifndef DRIVING_WALKING_H
#define DRIVING_WALKING_H

#include <climits>
#include <list>
#include <vector>
#include "global.h"
#include "algorithm"
#include "../data_structures/Graph.h"
#include "../data_structures/MutablePriorityQueue.h"

template<class T>
void drivingWalking(Graph<T>* g, const T& orig, const T& dest, const double& maxWalk);

template<class T>
void getBestRes(Graph<T>* g, const T& orig, const T& dest, std::list<Edge<T> *>& paths, const parkingVertex<T>* bestParking, drivingWalkingRes<T>& res1);

template<class T>
void yenAlgorithm(Graph<T>* g, const std::list<Edge<T> *>& bestPath, std::list<Edge<T> *>& secondBestPath ,const double& maxWalk, parkingVertex<T>* bestParking);

// template<class T>
// void notFoundBestPath(Graph<T>* g, const T& orig, const T& dest, std::list<Edge<T> *>& bestPath, std::list<Edge<T> *> secondBestPath, const double& maxWalk);

#endif //DRIVING_WALKING_H
