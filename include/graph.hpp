#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <algorithm>
#include <array>
#include <cstdint>
#include <unordered_map>
#include <vector>

struct GraphListEdge {
    uint32_t src;
    uint32_t dst;
    bool operator==(const GraphListEdge& other) const;
};

template <typename T>
struct GraphListNeighbor {
    uint32_t id;
    T data;
};
template <typename T>
struct GraphList {
    std::vector<std::vector<GraphListNeighbor<T>>> adj_list;
    std::vector<bool> active;
    GraphList(int n) {
        adj_list.resize(n);
        active.resize(n, true);
    }
    GraphListNeighbor<T>* find(uint32_t u, uint32_t v) {
        for (auto& n : adj_list[u])
            if (n.id == v) return &n;
        return nullptr;
    }
    void add_edge_one(uint32_t node1, uint32_t node2, T data) {
        auto neighbor = find(node1, node2);
        if (neighbor)
            neighbor->data = data;
        else
            adj_list[node1].push_back({node2, data});
    }
    void add_edge(uint32_t node1, uint32_t node2, T data) {
        if (!active[node1] || !active[node2])
            return;
        add_edge_one(node1, node2, data);
        add_edge_one(node2, node1, data);
    }
    void rm_edge_one(uint32_t node1, uint32_t node2) {
        auto& adj_row = adj_list[node1];
        auto it       = std::find_if(adj_row.begin(), adj_row.end(), [node2](GraphListNeighbor<T>& n) {
            return n.id == node2;
        });
        if (it != adj_row.end())
            adj_row.erase(it);
    }
    void rm_edge(uint32_t node1, uint32_t node2) {
        if(!active[node1] || !active[node2])
            return;
        rm_edge_one(node1, node2);
        rm_edge_one(node2, node1);
    }
    uint32_t add_vertex() {
        for (int i = 0; i < adj_list.size(); i++) {
            if (!active[i]) {
                adj_list[i].clear();
                active[i] = true;
                return i;
            }
        }
        adj_list.push_back({});
        active.push_back(true);

        return adj_list.size() - 1;
    }
    void rm_vertex(uint32_t node) {
        for (auto& neighbor : adj_list[node])
            rm_edge_one(neighbor.id, node);
        active[node] = false;
    }
};

template <>
struct std::hash<GraphListEdge> {
    std::size_t operator()(const GraphListEdge& p) const noexcept {
        uint32_t a, b;
        if (p.src < p.dst) {
            a = p.src;
            b = p.dst;
        } else {
            a = p.dst;
            b = p.src;
        }
        return (uint64_t) a << 32 | (uint64_t) b;
    }
};

#endif
