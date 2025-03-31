#ifndef TERMINAL
#define TERMINAL
#include <iostream>
#include <fstream>
#include <sstream>
#include "../data_structures/Graph.h"
#include "driving.h"
using namespace std;

struct readEdges{
    int origin;
    int dest;
};



// MUST BE COMPLETED AND ADDED THE CORRECT ARGUMENTS
// THIS SHOULD CALL RESTRICTED OR INDEPENDENT ROUTE
int drivingMode() {
    int error = 1;
    return error;
}

// THIS SHOULD CALL ONLY THE ENVIRONMENTAL ROUTE
int drivingWalkingMode() {
    int error = 1;
    return error;
}

int restrictedRoute() {
    int error = 1;
    return error;
}

int independentRoute() {
    int error = 1;
    return error;
}

int environmentalRoute() {
    int error = 1;
    return error;
}

// enum State {
//     INVALID = -1,
//     UNINITIALIZED,
//     DRIVING,
//     WALKDRIVING,
//     RESTRICTED,
//     INDEPENDENT,
//     ENVIRONMENTAL,
//     END,
// };

// ./thisfilename locations.csv distances.csv input.txt output.txt
// int main(int argc, char* argv[]) {
//
//     int error = 1;
//
//     // THEN WE CAN ADD A PRINT SAYING HOW IT MUST BE
//     if(argc != 5) {
//         return error;
//     }
//
//     string locationsFile = argv[1];
//     string distancesFile = argv[2];
//     string inputFile = argv[3];
//     string outputFile = argv[4];
//
//     ifstream locations(locationsFile);
//
//     if(!locations) {
//         return error;
//     }
//
//     string locationsLineString;
//
//     State state = UNINITIALIZED;
//
//     // COULD USE AN ENUM FOR LIKE LITTLE STATE MACHINE
//     // THIS IS MORE FOR THE INPUT AND THE OUTPUT LATER
//     // CAN END IT ALSO BASED ON THE STATE
//     while(getline(locations, locationsLineString)) {
//         istringstream locationLineStream(locationsLineString);
//         // MAYBE SEE THE MODE AND THEN CALL FOR THE NEXT METHOD
//         // OR MAYBE JUST CHANGE STATE
//         // COULD BE SIMPLER
//         // I CAN ONLY LET STUFF THAT IS RELATED TO HAPPEN
//         // I COULD ALSO JUST CALL SPECIFIC FUNCS / METHDS TO DEAL WITH THIS
//         // PROBALBE ITS BETTER
//         switch(state) {
//             case UNINITIALIZED:
//                 // QUERO IR BUSCAR O MODE
//                 break;
//
//         }
//     }
//
// }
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
    cout << "enter parseDrivingWalking" << endl;
    parkingVertex<T>* result = specificEdgeTypeParkingDijkstra(g, source, destination, maxTimeWalk);
    if (result != nullptr) {
        cout << "BestDrivingRoute:";
        for (auto v : result->drivingPath) {
            cout << v->getOrig()->getInfo() << ",";
        }
        cout << result->vertex->getInfo();
        cout << '(' << result->drivingDistance << ')' << endl;
        cout << "WalkingRoute:";
        for (auto v : result->walkingPath) {
            cout << v->getDest()->getInfo() << ",";
        }
        cout << destination;
        cout << '(' << result->walkingDistance << ')' << endl;
        cout << "TotalTime:" << result->drivingDistance+result->walkingDistance<<endl;
    }
    else {
        std::cout << "acaboakdhfvakshdfvu o path"  << std::endl;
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

//dividir em funçoes e numeros em todos
//fazer com routes e nao com nodes
template <class T>
bool batchmode(Graph<T> *g, string routePlaning, string filepath) {
    char ignore;
    string option,mode,include;
    bool firstRead = true;
    int source,destination,pos,includeNode, maxWalkTime, avoidNode, nodeOrigin, nodeDest;
    Vertex<T> *avoidEdgeOrig, *avoidEdgeDest;
    Vertex<T> *avoidVertex;

    ifstream inputFile("../input/"+filepath);

    if (!inputFile.is_open()) return 1;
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
            // Look for the word "Destination" in the line
            else if (line.find("Destination") != std::string::npos) {
                pos = line.find(":");
                if (pos != std::string::npos) {
                    destination = stoi(line.substr(pos + 1));
                    driving(g, source, destination);
                }
            }
        }
    }
    else if (routePlaning=="2"){ //so ta a ler o primeiro->nao sei se nao é por causa do continue// acho que afinal so ta a printar um
        while(getline(inputFile, line)) {
            pos = line.find(":");
            option= line.substr(0,pos);
            if (option=="Source") {
                source= stoi(line.substr(pos+1));
            }else if (option=="Destination") {
                destination= stoi(line.substr(pos+1));
            }else if (option=="AvoidNodes") {
                string nodes = line.substr(pos + 1);
                if (nodes.empty()) continue;
                stringstream ss(nodes);
                string node;
                while (getline(ss, node, ',')) {
                    avoidNode = stoi(node);
                    avoidVertex = g->findVertex(avoidNode);
                    avoidVertex->setShouldBeAvoided(true);
                }
            }else if (option=="AvoidSegments") {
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
            }else if(option=="IncludeNode") {
                include= line.substr(pos+1);
                if (!include.empty()) {
                    includeNode = stoi(include);
                    drivingRestricted(g,source,includeNode,destination);
                }else {
                    drivingRestricted(g,source,includeNode,destination); //provisorio
                }
            }
        }
    }else if (routePlaning=="3") {
        while(getline(inputFile, line)) {
            cout<<"Menu Interface"<< endl;
            pos = line.find(":");
            option= line.substr(0,pos);
            if (option=="Source") {
                source= stoi(line.substr(pos+1));
            }else if (option=="Destination") {
                destination= stoi(line.substr(pos+1));
            }else if (option=="Mode" && !firstRead) {
                //chamar a funçao para calcular
            }else if (option=="Mode" && firstRead){
                firstRead=false;
            }else if (option=="MaxWalkTime") {
                pos = line.find(":");
                maxWalkTime= stoi(line.substr(pos+1));
            }else if (option=="AvoidNodes") {
                pos = line.find(":");
                stringstream ss(line);
                string node;
                while (getline(ss, node, ',')) {
                    avoidNode = stoi(node);
                    avoidVertex = g->findVertex(avoidNode);
                    avoidVertex->setShouldBeAvoided(true);
                }
            }else if (option=="AvoidSegments") {
                stringstream ss(line);
                while (ss >> ignore >> nodeOrigin>> ignore >> nodeDest >>ignore) {
                    avoidEdgeOrig = g->findVertex(nodeOrigin);
                    avoidEdgeDest = g->findVertex(nodeDest);
                    for (Edge<T> *edge : avoidEdgeOrig->getAdj()){
                        if (edge->getDest()==avoidEdgeDest) {
                            edge->setShouldBeAvoided(true);
                            edge->getReverse()->setShouldBeAvoided(true);
                        }
                    }
                }
            }
    }
    }
    inputFile.close();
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