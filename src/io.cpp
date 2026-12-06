#include "../include/io.hpp"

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
        if (*header && line.rfind("element", 0) == 0)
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
