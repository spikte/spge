#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include "../include/graph.hpp"
#include "opengl.hpp"
#include "ray.hpp"
#include <glm/vec3.hpp>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using Face = std::vector<int>;
struct Geometry3D {
    std::vector<glm::vec3> points;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec4> colors;
    std::vector<glm::vec2> uvs;
    std::vector<Face> faces;

    glm::vec3 centroid() const;
    std::array<glm::vec3,2> bounding_box() const;
    void center_bounding_box();
    void move(const glm::vec3& offset);
    void center(const glm::vec3& center);
    void triangulate();
    void weld();

    std::unordered_map<GraphListEdge, std::vector<int>> get_edge_to_face() const;
    GraphList<GraphListEdge> get_face_graph() const;
    std::vector<glm::vec3> get_face_normals() const;
    std::vector<glm::vec3> get_vertex_normals() const;

    void order_faces();
    void set_color(glm::vec4 color);
    void set_color_normals_circle(float radius, const glm::vec3& center);
    std::vector<float> triangulation_delaunay() const;

    std::vector<float> getGPU_vertices() const;
    std::vector<float> getGPU_vertices_dynamic() const;
    std::vector<float> getGPU_vertices_static() const;
    std::vector<unsigned int> getGPU_indices() const;
};
Geometry3D get_geometry_background(std::vector<glm::vec4> colors);
Geometry3D get_geometry_sphere(float radius, int stacks, int slices);
Geometry3D get_geometry_box(glm::vec3 dims, glm::ivec3 divs);
Geometry3D get_geometry_rect(glm::vec2 dims, glm::ivec2 divs);
Geometry3D get_geometry_cylinder(float len, float radius, int stacks, int slices, bool open = false);


#endif
