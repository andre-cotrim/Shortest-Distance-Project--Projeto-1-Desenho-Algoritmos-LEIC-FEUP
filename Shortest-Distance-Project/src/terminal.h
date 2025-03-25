#ifndef TERMINAL
#define TERMINAL
#include <iostream>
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
    Vertex<T> *avoidNode, *avoidEdgeOrig, *avoidEdgeDest;
    int includeNode;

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
        avoidEdgeOrig = g->findVertex(stoi(origin));
        avoidEdgeDest = g->findVertex(stoi(dest));
        for (Edge<T> *edge : avoidEdgeOrig->getAdj()){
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
    Vertex<T> *avoidNode, *avoidEdgeOrig, *avoidEdgeDest;

    cout<<"Menu Interface"<< endl;
    cout << "MaxTimeWalking: ";
    cin >> maxTimeWalk;

    cout<<"Menu Interface"<< endl;
    cout << "AvoidNodes: ";
    getline(cin, nodesLine);
    stringstream parseAvoidNodes(nodesLine);
    string nodes;
    while (std::getline(parseAvoidNodes, nodes, ',')) {
        avoidNode = g->findVertex(stoi(nodes));
        avoidNode->setShouldBeAvoided(true);
    }

    cout<<"Menu Interface"<< endl;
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

//dividir em funçoes e adicionar user interface em todos e numeros em todos
template <class T>
bool batchmode(Graph<T> *g) {
    string routePlaning, filepath,option,mode,ignore;
    int source,destination,pos,includeNode, maxWalkTime, avoidNode, nodeOrigin, nodeDest;
    Vertex<T> *avoidEdgeOrig, *avoidEdgeDest;
    bool firstRead=true;
    Vertex<T> *avoidVertex;
    bool firstReading=true;
    cout<<"Menu Interface"<< endl;
    cout << "Filepath: ";
    cin >> filepath;

    cout<<"Menu Interface"<< endl;
    cout << "1. Independent Route Planning" << endl;
    cout <<"2. Restricted Route Planning"<< endl;
    cout << "3. Environmentally-Friendly Route Planning"<< endl;
    cin >> routePlaning;

    ifstream inputFile("../input/"+filepath);

    if (!inputFile.is_open()) return -1;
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
            }else if (option=="Mode" && !firstRead) {
                driving(g,source,destination);
            }else if (option=="Mode" && firstRead){
                firstRead=false;
            }
        }
        driving(g,source,destination);
    }if (routePlaning=="2"){
        while(getline(inputFile, line)) {
            cout<<"Menu Interface"<< endl;
            pos = line.find(":");
            option= line.substr(0,pos);
            if (option=="Source") {
                source= stoi(line.substr(pos+1));
            }else if (option=="Destination") {
                destination= stoi(line.substr(pos+1));
            }else if (option=="Mode" && !firstRead) {
                //chamar driving-walking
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
                    for (Edge<T> *edge : avoidEdgeOrig->getAdj()){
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
    cout << "Mode:";
    cout << "1.Driving";
    cout << "2.Driving-walking";
    cin >> mode;
    cout<<"Menu Interface"<< endl;
    cout << "Source ";
    cin >> source;
    cout<<"Menu Interface"<< endl;
    cout << "Destination ";
    cin >> destination;

    if (mode == "1") {
        parseDriving(g);
    }else if (mode == "2") {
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

#endif