#pragma once
#include "Node.h"

// An undirected, unweighted graph stored as adjacency lists.
// Vertices are numbered 0, 1, 2, ... in the order they are added.
// adj_[v] is the head of a chain of Node<int>. Each node holds one neighbor of v.
// Graph is not a template: vertices are always numbered with int.
//
// RULES (do not change):
//   - Keep every name and signature exactly as written.
//   - New neighbors go at the FRONT of a chain.
class Graph {
private:
    Node<int>** adj_;     // adjacency array of linked list heads; each node in a list holds one neighbor's number
    int capacity_;        // the most vertices this graph can hold
    int numVertices_;     // how many vertices have been added
    int numEdges_;        // how many friendships (each counted once)

public:
    // Done TODO 1: make the adjacency array. Every vertex starts with no neighbors.
    Graph(int capacity) : adj_(nullptr), capacity_(capacity), numVertices_(0), numEdges_(0) {
        adj_ = new Node<int>*[capacity_];
        for (int i = 0; i < capacity_; i++) {
            adj_[i] = nullptr;
        }
    }

    // Done TODO 2: free every node, every int it holds, and the adjacency array.
    // For every row of the adjacency array, steps through the linked list there and deletes each node.
    ~Graph() {
        Node<int> *temp, *next;

        for (int i = 0; i < capacity_; i++) {
            temp = adj_[i];
            while (temp != nullptr) {
                next = temp->next;
                delete temp;
                temp = next;
            }
        }
        delete[] adj_;
    }

    // Adds a vertex and returns its number. Returns -1 if the graph is full. GIVEN.
    int addVertex() {
        if (numVertices_ == capacity_) {
            return -1;
        }
        numVertices_++;
        return numVertices_ - 1;
    }

    // Done TODO 3: is there an edge between a and b?
    // Run through linked list at adj_[a] and check for b.
    bool hasEdge(int a, int b) const {
        if (a == b) {
            std::cout << "Error: adding edge between same vertex " << a << std::endl;
            return false;
        }
        Node<int> *temp = adj_[a];

        while (temp != nullptr) {
            std::cout << *temp->data << std::endl;
            if (*temp->data == b) {
                temp = nullptr;
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    // Done TODO 4: add an undirected edge between a and b.
    //   - Return false (and add nothing) if a or b is not a vertex,
    //     if a == b, or if the edge already exists.
    //   - Otherwise put b at the FRONT of a's chain, put a at the FRONT of b's chain,
    //     count the edge once, and return true.
    bool addEdge(int a, int b) {
        if (numVertices_ < a || numVertices_ < b || a == b || hasEdge(a, b)) {
            return false;
        }
        Node<int> *toA = new Node<int>(new int(a));
        Node<int> *toB = new Node<int>(new int(b));
        toA->next = adj_[b];
        toB->next = adj_[a];
        adj_[b] = toA;
        adj_[a] = toB;

        numEdges_++;
        return true;
    }

    // Done TODO 5: how many neighbors does v have?
    int degree(int v) const {
        int total = 0;
        Node<int> *temp = adj_[v];

        while (temp != nullptr) {
            total++;
            temp = temp->next;
        }
        temp = nullptr;
        return total;
    }

    // The first node in v's chain. Walk it with ->next. GIVEN.
    Node<int>* neighbors(int v) const {
        return adj_[v];
    }

    int numVertices() const { return numVertices_; }
    int numEdges() const { return numEdges_; }
};
