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

struct Corner {
    int vertex_id;
    int normal_id;
    int uv_id;
    bool operator==(const Corner& other) const;
};
struct CornerHash {
    size_t operator()(const Corner& c) const {
        size_t h = std::hash<int>()(c.vertex_id);
        h ^= std::hash<int>()(c.uv_id) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<int>()(c.normal_id) + 0x9e3779b9 + (h << 6) + (h >> 2);
        return h;
    }
};
struct GPULayout {
    std::vector<unsigned int> indices;
    std::vector<Corner> corners;
};
using Face = std::vector<Corner>;
std::vector<int> face2vertices();
enum GPUAttribute : std::uint8_t {
    GPUA_POSITION = 1 << 0,
    GPUA_NORMAL   = 1 << 1,
    GPUA_COLOR    = 1 << 2,
    GPUA_UV       = 1 << 3
};
struct Geometry3D {
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec4> colors;
    std::vector<glm::vec2> uvs;
    std::vector<Face> faces;

    glm::vec3 centroid() const;
    std::array<glm::vec3, 2> bounding_box() const;
    void center_bounding_box();
    void move(const glm::vec3& offset);
    void center(const glm::vec3& center);
    void triangulate();
    int vertex_degree(std::size_t i) const;
    int face_degree(std::size_t i) const;
    void weld();

    std::unordered_map<GraphListEdge, std::vector<int>> get_edge_to_face() const;
    GraphList<GraphListEdge> get_face_graph() const;
    std::vector<glm::vec3> get_face_normals() const;
    std::vector<glm::vec3> get_vertex_normals() const;

    void order_faces();
    void set_color(glm::vec4 color);
    void set_color_normals_circle(float radius, const glm::vec3& center);
    std::vector<float> triangulation_delaunay() const;

    GPULayout build_gpu_layout() const;
    std::vector<float> get_gpu_vertices(const GPULayout& layout, std::uint8_t attribute = 0x0F) const;

    bool get_face_hit(const Ray& ray, int &face, int& edge, int& vertex, float &t) const;
};
Geometry3D get_geometry_background(std::vector<glm::vec4> colors);
Geometry3D get_geometry_sphere(float radius, int stacks, int slices);
Geometry3D get_geometry_box(glm::vec3 dims, glm::ivec3 divs);
Geometry3D get_geometry_rect(glm::vec2 dims, glm::ivec2 divs);
Geometry3D get_geometry_cylinder(float len, float radius, int stacks, int slices, bool open = false);

#endif
