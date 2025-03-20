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
    vector<readEdges> avoidSegments;
    int includeNode;

    cout << "AvoidNodes: ";
    getline(cin, nodesLine);
    stringstream parseAvoidNodes(nodesLine);
    string nodes;
    while (std::getline(parseAvoidNodes, nodes, ',')) {
         avoidNode = g->findVertex(stoi(nodes));
        avoidNode->set
    }

    cout << "AvoidSegments: ";

    getline(cin, nodesLine);
    stringstream parseAvoidSegments(nodesLine);
    string origin,dest,ignore;
    while (parseAvoidNodes >> ignore >> origin >> ignore >> dest >>ignore) {
        avoidSegments.push_back({stoi(origin),stoi(dest)});
    }

    cout << "IncludeNone: ";
    cin >> includeNode;
}

void parseDrivingWalking() {
    int maxTimeWalk;
    string nodesLine;
    vector<int> avoidNodes;
    vector<readEdges> avoidSegments;

    cout << "MaxTimeWalking: ";
    cin >> maxTimeWalk;

    cout << "AvoidNodes: ";
    getline(cin, nodesLine);
    stringstream parseAvoidNodes(nodesLine);
    string nodes;
    while (std::getline(parseAvoidNodes, nodes, ',')) {
        avoidNodes.push_back(stoi(nodes));
    }

    cout << "AvoidSegments: ";

    getline(cin, nodesLine);
    stringstream parseAvoidSegments(nodesLine);
    string origin,dest,ignore;
    while (parseAvoidNodes >> ignore >> origin >> ignore >> dest >>ignore) {
        avoidSegments.push_back({stoi(origin),stoi(dest)});
    }
}

void terminal(){
    string routePlaning;
    string mode;
    int source;
    int destination;
    cout << "Choose mode (number)" << endl;
    cout << "1.Independent" << endl;
    cout << "2.Restruicted" << endl;
    cin >> routePlaning;

    cout << "Mode: ";
    cin >> mode;
    cout << "Source ";
    cin >> source;
    cout << "Destination ";
    cin >> destination;

    if (mode == "driving") {
        parseDriving();
    }else if (mode == "driving-walking") {
        parseDrivingWalking();
    }else{
        cout << "Invalid option";
     }

 } //falta restrições, funçoes de controlo e frases;
//fazer parsing de um ficheiro

bool parsingReadingFiles(string filepath) {
    ifstream inputFile(filepath);
    if (!inputFile.is_open()) return false;
    string line;
    getline(inputFile, line);

    while(getline(inputFile, line)) {
        size_t pos = line.find(":")+1;
        string mode = line.substr(pos);
    }
    inputFile.close();

}

int main(){
     terminal();
 }