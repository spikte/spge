#ifndef SIMPLICIAL_COMPLEX_HPP
#define SIMPLICIAL_COMPLEX_HPP

#include "../lib/Eigen/Sparse"
#include "geometry.hpp"
#include <cstdint>
#include <set>
#include <vector>

using Eigen::Matrix;
using Eigen::SparseMatrix;
using Eigen::Triplet;

using VectorU32 = Matrix<std::uint32_t, Eigen::Dynamic, 1>;
VectorU32 encode_set(int nv, std::set<std::uint32_t> set);

struct MeshSubset {
    std::set<std::uint32_t> vertices;
    std::set<std::uint32_t> edges;
    std::set<std::uint32_t> faces;
    MeshSubset(std::set<std::uint32_t> vertices={}, std::set<std::uint32_t> edges={}, std::set<std::uint32_t> faces={});
    bool operator==(const MeshSubset& other) const;
};
MeshSubset mesh_subset_diff(const MeshSubset& ms1, const MeshSubset& ms2);

struct SimplicialMesh {
    std::uint32_t nv;
    std::vector<std::array<std::uint32_t, 2>> edges;
    std::vector<std::array<std::uint32_t, 3>> face_vertices;
    std::vector<std::array<std::uint32_t, 3>> face_edges;
    SparseMatrix<std::uint32_t> A0;
    SparseMatrix<std::uint32_t> A1;

    SimplicialMesh();
    SimplicialMesh(const Geometry3D& geometry);
    bool is_valid() const;
    SparseMatrix<std::uint32_t> build_vertex_edge_adjacency_matrix() const;
    SparseMatrix<std::uint32_t> build_face_edge_adjacency_matrix() const;
    VectorU32 build_vertex_vector(const MeshSubset& subset) const;
    VectorU32 build_edge_vector(const MeshSubset& subset) const;
    VectorU32 build_face_vector(const MeshSubset& subset) const;
    MeshSubset star(const MeshSubset& subset) const;
    MeshSubset closure(const MeshSubset& subset) const;
    MeshSubset link(const MeshSubset& subset) const;
    bool is_complex(const MeshSubset& subset) const;
    int is_pure_complex(const MeshSubset& subset) const;
    MeshSubset boundary(const MeshSubset& subset) const;
};

#endif
