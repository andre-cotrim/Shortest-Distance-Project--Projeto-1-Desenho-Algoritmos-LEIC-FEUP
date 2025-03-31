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

/**
 * @brief Represents a vertex in the graph.
 *
 * @tparam T The type of the vertex identifiers.
 */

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

    std::string getCode() const;

    void setIndegree(unsigned int indegree);
    void setOutdegree(unsigned int outdegree);
    void setPath(Edge<T> *path);

    Vertex(std::string location, T in, std::string code, bool isParking);

    Edge<T> * addEdge(Vertex<T> *d, double drivingWeight, double walkingWeight);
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

    friend class MutablePriorityQueue<Vertex>;
protected:
    T info; // info node
    std::vector<Edge<T> *> adj; // outgoing edges

    // auxiliary fields
    bool visited = false; // used by DFS, BFS, Prim ...
    bool processing = false; // used by isDAG (in addition to the visited attribute)
    unsigned int indegree = 0; // used by topsort
    unsigned int outdegree = 0;
    double walkingDist = 0;
    double drivingDist = 0;
    Edge<T> * edgePath = nullptr;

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

/**
 * @brief Represents an edge in the graph.
 *
 * @tparam T The type of the vertex identifiers.
 */
template <class T>
class Edge {
public:

    Edge(Vertex<T> *orig, Vertex<T> *dest, double drivingWeight, double walkingWeight);

    Vertex<T>* getDest() const;
    double getWeight() const;
    void setWeight(double weight);
    double getDrivingWeight() const;
    double getWalkingWeight() const;
    bool isSelected() const;
    Vertex<T> * getOrig() const;
    Edge<T> *getReverse() const;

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

    bool shouldBeAvoided = false;

    // used to know if we are doing a
    // pathfinding with the walk or the
    // driving edge
    bool currSeeingWalking = true;
};

/********************** Graph  ****************************/

/**
 * @brief Represents a graph.
 *
 * @tparam T The type of the vertex identifiers.
 */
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
    bool addBidirectionalEdge(const T &sourc, const T &dest, double drivingWeight, double walkingWeight, bool shouldBeAvoided);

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

    bool addEdge(const T &sourc, const T &dest, double drivingWeight,  double walkingWeight);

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



/**
 * @brief Constructor for the Vertex class.
 *
 * @tparam T The type of the vertex identifiers.
 * @param location The location of the vertex.
 * @param in The id of the vertex.
 * @param code The code of the vertex.
 * @param isParking Boolean indicating if the vertex is a parking vertex.
 */
template <class T>
Vertex<T>::Vertex(std::string location, T in, std::string code, bool isParking):
    location(location), info(in), code(code), isParking(isParking) { }

/**
 * @brief Auxiliary function to add an outgoing edge to a vertex (this), with a given destination vertex (d) and edge weight (w).
 *
 *@tparam T The type of the vertex ident
 * @param d The destination vertex.
 * @param drivingWeight The weight of the edge for driving.
 * @param walkingWeight The weight of the edge for walking.
 * @return A pointer to the new edge.
 */
template <class T>
Edge<T> * Vertex<T>::addEdge(Vertex<T> *d, double drivingWeight, double walkingWeight) {
    auto newEdge = new Edge<T>(this, d, drivingWeight, walkingWeight);
    adj.push_back(newEdge);
    d->incoming.push_back(newEdge);
    return newEdge;
}


/**
 * @brief Auxiliary function to remove an outgoing edge (with a given destination (d)) from a vertex (this)
 *
 * @tparam T The type of the vertex ident
 * @param in The id of the destination vertex
 * @return True if successful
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


/**
 * @brief Auxiliary function to remove an outgoing edge of a vertex.
 *
 * @return True if the vertex is a parking spot.
 */
template <class T>
bool Vertex<T>::getIsParking() {
    return isParking;
}


/**
 * @brief Sets the parking status of the vertex.
 *
 * @param isParked Boolean indicating if the vertex is a parking vertex.
 */
template <class T>
void Vertex<T>::setIsParking(bool isParked){
    isParking = isParked;
}

/**
 * @brief Removes all outgoing edges from a vertex.
 */
template <class T>
void Vertex<T>::removeOutgoingEdges() {
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        it = adj.erase(it);
        deleteEdge(edge);
    }
}


/**
 * @brief Comparison operator for Vertex class.
 * @tparam T The type of the vertex ident.
 * @param vertex The vertex to compare with.
 * @return True if this vertex has a smaller distance.
 */
template <class T>
bool Vertex<T>::operator<(Vertex<T> & vertex) const {
    return this->getDist() < vertex.getDist();
}

/**
 * @brief Gets the id of the vertex.
 *
 * @return The id of the vertex.
 */
template <class T>
T Vertex<T>::getInfo() const {
    return this->info;
}

/**
 * @brief Gets the code of the vertex.
 *
 * @return The code of the vertex.
 */
template <class T>
std::string Vertex<T>::getCode() const {
    return this->code;
}

/**
 * @brief Gets the adjacent edges of the vertex.
 *
 * @return A vector of pointers to the adjacent edges.
 */
template <class T>
std::vector<Edge<T>*> Vertex<T>::getAdj() const {
    return this->adj;
}

/**
 * @brief Checks if the vertex has been visited.
 *
 * @return True if the vertex has been visited.
 */
template <class T>
bool Vertex<T>::isVisited() const {
    return this->visited;
}

/**
 * @brief Checks if the vertex is being processed.
 *
 * @return True if the vertex is being processed.
 */
template <class T>
bool Vertex<T>::isProcessing() const {
    return this->processing;
}

/**
 * @brief Gets the indegree of the vertex.
 *
 * @return The indegree of the vertex.
 */
template <class T>
unsigned int Vertex<T>::getIndegree() const {
    return this->indegree;
}

/**
 * @brief Gets the indegree of the vertex.
 *
 * @return The indegree of the vertex.
 */
template <class T>
double Vertex<T>::getWalkingDist() const {
    return this->walkingDist;
}

/**
 * @brief Gets the walking distance of the vertex.
 *
 * @return The walking distance of the vertex.
 */
template <class T>
void Vertex<T>::setWalkingDist(double walkingDist) {
    this->walkingDist = walkingDist;
}

/**
 * @brief Sets the driving distance of the vertex.
 *
 * @param drivingDist The driving distance to set.
 */
template <class T>
void Vertex<T>::setDrivingDist(double drivingDist) {
    this->drivingDist = drivingDist;
}

/**
 * @brief Gets the driving distance of the vertex.
 *
 * @return The driving distance of the vertex.
 */
template <class T>
double Vertex<T>::getDrivingDist() const {
    return this->drivingDist;
}

/**
 * @brief Gets the distance of the vertex based on the current mode.
 *
 * @return The distance of the vertex.
 */
template <class T>
double Vertex<T>::getDist() const {
    if(currSeeingWalking) {
        return this->walkingDist;
    }
    else {
        return this->drivingDist;
    }
}

/**
 * @brief Sets the distance of the vertex based on the current mode.
 *
 * @param dist The distance to set.
 */
template <class T>
void Vertex<T>::setDist(double dist) {
    if(currSeeingWalking) {
        this->walkingDist = dist;
    }
    else {
        this->drivingDist = dist;
    }
}

/**
 * @brief Gets the path edge of the vertex.
 *
 * @return A pointer to the path edge.
 */
template <class T>
Edge<T> * Vertex<T>::getPath() const {
    return edgePath;
}

/**
 * @brief Gets the incoming edges of the vertex.
 *
 * @return A vector of pointers to the incoming edges.
 */
template <class T>
std::vector<Edge<T> *> Vertex<T>::getIncoming() const {
    return this->incoming;
}

/**
 * @brief Gets the outdegree of the vertex.
 *
 * @return The outdegree of the vertex.
 */
template <class T>
unsigned int Vertex<T>::getOutdegree() const {
    return this->outdegree;
}

/**
 * @brief Sets the id stored in the vertex.
 *
 * @param in The id to set.
 */
template <class T>
void Vertex<T>::setInfo(T in) {
    this->info = in;
}

/**
 * @brief Sets the visited status of the vertex.
 *
 * @param visited The visited status to set.
 */
template <class T>
void Vertex<T>::setVisited(bool visited) {
    this->visited = visited;
}

/**
 * @brief Sets the processing status of the vertex.
 *
 * @param processing The processing status to set.
 */
template <class T>
void Vertex<T>::setProcessing(bool processing) {
    this->processing = processing;
}

/**
 * @brief Sets the indegree of the vertex.
 *
 * @param indegree The indegree to set.
 */
template <class T>
void Vertex<T>::setIndegree(unsigned int indegree) {
    this->indegree = indegree;
}

/**
 * @brief Sets the outdegree of the vertex.
 *
 * @param outdegree The outdegree to set.
 */
template <class T>
void Vertex<T>::setOutdegree(unsigned int outdegree) {
    this->outdegree = outdegree;
}

/**
 * @brief Sets the path edge of the vertex.
 *
 * @param path A pointer to the path edge of the vertex.
 */
template <class T>
void Vertex<T>::setPath(Edge<T> *path) {
    this->edgePath = path;
}

/**
 * @brief Deletes an edge from the vertex.
 *
 * @param edge A pointer to the edge to delete.
 */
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

/**
 * @brief Checks if the vertex should be avoided.
 *
 * @return True if the vertex should be avoided.
 */
template<class T>
bool Vertex<T>::getShouldBeAvoided() const {
    return this->shouldBeAvoided;
}

/**
 * @brief Sets if edge should be avoided.
 *
 * @param shouldBeAvoided The should be avoided status to set.
 */
template<class T>
void Vertex<T>::setShouldBeAvoided(bool shouldBeAvoided) {
    this->shouldBeAvoided = shouldBeAvoided;
}

/**
 * @brief Checks if the current mode is walking.
 *
 * @return True if the current mode is walking.
 */
template<class T>
bool Vertex<T>::getCurrSeeingWalking() const {
    return this->currSeeingWalking;
}

/**
 * @brief Sets the current mode to walking or driving.
 *
 * @param currSeeingWalking The current mode to set.
 */
template<class T>
void Vertex<T>::setCurrSeeingWalking(bool currSeeingWalking) {
    this->currSeeingWalking = currSeeingWalking;
}

/********************** Edge  ****************************/

/**
 * @brief Constructor for the Edge class.
 *
 * @param orig The origin vertex.
 * @param dest The destination vertex.
 * @param drivingWeight The weight of the edge for driving.
 * @param walkingWeight The weight of the edge for walking.
 */
template <class T>
Edge<T>::Edge(Vertex<T> *orig, Vertex<T> *dest, double drivingWeight, double walkingWeight): orig(orig), dest(dest), drivingWeight(drivingWeight), walkingWeight(walkingWeight) {}


/**
 * @brief Gets the destination vertex of the edge.
 *
 * @return A pointer to the destination vertex.
 */
template <class T>
Vertex<T> * Edge<T>::getDest() const {
    return this->dest;
}

/**
 * @brief Gets the weight of the edge based on the current mode.
 *
 * @return The weight of the edge.
 */
template <class T>
double Edge<T>::getWeight() const {
    if(currSeeingWalking) {
        return walkingWeight;
    }
    else {
        return drivingWeight;
    }
}

/**
 * @brief Sets the weight of the edge based on the current mode.
 *
 * @param weight The weight of the edge to set.
 */
template <class T>
void Edge<T>::setWeight(double weight) {
    if(currSeeingWalking) {
        this->walkingWeight = weight;
    }
    else {
        this->drivingWeight = weight;
    }
}

/**
 * @brief Gets the origin vertex of the edge.
 *
 * @return A pointer to the origin vertex.
 */
template <class T>
Vertex<T> * Edge<T>::getOrig() const {
    return this->orig;
}

/**
 * @brief Gets the reverse edge.
 *
 * @return A pointer to the reverse edge.
 */
template <class T>
Edge<T> *Edge<T>::getReverse() const {
    return this->reverse;
}

/**
 * @brief Checks if the edge is selected.
 *
 * @return True if the edge is selected.
 */
template <class T>
bool Edge<T>::isSelected() const {
    return this->selected;
}

/**
 * @brief Sets the selected status of the edge.
 *
 * @param selected The selected status to set.
 */
template <class T>
void Edge<T>::setSelected(bool selected) {
    this->selected = selected;
}

/**
 * @brief Sets the reverse edge.
 *
 * @param reverse A pointer to the reverse edge.
 */
template <class T>
void Edge<T>::setReverse(Edge<T> *reverse) {
    this->reverse = reverse;
}

/**
 * @brief Checks the current mode.
 *
 * @return True if the current mode is walking.
 */
template<class T>
bool Edge<T>::getCurrSeeingWalking() const {
    return this->currSeeingWalking;
}

/**
 * @brief Sets the current mode to walking or driving.
 *
 * @param currSeeingWalking The current mode to set.
 */
template<class T>
void Edge<T>::setCurrSeeingWalking(bool currSeeingWalking) {
    this->currSeeingWalking = currSeeingWalking;
}

/**
 * @brief Gets the driving weight of the edge.
 *
 * @tparam T The type of the vertex identifiers.
 * @return The driving weight of the edge.
 */
template<class T>
double Edge<T>::getDrivingWeight() const {
    return this->drivingWeight;
}

/**
 * @brief Gets the walking weight of the edge.
 *
 * @tparam T The type of the vertex identifiers.
 * @return The walking weight of the edge.
 */
template<class T>
double Edge<T>::getWalkingWeight() const {
    return this->walkingWeight;
}

/**
 * @brief Checks if the edge should be avoided.
 *
 * @tparam T The type of the vertex identifiers.
 * @return True if the edge should be avoided, otherwise false.
 */
template<class T>
bool Edge<T>::getShouldBeAvoided() const {
    return this->shouldBeAvoided;
}

/**
 * @brief Sets if the edge should be avoided.
 *
 * @tparam T The type of the vertex identifiers.
 * @param shouldBeAvoided The should be avoided status to set.
 */
template<class T>
void Edge<T>::setShouldBeAvoided(bool shouldBeAvoided) {
    this->shouldBeAvoided = shouldBeAvoided;
    if(this->reverse != nullptr) {
        this->reverse->shouldBeAvoided = shouldBeAvoided;
    }
}

/********************** Graph  ****************************/

/**
 * @brief Finds a vertex by its code.
 *
 * @param Code The code of the vertex to find.
 * @return A pointer to the found vertex, or nullptr if not found.
 */
template <class T>
Vertex<T> * Graph<T>::getVertex(std::string Code) {
    for (Vertex<T> * ver : vertexSet) {
        if (ver->getCode() == Code) return  ver;
    }
    return nullptr;
}

/**
 * @brief Gets the number of vertices in the graph.
 *
 * @return The number of vertices.
 */
template <class T>
int Graph<T>::getNumVertex() const {
    return vertexSet.size();
}

/**
 * @brief Gets the set of vertices in the graph.
 *
 * @return A vector containing pointers to all vertices.
 */
template <class T>
std::vector<Vertex<T> *> Graph<T>::getVertexSet() const {
    return vertexSet;
}

/**
 * @brief Finds a vertex by its id.
 *
 * @param in The id of the vertex to find.
 * @return A pointer to the found vertex, or nullptr if not found.
 */
template <class T>
Vertex<T> * Graph<T>::findVertex(const T &in) const {
    for (auto v : vertexSet)
        if (v->getInfo() == in)
            return v;
    return nullptr;
}

/**
 * @brief Finds the index of a vertex by its content.
 *
 * @param in The content of the vertex.
 * @return The index of the vertex, or -1 if not found.
 */
template <class T>
int Graph<T>::findVertexIdx(const T &in) const {
    for (unsigned i = 0; i < vertexSet.size(); i++)
        if (vertexSet[i]->getInfo() == in)
            return i;
    return -1;
}

/**
 * @brief Adds a new vertex to the graph with a given content or info (in) to a graph (this).
 *
 * @param location The location of the vertex.
 * @param in The id of the vertex.
 * @param code The code of the vertex.
 * @param isParking Whether the vertex represents a parking location.
 * @return Returns true if successful, and false if a vertex with that content already exists.
 */
template <class T>
bool Graph<T>::addVertex(std::string location, const T &in, std::string code, bool isParking) {
    if (findVertex(in) != nullptr)
        return false;
    vertexSet.push_back(new Vertex<T>(location, in, code, isParking));
    return true;
}

/**
* @brief Removes a vertex from the graph with a given content (in) from a graph (this), and all outgoing and incoming edges.
 *
 * @param in The if of the vertex to remove.
 * @return true if successful, and false if such vertex does not exist.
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

/**
 * @brief Adds a directed edge between two vertices to a graph (this), given the contents of the source anddestination vertices and the edge weight (w).
 *
 * @param sourc The source vertex.
 * @param dest The destination vertex.
 * @param drivingWeight The weight for driving distance.
 * @param walkingWeight The weight for walking distance.
 * @return Returns true if successful, and false if the source or destination vertex does not exist.
 */
template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, double drivingWeight,  double walkingWeight) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    v1->addEdge(v2, drivingWeight, walkingWeight);
    v2->setIndegree(v2->getIncoming().size());
    v1->setOutdegree(v1->getAdj().size());
    return true;
}

/**
* @brief Removes a directed edge between two vertices
 * @param sourc The source vertex.
 * @param dest The destination vertex.
 * @return Returns true if successful, and false if such edge does not exist.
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


/**
 * @brief Adds a bidirectional edge between two vertices.
 *
 * @param sourc The source vertex.
 * @param dest The destination vertex.
 * @param drivingWeight The weight for driving distance.
 * @param walkingWeight The weight for walking distance.
 * @param shouldBeAvoided If the edge should be avoided
 * @return True if the edge was added successfully
 */
template <class T>
bool Graph<T>::addBidirectionalEdge(const T &sourc, const T &dest, double drivingWeight, double walkingWeight, bool shouldBeAvoided) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    if (v1 == nullptr || v2 == nullptr)
        return false;
    auto e1 = v1->addEdge(v2, drivingWeight, walkingWeight);
    auto e2 = v2->addEdge(v1, drivingWeight, walkingWeight);
    e1->setReverse(e2);
    e2->setReverse(e1);
    e1->setShouldBeAvoided(shouldBeAvoided);
    e2->setShouldBeAvoided(shouldBeAvoided);
    return true;
}

/**
 * @brief Deletes a dynamically allocated matrix.
 *
 * @param m The matrix to delete.
 * @param n The number of rows in the matrix.
 */
inline void deleteMatrix(int **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

/**
 * @brief Deletes a dynamically allocated matrix.
 *
 * @param m The matrix to delete.
 * @param n The number of rows in the matrix.
 */
inline void deleteMatrix(double **m, int n) {
    if (m != nullptr) {
        for (int i = 0; i < n; i++)
            if (m[i] != nullptr)
                delete [] m[i];
        delete [] m;
    }
}

/**
 * @brief Resets the graph by setting graph to default values.
 *
 *  O(V)
 */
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

/**
 * @brief Resets the "shouldBeAvoided" flag for all vertices and edges.
 *
 * O(V + E)
 */
template <class T>
void Graph<T>::resetShouldBeAvoided() {
    for(Vertex<T>* v : getVertexSet()) {
        v->setShouldBeAvoided(false);
        for(Edge<T>* e : v->getAdj()) {
            e->setShouldBeAvoided(false);
        }
    }
}

/**
 * @brief Sets the current mode for walking paths.
 *
 * @param currSeeingWalking Whether the current view mode is walking.
 */
template <class T>
void Graph<T>::setCurrSeeingWalking(bool currSeeingWalking) {
    for(Vertex<T>* v : this->getVertexSet()) {
        v->setCurrSeeingWalking(currSeeingWalking);
        for(Edge<T>* e : v->getAdj()) {
            e->setCurrSeeingWalking(currSeeingWalking);
        }
    }
}

/**
 * @brief Destructor for the Graph class.
 */
template <class T>
Graph<T>::~Graph() {
    deleteMatrix(distMatrix, vertexSet.size());
    deleteMatrix(pathMatrix, vertexSet.size());
}

#endif /* DA_TP_CLASSES_GRAPH */