// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#ifndef DA_TP_CLASSES_GRAPH
#define DA_TP_CLASSES_GRAPH

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <string>
#include "../data_structures/MutablePriorityQueue.h" // not needed for now

template <class T>
class Edge;

#define INF std::numeric_limits<double>::max()

/************************* Vertex  **************************/

template <class T>
class Vertex {
public:
    Vertex(T in);
    bool operator<(Vertex<T> & vertex) const; // // required by MutablePriorityQueue

    T getInfo() const;
    std::vector<Edge<T> *> getAdj() const;
    bool isVisited() const;
    bool isProcessing() const;
    unsigned int getIndegree() const;
    unsigned int getOutdegree() const;
    Edge<T> *getPath() const;
    std::vector<Edge<T> *> getIncoming() const;

    void setInfo(T info);
    void setVisited(bool visited);
    void setProcessing(bool processing);

    int getLow() const;
    void setLow(int value);
    int getNum() const;
    std::string getCode() const;
    void setNum(int value);

    void setIndegree(unsigned int indegree);
    void setOutdegree(unsigned int outdegree);
    void setPath(Edge<T> *path);

    Vertex(std::string location, T in, std::string code, bool isParking);

    Edge<T> * addEdge(Vertex<T> *d, double w, bool isWalk);
    bool removeEdge(T in);
    void removeOutgoingEdges();
    bool getIsParking();
    void setIsParking(bool isParked);

    double getWalkingDist() const;
    double getDrivingDist() const;
    void setWalkingDist(double walkingDist);
    void setDrivingDist(double drivingDist);

    bool getShouldBeAvoided() const;
    void setShouldBeAvoided(bool shouldBeAvoided);

    bool getCurrSeeingWalking() const;
    void setCurrSeeingWalking(bool currSeeingWalking);
    double getDist() const;
    void setDist(double dist);
    Edge<T>* getWalkingEdgePath() const;
    Edge<T>* getDrivingEdgePath() const;

    friend class MutablePriorityQueue<Vertex>;
protected:
    T info; // info node // can be info
    std::vector<Edge<T> *> adj; // outgoing edges

    // auxiliary fields
    bool visited = false; // used by DFS, BFS, Prim ...
    bool processing = false; // used by isDAG (in addition to the visited attribute)
    int low = -1, num = -1; // used by SCC Tarjan
    unsigned int indegree = 0; // used by topsort
    unsigned int outdegree = 0;
    double walkingDist = 0;
    double drivingDist = 0;
    Edge<T> * drivingEdgePath = nullptr;
    Edge<T> * walkingEdgePath = nullptr;

    std::vector<Edge<T> *> incoming; // incoming edges

    int queueIndex = 0; // required by MutablePriorityQueue and UFDS

    std::string location = "";

    std::string code = "";

    bool isParking = false;

    bool shouldBeAvoided = false;

    // used to know if we are doing a
    // pathfinding with the walk or the
    // driving edge
    bool currSeeingWalking = true;

    void deleteEdge(Edge<T> *edge);
};

/********************** Edge  ****************************/

template <class T>
class Edge {
public:

    Edge(Vertex<T> *orig, Vertex<T> *dest, double walk_weight, bool isWalk = true);

    Vertex<T> * getDest() const;
    double getWeight() const;
    void setWeight(double weight);
    double getDrivingWeight() const;
    double getWalkingWeight() const;
    bool isSelected() const;
    Vertex<T> * getOrig() const;
    Edge<T> *getReverse() const;
    double getFlow() const;

    void setSelected(bool selected);
    void setReverse(Edge<T> *reverse);
    void setFlow(double flow);

    bool getShouldBeAvoided() const;
    void setShouldBeAvoided(bool shouldBeAvoided);

    bool getCurrSeeingWalking() const;
    void setCurrSeeingWalking(bool currSeeingWalking);

protected:
    Vertex<T> * dest; // destination vertex
    double drivingWeight;
    double walkingWeight;

    // auxiliary fields
    bool selected = false;

    // used for bidirectional edges
    Vertex<T> *orig;
    Edge<T> *reverse = nullptr;

    double flow; // for flow-related problems

    bool shouldBeAvoided = false;

    // used to know if we are doing a
    // pathfinding with the walk or the
    // driving edge
    bool currSeeingWalking = true;
};

/********************** Graph  ****************************/

template <class T>
class Graph {
public:
    ~Graph();

    /*
    * Auxiliary function to find a vertex with a given the content.
    */

    Vertex<T> *findVertex(const T &in) const;

    /*
     *  Adds a vertex with a given content or info (in) to a graph (this).
     *  Returns true if successful, and false if a vertex with that content already exists.
     */

    bool addVertex(std::string location, const T &in, std::string code, bool isParking);
    bool removeVertex(const T &in);

    /*
     * Adds an edge to a graph (this), given the contents of the source and
     * destination vertices and the edge weight (w).
     * Returns true if successful, and false if the source or destination vertex does not exist.
     */

    // bool addEdge(const T &sourc, const T &dest, double w);
    bool removeEdge(const T &source, const T &dest);
    bool addBidirectionalEdge(const T &sourc, const T &dest, double w, bool isWalk, bool shouldBeAvoided);

    int getNumVertex() const;

    std::vector<Vertex<T> *> getVertexSet() const;
    Vertex<T> * getVertex(std::string Code);
    void reset();
    void resetShouldBeAvoided();

    void setCurrSeeingWalking(bool currSeeingWalking);

protected:

    std::vector<Vertex<T> *> vertexSet;    // vertex set

    double ** distMatrix = nullptr;   // dist matrix for Floyd-Warshall
    int **pathMatrix = nullptr;   // path matrix for Floyd-Warshall

    bool addEdge(const T &sourc, const T &dest, double w, bool isWalk);

    /*
     * Finds the index of the vertex with a given content.
     */
    int findVertexIdx(const T &in) const;
    /**
    * Auxiliary function to set the "path" field to make a spanning tree.
    */

};

void deleteMatrix(int **m, int n);
void deleteMatrix(double **m, int n);

/************************* Vertex  **************************/

template <class T>
Vertex<T>::Vertex(std::string location, T in, std::string code, bool isParking):
    location(location), info(in), code(code), isParking(isParking) { }
/*
 * Auxiliary function to add an outgoing edge to a vertex (this),
 * with a given destination vertex (d) and edge weight (w).
 */
template <class T>
Edge<T> * Vertex<T>::addEdge(Vertex<T> *d, double w, bool isWalk) {
    auto newEdge = new Edge<T>(this, d, w, isWalk);
    adj.push_back(newEdge);
    d->incoming.push_back(newEdge);
    return newEdge;
}

/*
 * Auxiliary function to remove an outgoing edge (with a given destination (d))
 * from a vertex (this).
 * Returns true if successful, and false if such edge does not exist.
 */

template <class T>
bool Vertex<T>::removeEdge(T in) {
    bool removedEdge = false;
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        Vertex<T> *dest = edge->getDest();
        if (dest->getInfo() == in) {
            it = adj.erase(it);
            deleteEdge(edge);
            removedEdge = true; // allows for multiple edges to connect the same pair of vertices (multigraph)
        }
        else {
            it++;
        }
    }

    return removedEdge;
}

/*
 * Auxiliary function to remove an outgoing edge of a vertex.
 */
template <class T>
bool Vertex<T>::getIsParking() {
    return isParking;
}
template <class T>
void Vertex<T>::setIsParking(bool isParked){
    isParking = isParked;
}

template <class T>
void Vertex<T>::removeOutgoingEdges() {
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        it = adj.erase(it);
        deleteEdge(edge);
    }
}

template <class T>
bool Vertex<T>::operator<(Vertex<T> & vertex) const {
    return this->getDist() < vertex.getDist();
}

template <class T>
T Vertex<T>::getInfo() const {
    return this->info;
}

template <class T>
int Vertex<T>::getLow() const {
    return this->low;
}

template <class T>
void Vertex<T>::setLow(int value) {
    this->low = value;
}

template <class T>
std::string Vertex<T>::getCode() const {
    return this->code;
}

template <class T>
int Vertex<T>::getNum() const {
    return this->num;
}

template <class T>
void Vertex<T>::setNum(int value) {
    this->num = value;
}

template <class T>
std::vector<Edge<T>*> Vertex<T>::getAdj() const {
    return this->adj;
}

template <class T>
bool Vertex<T>::isVisited() const {
    return this->visited;
}

template <class T>
bool Vertex<T>::isProcessing() const {
    return this->processing;
}

template <class T>
unsigned int Vertex<T>::getIndegree() const {
    return this->indegree;
}

template <class T>
double Vertex<T>::getWalkingDist() const {
    return this->walkingDist;
}

template <class T>
void Vertex<T>::setWalkingDist(double walkingDist) {
    this->walkingDist = walkingDist;
}

template <class T>
void Vertex<T>::setDrivingDist(double drivingDist) {
    this->drivingDist = drivingDist;
}

template <class T>
double Vertex<T>::getDrivingDist() const {
    return this->drivingDist;
}

template <class T>
double Vertex<T>::getDist() const {
    if(currSeeingWalking) {
        return this->walkingDist;
    }
    else {
        return this->drivingDist;
    }
}

template <class T>
Edge<T>* Vertex<T>::getWalkingEdgePath() const {
    return this->walkingEdgePath;
}

template <class T>
Edge<T>* Vertex<T>::getDrivingEdgePath() const {
    return this->drivingEdgePath;
}

template <class T>
void Vertex<T>::setDist(double dist) {
    if(currSeeingWalking) {
        this->walkingDist = dist;
    }
    else {
        this->drivingDist = dist;
    }
}

template <class T>
Edge<T> *Vertex<T>::getPath() const {
    if(currSeeingWalking) {
        return this->walkingEdgePath;
    }
    else {
        return this->drivingEdgePath;
    }
}

template <class T>
std::vector<Edge<T> *> Vertex<T>::getIncoming() const {
    return this->incoming;
}

template <class T>
unsigned int Vertex<T>::getOutdegree() const {
    return this->outdegree;
}

template <class T>
void Vertex<T>::setInfo(T in) {
    this->info = in;
}

template <class T>
void Vertex<T>::setVisited(bool visited) {
    this->visited = visited;
}

template <class T>
void Vertex<T>::setProcessing(bool processing) {
    this->processing = processing;
}

template <class T>
void Vertex<T>::setIndegree(unsigned int indegree) {
    this->indegree = indegree;
}

template <class T>
void Vertex<T>::setOutdegree(unsigned int outdegree) {
    this->outdegree = outdegree;
}

template <class T>
void Vertex<T>::setPath(Edge<T> *path) {
    if(currSeeingWalking) {
        this->walkingEdgePath = path;
    }
    else {
        this->drivingEdgePath = path;
    }
}

template <class T>
void Vertex<T>::deleteEdge(Edge<T> *edge) {
    Vertex<T> *dest = edge->getDest();
    // Remove the corresponding edge from the incoming list
    auto it = dest->incoming.begin();
    while (it != dest->incoming.end()) {
        if ((*it)->getOrig()->getInfo() == info) {
            it = dest->incoming.erase(it);
        }
        else {
            it++;
        }
    }
    delete edge;
}

template<class T>
bool Vertex<T>::getShouldBeAvoided() const {
    return this->shouldBeAvoided;
}

template<class T>
void Vertex<T>::setShouldBeAvoided(bool shouldBeAvoided) {
    this->shouldBeAvoided = shouldBeAvoided;
}

template<class T>
bool Vertex<T>::getCurrSeeingWalking() const {
    return this->currSeeingWalking;
}

template<class T>
void Vertex<T>::setCurrSeeingWalking(bool currSeeingWalking) {
    this->currSeeingWalking = currSeeingWalking;
}

/********************** Edge  ****************************/

template <class T>
Edge<T>::Edge(Vertex<T> *orig, Vertex<T> *dest, double weight, bool isWalk): orig(orig), dest(dest), weight(weight), isWalk(isWalk) {}

template <class T>
Vertex<T> * Edge<T>::getDest() const {
    return this->dest;
}

template <class T>
double Edge<T>::getWeight() const {
    if(currSeeingWalking) {
        return walkingWeight;
    }
    else {
        return drivingWeight;
    }
}

template <class T>
void Edge<T>::setWeight(double weight) {
    if(currSeeingWalking) {
        this->walkingWeight = weight;
    }
    else {
        this->drivingWeight = weight;
    }
}

template <class T>
Vertex<T> * Edge<T>::getOrig() const {
    return this->orig;
}

template <class T>
Edge<T> *Edge<T>::getReverse() const {
    return this->reverse;
}

template <class T>
bool Edge<T>::isSelected() const {
    return this->selected;
}

template <class T>
double Edge<T>::getFlow() const {
    return flow;
}

template <class T>
void Edge<T>::setSelected(bool selected) {
    this->selected = selected;
}

template <class T>
void Edge<T>::setReverse(Edge<T> *reverse) {
    this->reverse = reverse;
}

template <class T>
void Edge<T>::setFlow(double flow) {
    this->flow = flow;
}

template<class T>
bool Edge<T>::getCurrSeeingWalking() const {
    return this->currSeeingWalking;
}

template<class T>
void Edge<T>::setCurrSeeingWalking(bool currSeeingWalking) {
    this->currSeeingWalking = currSeeingWalking;
}

template<class T>
double Edge<T>::getDrivingWeight() const {
    return this->drivingWeight;
}

template<class T>
double Edge<T>::getWalkingWeight() const {
    return this->walkingWeight;
}

template<class T>
bool Edge<T>::getShouldBeAvoided() const {
    return this->shouldBeAvoided;
}

template<class T>
void Edge<T>::setShouldBeAvoided(bool shouldBeAvoided) {
    this->shouldBeAvoided = shouldBeAvoided;
}

/********************** Graph  ****************************/
template <class T>
Vertex<T> * Graph<T>::getVertex(std::string Code) {
    for (Vertex<T> * ver : vertexSet) {
        if (ver->getCode() == Code) return  ver;
    }
    return nullptr;
}

template <class T>
int Graph<T>::getNumVertex() const {
    return vertexSet.size();
}

template <class T>
std::vector<Vertex<T> *> Graph<T>::getVertexSet() const {
    return vertexSet;
}

/*
 * Auxiliary function to find a vertex with a given content.
 */
template <class T>
Vertex<T> * Graph<T>::findVertex(const T &in) const {
    for (auto v : vertexSet)
        if (v->getInfo() == in)
            return v;
    return nullptr;
}

/*
 * Finds the index of the vertex with a given content.
 */
template <class T>
int Graph<T>::findVertexIdx(const T &in) const {
    for (unsigned i = 0; i < vertexSet.size(); i++)
        if (vertexSet[i]->getInfo() == in)
            return i;
    return -1;
}

/*
 *  Adds a vertex with a given content or info (in) to a graph (this).
 *  Returns true if successful, and false if a vertex with that content already exists.
 */

template <class T>
bool Graph<T>::addVertex(std::string location, const T &in, std::string code, bool isParking) {
    if (findVertex(in) != nullptr)
        return false;
    vertexSet.push_back(new Vertex<T>(location, in, code, isParking));
    return true;
}

/*
 *  Removes a vertex with a given content (in) from a graph (this), and
 *  all outgoing and incoming edges.
 *  Returns true if successful, and false if such vertex does not exist.
 */
template <class T>
bool Graph<T>::removeVertex(const T &in) {
    for (auto it = vertexSet.begin(); it != vertexSet.end(); it++) {
        if ((*it)->getInfo() == in) {
            auto v = *it;
            v->removeOutgoingEdges();
            for (auto u : vertexSet) {
                u->removeEdge(v->getInfo());
            }
            vertexSet.erase(it);
            delete v;
            return true;
        }
    }
    return false;
}

/*
 * Adds an edge to a graph (this), given the contents of the source and
 * destination vertices and the edge weight (w).
 * Returns true if successful, and false if the source or destination vertex does not exist.
 */
template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, double w, bool isWalk) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    v1->addEdge(v2, w, isWalk);
    v2->setIndegree(v2->getIncoming().size());
    v1->setOutdegree(v1->getAdj().size());
    return true;
}

/*
 * Removes an edge from a graph (this).
 * The edge is identified by the source (sourc) and destination (dest) contents.
 * Returns true if successful, and false if such edge does not exist.
 */

// WE CHANGED SOME THINGS IN HERE,
// IT MIGHT HAVE SOME BUGS :/
template <class T>
bool Graph<T>::removeEdge(const T &sourc, const T &dest) {
    Vertex<T> * srcVertex = findVertex(sourc);
    if (srcVertex == nullptr) {
        return false;
    }

    bool sucess = srcVertex->removeEdge(dest);

    if(!sucess) {
        return false;
    }

    // ELSE IT WAS SUCESSFUL

    Vertex<T>* destVertex = findVertex(dest);
    destVertex->setIndegree(destVertex->getIncoming().size());
    srcVertex->setOutdegree(srcVertex->getAdj().size());

    return true;

}

template <class T>
bool Graph<T>::addBidirectionalEdge(const T &sourc, const T &dest, double w, bool isWalk, bool shouldBeAvoided) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    auto e1 = v1->addEdge(v2, w, isWalk);
    auto e2 = v2->addEdge(v1, w, isWalk);
    e1->setReverse(e2);
    e2->setReverse(e1);
    e1->setShouldBeAvoided(shouldBeAvoided);
    e2->setShouldBeAvoided(shouldBeAvoided);
    return true;
}

inline void deleteMatrix(int **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

inline void deleteMatrix(double **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

template <class T>
void Graph<T>::reset() {
    for(Vertex<T>* v : getVertexSet()) {
        v->setWalkingDist(INF);
        v->setDrivingDist(INF);
        v->setVisited(false);
        v->setProcessing(false);
        v->setPath(nullptr);
    }
}

template <class T>
void Graph<T>::resetShouldBeAvoided() {
    for(Vertex<T>* v : getVertexSet()) {
        v->setShouldBeAvoided(false);
        for(Edge<T>* e : v->getAdj()) {
            e->setShouldBeAvoided(false);
        }
    }
}

template <class T>
void Graph<T>::setCurrSeeingWalking(bool currSeeingWalking) {
    for(Vertex<T>* v : this->getVertexSet()) {
        v->setSeeingWalking(currSeeingWalking);
    }
}

template <class T>
Graph<T>::~Graph() {
    deleteMatrix(distMatrix, vertexSet.size());
    deleteMatrix(pathMatrix, vertexSet.size());
}

#endif /* DA_TP_CLASSES_GRAPH */