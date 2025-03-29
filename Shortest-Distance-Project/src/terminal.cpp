

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include "../data_structures/Graph.h"
using namespace std;

struct readEdges{
    int origin;
    int dest;
};

int main(int argc, char* argv[]) {

    int error = 1;

    // THEN WE CAN ADD A PRINT SAYING HOW IT MUST BE
    if(argc != 5) {
        return error;
    }

    string locationsFile = argv[1];
    string distancesFile = argv[2];
    string inputFile = argv[3];
    string outputFile = argv[4];

    ifstream locations(locationsFile);

    if(!locations) {
        return error;
    }

    string locationsLineString;

    State state = UNINITIALIZED;

    // COULD USE AN ENUM FOR LIKE LITTLE STATE MACHINE
    // THIS IS MORE FOR THE INPUT AND THE OUTPUT LATER
    // CAN END IT ALSO BASED ON THE STATE
    while(getline(locations, locationsLineString)) {
        istringstream locationLineStream(locationsLineString);
        // MAYBE SEE THE MODE AND THEN CALL FOR THE NEXT METHOD
        // OR MAYBE JUST CHANGE STATE
        // COULD BE SIMPLER
        // I CAN ONLY LET STUFF THAT IS RELATED TO HAPPEN
        // I COULD ALSO JUST CALL SPECIFIC FUNCS / METHDS TO DEAL WITH THIS
        // PROBALBE ITS BETTER
    }
}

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

template <class T>
void parseDriving(Graph<T> *g){
    string nodesLine;
    Vertex<T> avoidNode;
    int includeNode;
    Vertex<T> avoidEdgeOrig, avoidEdgeDest;

    cout << "AvoidNodes: ";
    getline(cin, nodesLine);
    stringstream parseAvoidNodes(nodesLine);
    string nodes;
    while (std::getline(parseAvoidNodes, nodes, ',')) {
        avoidNode = g->findVertex(stoi(nodes));
        avoidNode->setShouldBeAvoided(true);
    }

    cout << "AvoidSegments: ";

    getline(cin, nodesLine);
    stringstream parseAvoidSegments(nodesLine);
    string origin,dest,ignore;
    while (parseAvoidSegments >> ignore >> origin >> ignore >> dest >>ignore) {
        avoidEdgeOrig = g->findVertex(origin);
        avoidEdgeDest = g->findVertex(dest);
        for (Edge<T> *edge : avoidEdgeOrig.getAdj()){
            if (edge->getDest()==avoidEdgeDest) {
                edge->setShouldBeAvoided(true);
                edge->getReverse()->setShouldBeAvoided(true);
            }
        }
    }

    cout << "IncludeNode: ";
    cin >> includeNode;
}

template <class T>
void parseDrivingWalking(Graph<T> *g){
    int maxTimeWalk;
    string nodesLine;
    Vertex<T> avoidNode;
    Vertex<T> avoidEdgeOrig;
    Vertex<T> avoidEdgeDest;

    cout << "MaxTimeWalking: ";
    cin >> maxTimeWalk;

    cout << "AvoidNodes: ";
    getline(cin, nodesLine);
    stringstream parseAvoidNodes(nodesLine);
    string nodes;
    while (std::getline(parseAvoidNodes, nodes, ',')) {
        avoidNode = g->findVertex(stoi(nodes));
        avoidNode->setShouldBeAvoided(true);
    }

    cout << "AvoidSegments: ";

    getline(cin, nodesLine);
    stringstream parseAvoidSegments(nodesLine);
    string origin,dest,ignore;
    while (parseAvoidNodes >> ignore >> origin >> ignore >> dest >>ignore) {
        avoidEdgeOrig = g->findVertex(origin);
        avoidEdgeDest = g->findVertex(dest);
        for (Edge<T> *edge : avoidEdgeOrig.getAdj()){
            if (edge->getDest()==avoidEdgeDest) {
                edge->setShouldBeAvoided(true);
                edge->getReverse()->setShouldBeAvoided(true);
            }
        }
    }
}

//dividir em funçoes e adicionar user interface em todos e numeros em todos
template <class T>
bool batchmode(Graph<T> *g) {
    string routePlaning, filepath,option,mode,ignore;
    int source,destination,pos,includeNode, maxWalkTime, avoidNode, nodeOrigin, nodeDest;
    Vertex<T> avoidEdgeOrig, avoidEdgeDest;
    bool firstRead=true;

    Vertex<T> avoidVertex;
    bool firstReading=true;
    cout<<"Menu Interface"<< endl;
    cout << "Filepath: ";
    cin >> filepath;

    cout<<"Menu Interface"<< endl;
    cout << "1. Independent Route Planning" << endl;
    cout <<"2. Restricted Route Planning"<< endl;
    cout << "3. Environmentally-Friendly Route Planning"<< endl;
    cin >> routePlaning;

    ifstream inputFile(filepath);
    if (!inputFile.is_open()) return false;
    string line;
    getline(inputFile, line);
    //tenho que fazer parar e chamar funçao para calcular
    if (routePlaning=="1") {
        //em vez de fazer em while, fazer seguido
        while(getline(inputFile, line)) {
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
            }
        }
    }if (routePlaning=="2"){
        while(getline(inputFile, line)) {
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
                    for (Edge<T> *edge : avoidEdgeOrig.getAdj()){
                        if (edge->getDest()==avoidEdgeDest) {
                            edge->setShouldBeAvoided(true);
                            edge->getReverse()->setShouldBeAvoided(true);
                        }
                    }
                }
            }else if(option=="IncludeNode") {
                pos = line.find(":");
                includeNode= stoi(line.substr(pos+1));
            }
        }
    }else if (routePlaning=="3") {
        while(getline(inputFile, line)) {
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
                    for (Edge<T> *edge : avoidEdgeOrig.getAdj()){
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
template <class T>
void inputMode(Graph<T> *g) {

    string routePlaning,mode;
    int source;
    int destination;

    cout<<"Menu Interface"<< endl;
    cout << "1. Independent Route Planning" << endl;
    cout <<"2. Restricted Route Planning"<< endl;
    cout << "3. Environmentally-Friendly Route Planning"<< endl;
    cin >> routePlaning;

    cout<<"Menu Interface"<< endl;
    cout << "Mode: (driving or driving-walking)";
    cin >> mode;
    cout<<"Menu Interface"<< endl;
    cout << "Source ";
    cin >> source;
    cout<<"Menu Interface"<< endl;
    cout << "Destination ";
    cin >> destination;

    if (mode == "driving") {
        parseDriving(g);
    }else if (mode == "driving-walking") {
        parseDrivingWalking(g);
    }else{
        cout << "Invalid option";
    }

}
//melhorar depois e restriçoes
template <class T>
void terminal(Graph<T> *g){
    int terminalMode;

    cout<<"Menu Interface"<< endl;
    cout<<"1. Input mode"<< endl;
    cout<<"2. Batch mode"<<endl;
    cin >> terminalMode;
    if (terminalMode==2) batchmode(g);
    else inputMode(g);
 } //falta restrições, funçoes de controlo e frases;

