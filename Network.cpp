#include "Network.h"
#include <iostream>
#include <fstream>
#include <queue>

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

// Done TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE];
    for (int i = 0; i < MAX_PEOPLE; i++) {
        people_[i] = nullptr;
    }
}

// Done TODO 7: free every Person and the people_ array.
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    for (int i = 0; i < MAX_PEOPLE; i++) {
        delete people_[i];
    }
    delete[] people_;
}

// Done TODO 8: open the network file and build the network.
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
    // DONE
    // Open file
    std::ifstream file;
    file.open(fileName);
    if (!file.is_open()) {
        std::cout << "Error: could not open file " << fileName << std::endl;
        return false;
    }

    // FIX
    // Get info at lines labeled PERSON
    std::string line, label, name, bio;
    std::string person1, person2;
    int i = 0;
    while (nextLine(file, line)) {
        splitFirst(line, label, line);          // Split label from rest of line
        if (label == "PERSON") {
            splitFirst(line, name, bio);        // Split name and bio
            if (index_.contains(name)) {
                std::cout << "Error: " << name << " is listed twice." << std::endl;
            } else {
                graph_.addVertex();
                people_[i] = new Person(name, bio);
                index_.insert({name, i});
                i++;
                    std::cout << *people_[i-1] << std::endl;    // Debug
            }
        } if (label == "FRIENDS") {
            splitFirst(line, person1, person2);

            // Debug
            if (person1 == "Milo" && person2 == "Jade") {
                std::cout << "Milo-Jade: " << indexOf(person1) << "-" << indexOf(person2) << std::endl;   // Debug
            }

            if (!index_.contains(person1)) {
                std::cout << "Error: " << person1 << " is not in the network." << std::endl;
                return false;
            } if (!index_.contains(person2)) {
                std::cout << "Error: " << person2 << " is not in the network." << std::endl;
                return false;
            } if (person1 == person2 || graph_.hasEdge(indexOf(person1), indexOf(person2))) {
                std::cout << "Error: bad friendship " << person1 << " " << person2 << "." << std::endl;
                return false;
            }
            graph_.addEdge(indexOf(person1), indexOf(person2));

            // Debug
            // std::cout << *graph_.neighbors(indexOf(person1))->data << "-" << *graph_.neighbors(indexOf(person2))->data << std::endl;
        }
    }
    return true;
}

// ===================== SEARCHING =====================

// Done TODO 9: breadth-first search from start.
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.
void Network::bfs(int start, int* parent, int* dist) const {
    Queue<int> q;
    Node<int>* temp = graph_.neighbors(start);
    int v = start;      // Current vertex

    dist[start] = 0;
    parent[start] = -1;

    int i = 1;
    while (!q.isEmpty() || i == 1) {
        // Enqueue neighbors, set dist[] and parent[] of each
        while (temp->next != nullptr) {
            if (dist[v] > -1) {
                q.enqueue(temp->next->data);
                dist[v] = i;
                parent[v] = *temp->data;
                temp = temp->next;
            }
        }
        // Sets current vertex to next in queue
        v = *q.dequeue();
        temp = graph_.neighbors(v);
        i++;
    }
}

// Fix TODO 10: print how a and b are connected.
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
    if (!index_.contains(a)) {
        std::cout << "Error: " << a << " is not in the network." << std::endl;
    } if (a == b) {
        std::cout << "That is the same person." << std::endl;
    }

    int parent[graph_.numVertices()], dist[graph_.numEdges()];
    bfs(indexOf(a), parent, dist);
    if (dist[indexOf(b)] == -1) {
        std::cout << a << " and " << b << " are not connected." << std::endl;
    }
    std::cout << "Degrees of separation: " << dist[indexOf(b)] << std::endl;
    std::cout << "Path: ";

    // Use parent[] to draw path
}

// Done TODO 11: suggest new friends for name: friends of friends who are not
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
    if (!index_.contains(name)) {
        std::cout << "Error: " << name << " is not in the network." << std::endl;
        return;
    }
    std::cout << "Friend suggestions for " << name << ":" << std::endl;

    int parent[graph_.numVertices()], dist[graph_.numEdges()];
    int parent2[graph_.numVertices()], dist2[graph_.numEdges()];
    int k, v2;
    bool foundFriend = false;
    bfs(indexOf(name), parent, dist);
    for (int v = 0; v < graph_.numVertices(); v++) {
        k = 0;
        if (dist[v] == 2) {
            // BFS from current vertex, compare vertices with dist == 1 to those from start vertex with dist == 1
            v2 = v;
            bfs(v2, parent2, dist2);
            for (int v = 0; v < graph_.numVertices(); v++) {
                if (dist[v] == 1 && dist2[v2] == 1) {
                    k++;
                }
            }
            std::cout << people_[v] << " (" << k << " mutual)" << std::endl;
            foundFriend = true;
        }
    }
    if (!foundFriend) {
        std::cout << "(none)" << std::endl;
    }
}

// ===================== GROUPS =====================

// Done TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    // All vertices of a group are assigned groupNumber
    // group[w] == 0 means vertex is unvisited
    group[v] = groupNumber;
    for (int w = 0; w < graph_.numVertices(); w++) {
        if (group[w] == 0 && graph_.hasEdge(w, v)) {
            markGroup(w, group, groupNumber);
        }
    }
}

// Done TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    // DFS but only print vertices with same group[]
    int v = 0;
    int groupNumber = 1;
    int totalGroups = 0;
    int group[graph_.numVertices()];
    int size[graph_.numVertices()];

    markGroup(v, group, groupNumber);
    // Count groups and size of each
    for (int i = 0; i < graph_.numVertices(); i++) {
        size[groupNumber]++;
        if (group[i] != groupNumber) {
            groupNumber++;
            totalGroups++;
        }
    }
    std::cout << "Friend groups: " << groupNumber << std::endl;

    // List each group number, size, and members
    groupNumber = 1;
    for (int i = 0; i < totalGroups; i++) {
        std::cout << "Group " << groupNumber << " (" << size[groupNumber] << "): ";
        for (int j : group) {
            if (group[j] == groupNumber) {
                std::cout << people_[group[j]] << " ";
            }
        }
    }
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
