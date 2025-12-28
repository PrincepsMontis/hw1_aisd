#include "SetGraph.h"

SetGraph::SetGraph(int verticesCount) : adjacencySets(verticesCount) {}

SetGraph::SetGraph(const IGraph& graph) : adjacencySets(graph.VerticesCount()) {
    for (int i = 0; i < graph.VerticesCount(); ++i) {
        std::vector<int> nextVertices = graph.GetNextVertices(i);
        for (int to : nextVertices) {
            adjacencySets[i].insert(to);
        }
    }
}

void SetGraph::AddEdge(int from, int to) {
    adjacencySets[from].insert(to);
}

int SetGraph::VerticesCount() const {
    return adjacencySets.size();
}

std::vector<int> SetGraph::GetNextVertices(int vertex) const {
    std::vector<int> nextVertices(adjacencySets[vertex].begin(), 
                                  adjacencySets[vertex].end());
    return nextVertices;
}

std::vector<int> SetGraph::GetPrevVertices(int vertex) const {
    std::vector<int> prevVertices;
    for (int from = 0; from < adjacencySets.size(); ++from) {
        if (adjacencySets[from].count(vertex)) {
            prevVertices.push_back(from);
        }
    }
    return prevVertices;
}
