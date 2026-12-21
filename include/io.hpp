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
glm::vec3 parse_line_obj_vertex(const std::string& line);
glm::vec2 parse_line_obj_textcoords(const std::string& line);
glm::vec3 parse_line_obj_normals(const std::string& line);
Face parse_line_obj_face(const std::string& line);
void parse_line_obj(const std::string& line, Geometry3D& data);
int read_obj(const std::string& filepath, Geometry3D& data);

#endif
