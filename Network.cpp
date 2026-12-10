#include "Network.h"
#include <iostream>

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }
    return index_.at(name);
}

// ===================== SETUP =====================

// TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    if (MAX_PEOPLE > 0) {
        people_ = new Person*[MAX_PEOPLE];                  // declares people_ a new array of Person pointers
        for (int i = 0; i < MAX_PEOPLE; i++) {              // loops through each slot in array
            people_[i] = nullptr;                           // sets each pointer to nullptr
        }
    }
}

// TODO 7: free every Person and the people_ array.
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    if (people_ != nullptr) {
        for (int i = 0; i < MAX_PEOPLE; i++) {                  // for loop iterates through entire people_ array
            delete people_[i];                                  // deletes value stored in slot
            people_[i] = nullptr;                               // points slot to nullptr
        }
        delete[] people_;                                       // deletes array
        people_ = nullptr;                                      // avoids dangling pointers
    }
}

// TODO 8: open the network file and build the network.
//   The file has two kinds of lines:
//     PERSON <name> <bio>     name is one word. bio is the rest of the line.
//     FRIENDS <name> <name>
//   - If the file will not open, print exactly:
//       Error: could not open file <fileName>
//   - For PERSON: if the name is already in the network, print exactly:
//       Error: <name> is listed twice.
//     Otherwise add a vertex, make the Person, and store name -> vertex in index_.
//   - For FRIENDS: if either name is not in the network, print exactly:
//       Error: <name> is not in the network.
//     If the friendship is to yourself or is listed twice, print exactly:
//       Error: bad friendship <name> <name>.
//   - Any other line: print exactly:
//       Error: unknown line: <line>
//   - Return false right after printing any error. Return true at the end.
bool Network::load(const std::string& fileName) {
    std::ifstream in(fileName);                                                     // loads file as in
    if (!in.is_open()) {                                                            // if in cannot open print error
        std::cout << "Error: could not open file " << fileName << std::endl;        // and return false
        return false;
    }

    std::string line;                                                               // string variable to store non blank lines of txt
    while (nextLine(in,line)) {                                               // while loop will iterate as long as there are nonempty lines of text left

        std::string first, rest;                                                    // declares string variables to pass into splitFirst
        splitFirst(line, first, rest);                                        // calls splitFirst to seperate line

        if ( first == "PERSON") {
            std::string name, bio;

            splitFirst(rest, name, bio);                        // splits remainder of line to isolate name
            if (indexOf(name) != -1) {                                            // indexOf returns -1 for new names, if not a new name display error
                std::cout << "Error: " << name << " is listed twice." << std::endl;
                return false;                                                     // ends funct for bad files
            }

            int v = graph_.addVertex();                                           // creates new vertext for new person
            if (v < 0) {                                                          // addVertext returns -1 if at capacity
                return false;                                                     // ends function if at capacity
            }
            people_[v] = new Person(name, bio);                                   // creates Person object
            index_[name] = v;                                                     // assigns vertex number to the name
        } else if ( first == "FRIENDS") {
            std::string name1, name2;
            splitFirst(rest, name1, name2);

            int vertex1 = indexOf(name1);
            int vertex2 = indexOf(name2);

            if (vertex1 == -1) {                                                               // checks if friend is in network
                std::cout << "Error: " << name1 << " is not in the network." << std::endl;     // displays error
                return false;
            }
            if (vertex2 == -1) {                                                               // checks if friend is in network
                std::cout << "Error: " << name2 << " is not in the network." << std::endl;     // displays error
                return false;
            }
            if ( !graph_.addEdge(vertex1, vertex2) ) {                                          // addEdge returns false if out of bounds or invalid
                std::cout << "Error: bad friendship " << name1 << " " << name2 << "." << std::endl; // displays error
                return false;
            }
        }else {
            std::cout << "Error: unknown line: " << line << std::endl;                              // if first word isn't PERSON or FRIENDS line fails
            return false;
        }
    } // end of while loop

    return true;    // returns true if entire file loads with no errors

}

// ===================== SEARCHING =====================

// TODO 9: breadth-first search from start.
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.
void Network::bfs(int start, int* parent, int* dist) const {
    int totalVertices = graph_.numVertices();                   // stores number of vertices

    for ( int i = 0; i < totalVertices; i++ ) {                 // sets all vertices to -1 for each array slot
        parent[i] = -1;                                         // -1 for start and for anyone unreached
        dist[i] = -1;
    }

    if ( start < 0 || start >= totalVertices ) {                // checks for valid starting vertice
        return;
    }

    Queue<int> bfsQueue;                                        // creates queue of ints for search
    dist[start] = 0;                                            // starting vertice is reached so start == 0
    bfsQueue.enqueue(new int(start));
    Node<int>* current = graph_.neighbors(start);

    while ( !bfsQueue.isEmpty() ) {
        int* first = bfsQueue.dequeue();                        // takes the pointer from queue and dequeues it
        int v = *first;                                         // stores the int value
        delete first;                                           // deletes variable to prevent leak

        Node<int>* current = graph_.neighbors(v);               // get's start of linked list for v's neighbors
        while ( current != nullptr ) {                          // loops while there are valid neighbors to explore/searches entire chains
            if ( current->data != nullptr ) {
                int neighborVertex = *(current->data);          // stores a neighbor of current
                if ( dist[neighborVertex] == -1 ) {             // if the neighbor has NOT been visited yet
                    dist[neighborVertex] = dist[v] + 1;         // distance adds another edge out in the path
                    parent[neighborVertex] = v;                 // records our path, who (which vertex) we came from
                    bfsQueue.enqueue(new int(neighborVertex));  // neighbor vertex added to queue
                }
            }
            current = current->next;                            // continues to check the next path options
        }
    }
}

// TODO 10: print how a and b are connected.
//   - If a name is not in the network, print exactly (check a first):
//       Error: <name> is not in the network.
//   - If a and b are the same person, print exactly:
//       That is the same person.
//   - If there is no path, print exactly:
//       <a> and <b> are not connected.
//   - Otherwise print exactly two lines:
//       Degrees of separation: <d>
//       Path: <a> -> <name> -> ... -> <b>
//   Hint: parent[] walks the path BACKWARD, from b to a.
void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    int vertexA = indexOf(a);       // finds vertex # of A
    int vertexB = indexOf(b);       // finds vertex # of b
    if (vertexA == -1) {            // -1 = not visited so vertex not in network
        std::cout << "Error: " << a << " is not in the network." << std::endl;
        return;
    }
    if (vertexB == -1) {            // -1 = not visited so vertex not in network
        std::cout << "Error: " << b << " is not in the network." << std::endl;
        return;
    }
    if ( vertexA == vertexB ) {     // no vertex #s repeat, if equal they are the same person
        std::cout << "This is the same person." << std::endl;
        return;
    }

    int count = graph_.numVertices();       // total people in the network
    int* parent = new int[count];           // parent node came from to reach vertex
    int* dist = new int[count];             // shortest path found
    bfs(vertexA, parent, dist);             // fills each array starting at vertexA

    if ( dist[vertexB] == -1) {             // vertexB never reached vertexA
        std::cout << vertexA << " and " << vertexB << " are not connected." << std::endl;
    }else {
        std::cout<< "Degrees of seperation: " << dist[vertexB] << std::endl;

        int steps = dist[vertexB]+1;            // will count the people on each step of path
        int* path = new int[steps];             // array to hold the path from A to B in order
        int current = vertexB;                  // will old vertexB in order to work backwards for path

        for ( int i = steps; i >= 0; i--) {
            path[i] = current;                  // puts current person first
            current = parent[current];          // works backwards moving to current's parent
        }

        std::cout << "Path: ";
        for ( int i = 0; i < steps; i++) {
            if (i>0) {                              // if it is not last name in path
                std::cout << " -> ";                // print -> next arrow
            }
            std::cout << people_[path[i]]->getName();   // print name of person
        }
        std::cout << std::endl;
        delete [] path;                             // deletes path when finished
    }
    delete [] parent;                               // deletes both arrays when finished
    delete [] dist;
}

// TODO 11: suggest new friends for name: friends of friends who are not
// already friends with name, and are not name.
//   - If name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   - Otherwise print:
//       Friend suggestions for <name>:
//     then one line per suggestion, in vertex order (the order people appear in the file):
//         <suggestion> (<k> mutual)
//     where k is how many friends they share with name.
//     If there are none, print:
//         (none)
void Network::suggestFriends(const std::string& name) const {
    int vertex = indexOf(name);                                 // finds vertex
    if ( vertex == -1) {                                        // -1 = not visited so vertex not in network
        std::cout<< "Error: " << name << " is not in the network." << std::endl;
        return;
    }

    int count = graph_.numVertices();       // total people in the network
    int* mutuals = new int[count];          // new array to store mutual connections/friends
    for (int i = 0; i < count; i++) {       // iterates through entire array
        mutuals[i] = 0;                     // sets each to a starting 0 value
    }

    for (Node<int>* friends = graph_.neighbors(vertex); friends != nullptr; friends = friends->next) {          // for each friend/ neighbor of the vertex
        int friendsVertex = *(friends->data);                                                                   // gets the vertex number
        for (Node<int>* mutualFriend = graph_.neighbors(friendsVertex); friendsVertex != nullptr; friendsVertex = friendsVertex->next) { // finds all the friends of friends
            int m = *mutualFriend->data;                                                                        // gets vertex number
            if (m != vertex && !graph_.hasEdge(m, vertex)) {                                                // skips the connection if it is the original person/vertex
                mutuals[m]++;                                                                                   // and skips if that mutual is already friends with original person/vertex
            }
        }
    } // end of outer for

    //format output
    std::cout<< "Friend suggestions for " << name << ":" << std::endl;
    bool found = false;         // track if any suggestions made or not

    for (int j = 0; j < count; j++) {
        if (mutuals[j] > 0) {
            std::cout<<" " << people_[j]->getName() << " (" << mutuals[j] << " mutual)" <<std::endl;
            found = true;
        }
    }

    if ( found == false ) {
        std::cout<< " (none)" << std::endl;
    }
    delete [] mutuals;                                     // deletes arrau when finished
}

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    group[v] = groupNumber;

    for (Node<int>* friends = graph_.neighbors(v); friends != nullptr; friends = friends->next) {           // iterates through each friend of v
        int w = *(friends->data);                                                           // gets friends vertex number
        if ( group[w] == 0 ) {                                                              // if 0 means w has not been given a group yet
            markGroup(w, group, groupNumber);                                             // recurive, goes all the way down w then back up
        }
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int total = graph_.numVertices();                   // total # of people in the network
    int* group = new int[total];

    for ( int i = 0; i < total; i++) {                  // sets each group slot to 0
        group[i] = 0;
    }

    int numOfgroups = 0;                                      // will track # of groups found
    for (int v = 0; v < total; v++) {
        if (group[v] == 0) {                                  // 0 = unvisited yet
            numOfgroups++;                                    // increase number of groups
            markGroup(v, group, numOfgroups);      // dfs reaches everyone in that group connected to v
        }
    }

    //format output
    std::cout << "Friend groups: " << numOfgroups << std::endl;
    for (int k = 1; k <= numOfgroups; k++) {        // iterates through all groups starting at 1
        int size = 0;                               // counts total in that friend group
        for (int v = 0; v < total; v++) {
            if (group[v] == k) {
                size++;
            }
        }

        std::cout << "Group: " << k << " (" << size << "): ";
        bool first = true;
        for (int m = 0; m < total; m++) {
            if (group[m] == k) {
                if (!first) {
                    std::cout<<", ";
                }
                std::cout<< people_[group[m]]->getName();
                first = false;
            }
        }
        std::cout<<std::endl;
    }
    delete [] group;                // delete array when finished
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
void Network::hashReport() const {
    std::cout << "Extra credit not done." << std::endl;
}
