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
void printDrivingWalking(parkingVertex<T>* result, int destination, string solution) {
        std::cout << "BestDrivingRoute"+solution+":";
        for (auto v : result->drivingPath) {
            std::cout << v->getOrig()->getInfo() << ",";
        }
        std::cout << result->vertex->getInfo();
        std::cout << '(' << result->drivingDistance << ')' << std::endl;
        std::cout << "ParkingNode"+solution+":" << result->vertex->getInfo() << std::endl;
        std::cout << "WalkingRoute"+solution+":";
        for (auto v : result->walkingPath) {
            std::cout << v->getDest()->getInfo() << ",";
        }
        std::cout << destination;
        std::cout << '(' << result->walkingDistance << ')' << std::endl;
        std::cout << "TotalTime"+solution+":" << result->drivingDistance+result->walkingDistance<< std::endl;
}

#endif //DRIVING_WALKING_H
