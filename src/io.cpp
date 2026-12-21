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
        data.vertices.reserve(nb_elements);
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
    data.vertices.push_back({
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
    for (size_t i = 0; i < n_indices; i++)
        face.push_back({std::stoi(line_split[1 + i]), -1, -1}); // TODO: Support normal and uv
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
        if (data.vertices.size() < data.vertices.capacity()) // Not too sure about that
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
glm::vec3 parse_line_obj_vertex(const std::string& line) {
    std::istringstream line_stream(line.substr(2));
    glm::vec3 v;
    line_stream >> v.x >> v.y >> v.z; // Interesting feature
    return v;
}
glm::vec2 parse_line_obj_textcoords(const std::string& line) {
    std::istringstream line_stream(line.substr(2));
    glm::vec2 v;
    line_stream >> v.s >> v.t;
    return v;
}
glm::vec3 parse_line_obj_normals(const std::string& line) {
    std::istringstream line_stream(line.substr(2));
    glm::vec3 v;
    line_stream >> v.x >> v.y >> v.z;
    return v;
}
Face parse_line_obj_face(const std::string& line) {
    //TODO: Use stream ?
    static const std::regex pattern(R"((\d+)/?(\d*)/?(\d*))");

    Face face;
    std::vector<std::string> line_split = split_string(line, " ");
    for (size_t i = 1; i < line_split.size(); i++) {
        std::smatch m;
        if (std::regex_match(line_split[i], m, pattern))
            face.push_back({std::stoi(m[1]) - 1,
                            m[2].length() ? std::stoi(m[2]) - 1 : -1,
                            m[3].length() ? std::stoi(m[3]) - 1 : -1});
    }
    return face;
}
void parse_line_obj(const std::string& line, Geometry3D& data) {
    // Comment (TODO: should i support line starting with space(s) ?)
    if (line[0] == '#')
        return;
    if (line.substr(0, 2) == "vt")
        data.uvs.push_back(parse_line_obj_textcoords(line));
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

    file = std::ifstream(filepath);
    if (!file.is_open())
        return -1;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        parse_line_obj(line, geometry);
    }
    for (const Face& f : geometry.faces)
        for (const Corner& c : f)
            if (c.vertex_id < 0 || c.vertex_id >= (int) geometry.vertices.size() ||
                c.normal_id >= (int) geometry.normals.size() ||
                c.uv_id >= (int) geometry.uvs.size())
                return -1;
    return 1;
}
