#ifndef TERMINAL
#define TERMINAL
#include <iostream>
#include <fstream>
#include <sstream>
#include "../data_structures/Graph.h"
#include "driving.h"
#include "driving-walking.h"
using namespace std;

/**
 * @brief Parses user input to specify nodes and segments to avoid, and an optional node to include.
 *
 * This function allows the user to define nodes and edges to avoid in a driving route. Additionally,
 * the user can specify an important node that must be included in the path. It then calls
 * `drivingRestricted()` to compute the restricted route.
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph containing the route information.
 * @param source The source vertex for the route.
 * @param destination The destination vertex for the route.
 */
template <class T>
void parseDriving(Graph<T> *g, int source, int destination){
    Vertex<T> *avoidNode, *avoidEdgeOrig, *avoidEdgeDest;
    string nodesLine;
    cout << "AvoidNodes:";
    cin.ignore();
    getline(cin, nodesLine);
    stringstream parseAvoidNodes(nodesLine);
    string nodes;
    while (getline(parseAvoidNodes, nodes,',')) {
        avoidNode = g->findVertex(stoi(nodes));
        if (avoidNode != nullptr) {
            avoidNode->setShouldBeAvoided(true);
        }
    }

    cout << "AvoidSegments:";
    getline(cin, nodesLine);
    stringstream parseAvoidSegments(nodesLine);
    if (!nodesLine.empty()){
        stringstream parseAvoidSegments(nodesLine);
        int origin,dest;
        string pair;
        char ignore;
        while (parseAvoidSegments >> ignore >> origin>> ignore >> dest >>ignore){
            stringstream ss(pair);
            ss >> origin >> ignore >> dest;
            avoidEdgeOrig = g->findVertex((origin));
            avoidEdgeDest = g->findVertex((dest));
            for (Edge<T> *edge : avoidEdgeOrig->getAdj()){
                if (edge->getDest()==avoidEdgeDest) {
                    edge->setShouldBeAvoided(true);
                    edge->getReverse()->setShouldBeAvoided(true);
                }
            }
            parseAvoidSegments>>ignore;
        }
    }

    int includeNode;
    cout << "IncludeNode:";
    getline(cin, nodesLine);
    if (!nodesLine.empty() && stoi(nodesLine)) includeNode = stoi(nodesLine);
    else includeNode = 0;
    drivingRestricted(g,source,includeNode,destination);
}

/**
 * @brief Parses user input for route planning with both driving and walking considerations.
 *
 * This function allows the user to specify the maximum walking time, nodes to avoid,
 * and segments to avoid. It then updates the graph accordingly.
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph containing the route information.
 * @param source The source vertex.
 * @param destination The destination vertex.
 */
template <class T>
void parseDrivingWalking(Graph<T> *g, int source, int destination){
    double maxTimeWalk;
    string nodesLine;
    Vertex<T> *avoidNode, *avoidEdgeOrig, *avoidEdgeDest;

    cout << "MaxTimeWalking: ";
    cin >> maxTimeWalk;

    cout << "AvoidNodes:";
    cin.ignore();
    getline(cin, nodesLine);
    stringstream parseAvoidNodes(nodesLine);
    string nodes;
    while (getline(parseAvoidNodes, nodes,',')) {
        avoidNode = g->findVertex(stoi(nodes));
        if (avoidNode != nullptr) {
            avoidNode->setShouldBeAvoided(true);
        }
    }

    cout << "AvoidSegments:";
    getline(cin, nodesLine);
    stringstream parseAvoidSegments(nodesLine);
    if (!nodesLine.empty()){
        stringstream parseAvoidSegments(nodesLine);
        int origin,dest;
        string pair;
        char ignore;
        while (parseAvoidSegments >> ignore >> origin>> ignore >> dest >>ignore){
            stringstream ss(pair);
            ss >> origin >> ignore >> dest;
            avoidEdgeOrig = g->findVertex((origin));
            avoidEdgeDest = g->findVertex((dest));
            for (Edge<T> *edge : avoidEdgeOrig->getAdj()){
                if (edge->getDest()==avoidEdgeDest) {
                    edge->setShouldBeAvoided(true);
                    edge->getReverse()->setShouldBeAvoided(true);
                }
            }
            parseAvoidSegments>>ignore;
        }
    }
    computeDrivingWalking(g, source, destination, maxTimeWalk);
}

/**
 * @brief Computes the driving and walking route based on user input.
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph.
 * @param source The source vertex.
 * @param destination The destination vertex.
 * @param maxTimeWalk The maximum walking time allowed.
 *
 * Time complexity O(max(d[dest])(V + E) log V)
 * where max(d[end]) is the maximum distance from the origin to the end/dest)
 */
template <class T>
void computeDrivingWalking(Graph<T> *g, int source, int destination, double maxTimeWalk){
    parkingVertex<T>* result = specificEdgeTypeParkingDijkstra(g, source, destination, maxTimeWalk);
    if (result != nullptr) {
        printDrivingWalking(result, destination,"");
    }
    else {
        std::cout << "No possible route with max walking time of "+ to_string((int)maxTimeWalk) +" minutes" << std::endl;
        while (result == nullptr) {
            maxTimeWalk++;
            result = specificEdgeTypeParkingDijkstra(g, source, destination, maxTimeWalk);
        }
        printDrivingWalking(result, destination,"1");
        g->findVertex(result->vertex->getInfo())->setShouldBeAvoided(true);
        result = specificEdgeTypeParkingDijkstra(g, source, destination, maxTimeWalk);
        while (result == nullptr) {
            maxTimeWalk++;
            result = specificEdgeTypeParkingDijkstra(g, source, destination, maxTimeWalk);
        }
        printDrivingWalking(result, destination,"2");
    }
}
/**
 * @brief Handles user input for route planning and executes the chosen mode.
 *
 * This function presents a menu to the user, allowing them to choose between different route planning modes.
 * It then collects the source and destination inputs and calls the appropriate function based on the selected mode.
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph containing the route information.
 */
template <class T>
void inputMode(Graph<T> *g) {
    string routePlaning,mode;
    int source;
    int destination;
    cout<<"Menu Interface"<< endl;
    cout << "Mode:" << endl;
    cout << "1. Independent Route Planning" << endl;
    cout <<"2. Restricted Route Planning"<< endl;
    cout << "3. Environmentally-Friendly Route Planning"<< endl;
    cin >> routePlaning;

    cout<<"Menu Interface"<< endl;
    cout << "Source:";
    cin >> source;
    cout << "Destination:";
    cin >> destination;

    if (stoi(routePlaning)==1) {
        driving(g,source,destination);
    }else if (stoi(routePlaning)==2) { //confirmar isto no futuro
        parseDriving(g,source,destination);
    }else if (stoi(routePlaning)==3) {
        parseDrivingWalking(g, source, destination);
    }
}

/**
 * @brief Processes batch mode input from a file and executes the chosen route planning mode.
 *
 * This function reads input from a file, processes the data, and executes the appropriate route planning function.
 *
 * @tparam T The type of the vertex identifiers.
 * @param g Pointer to the graph.
 * @param routePlaning The route planning mode.
 * @param filepath The path to the input file.
 * @return True if the batch mode execution is successful.
 */
template <class T>
bool batchmode(Graph<T> *g, string routePlaning, string filepath) {
    char ignore;
    string option,mode,include;
    bool firstRead = true;
    int source,destination,pos,includeNode, maxWalkTime, avoidNode, nodeOrigin, nodeDest;
    Vertex<T> *avoidEdgeOrig, *avoidEdgeDest;
    Vertex<T> *avoidVertex;

    ifstream inputFile("../input/"+filepath);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Unable to open file for reading/input!" << std::endl;
        return 1;
    }

    if (freopen("../output/output.txt", "w", stdout) == nullptr) {
        std::cerr << "Error: Unable to open file for writing!" << std::endl;
        return 1;
    }

    string line;
    if (routePlaning == "1") {
        while (getline(inputFile, line)) {
            // Look for the word "Source" in the line
            if (line.find("Source") != std::string::npos) {
                pos = line.find(":");
                if (pos != std::string::npos) {
                    source = stoi(line.substr(pos + 1));
                }
            }

            else if (line.find("Destination") != std::string::npos) {
                pos = line.find(":");
                if (pos != std::string::npos) {
                    destination = stoi(line.substr(pos + 1));
                    try {
                        driving(g, source, destination);
                    }
                    catch (...) {
                        cout << "DrivingRoute: None" << endl;
                    }
                }
            }
        }
    }
    else if (routePlaning=="2") {
        //so ta a ler o primeiro->nao sei se nao é por causa do continue// acho que afinal so ta a printar um
        while(getline(inputFile, line)) {
            if (line.find("Source") != std::string::npos){
                pos = line.find(":");
                if (pos != std::string::npos) {
                    source = stoi(line.substr(pos + 1));
                }
            }else if (line.find("Destination") != std::string::npos) {
                pos = line.find(":");
                if (pos != std::string::npos) {
                    destination = stoi(line.substr(pos + 1));
                }
            } else if (line.find("AvoidNodes") != std::string::npos) {
                pos = line.find(":");
                string nodes = line.substr(pos + 1);
                if (nodes.empty()) continue;
                stringstream ss(nodes);
                string node;
                while (getline(ss, node, ',')) {
                    avoidNode = stoi(node);
                    avoidVertex = g->findVertex(avoidNode);
                    avoidVertex->setShouldBeAvoided(true);
                }
            } else if (line.find("AvoidSegments") != std::string::npos) {
                pos = line.find(":");
                string edges = line.substr(pos + 1);
                if (edges.empty()) continue;
                stringstream ss(edges);

                while (ss >> ignore >> nodeOrigin>> ignore >> nodeDest >>ignore) {
                    avoidEdgeOrig = g->findVertex(nodeOrigin);
                    avoidEdgeDest = g->findVertex(nodeDest);
                    for (Edge<T> *edge : avoidEdgeOrig->getAdj()){
                        if (edge->getDest()==avoidEdgeDest) {
                            edge->setShouldBeAvoided(true);
                            edge->getReverse()->setShouldBeAvoided(true);
                        }
                    }
                    ss>>ignore;
                }
            } else if (line.find("IncludeNode") != std::string::npos) {
                pos = line.find(":");
                include = line.substr(pos + 1);
                if (!include.empty()) {
                    includeNode = stoi(include);
                } else {
                    includeNode = 0;
                }
                try {
                    drivingRestricted(g, source, includeNode, destination);
                }
                catch (...) {
                    cout << "RestrictedDrivingRoute: None" << endl;
                }
            }
        }
    }
    else if (routePlaning == "3") {
        while (getline(inputFile, line)) {
            pos = line.find(":");
            option = line.substr(0, pos);

            if (option == "Source") {
                source = stoi(line.substr(pos + 1));
            }
            else if (option == "Destination") {
                destination = stoi(line.substr(pos + 1));
            }
            else if (option == "Mode" && firstRead) {
                firstRead = false;
            }
            else if (option == "MaxWalkTime") {
                maxWalkTime = stoi(line.substr(pos + 1));  // Removed redundant `find(":")`
            }
            else if (option == "AvoidNodes") {
                string nodesStr = line.substr(pos + 1);  // Extract only the values
                stringstream ss(nodesStr);
                string node;
                while (getline(ss, node, ',')) {
                    avoidNode = stoi(node);
                    avoidVertex = g->findVertex(avoidNode);
                    if (avoidVertex) {
                        avoidVertex->setShouldBeAvoided(true);
                    }
                }
            }
            else if (option == "AvoidSegments") {
                string segmentsStr = line.substr(pos + 1);  // Extract only the values
                stringstream ss(segmentsStr);
                while (ss >> ignore >> nodeOrigin >> ignore >> nodeDest >> ignore) {
                    avoidEdgeOrig = g->findVertex(nodeOrigin);
                    avoidEdgeDest = g->findVertex(nodeDest);
                    if (avoidEdgeOrig && avoidEdgeDest) {
                        for (Edge<T>* edge : avoidEdgeOrig->getAdj()) {
                            if (edge->getDest() == avoidEdgeDest) {
                                edge->setShouldBeAvoided(true);
                                edge->getReverse()->setShouldBeAvoided(true);
                            }
                        }
                    }
                }
                cout << "Source:" << source << endl;
                cout << "Destination:" << destination << endl;
                try {
                    computeDrivingWalking(g, source, destination, maxWalkTime);
                }
                catch (...) {
                    cout << "DrivingWalkingRoute: None" << endl;
                }
            }
        }
    }
    inputFile.close();
    fclose(stdout);
    return 0;
}

/**
 * @brief Escolhe o modo de execução do programa (input ou batch mode).
 *
 * @tparam T O tipo de dados usado no grafo.
 * @param g Ponteiro para o grafo que será utilizado.
 * @param routePlaning Define o modo de execução: "input" para modo interativo, qualquer outro valor para batch mode.
 * @param filepath Caminho do arquivo a ser usado no modo batch.
 */
template <class T>
void terminal(Graph<T> *g, string routePlaning, string filepath){
    if (routePlaning == "input") {
        inputMode(g);
    }
    else batchmode(g, routePlaning, filepath);
 }

#endif