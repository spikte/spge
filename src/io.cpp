#include "../include/io.hpp"
#include <algorithm>
#include <fstream>
#include <regex>
#include <unordered_map>

// From: https://stackoverflow.com/questions/14265581/parse-split-a-string-in-c-using-string-delimiter-standard-c
static std::vector<std::string> split_string(std::string s, const std::string& delimiter) {
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);

    return tokens;
}
// From: https://stackoverflow.com/questions/216823/how-can-i-trim-a-stdstring
inline void ltrim(std::string& s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
                return !std::isspace(ch);
            }));
}

/* POLY */
void parse_line_poly_ascii_element(const std::string& line, Geometry3D& data) {
    std::vector<std::string> line_split;
    int nb_elements;

    line_split  = split_string(line, " ");
    nb_elements = std::stoi(line_split[2]);
    if (line_split[1] == "vertex")
        data.points.reserve(nb_elements);
    else if (line_split[1] == "face")
        data.faces.reserve(nb_elements);
}
void parse_line_poly_ascii_property(const std::string& line, Geometry3D& data, std::unordered_map<std::string, size_t>& order) {
    std::vector<std::string> line_split;

    line_split           = split_string(line, " ");
    order[line_split[2]] = order.size();
}
void parse_line_ascii_vertex(const std::string& line, Geometry3D& data, std::unordered_map<std::string, size_t>& order) {
    std::vector<std::string> line_split;

    line_split = split_string(line, " ");
    data.points.push_back({
        std::stof(line_split[order["x"]]),
        std::stof(line_split[order["y"]]),
        std::stof(line_split[order["z"]]),
    });
}
void parse_line_ascii_face(const std::string& line, Geometry3D& data) {
    std::vector<std::string> line_split;
    size_t n_indices;
    Face face;

    line_split = split_string(line, " ");
    n_indices  = std::stoi(line_split[0]);
    for (size_t i = 0; i < n_indices; i++) {
        face.push_back(std::stoi(line_split[1 + i]));
    }
    data.faces.push_back(face);
}
void parse_line_poly_ascii(const std::string& line, Geometry3D& data, bool* header, std::unordered_map<std::string, size_t>& order) {
    if (*header) {
        if (line.rfind("element", 0) == 0)
            parse_line_poly_ascii_element(line, data);
        else if (line.rfind("property") == 0)
            parse_line_poly_ascii_property(line, data, order);
        else if (line.rfind("end_header", 0) == 0)
            *header = false;
    } else {
        if (data.points.size() < data.points.capacity()) // Not too sure about that
            parse_line_ascii_vertex(line, data, order);
        else
            parse_line_ascii_face(line, data);
    }
}
int read_poly_ascii(const std::string& filepath, Geometry3D& data) {
    std::ifstream file;
    std::string line;
    bool header;
    std::unordered_map<std::string, size_t> order;

    file = std::ifstream(filepath);
    if (!file.is_open())
        return -1;
    header = true;
    while (std::getline(file, line))
        parse_line_poly_ascii(line, data, &header, order);
    return 1;
}

/* OBJ */
bool _ObjCorner::operator==(const _ObjCorner& other) const {
    return vertex_id == other.vertex_id &&
           normal_id == other.normal_id &&
           texture_id == other.texture_id;
}
glm::vec3 parse_line_obj_vertex(const std::string& line) {
    std::vector<std::string> line_split = split_string(line, " ");
    return glm::vec3(
        std::stof(line_split[1]),
        std::stof(line_split[2]),
        std::stof(line_split[3]));
}
glm::vec2 parse_line_obj_textcoords(const std::string& line) {
    std::vector<std::string> line_split = split_string(line, " ");
    return glm::vec2(
        std::stof(line_split[1]),
        std::stof(line_split[2]));
}
glm::vec3 parse_line_obj_normals(const std::string& line) {
    std::vector<std::string> line_split = split_string(line, " ");
    return glm::vec3(
        std::stof(line_split[1]),
        std::stof(line_split[2]),
        std::stof(line_split[3]));
}
_ObjFace parse_line_obj_face(const std::string& line) {
    static const std::regex pattern(R"((\d+)/?(\d*)/?(\d*))");

    _ObjFace face;
    std::vector<std::string> line_split = split_string(line, " ");
    for (size_t i = 1; i < line_split.size(); i++) {
        std::smatch m;
        if (std::regex_match(line_split[i], m, pattern))
            face.push_back({std::stoi(m[1]),
                            m[2].length() ? std::stoi(m[2]) : -1,
                            m[3].length() ? std::stoi(m[3]) : -1});
    }
    return face;
}
void parse_line_obj(const std::string& line, ObjData& data) {
    // Comment (TODO: should i support line starting with space(s) ?)
    if (line[0] == '#')
        return;
    if (line.substr(0, 2) == "vt")
        data.textures.push_back(parse_line_obj_textcoords(line));
    else if (line.substr(0, 2) == "vn")
        data.normals.push_back(parse_line_obj_normals(line));
    else if (line.substr(0, 2) == "vp")
        return; // TODO: Support for free form
    else if (line[0] == 'v')
        data.vertices.push_back(parse_line_obj_vertex(line));
    else if (line[0] == 'f')
        data.faces.push_back(parse_line_obj_face(line));
}
int read_obj(const std::string& filepath, Geometry3D& geometry) {
    std::ifstream file;
    std::string line;
    ObjData data;

    file = std::ifstream(filepath);
    if (!file.is_open())
        return -1;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        parse_line_obj(line, data);
    }

    std::unordered_map<_ObjCorner, int, _ObjCornerHash> corners_map;
    int ncorner = 0;
    for (const _ObjFace& face : data.faces) {
        for (const _ObjCorner& corner : face) {
            // Shouldn't happen if the .obj file is well formed
            if (corner.vertex_id == -1 || corner.vertex_id > (int) data.vertices.size())
                return -1;
            if (corner.normal_id > (int) data.normals.size())
                return -1;
            if (corner.texture_id > (int) data.textures.size())
                return -1;
            auto it = corners_map.find(corner);
            if (it == corners_map.end())
                corners_map[corner] = ncorner++;
        }
    }

    geometry.points.resize(ncorner);
    geometry.normals.resize(ncorner);
    geometry.uvs.resize(ncorner);

    for (const auto& face : data.faces) {
        Face geometry_face;
        for (const auto& corner : face) {
            // Shouldn't happen if the .obj file is well formed
            int id = corners_map[corner];

            geometry_face.push_back(id);
            geometry.points[id] = data.vertices[corner.vertex_id - 1];
            if (corner.normal_id != -1)
                geometry.normals[id] = data.normals[corner.normal_id - 1];
            else
                geometry.normals[id] = glm::vec3(0);
            if (corner.texture_id != -1)
                geometry.uvs[id] = data.textures[corner.texture_id - 1];
            else
                geometry.uvs[id] = glm::vec2(0);
        }
        geometry.faces.push_back(geometry_face);
    }
    return 1;
}
