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

template <class T>
void parseDrivingWalking(Graph<T> *g){
    int maxTimeWalk;
    string nodesLine;
    Vertex<T> *avoidNode, *avoidEdgeOrig, *avoidEdgeDest;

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
        avoidEdgeOrig = g->findVertex(stoi(origin));
        avoidEdgeDest = g->findVertex(stoi(dest));
        for (Edge<T> *edge : avoidEdgeOrig->getAdj()){
            if (edge->getDest()==avoidEdgeDest) {
                edge->setShouldBeAvoided(true);
                edge->getReverse()->setShouldBeAvoided(true);
            }
        }
    }
}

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
        parseDrivingWalking(g);
    }
}

//dividir em funçoes e numeros em todos
//fazer com routes e nao com nodes
template <class T>
bool batchmode(Graph<T> *g) {
    char ignore;
    string routePlaning, filepath,option,mode,include;
    int source,destination,pos,includeNode, maxWalkTime, avoidNode, nodeOrigin, nodeDest;
    Vertex<T> *avoidEdgeOrig, *avoidEdgeDest;
    bool firstRead=true;
    Vertex<T> *avoidVertex;
    cout<<"Menu Interface"<< endl;
    cout << "Filepath: ";
    cin >> filepath;

    cout<<"Menu Interface"<< endl;
    cout << "1. Independent Route Planning" << endl;
    cout <<"2. Restricted Route Planning"<< endl;
    cout << "3. Environmentally-Friendly Route Planning"<< endl;
    cin >> routePlaning;

    ifstream inputFile("../input/"+filepath);

    if (!inputFile.is_open()) return 1;
    string line;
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
                driving(g,source,destination);
            }
        }
    }if (routePlaning=="2"){ //so ta a ler o primeiro->nao sei se nao é por causa do continue// acho que afinal so ta a printar um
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

//melhorar depois e restriçoes
template <class T>
void terminal(Graph<T> *g){
    int terminalMode;
    do {
        cout<<"Menu Interface"<< endl;
        cout<<"1. Input mode"<< endl;
        cout<<"2. Batch mode"<<endl;
        cin >> terminalMode;
    } while (terminalMode != 1 && terminalMode != 2);
    if (terminalMode==2) batchmode(g);
    else inputMode(g);
 } //falta restrições, funçoes de controlo e frases;

#endif