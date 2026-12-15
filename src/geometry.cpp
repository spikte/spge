#include "../include/geometry.hpp"

glm::vec3 Geometry3D::centroid() const {
    glm::vec3 centroid{0};

    if (points.empty())
        return centroid;
    for (auto const& point : points)
        centroid += point;
    centroid /= points.size();

    return centroid;
}
std::array<glm::vec3, 2> Geometry3D::bounding_box() const {
    glm::vec3 min{std::numeric_limits<float>::max()};
    glm::vec3 max{-std::numeric_limits<float>::max()};
    for (auto& point : points) {
        if (point.x < min.x)
            min.x = point.x;
        if (point.y < min.y)
            min.y = point.y;
        if (point.z < min.z)
            min.z = point.z;

        if (point.x > max.x)
            max.x = point.x;
        if (point.y > max.y)
            max.y = point.y;
        if (point.z > max.z)
            max.z = point.z;
    }
    return {min, max};
}
void Geometry3D::center_bounding_box() {
    std::array<glm::vec3, 2> bbox = bounding_box();
    glm::vec3 center              = (bbox[0] + bbox[1]) / 2.0f;
    for (auto& point : points) {
        point -= center;
    }
}
void Geometry3D::move(const glm::vec3& offset) {
    for (auto& point : points)
        point += offset;
}
void Geometry3D::center(const glm::vec3& center) {
    move(center - centroid());
}
void Geometry3D::triangulate() {
    std::vector<Face> new_faces;
    for (auto const& face : faces) {
        if (face.size() == 3)
            new_faces.push_back(face);
        for (int i = 1; i < face.size() - 1; i++) {
            new_faces.push_back({face[0],
                                 face[i],
                                 face[i + 1]});
        }
    }
    faces = std::move(new_faces);
}
// Remove duplicate points
void Geometry3D::weld() {
    std::vector<int> remap(points.size());
    for (int i = 0; i < points.size(); i++) {
        remap[i] = i;
    }
    int cumsum = 0;
    for (int i = 0; i < points.size(); i++) {
        if (remap[i] != i)
            continue;
        else {
            remap[i]       = cumsum;
            points[cumsum] = points[i];
        }
        for (int j = i + 1; j < points.size(); j++) {
            if (points[i] == points[j])
                remap[j] = cumsum;
        }
        cumsum++;
    }
    for (auto& face : faces) {
        for (int k = 0; k < face.size(); k++)
            face[k] = remap[face[k]];
    }
    points.resize(cumsum);
}
// Map edges to its faces
std::unordered_map<GraphListEdge, std::vector<int>> Geometry3D::get_edge_to_face() const {
    std::unordered_map<GraphListEdge, std::vector<int>> edge_to_face;

    for (int i = 0; i < faces.size(); i++) {
        const auto& face = faces[i];
        for (int j = 0; j < face.size(); j++) {
            int a = j;
            int b = (j + 1) % face.size();
            edge_to_face[{(uint32_t) face[a], (uint32_t) face[b]}].push_back(i);
        }
    }

    return edge_to_face;
}
GraphList<GraphListEdge> Geometry3D::get_face_graph() const {
    auto edge_to_face = get_edge_to_face();
    GraphList<GraphListEdge> face_graph(faces.size());

    for (const auto& [edge, edge_faces] : edge_to_face) {
        for (int i = 0; i < edge_faces.size() - 1; i++) {
            for (int j = i + 1; j < edge_faces.size(); j++) {
                face_graph.add_edge(edge_faces[i], edge_faces[j], edge);
            }
        }
    }

    return face_graph;
}

static bool has_directed_edge(const std::vector<int>& face, int src, int dst) {
    for (int i = 0; i < face.size(); i++) {
        uint32_t a = face[i];
        uint32_t b = face[(i + 1) % face.size()];
        if (a == src && b == dst)
            return true;
    }
    return false;
}
// For each face
//  If visited continue
//  If not visited add it to the stack
//  Mark this face as visited
//  While the stack is not empty
//    Pop face f
//    For each of its neighbors n
//       If n is visited continue
//       If the edge between f-n follow the same order
//          flip n vertices order
//       Mark n as visited
void Geometry3D::order_faces() {
    auto edge_to_face = get_edge_to_face();
    std::stack<uint32_t> to_visit;
    std::vector<bool> visited(faces.size(), false);

    for (uint32_t face = 0; face < faces.size(); face++) {
        if (visited[face])
            continue;
        to_visit.push(face);
        visited[face] = true;
        while (!to_visit.empty()) {
            uint32_t f = to_visit.top();
            to_visit.pop();
            for (size_t k = 0; k < faces[f].size(); k++) {
                uint32_t a = faces[f][k];
                uint32_t b = faces[f][(k + 1) % faces[f].size()];
                for (auto& n : edge_to_face[{a, b}]) {
                    if (n == f || visited[n])
                        continue;
                    if (has_directed_edge(faces[n], a, b)) {
                        std::reverse(faces[n].begin(), faces[n].end());
                    }
                    visited[n] = true;
                    to_visit.push(n);
                }
            }
        }
    }
}
// Assume no duplicate points
std::vector<glm::vec3> Geometry3D::get_face_normals() const {
    std::vector<glm::vec3> normals;
    for (const auto& face : faces) {
        const glm::vec3& p0 = points[face[0]];
        const glm::vec3& p1 = points[face[1]];
        const glm::vec3& p2 = points[face[2]];
        normals.push_back(glm::cross(p1 - p0, p2 - p0));
    }
    return normals;
}
std::vector<glm::vec3> Geometry3D::get_vertex_normals() const {
    std::vector<glm::vec3> face_normals = get_face_normals();
    std::vector<glm::vec3> vertex_normals(points.size(), glm::vec3(0.0));
    // There's surely better way to do this (accumulated mean ? Idk) but for
    // the moment I just want it to work
    for (size_t i = 0; i < faces.size(); i++) {
        for (const auto& vertex : faces[i]) {
            vertex_normals[vertex] += face_normals[i];
        }
    }
    for (auto& normal : vertex_normals) {
        float len = glm::length(normal);
        normal    = len > 1e-12f ? normal / len : glm::vec3(0.0f);
    }

    return vertex_normals;
}
void Geometry3D::set_color(glm::vec4 color) {
    colors.clear();
    colors.resize(points.size(), color);
}
void Geometry3D::set_color_normals_circle(float radius, const glm::vec3& center) {
    colors.clear();
    for (std::size_t i = 0; i < points.size(); i++) {
        glm::vec3 normal = (points[i] - center) / radius;
        colors.push_back(glm::vec4(normal * 0.5f + 0.5f, 1.0f));
    }
}

std::vector<float> Geometry3D::getGPU_vertices() const {
    std::vector<float> vertices;
    auto filled_colors = colors;
    while (filled_colors.size() < points.size())
        filled_colors.push_back(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
    // Fil missing UV
    auto filled_uvs = uvs;
    while (filled_uvs.size() < points.size())
        filled_uvs.push_back(glm::vec2(0.0));

    auto filled_normals = normals.empty() ? get_vertex_normals() : normals;
    for (std::size_t i = 0; i < points.size(); i++) {
        const glm::vec3& point  = points[i];
        const glm::vec3& normal = filled_normals[i];
        const glm::vec4& color  = filled_colors[i];
        const glm::vec2& uv     = filled_uvs[i];
        vertices.push_back(point.x);
        vertices.push_back(point.y);
        vertices.push_back(point.z);
        vertices.push_back(normal.x);
        vertices.push_back(normal.y);
        vertices.push_back(normal.z);
        vertices.push_back(color.r);
        vertices.push_back(color.g);
        vertices.push_back(color.b);
        vertices.push_back(color.a);
        vertices.push_back(uv.s);
        vertices.push_back(uv.t);
    }

    return vertices;
}
std::vector<float> Geometry3D::getGPU_vertices_dynamic() const {
    std::vector<float> vertices_dynamic;

    auto filled_normals = normals.empty() ? get_vertex_normals() : normals;
    for (std::size_t i = 0; i < points.size(); i++) {
        const glm::vec3& point  = points[i];
        const glm::vec3& normal = filled_normals[i];
        vertices_dynamic.push_back(point.x);
        vertices_dynamic.push_back(point.y);
        vertices_dynamic.push_back(point.z);
        vertices_dynamic.push_back(normal.x);
        vertices_dynamic.push_back(normal.y);
        vertices_dynamic.push_back(normal.z);
    }

    return vertices_dynamic;
}
std::vector<float> Geometry3D::getGPU_vertices_static() const {
    std::vector<float> vertices_static;
    auto filled_colors = colors;
    while (filled_colors.size() < points.size())
        filled_colors.push_back(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
    // Fil missing UV
    auto filled_uvs = uvs;
    while (filled_uvs.size() < points.size())
        filled_uvs.push_back(glm::vec2(0.0));

    auto filled_normals = normals.empty() ? get_vertex_normals() : normals;
    for (std::size_t i = 0; i < points.size(); i++) {
        const glm::vec4& color = filled_colors[i];
        const glm::vec2& uv    = filled_uvs[i];
        vertices_static.push_back(color.r);
        vertices_static.push_back(color.g);
        vertices_static.push_back(color.b);
        vertices_static.push_back(color.a);
        vertices_static.push_back(uv.s);
        vertices_static.push_back(uv.t);
    }

    return vertices_static;
}
std::vector<unsigned int> Geometry3D::getGPU_indices() const {
    std::vector<unsigned int> indices;

    for (auto const& face : faces) {
        for (size_t i = 1; i < face.size() - 1; i++) {
            indices.push_back(face[0]);
            indices.push_back(face[i]);
            indices.push_back(face[i + 1]);
        }
    }

    return indices;
}

Geometry3D get_geometry_sphere(float radius, int stacks, int slices) {
    Geometry3D geometry;
    double phi_offset   = PI / (double) stacks;
    double theta_offset = 2 * PI / (double) slices;

    // x = r·sin φ·cos θ
    // y = r·cos φ (height: +r at the top, −r at the bottom)
    // z = r·sin φ·sin θ
    for (int stack = 0; stack < stacks + 1; stack++) {
        for (int slice = 0; slice < slices + 1; slice++) {
            // Points
            double phi   = stack * phi_offset;
            double theta = slice * theta_offset;
            glm::vec3 p(
                radius * std::sin(phi) * std::cos(theta),
                radius * std::cos(phi),
                radius * std::sin(phi) * std::sin(theta));
            geometry.points.push_back(p);

            // UV
            geometry.uvs.push_back({
                (float) slice / (float) slices,
                (float) stack / (float) stacks,
            });
        }
    }
    int width = slices + 1;
    for (int stack = 0; stack < stacks; stack++) {
        for (int slice = 0; slice < slices; slice++) {
            int i = stack;
            int j = slice;
            geometry.faces.push_back({
                i * width + j,
                i * width + j + 1,
                (i + 1) * width + j,
            });
            geometry.faces.push_back({
                i * width + j + 1,
                (i + 1) * width + j + 1,
                (i + 1) * width + j,
            });
        }
    }
    return geometry;
}
Geometry3D get_geometry_background(std::vector<glm::vec4> colors) {
    Geometry3D geometry;

    geometry.points = {
        {-1, 1, 0},
        {1, 1, 0},
        {1, -1, 0},
        {-1, -1, 0}};
    geometry.faces = {
        {1, 0, 3},
        {1, 3, 2},
    };
    geometry.uvs = {
        {0, 0},
        {1, 0},
        {1, 1},
        {0, 1}};
    geometry.colors = colors;

    return geometry;
}
Geometry3D get_geometry_box(glm::vec3 dims, glm::ivec3 divs) {
    Geometry3D geometry;

    for (int ax = 0; ax < 3; ax++) {
        for (int face : {-1, 1}) {
            int u = (ax + 1) % 3;
            int v = (ax + 2) % 3;
            if (face == -1)
                std::swap(u, v);

            float nu        = dims[u] / divs[u];
            float nv        = dims[v] / divs[v];
            int start_index = geometry.points.size();
            for (int i = 0; i < divs[u] + 1; i++) {
                for (int j = 0; j < divs[v] + 1; j++) {
                    glm::vec3 point;
                    point[ax] = face * (dims[ax] / 2.0f);
                    point[u]  = -dims[u] / 2.0f + float(i) * nu;
                    point[v]  = -dims[v] / 2.0f + float(j) * nv;
                    geometry.points.push_back(point);

                    // The `nu`,`nv`,`u` and `v` are missleadning here, nothing to do with the uv we're doing below
                    // Also not sure about the order of u and v here, TODO: verify here
                    geometry.uvs.push_back({
                        i / (float) divs[u],
                        j / (float) divs[v],
                    });
                }
            }

            int face_width = divs[v] + 1;
            for (int i = 0; i < divs[u]; i++) {
                for (int j = 0; j < divs[v]; j++) {
                    int a = start_index + i * face_width + j;
                    int b = start_index + i * face_width + j + 1;
                    int c = start_index + (i + 1) * face_width + j + 1;
                    int d = start_index + (i + 1) * face_width + j;
                    geometry.faces.push_back({b, a, d});
                    geometry.faces.push_back({b, d, c});
                }
            }
        }
    }
    return geometry;
}
Geometry3D get_geometry_rect(glm::vec2 dims, glm::ivec2 divs) {
    Geometry3D geometry;

    float nx = dims.x / divs.x;
    float ny = dims.y / divs.y;
    for (int i = 0; i <= divs.y; i++) {
        for (int j = 0; j <= divs.x; j++) {
            glm::vec3 p;
            p.x = -dims[0] / 2.f + j * nx;
            p.y = -dims[1] / 2.f + i * ny;
            p.z = 0;
            geometry.points.push_back(p);
            geometry.uvs.push_back({
                j / (float) divs.x,
                i / (float) divs.y,
            });
        }
    }
    int width = divs[1] + 1;
    for (int i = 0; i < divs[0]; i++) {
        for (int j = 0; j < divs[1]; j++) {
            geometry.faces.push_back({i * width + (j + 1),
                                      i * width + j,
                                      (i + 1) * width + j});
            geometry.faces.push_back({
                i * width + (j + 1),
                (i + 1) * width + j,
                (i + 1) * width + (j + 1),
            });
        }
    }

    return geometry;
}
Geometry3D get_geometry_cylinder(float len, float radius, int stacks, int slices, bool open) {
    Geometry3D geometry;

    float ni = len / stacks;
    for (int i = 0; i <= stacks; i++) {
        float z = len / 2.f - i * ni;
        for (int j = 0; j <= slices; j++) {
            float theta = 2.0f * PI * j / slices;
            geometry.points.push_back(glm::vec3(
                radius * std::cos(theta),
                radius * std::sin(theta),
                z));
            geometry.uvs.push_back({j / (float) slices,
                                    i / (float) stacks});
        }
    }
    int width = slices + 1;
    for (int i = 0; i < stacks; i++) {
        for (int j = 0; j < slices; j++) {
            geometry.faces.push_back({i * width + (j + 1),
                                      i * width + j,
                                      (i + 1) * width + j});
            geometry.faces.push_back({
                i * width + (j + 1),
                (i + 1) * width + j,
                (i + 1) * width + (j + 1),
            });
        }
    }
    if (!open) {
        geometry.points.push_back(glm::vec3(0.0, 0.0, len / 2.f));
        geometry.points.push_back(glm::vec3(0.0, 0.0, -len / 2.f));
        // Not sure about the uv but oh well
        geometry.uvs.push_back({0.5f, 0.f});
        geometry.uvs.push_back({0.5f, 1.f});

        int center_front_id   = geometry.points.size() - 2;
        int center_back_id    = geometry.points.size() - 1;
        int back_circle_start = stacks * width;
        for (int i = 0; i <= slices; i++) {
            // Front
            geometry.faces.push_back({
                i + 1,
                center_front_id,
                i,
            });
            // Back
            geometry.faces.push_back({
                back_circle_start + i,
                center_back_id,
                back_circle_start + i + 1,
            });
        }
    }

    return geometry;
}
