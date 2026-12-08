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
    Node<int>** adj_;     // an array of capacity_ chain heads
    int capacity_;        // the most vertices this graph can hold
    int numVertices_;     // how many vertices have been added
    int numEdges_;        // how many friendships (each counted once)

public:
    // TODO 1: make the adjacency array. Every vertex starts with no neighbors.
    Graph(int capacity) : adj_(nullptr), capacity_(capacity), numVertices_(0), numEdges_(0) {
        if (capacity_ > 0) {
            adj_ = new Node<int>*[capacity_];               // declares adj_ a new array of capacity pointers
            for (int i = 0; i < capacity_; i++) {           // loops through each slot in array
                adj_[i] = nullptr;                          // sets each pointer to nullptr
            }
        }
    }

    // TODO 2: free every node, every int it holds, and the adjacency array.
    ~Graph() {
        if (adj_ != nullptr) {                                  
            for (int i = 0; i < capacity_; i++) {               // for loop iterates through entire adj_ array
                Node<int>* temp = adj_[i];                      // assigns temp node that will iterate through slot's chain
                while (temp != nullptr) {                       // while temp chain is not empty
                    Node<int>* next = temp->next;               // store next
                    delete temp->data;                          // delete tempt's data
                    delete temp;                                // delete tempt node
                    temp = next;                                // move to next in chain until chain is empty
                }
            }
            delete[] adj_;                                      // deletes adj_ array now that array is empty
            adj_ = nullptr;                                     // points adj_ to nullptr to avoid dangling pointers
        }
    }

    // Adds a vertex and returns its number. Returns -1 if the graph is full. GIVEN.
    int addVertex() {
        if (numVertices_ == capacity_) {
            return -1;
        }
        numVertices_++;
        return numVertices_ - 1;
    }

    // TODO 3: is there an edge between a and b?
    bool hasEdge(int a, int b) const {
        if ( a < 0 || b < 0 || a >= numVertices_ || b >= numVertices_ ) {   // bounds check
            return false;                                                   // returns false if out of bounds
        }

        Node<int>* temp = adj_[a];                          // assigns temp to a's chain
        while (temp != nullptr) {
            Node<int>* next = temp->next;                   // assigns next to temp's next node
            if (temp->data != nullptr && *temp->data == b) {// checks if data ptr not null and compares against b int
                return true;                                // edge is found
            }
            temp = next;                                    // sets temp to next to continue checking chain
        }
        return false;                                       // returns false if no edge found
    }

    // TODO 4: add an undirected edge between a and b.
    //   - Return false (and add nothing) if a or b is not a vertex,
    //     if a == b, or if the edge already exists.
    //   - Otherwise put b at the FRONT of a's chain, put a at the FRONT of b's chain,
    //     count the edge once, and return true.
    bool addEdge(int a, int b) {
        if ( a < 0 || b < 0 || a >= numVertices_ || b >= numVertices_ || a == b || hasEdge(a, b) == true) {
            return false;                                   // checks bounds, returns false if out of bounds
        }

        Node<int>* temp1 = new Node<int>(new int(b));       // creates new temp1 node = int b
        temp1->next = adj_[a];                              // points temp1 to a's chain
        adj_[a] = temp1;                                    // sets a's chain = temp1

        Node<int>* temp2 = new Node<int>(new int(a));       // creates new temp2 node = int a
        temp2->next = adj_[b];                              // points temp2 to b's chain
        adj_[b] = temp2;                                    // sets b's chain = temp2

        numEdges_++;                            // increase edge count by 1
        return true;
    }

    // TODO 5: how many neighbors does v have?
    int degree(int v) const {
        if (v < 0 || v >= numVertices_) {                   // checks bounds, returns -1 if out of bounds
            return -1;
        }

        int degree = 0;                                     // starts degree count as 0
        Node<int>* temp = adj_[v];                          // sets temp = adj_[v] to iterate through chain

        while (temp != nullptr) {                           // loop continues until chain end (nullptr) reached
            Node<int>* next = temp->next;                   // next stored
            if (temp->data != nullptr) {                    // checks for valid int data
                degree++;                                   // increase degree count
            }
            temp = next;                                    // move to check next value
        }
        return degree;                      // return total degree count
    }

    // The first node in v's chain. Walk it with ->next. GIVEN.
    Node<int>* neighbors(int v) const {
        return adj_[v];
    }

    int numVertices() const { return numVertices_; }
    int numEdges() const { return numEdges_; }
};
