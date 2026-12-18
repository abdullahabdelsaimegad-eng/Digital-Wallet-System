
#pragma once

#include <cstddef>

struct WalletGraphInspector;

class WalletGraph {
private:
    struct Edge {
        int destinationWalletId;
        Edge* next;

        explicit Edge(int destination)
            : destinationWalletId(destination), next(nullptr) {
        }
    };

    struct Vertex {
        int walletId;
        Edge* firstEdge;
        Vertex* nextVertex;

        explicit Vertex(int id)
            : walletId(id), firstEdge(nullptr), nextVertex(nullptr) {
        }
    };

    struct VisitedNode {
        int walletId;
        VisitedNode* next;
    };

    Vertex* firstVertex;
    std::size_t vertexCount;

    friend struct WalletGraphInspector;

    // Find a vertex (modifiable version)
    Vertex* findVertex(int walletId) {
        for (Vertex* current = firstVertex;
             current != nullptr;
             current = current->nextVertex) {

            if (current->walletId == walletId) {
                return current;
            }
        }

        return nullptr;
    }

    // Find a vertex (read-only version)
    const Vertex* findVertex(int walletId) const {
        for (const Vertex* current = firstVertex;
             current != nullptr;
             current = current->nextVertex) {

            if (current->walletId == walletId) {
                return current;
            }
        }

        return nullptr;
    }

    // Check whether a wallet was already visited
    static bool wasVisited(
        const VisitedNode* visited,
        int walletId
    ) {
        for (const VisitedNode* current = visited;
             current != nullptr;
             current = current->next) {

            if (current->walletId == walletId) {
                return true;
            }
        }

        return false;
    }

    // Release the visited linked list
    static void clearVisited(VisitedNode*& visited) {
        while (visited != nullptr) {
            VisitedNode* next = visited->next;
            delete visited;
            visited = next;
        }
    }

    // Recursive Depth First Search
    bool depthFirstSearch(
        const Vertex* current,
        int targetWalletId,
        VisitedNode*& visited
    ) const {

        if (current == nullptr) {
            return false;
        }

        if (current->walletId == targetWalletId) {
            return true;
        }

        visited = new VisitedNode{
            current->walletId,
            visited
        };

        for (const Edge* edge = current->firstEdge;
             edge != nullptr;
             edge = edge->next) {

            if (wasVisited(visited, edge->destinationWalletId)) {
                continue;
            }

            const Vertex* neighbor =
                findVertex(edge->destinationWalletId);

            if (neighbor != nullptr &&
                depthFirstSearch(
                    neighbor,
                    targetWalletId,
                    visited
                )) {

                return true;
            }
        }

        return false;
    }

public:

    // Constructor
    WalletGraph()
        : firstVertex(nullptr), vertexCount(0) {
    }

    // Destructor
    ~WalletGraph() {
        clear();
    }

    // Prevent copying and moving
    WalletGraph(const WalletGraph&) = delete;
    WalletGraph& operator=(const WalletGraph&) = delete;

    WalletGraph(WalletGraph&&) = delete;
    WalletGraph& operator=(WalletGraph&&) = delete;

    // Remove all vertices and edges
    void clear() {
        Vertex* currentVertex = firstVertex;

        while (currentVertex != nullptr) {
            Edge* currentEdge = currentVertex->firstEdge;

            while (currentEdge != nullptr) {
                Edge* nextEdge = currentEdge->next;

                delete currentEdge;
                currentEdge = nextEdge;
            }

            Vertex* nextVertex = currentVertex->nextVertex;

            delete currentVertex;
            currentVertex = nextVertex;
        }

        firstVertex = nullptr;
        vertexCount = 0;
    }

    // Add a wallet vertex
    bool addWalletNode(int walletId) {
        if (findVertex(walletId) != nullptr) {
            return false;
        }

        Vertex* newVertex = new Vertex(walletId);

        if (firstVertex == nullptr) {
            firstVertex = newVertex;
        }
        else {
            Vertex* last = firstVertex;

            while (last->nextVertex != nullptr) {
                last = last->nextVertex;
            }

            last->nextVertex = newVertex;
        }

        ++vertexCount;

        return true;
    }

    // Check whether a wallet exists
    bool containsWallet(int walletId) const {
        return findVertex(walletId) != nullptr;
    }

    // Add a directed transfer edge
    bool addTransferEdge(
        int sourceWalletId,
        int destinationWalletId
    ) {
        // Self-transfers are not allowed
        if (sourceWalletId == destinationWalletId) {
            return false;
        }

        Vertex* source = findVertex(sourceWalletId);

        if (source == nullptr ||
            findVertex(destinationWalletId) == nullptr) {

            return false;
        }

        Edge* last = nullptr;

        for (Edge* edge = source->firstEdge;
             edge != nullptr;
             edge = edge->next) {

            // Avoid duplicate edges
            if (edge->destinationWalletId == destinationWalletId) {
                return true;
            }

            last = edge;
        }

        Edge* newEdge = new Edge(destinationWalletId);

        if (last == nullptr) {
            source->firstEdge = newEdge;
        }
        else {
            last->next = newEdge;
        }

        return true;
    }

    // Check whether a path exists using DFS
    bool hasPath(
        int startWalletId,
        int targetWalletId
    ) const {

        const Vertex* start = findVertex(startWalletId);

        if (start == nullptr ||
            findVertex(targetWalletId) == nullptr) {

            return false;
        }

        VisitedNode* visited = nullptr;
        bool found = false;

        try {
            found = depthFirstSearch(
                start,
                targetWalletId,
                visited
            );
        }
        catch (...) {
            clearVisited(visited);
            throw;
        }

        clearVisited(visited);

        return found;
    }

    // Check whether adding an edge would create a cycle
    bool wouldCreateCycle(
        int sourceWalletId,
        int destinationWalletId
    ) const {

        return hasPath(
            destinationWalletId,
            sourceWalletId
        );
    }
};
