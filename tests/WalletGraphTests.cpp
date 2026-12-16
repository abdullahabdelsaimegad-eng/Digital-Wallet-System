#include "../DataStructures/WalletGraph.h"

#include <iostream>

struct WalletGraphInspector {
    static int vertexCount(const WalletGraph& graph) {
        return graph.vertexCount;
    }

    static int countVertices(const WalletGraph& graph) {
        int count = 0;
        for (WalletGraph::Vertex* v = graph.firstVertex; v != nullptr; v = v->nextVertex) {
            ++count;
        }
        return count;
    }

    static int edgeCountFrom(const WalletGraph& graph, int walletId) {
        WalletGraph::Vertex* vertex = graph.findVertex(walletId);
        if (vertex == nullptr) return -1;
        int count = 0;
        for (WalletGraph::Edge* e = vertex->firstEdge; e != nullptr; e = e->next) {
            ++count;
        }
        return count;
    }

    static int totalEdges(const WalletGraph& graph) {
        int count = 0;
        for (WalletGraph::Vertex* v = graph.firstVertex; v != nullptr; v = v->nextVertex) {
            for (WalletGraph::Edge* e = v->firstEdge; e != nullptr; e = e->next) {
                ++count;
            }
        }
        return count;
    }

    static bool hasNoDuplicateVertices(const WalletGraph& graph) {
        for (WalletGraph::Vertex* a = graph.firstVertex; a != nullptr; a = a->nextVertex) {
            for (WalletGraph::Vertex* b = a->nextVertex; b != nullptr; b = b->nextVertex) {
                if (a->walletId == b->walletId) return false;
            }
        }
        return true;
    }

    static bool hasNoDuplicateEdges(const WalletGraph& graph) {
        for (WalletGraph::Vertex* v = graph.firstVertex; v != nullptr; v = v->nextVertex) {
            for (WalletGraph::Edge* a = v->firstEdge; a != nullptr; a = a->next) {
                for (WalletGraph::Edge* b = a->next; b != nullptr; b = b->next) {
                    if (a->destinationWalletId == b->destinationWalletId) return false;
                }
            }
        }
        return true;
    }

    static bool isConsistent(const WalletGraph& graph) {
        return vertexCount(graph) == countVertices(graph) &&
               hasNoDuplicateVertices(graph) &&
               hasNoDuplicateEdges(graph);
    }
};

static int testsRun = 0;
static int testsFailed = 0;

#define CHECK(condition)                                                        \
    do {                                                                        \
        ++testsRun;                                                             \
        if (!(condition)) {                                                     \
            ++testsFailed;                                                      \
            std::cout << "  FAILED line " << __LINE__ << ": " #condition "\n";  \
        }                                                                       \
    } while (0)

using Inspector = WalletGraphInspector;

void testEmptyGraph() {
    std::cout << "testEmptyGraph\n";
    WalletGraph graph;
    CHECK(Inspector::vertexCount(graph) == 0);
    CHECK(!graph.containsWallet(1));
    CHECK(!graph.hasPath(1, 2));
    CHECK(!graph.hasPath(1, 1));
    CHECK(Inspector::isConsistent(graph));
}

void testAddWalletNode() {
    std::cout << "testAddWalletNode\n";
    WalletGraph graph;
    CHECK(graph.addWalletNode(1));
    CHECK(graph.addWalletNode(2));
    CHECK(graph.addWalletNode(3));
    CHECK(graph.containsWallet(1));
    CHECK(graph.containsWallet(2));
    CHECK(graph.containsWallet(3));
    CHECK(!graph.containsWallet(4));
    CHECK(Inspector::vertexCount(graph) == 3);
    CHECK(Inspector::isConsistent(graph));
}

void testDuplicateWalletRejected() {
    std::cout << "testDuplicateWalletRejected\n";
    WalletGraph graph;
    CHECK(graph.addWalletNode(5));
    CHECK(!graph.addWalletNode(5));
    CHECK(!graph.addWalletNode(5));
    CHECK(Inspector::vertexCount(graph) == 1);
    CHECK(Inspector::countVertices(graph) == 1);
    CHECK(graph.addWalletNode(6));
    CHECK(!graph.addWalletNode(6));
    CHECK(Inspector::vertexCount(graph) == 2);
    CHECK(Inspector::isConsistent(graph));
}

void testAddTransferEdge() {
    std::cout << "testAddTransferEdge\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addWalletNode(3);

    CHECK(graph.addTransferEdge(1, 2));
    CHECK(Inspector::edgeCountFrom(graph, 1) == 1);
    CHECK(Inspector::edgeCountFrom(graph, 2) == 0);

    CHECK(graph.addTransferEdge(1, 3));
    CHECK(Inspector::edgeCountFrom(graph, 1) == 2);
    CHECK(Inspector::totalEdges(graph) == 2);
    CHECK(Inspector::isConsistent(graph));
}

void testAddTransferEdgeRejectsBadInput() {
    std::cout << "testAddTransferEdgeRejectsBadInput\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);

    CHECK(!graph.addTransferEdge(1, 99));
    CHECK(!graph.addTransferEdge(99, 1));
    CHECK(!graph.addTransferEdge(98, 99));
    CHECK(!graph.addTransferEdge(1, 1));
    CHECK(Inspector::totalEdges(graph) == 0);
    CHECK(!graph.containsWallet(99));
    CHECK(Inspector::vertexCount(graph) == 2);
}

void testRepeatedEdgeStoredOnce() {
    std::cout << "testRepeatedEdgeStoredOnce\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    CHECK(graph.addTransferEdge(1, 2));
    CHECK(graph.addTransferEdge(1, 2));
    CHECK(graph.addTransferEdge(1, 2));
    CHECK(Inspector::edgeCountFrom(graph, 1) == 1);
    CHECK(Inspector::totalEdges(graph) == 1);
    CHECK(Inspector::isConsistent(graph));
}

void testDirectPath() {
    std::cout << "testDirectPath\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addTransferEdge(1, 2);
    CHECK(graph.hasPath(1, 2));
    CHECK(!graph.hasPath(2, 1));
}

void testTransitivePath() {
    std::cout << "testTransitivePath\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addWalletNode(3);
    graph.addTransferEdge(1, 2);
    graph.addTransferEdge(2, 3);

    CHECK(graph.hasPath(1, 2));
    CHECK(graph.hasPath(2, 3));
    CHECK(graph.hasPath(1, 3));
    CHECK(!graph.hasPath(3, 1));
    CHECK(!graph.hasPath(3, 2));
    CHECK(!graph.hasPath(2, 1));
}

void testPathToSelf() {
    std::cout << "testPathToSelf\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    CHECK(graph.hasPath(1, 1));
    CHECK(graph.hasPath(2, 2));
    CHECK(!graph.hasPath(3, 3));
}

void testPathWithMissingWallets() {
    std::cout << "testPathWithMissingWallets\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addTransferEdge(1, 2);
    CHECK(!graph.hasPath(1, 99));
    CHECK(!graph.hasPath(99, 1));
    CHECK(!graph.hasPath(98, 99));
}

void testDisconnectedGraph() {
    std::cout << "testDisconnectedGraph\n";
    WalletGraph graph;
    for (int id = 1; id <= 4; ++id) graph.addWalletNode(id);
    graph.addTransferEdge(1, 2);
    graph.addTransferEdge(3, 4);

    CHECK(graph.hasPath(1, 2));
    CHECK(graph.hasPath(3, 4));
    CHECK(!graph.hasPath(1, 3));
    CHECK(!graph.hasPath(1, 4));
    CHECK(!graph.hasPath(3, 2));
}

void testBranchingGraph() {
    std::cout << "testBranchingGraph\n";
    WalletGraph graph;
    for (int id = 1; id <= 6; ++id) graph.addWalletNode(id);
    graph.addTransferEdge(1, 2);
    graph.addTransferEdge(1, 3);
    graph.addTransferEdge(2, 4);
    graph.addTransferEdge(3, 5);
    graph.addTransferEdge(5, 6);

    CHECK(graph.hasPath(1, 4));
    CHECK(graph.hasPath(1, 6));
    CHECK(graph.hasPath(3, 6));
    CHECK(!graph.hasPath(2, 6));
    CHECK(!graph.hasPath(4, 6));
    CHECK(!graph.hasPath(6, 1));
}

void testDiamondGraph() {
    std::cout << "testDiamondGraph\n";
    WalletGraph graph;
    for (int id = 1; id <= 4; ++id) graph.addWalletNode(id);
    graph.addTransferEdge(1, 2);
    graph.addTransferEdge(1, 3);
    graph.addTransferEdge(2, 4);
    graph.addTransferEdge(3, 4);

    CHECK(graph.hasPath(1, 4));
    CHECK(!graph.hasPath(4, 1));
    CHECK(!graph.hasPath(2, 3));
    CHECK(!graph.hasPath(3, 2));
}

void testSearchTerminatesOnCycles() {
    std::cout << "testSearchTerminatesOnCycles\n";
    WalletGraph graph;
    for (int id = 1; id <= 4; ++id) graph.addWalletNode(id);
    graph.addTransferEdge(1, 2);
    graph.addTransferEdge(2, 3);
    graph.addTransferEdge(3, 1);

    CHECK(graph.hasPath(1, 3));
    CHECK(graph.hasPath(3, 2));
    CHECK(graph.hasPath(2, 1));
    CHECK(!graph.hasPath(1, 4));
    CHECK(!graph.hasPath(4, 1));
}

void testNonSequentialIds() {
    std::cout << "testNonSequentialIds\n";
    WalletGraph graph;
    graph.addWalletNode(1001);
    graph.addWalletNode(7);
    graph.addWalletNode(-5);
    graph.addTransferEdge(1001, 7);
    graph.addTransferEdge(7, -5);
    CHECK(graph.hasPath(1001, -5));
    CHECK(!graph.hasPath(-5, 1001));
}

void testClear() {
    std::cout << "testClear\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addTransferEdge(1, 2);
    graph.clear();

    CHECK(Inspector::vertexCount(graph) == 0);
    CHECK(!graph.containsWallet(1));
    CHECK(!graph.hasPath(1, 2));
    CHECK(Inspector::totalEdges(graph) == 0);

    graph.clear();
    CHECK(Inspector::vertexCount(graph) == 0);

    CHECK(graph.addWalletNode(1));
    CHECK(graph.addWalletNode(2));
    CHECK(graph.addTransferEdge(2, 1));
    CHECK(graph.hasPath(2, 1));
    CHECK(!graph.hasPath(1, 2));
    CHECK(Inspector::isConsistent(graph));
}

void testLongChain() {
    std::cout << "testLongChain\n";
    WalletGraph graph;
    const int length = 3000;
    for (int id = 1; id <= length; ++id) graph.addWalletNode(id);
    for (int id = 1; id < length; ++id) graph.addTransferEdge(id, id + 1);

    CHECK(Inspector::vertexCount(graph) == length);
    CHECK(Inspector::totalEdges(graph) == length - 1);
    CHECK(graph.hasPath(1, length));
    CHECK(!graph.hasPath(length, 1));
    CHECK(Inspector::isConsistent(graph));
}

void testCycleExampleFromGuide() {
    std::cout << "testCycleExampleFromGuide\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addWalletNode(3);
    graph.addTransferEdge(1, 2);
    graph.addTransferEdge(2, 3);

    CHECK(graph.wouldCreateCycle(3, 1));
    CHECK(!graph.wouldCreateCycle(1, 3));
    CHECK(graph.wouldCreateCycle(2, 1));
    CHECK(graph.wouldCreateCycle(3, 2));
    CHECK(!graph.wouldCreateCycle(1, 2));
    CHECK(!graph.wouldCreateCycle(2, 3));
}

void testCycleCheckDoesNotChangeGraph() {
    std::cout << "testCycleCheckDoesNotChangeGraph\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addWalletNode(3);
    graph.addTransferEdge(1, 2);
    graph.addTransferEdge(2, 3);

    CHECK(graph.wouldCreateCycle(3, 1));
    CHECK(graph.wouldCreateCycle(3, 1));
    CHECK(Inspector::totalEdges(graph) == 2);
    CHECK(Inspector::edgeCountFrom(graph, 3) == 0);
    CHECK(!graph.hasPath(3, 1));
    CHECK(Inspector::isConsistent(graph));
}

void testCycleWithMissingWalletsAndSelf() {
    std::cout << "testCycleWithMissingWalletsAndSelf\n";
    WalletGraph graph;
    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addTransferEdge(1, 2);

    CHECK(!graph.wouldCreateCycle(1, 99));
    CHECK(!graph.wouldCreateCycle(99, 1));
    CHECK(!graph.wouldCreateCycle(98, 99));
    CHECK(graph.wouldCreateCycle(1, 1));
    CHECK(!graph.wouldCreateCycle(7, 7));
}

void testCycleUnrelatedWalletsAndBranches() {
    std::cout << "testCycleUnrelatedWalletsAndBranches\n";
    WalletGraph graph;
    for (int id = 1; id <= 6; ++id) graph.addWalletNode(id);
    graph.addTransferEdge(1, 2);
    graph.addTransferEdge(1, 3);
    graph.addTransferEdge(3, 4);
    graph.addTransferEdge(5, 6);

    CHECK(graph.wouldCreateCycle(4, 1));
    CHECK(graph.wouldCreateCycle(4, 3));
    CHECK(!graph.wouldCreateCycle(2, 3));
    CHECK(!graph.wouldCreateCycle(4, 5));
    CHECK(graph.wouldCreateCycle(6, 5));
    CHECK(!graph.wouldCreateCycle(5, 6));
    CHECK(!graph.wouldCreateCycle(2, 6));
}

void testCycleOnEmptyAndAfterClear() {
    std::cout << "testCycleOnEmptyAndAfterClear\n";
    WalletGraph graph;
    CHECK(!graph.wouldCreateCycle(1, 2));

    graph.addWalletNode(1);
    graph.addWalletNode(2);
    graph.addTransferEdge(1, 2);
    CHECK(graph.wouldCreateCycle(2, 1));
    graph.clear();
    CHECK(!graph.wouldCreateCycle(2, 1));
}

bool simulateTransfer(WalletGraph& graph, int sourceWalletId, int destinationWalletId,
                      bool approvedAndCompleted, bool& cycleSignal) {
    cycleSignal = graph.wouldCreateCycle(sourceWalletId, destinationWalletId);
    if (!approvedAndCompleted) {
        return false;
    }
    return graph.addTransferEdge(sourceWalletId, destinationWalletId);
}

void testTransferServiceWorkflow() {
    std::cout << "testTransferServiceWorkflow\n";
    WalletGraph graph;
    graph.addWalletNode(10);
    graph.addWalletNode(20);
    graph.addWalletNode(30);
    bool cycleSignal = false;

    CHECK(simulateTransfer(graph, 10, 20, true, cycleSignal));
    CHECK(!cycleSignal);
    CHECK(graph.hasPath(10, 20));

    CHECK(!simulateTransfer(graph, 20, 30, false, cycleSignal));
    CHECK(!cycleSignal);
    CHECK(!graph.hasPath(20, 30));
    CHECK(Inspector::totalEdges(graph) == 1);

    CHECK(simulateTransfer(graph, 20, 30, true, cycleSignal));
    CHECK(!cycleSignal);
    CHECK(graph.hasPath(10, 30));

    CHECK(!simulateTransfer(graph, 30, 10, false, cycleSignal));
    CHECK(cycleSignal);
    CHECK(Inspector::totalEdges(graph) == 2);
    CHECK(!graph.hasPath(30, 10));

    CHECK(simulateTransfer(graph, 30, 10, true, cycleSignal));
    CHECK(cycleSignal);
    CHECK(graph.hasPath(30, 10));
    CHECK(Inspector::isConsistent(graph));
}

void testCycleOnLongChain() {
    std::cout << "testCycleOnLongChain\n";
    WalletGraph graph;
    const int length = 3000;
    for (int id = 1; id <= length; ++id) graph.addWalletNode(id);
    for (int id = 1; id < length; ++id) graph.addTransferEdge(id, id + 1);
    CHECK(graph.wouldCreateCycle(length, 1));
    CHECK(!graph.wouldCreateCycle(1, length));
}

int main() {
    testEmptyGraph();
    testAddWalletNode();
    testDuplicateWalletRejected();
    testAddTransferEdge();
    testAddTransferEdgeRejectsBadInput();
    testRepeatedEdgeStoredOnce();
    testDirectPath();
    testTransitivePath();
    testPathToSelf();
    testPathWithMissingWallets();
    testDisconnectedGraph();
    testBranchingGraph();
    testDiamondGraph();
    testSearchTerminatesOnCycles();
    testNonSequentialIds();
    testClear();
    testLongChain();

    testCycleExampleFromGuide();
    testCycleCheckDoesNotChangeGraph();
    testCycleWithMissingWalletsAndSelf();
    testCycleUnrelatedWalletsAndBranches();
    testCycleOnEmptyAndAfterClear();
    testTransferServiceWorkflow();
    testCycleOnLongChain();

    std::cout << "\n" << (testsRun - testsFailed) << "/" << testsRun << " checks passed\n";
    return testsFailed == 0 ? 0 : 1;
}