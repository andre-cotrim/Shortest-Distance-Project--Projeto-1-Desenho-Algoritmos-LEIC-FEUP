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

//melhorar depois e restriçoes
//rever tudo depois de considerar as 3
template <class T>
void terminal(Graph<T> *g){
    string routePlaning;
    string mode;
    int source;
    int destination;
    cout << "Independent or Restricted or Friendly" << endl;
    cin >> routePlaning;

    cout << "Mode: (driving or driving-walking)";
    cin >> mode;
    cout << "Source ";
    cin >> source;
    cout << "Destination ";
    cin >> destination;

    if (mode == "driving") {
        parseDriving(g);
    }else if (mode == "driving-walking") {
        parseDrivingWalking(g);
    }else{
        cout << "Invalid option";
     }

 } //falta restrições, funçoes de controlo e frases;
//fazer parsing de um ficheiro

template <class T>
bool parsingReadingFiles(Graph<T> *g) {
    string routePlaning, filepath,option,mode,ignore;
    int source,destination,pos,includeNode, maxWalkTime, avoidNode, nodeOrigin, nodeDest;
    Vertex<T> avoidEdgeOrig, avoidEdgeDest;
    bool firstRead=true;

    Vertex<T> avoidVertex;
    bool firstReading=true;

    cout << "Filepath: ";
    cin >> filepath;

    cout << "Independent or Restricted or Friendly" << endl; //confirmar souto
    cin >> routePlaning;

    ifstream inputFile(filepath);
    if (!inputFile.is_open()) return false;
    string line;
    getline(inputFile, line);
    //tenho que fazer parar e chamar funçao para calcular
    if (routePlaning=="Independent") {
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
    }if (routePlaning=="Restricted"){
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
    }else if (routePlaning=="Friendly") {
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

