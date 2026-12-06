#ifndef IO_HPP
#define IO_HPP

#include "geometry.hpp"
#include <string>
#include <fstream>
#include <cstdint>
#include <variant>
#include <unordered_map>
#include <algorithm>


/* POLY file format */
enum class PolyFormat {
    ASCII_1,
    BINARY_LITTLE_ENDIAN_1,
    BINARY_BIG_ENDIAN_1,
    NONE
};

void parse_line_poly_ascii_element(const std::string& line, Geometry3D& data);
void parse_line_poly_ascii_property(const std::string& line, Geometry3D& data);
void parse_line_ascii_vertex(const std::string& line, Geometry3D& data, std::unordered_map<std::string,size_t>& order);
void parse_line_ascii_face(const std::string& line, Geometry3D& data);
void parse_line_poly_ascii(const std::string& line, Geometry3D& data, bool* header, std::unordered_map<std::string,size_t>& order);
int read_poly_ascii(const std::string& filepath, Geometry3D& data);


#endif
