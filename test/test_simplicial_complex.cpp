#include "../include/simplicial_complex.hpp"
#include "../include/geometry.hpp"
#include "../include/io.hpp"
#include "soft_assert.hpp"
#include <string>


void test_simplicial_complex() {
    Geometry3D bunny_geo;
    if(read_obj("./assets/mesh/bunny.obj", bunny_geo) == -1) {
       SOFT_ASSERT_EQUAL(0, -1);
       return;
    }
    SimplicialMesh mesh(bunny_geo);

    // is_complex
    SOFT_ASSERT_EQUAL(mesh.is_complex({{615}, {}, {}}), true);
    SOFT_ASSERT_EQUAL(mesh.is_complex({{}, {607}, {}}), false);
    SOFT_ASSERT_EQUAL(mesh.is_complex({{8880, 8996}, {1988}, {}}), true);
    SOFT_ASSERT_EQUAL(mesh.is_complex({{}, {}, {584}}), false);
    SOFT_ASSERT_EQUAL(mesh.is_complex({{}, {1988, 1989, 1987}, {711}}), false);
    SOFT_ASSERT_EQUAL(mesh.is_complex({{8880,8620,8996}, {1988, 1989, 1987}, {711}}), true);

    // is_pure_complex
    SOFT_ASSERT_EQUAL(mesh.is_pure_complex({{731}, {}, {}}), 0);
    SOFT_ASSERT_EQUAL(mesh.is_pure_complex({{}, {1969}, {}}), -1);
    SOFT_ASSERT_EQUAL(mesh.is_pure_complex({{9298, 2450}, {6647}, {}}), 1);
    SOFT_ASSERT_EQUAL(mesh.is_pure_complex({{}, {}, {1261}}), -1);
    SOFT_ASSERT_EQUAL(mesh.is_pure_complex({{}, {1988, 1989, 1987}, {711}}), -1);
    SOFT_ASSERT_EQUAL(mesh.is_pure_complex({{8880, 8620, 8996}, {1988, 1989, 1987}, {711}}), 2);
    SOFT_ASSERT_EQUAL(mesh.is_pure_complex({{8880, 8620, 8996, 9298, 2450}, {1988, 1989, 1987, 6647}, {711}}), -1);

    // A0
    SOFT_ASSERT_EQUAL(mesh.A0.rows(), mesh.edges.size());
    SOFT_ASSERT_EQUAL(mesh.A0.cols(), mesh.nv);
    VectorU32 row_sums = mesh.A0 * VectorU32::Ones(mesh.nv);
    for(std::size_t i = 0; i < mesh.A0.rows(); i++)
        SOFT_ASSERT_EQUAL(row_sums[i], 2);
    VectorU32 col_sums = mesh.A0.transpose() * VectorU32::Ones(mesh.edges.size());
    for(std::size_t i = 0; i < mesh.A0.cols(); i++)
        SOFT_ASSERT_EQUAL(col_sums[i], bunny_geo.vertex_degree(i));

    // A1
    SOFT_ASSERT_EQUAL(mesh.A1.rows(), mesh.face_vertices.size());
    SOFT_ASSERT_EQUAL(mesh.A1.cols(), mesh.edges.size());
    row_sums = mesh.A1 * VectorU32::Ones(mesh.edges.size());
    for(std::size_t i = 0; i < mesh.A1.rows(); i++)
        SOFT_ASSERT_EQUAL(row_sums[i], bunny_geo.face_degree(i));
    col_sums = mesh.A1.transpose() * VectorU32::Ones(mesh.face_vertices.size());
    for(std::size_t i = 0; i < mesh.A1.cols(); i++)
        SOFT_ASSERT_EQUAL(col_sums[i], 2);

    MeshSubset S{{1, 2, 3}, {1, 2, 3}, {1, 2, 3}};
    // Vertex vector
    VectorU32 vertex_vector = mesh.build_vertex_vector(S);
    for(std::size_t i = 0; i < vertex_vector.size(); i++) {
        bool is_1_or_0 = vertex_vector[i] == 0 || vertex_vector[i] == 1;
        SOFT_ASSERT_EQUAL(is_1_or_0, true);
    }
    // Edge vector
    VectorU32 edge_vector = mesh.build_edge_vector(S);
    for(std::size_t i = 0; i < edge_vector.size(); i++) {
        bool is_1_or_0 = edge_vector[i] == 0 || edge_vector[i] == 1;
        SOFT_ASSERT_EQUAL(is_1_or_0, true);
    }
    // Face vector
    VectorU32 face_vector = mesh.build_face_vector(S);
    for(std::size_t i = 0; i < face_vector.size(); i++) {
        bool is_1_or_0 = face_vector[i] == 0 || face_vector[i] == 1;
        SOFT_ASSERT_EQUAL(is_1_or_0, true);
    }

    // Boundary
    std::set<std::uint32_t> vertices = {2026, 3598, 3791, 3792, 8480, 8615, 8729, 8737, 8748,  8866,
                                 8880, 8894, 8996, 9015, 9113, 9172, 9185, 9313, 10054, 12147};
    std::set<std::uint32_t> edges = {1988,  4246,  4247,  4248,  6741,  7138,  7139,  7140,  7865,  13648, 15454,
                              15455, 15456, 21304, 21305, 21306, 21376, 21377, 21378, 21587, 21588, 21589,
                              21590, 21591, 21613, 21614, 21615, 22168, 22189, 22190, 22473, 22520, 22529,
                              22530, 23358, 23501, 23502, 24999, 26859, 26860, 26861, 27971, 28011, 29964};
    std::set<std::uint32_t> faces = {1597,  2797,  6604,  9512,  9550,  9663,  9664,  9675,  9820,  9872,  9993,  10147, 10175,
                              10619, 10693, 11524, 11617, 12178, 12716, 13406, 13438, 14622, 16029, 17736, 17884};
    S = MeshSubset(vertices, edges, faces);
    MeshSubset double_boundary = mesh.boundary(mesh.boundary(S));
    SOFT_ASSERT_EQUAL(double_boundary.vertices.size(), 0);
    SOFT_ASSERT_EQUAL(double_boundary.edges.size(), 0);
    SOFT_ASSERT_EQUAL(double_boundary.faces.size(), 0);

    SOFT_ASSERT_EQUAL(mesh.boundary(MeshSubset({915})), MeshSubset());
    SOFT_ASSERT_EQUAL(mesh.boundary(MeshSubset({8621, 8620}, {6381}, {})), MeshSubset({8621, 8620}));
    SOFT_ASSERT_EQUAL(mesh.boundary(MeshSubset({9484, 9483, 9112}, {9384, 9385, 9386}, {3744})), MeshSubset({9484, 9483, 9112}, {9384, 9385, 9386}));
    SOFT_ASSERT_EQUAL(mesh.boundary(MeshSubset({8669, 12283, 12306, 12308, 12347}, {14904, 15159, 22231, 23221, 32126, 32252, 35098}, {15938, 18115, 25491})),
                      MeshSubset({8669, 12283, 12306, 12308, 12347}, {14904, 15159, 22231, 23221, 32252}));

    // Star
    SOFT_ASSERT_EQUAL(mesh.star(MeshSubset({12311})),
                      MeshSubset({12311},
                                 {15481, 15482, 21057, 21529, 21530, 21586},
                                 {6619, 9381, 9638, 9662, 10652, 19575}));
    SOFT_ASSERT_EQUAL(mesh.star(MeshSubset({12311, 506})),
                      MeshSubset({506, 12311},
                                 {15481, 15482, 15516, 15517, 15599, 21057, 21529, 21530, 21531, 21586},
                                 {6619, 6635, 6678, 9381, 9638, 9662, 10652, 10742, 19575}));
    SOFT_ASSERT_EQUAL(mesh.star(MeshSubset({}, {21531}, {})),
                      MeshSubset({}, {21531}, {9638, 10742}));
    SOFT_ASSERT_EQUAL(mesh.star(MeshSubset({}, {}, {841})),
                      MeshSubset({}, {}, {841}));
    MeshSubset star_once = mesh.star(MeshSubset({1, 2, 3}, {1, 2, 3}, {1, 2, 3}));
    MeshSubset star_twice = mesh.star(star_once);
    SOFT_ASSERT_EQUAL(star_twice, star_once);

    // Closure
    SOFT_ASSERT_EQUAL(mesh.closure(MeshSubset({794})),
                      MeshSubset({794}));
    SOFT_ASSERT_EQUAL(mesh.closure(MeshSubset({731, 1064})),
                      MeshSubset({731, 1064}));
    SOFT_ASSERT_EQUAL(mesh.closure(MeshSubset({}, {25907}, {})),
                      MeshSubset({12426, 12495}, {25907}, {}));
    SOFT_ASSERT_EQUAL(mesh.closure(MeshSubset({}, {}, {12935})),
                      MeshSubset({12415, 12456, 12540}, {27226, 27227, 27228}, {12935}));
    MeshSubset closure_once = mesh.closure(MeshSubset({1, 2, 3}, {1, 2, 3}, {1, 2, 3}));
    MeshSubset closure_twice = mesh.closure(closure_once);
    SOFT_ASSERT_EQUAL(closure_twice, closure_once);

    // Link
    SOFT_ASSERT_EQUAL(mesh.link(MeshSubset({12415})),
                      MeshSubset({12347, 12381, 12384, 12456, 12458, 12540},
                                 {14903, 21875, 23607, 27226, 27910, 30078}, {}));
    SOFT_ASSERT_EQUAL(mesh.link(MeshSubset({12426, 12493})),
                      MeshSubset({506, 12391, 12424, 12427, 12492, 12495, 12543, 12565},
                                 {3612, 12664, 15517, 15599, 18579, 18698, 21193, 21667}, {}));
    SOFT_ASSERT_EQUAL(mesh.link(MeshSubset({}, {21355}, {})),
                      MeshSubset({12205, 12308}, {}, {}));
    SOFT_ASSERT_EQUAL(mesh.link(MeshSubset({}, {}, {1261})),
                      MeshSubset());
}
