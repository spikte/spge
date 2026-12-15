#ifndef IO_HPP
#define IO_HPP

#include "geometry.hpp"
#include <array>
#include <string>
#include <unordered_map>

/* POLY */
enum class PolyFormat {
    ASCII_1,
    BINARY_LITTLE_ENDIAN_1,
    BINARY_BIG_ENDIAN_1,
    NONE
};

void parse_line_poly_ascii_element(const std::string& line, Geometry3D& data);
void parse_line_poly_ascii_property(const std::string& line, Geometry3D& data);
void parse_line_ascii_vertex(const std::string& line, Geometry3D& data, std::unordered_map<std::string, size_t>& order);
void parse_line_ascii_face(const std::string& line, Geometry3D& data);
void parse_line_poly_ascii(const std::string& line, Geometry3D& data, bool* header, std::unordered_map<std::string, size_t>& order);
int read_poly_ascii(const std::string& filepath, Geometry3D& data);

/* OBJ */
// Because in .obj there isn't duplication of normal/texture
// I just build vector that I then duplicate thanks to the face indexes
struct _ObjCorner {
    int vertex_id;
    int texture_id;
    int normal_id;

    bool operator==(const _ObjCorner& other) const;
};
struct _ObjCornerHash {
    size_t operator()(const _ObjCorner& c) const {
        size_t h = std::hash<int>()(c.vertex_id);
        h ^= std::hash<int>()(c.texture_id) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<int>()(c.normal_id) + 0x9e3779b9 + (h << 6) + (h >> 2);
        return h;
    }
};
using _ObjFace = std::vector<_ObjCorner>;
struct ObjData {
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> textures;
    std::vector<_ObjFace> faces;
};
glm::vec3 parse_line_obj_vertex(const std::string& line);
glm::vec2 parse_line_obj_textcoords(const std::string& line);
glm::vec3 parse_line_obj_normals(const std::string& line);
std::vector<_ObjCorner> parse_line_obj_face(const std::string& line);
void parse_line_obj(const std::string& line, ObjData& data);
int read_obj(const std::string& filepath, Geometry3D& data);

#endif
