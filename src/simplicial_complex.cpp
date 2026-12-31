#include "../include/simplicial_complex.hpp"
#include <algorithm>
#include <unordered_map>

VectorU32 encode_set(int nv, std::set<std::uint32_t> set) {
    VectorU32 encoded_set(nv, 1);
    encoded_set.setZero();
    for (const std::uint32_t el : set)
        encoded_set(el, 0) = 1;
    return std::move(encoded_set);
}
MeshSubset mesh_subset_diff(const MeshSubset& ms1, const MeshSubset& ms2) {
    MeshSubset diff;

    // clang-format off
    std::set_difference(ms1.vertices.begin(), ms1.vertices.end(),
                        ms2.vertices.begin(), ms2.vertices.end(),
                        std::inserter(diff.vertices, diff.vertices.begin()));
    std::set_difference(ms1.edges.begin(), ms1.edges.end(),
                        ms2.edges.begin(), ms2.edges.end(),
                        std::inserter(diff.edges, diff.edges.begin()));
    std::set_difference(ms1.faces.begin(), ms1.faces.end(),
                        ms2.faces.begin(), ms2.faces.end(),
                        std::inserter(diff.faces, diff.faces.begin()));
    // clang-format on

    return std::move(diff);
}


MeshSubset::MeshSubset(std::set<std::uint32_t> vertices, std::set<std::uint32_t> edges, std::set<std::uint32_t> faces): vertices(vertices), edges(edges), faces(faces) { }
bool MeshSubset::operator==(const MeshSubset& other) const {
    return vertices == other.vertices && edges == other.edges && faces == other.faces;
}

SimplicialMesh::SimplicialMesh() {}
SimplicialMesh::SimplicialMesh(const Geometry3D& geometry) {
    nv = geometry.vertices.size();
    std::unordered_map<std::uint64_t, std::uint32_t> edges_map;
    for (const auto& face : geometry.faces) {
        face_edges.push_back({0, 0, 0});
        for (int i = 0; i < 3; i++) {
            std::uint32_t src = face[i].vertex_id;
            std::uint32_t dst = face[(i + 1) % 3].vertex_id;
            if (src > dst)
                std::swap(src, dst);
            std::uint64_t key = (std::uint64_t) src << 32 | (std::uint64_t) dst;
            auto it           = edges_map.find(key);
            if (it == edges_map.end()) {
                edges.push_back({src, dst});
                std::size_t edge_index = edges.size() - 1;
                edges_map[key]         = edge_index;
                face_edges.back()[i]   = edge_index;
            } else
                face_edges.back()[i] = it->second;
        }
        face_vertices.push_back({(std::uint32_t) face[0].vertex_id,
                                 (std::uint32_t) face[1].vertex_id,
                                 (std::uint32_t) face[2].vertex_id});
    }
    A0 = build_vertex_edge_adjacency_matrix();
    A1 = build_face_edge_adjacency_matrix();
}
bool SimplicialMesh::is_valid() const {
    // The two faces vector must have the same size
    if (face_vertices.size() != face_edges.size())
        return false;
    // Every faces edges and vertices must be in the mesh
    for (int face_i = 0; face_i < face_vertices.size(); face_i++) {
        auto const& fvertices = face_vertices[face_i];
        auto const& fedges    = face_edges[face_i];
        for (int i = 0; i < 3; i++) {
            if (fvertices[i] >= nv)
                return false;
            if (fedges[i] >= edges.size())
                return false;
        }
    }
    // Every edges vertices must be in the mesh
    for (const auto& edge : edges) {
        if (edge[0] >= nv || edge[1] >= nv)
            return false;
    }

    return true;
}

SparseMatrix<std::uint32_t> SimplicialMesh::build_vertex_edge_adjacency_matrix() const {
    SparseMatrix<std::uint32_t> M(edges.size(), nv);
    std::vector<Triplet<std::uint32_t>> triplets;

    triplets.reserve(edges.size() * 2);
    for (int i = 0; i < edges.size(); i++) {
        triplets.emplace_back(i, edges[i][0], 1);
        triplets.emplace_back(i, edges[i][1], 1);
    }
    M.setFromTriplets(triplets.begin(), triplets.end());

    return std::move(M);
}

SparseMatrix<std::uint32_t> SimplicialMesh::build_face_edge_adjacency_matrix() const {
    SparseMatrix<std::uint32_t> M(face_edges.size(), edges.size());
    std::vector<Triplet<std::uint32_t>> triplets;

    triplets.reserve(face_edges.size() * 3);
    for (int i = 0; i < face_edges.size(); i++) {
        triplets.emplace_back(i, face_edges[i][0], 1);
        triplets.emplace_back(i, face_edges[i][1], 1);
        triplets.emplace_back(i, face_edges[i][2], 1);
    }
    M.setFromTriplets(triplets.begin(), triplets.end());

    return std::move(M);
}

VectorU32 SimplicialMesh::build_vertex_vector(const MeshSubset& subset) const {
    return std::move(encode_set(nv, subset.vertices));
}
VectorU32 SimplicialMesh::build_edge_vector(const MeshSubset& subset) const {
    return std::move(encode_set(edges.size(), subset.edges));
}
VectorU32 SimplicialMesh::build_face_vector(const MeshSubset& subset) const {
    return std::move(encode_set(face_vertices.size(), subset.faces));
}
MeshSubset SimplicialMesh::star(const MeshSubset& subset) const {
    MeshSubset star            = subset;
    VectorU32 vertices_encoded = build_vertex_vector(subset);
    VectorU32 edges_encoded    = build_edge_vector(subset);

    VectorU32 edge_in_star = A0 * vertices_encoded;
    VectorU32 face_in_star = A1 * edges_encoded + A1 * edge_in_star;

    for (std::uint32_t i = 0; i < edges.size(); i++) {
        if (edge_in_star(i, 0) != 0)
            star.edges.insert(i);
    }
    for (std::uint32_t i = 0; i < face_edges.size(); i++) {
        if (face_in_star(i, 0) != 0)
            star.faces.insert(i);
    }

    return std::move(star);
}
MeshSubset SimplicialMesh::closure(const MeshSubset& subset) const {
    MeshSubset closure      = subset;
    VectorU32 edges_encoded = build_edge_vector(subset);
    VectorU32 faces_encoded = build_face_vector(subset);

    VectorU32 edge_in_closure   = A1.transpose() * faces_encoded + edges_encoded;
    VectorU32 vertex_in_closure = A0.transpose() * edge_in_closure;
    for (std::uint32_t i = 0; i < nv; i++) {
        if (vertex_in_closure(i, 0) != 0)
            closure.vertices.insert(i);
    }
    for (std::uint32_t i = 0; i < edges.size(); i++) {
        if (edge_in_closure(i, 0) != 0)
            closure.edges.insert(i);
    }

    return std::move(closure);
}
MeshSubset SimplicialMesh::link(const MeshSubset& subset) const {
    // I guess there's maybe faster way to do this than computing each operation
    return mesh_subset_diff(closure(star(subset)), star(closure(subset)));
}
bool SimplicialMesh::is_complex(const MeshSubset& subset) const {
    for (std::uint32_t face : subset.faces) {
        if (face >= face_vertices.size())
            return false;
        const auto& fedges = face_edges[face];
        for (const std::uint32_t e : fedges) {
            if (e >= edges.size())
                return false;
            if (subset.edges.find(e) == subset.edges.end())
                return false;
        }
        // We don't check the vertices because if the edge of the face are in
        // the subset then those vertices will be check in the next loop
        // If not then we return false anyway
    }
    for (std::uint32_t edge : subset.edges) {
        const auto& evertices = edges[edge];
        for (const std::uint32_t v : evertices) {
            if (v >= nv)
                return false;
            if (subset.vertices.find(v) == subset.vertices.end())
                return false;
        }
    }
    return true;
}
int SimplicialMesh::is_pure_complex(const MeshSubset& subset) const {
    if (!is_complex(subset))
        return -1;
    int degree;

    if (!subset.faces.empty())
        degree = 3;
    else if (!subset.edges.empty())
        degree = 2;
    else
        degree = 1;
    VectorU32 vertices_encoded = encode_set(nv, subset.vertices);
    VectorU32 edges_encoded    = encode_set(edges.size(), subset.edges);
    for (std::uint32_t face : subset.faces) {
        const auto& fvertices = face_vertices[face];
        const auto& fedges    = face_edges[face];
        for (int i = 0; i < 3; i++) {
            vertices_encoded[fvertices[i]] = 3;
            edges_encoded[fedges[i]]       = 3;
        }
    }
    for (std::uint32_t e : subset.edges) {
        const auto& edge = edges[e];
        if (edges_encoded[e] == 1)
            edges_encoded[e] = 2;
        if (vertices_encoded[edge[0]] == 1)
            vertices_encoded[edge[0]] = 2;
        if (vertices_encoded[edge[1]] == 1)
            vertices_encoded[edge[1]] = 2;
    }
    for (std::uint32_t v = 0; v < nv; v++)
        if (vertices_encoded[v] != 0 && vertices_encoded[v] < degree)
            return -1;
    for (std::uint32_t e = 0; e < edges.size(); e++)
        if (edges_encoded[e] != 0 && edges_encoded[e] < degree)
            return -1;
    return degree - 1;
}
MeshSubset SimplicialMesh::boundary(const MeshSubset& subset) const {
    int degree = is_pure_complex(subset);
    if (degree <= 0)
        return {};
    MeshSubset boundary;
    if (degree == 2) {
        VectorU32 faces_encoded = encode_set(face_edges.size(), subset.faces);
        VectorU32 edge_face_count = A1.transpose() * faces_encoded;
        for(std::uint32_t e = 0; e < edges.size(); e++) {
            if(edge_face_count[e] == 1) {
                boundary.edges.insert(e);
                boundary.vertices.insert(edges[e][0]);
                boundary.vertices.insert(edges[e][1]);
            }
        }
    }
    else if(degree == 1) {
        VectorU32 edges_encoded = encode_set(edges.size(), subset.edges);
        VectorU32 vertex_edge_count = A0.transpose() * edges_encoded;
        for(std::uint32_t v = 0; v < nv; v++) {
            if(vertex_edge_count[v] == 1)
                boundary.vertices.insert(v);
        }
    }

    return boundary;
}
