#include "../include/geometry.hpp"
#include <glm/geometric.hpp>
#include <limits>

bool Corner::operator==(const Corner& other) const {
    return vertex_id == other.vertex_id && normal_id == other.normal_id && uv_id == other.uv_id;
}
glm::vec3 Geometry3D::centroid() const {
    glm::vec3 centroid{0};

    if (vertices.empty())
        return centroid;
    for (auto const& point : vertices)
        centroid += point;
    centroid /= vertices.size();

    return centroid;
}
std::array<glm::vec3, 2> Geometry3D::bounding_box() const {
    glm::vec3 min{std::numeric_limits<float>::max()};
    glm::vec3 max{-std::numeric_limits<float>::max()};
    for (auto& point : vertices) {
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
    for (auto& point : vertices) {
        point -= center;
    }
}
void Geometry3D::move(const glm::vec3& offset) {
    for (auto& point : vertices)
        point += offset;
}
void Geometry3D::center(const glm::vec3& center) {
    move(center - centroid());
}
void Geometry3D::triangulate() {
    std::vector<Face> new_faces;
    for (auto const& face : faces) {
        for (int i = 1; i < face.size() - 1; i++) {
            new_faces.push_back({face[0],
                                 face[i],
                                 face[i + 1]});
        }
    }
    faces = std::move(new_faces);
}
int Geometry3D::vertex_degree(std::size_t i) const {
    int degree = 0;
    for (const Face& face : faces) {
        for (const Corner& corner : face) {
            if (corner.vertex_id == i)
                degree++;
        }
    }
    return degree;
}
int Geometry3D::face_degree(std::size_t i) const {
    return faces[i].size();
}
// Remove duplicate vertices
void Geometry3D::weld() {
    std::vector<int> remap(vertices.size());
    for (int i = 0; i < vertices.size(); i++) {
        remap[i] = i;
    }
    int cumsum = 0;
    for (int i = 0; i < vertices.size(); i++) {
        if (remap[i] != i)
            continue;
        else {
            remap[i]         = cumsum;
            vertices[cumsum] = vertices[i];
        }
        for (int j = i + 1; j < vertices.size(); j++) {
            if (vertices[i] == vertices[j])
                remap[j] = cumsum;
        }
        cumsum++;
    }
    for (auto& face : faces) {
        for (int k = 0; k < face.size(); k++)
            face[k].vertex_id = remap[face[k].vertex_id];
    }
    vertices.resize(cumsum);
}
// Map edges to its faces
std::unordered_map<GraphListEdge, std::vector<int>> Geometry3D::get_edge_to_face() const {
    std::unordered_map<GraphListEdge, std::vector<int>> edge_to_face;

    for (int i = 0; i < faces.size(); i++) {
        const auto& face = faces[i];
        for (int j = 0; j < face.size(); j++) {
            int a = j;
            int b = (j + 1) % face.size();
            edge_to_face[{(uint32_t) face[a].vertex_id, (uint32_t) face[b].vertex_id}].push_back(i);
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

static bool has_directed_edge(const Face& face, int src, int dst) {
    for (int i = 0; i < face.size(); i++) {
        uint32_t a = face[i].vertex_id;
        uint32_t b = face[(i + 1) % face.size()].vertex_id;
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
                uint32_t a = faces[f][k].vertex_id;
                uint32_t b = faces[f][(k + 1) % faces[f].size()].vertex_id;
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
// Assume no duplicate vertices and a triangulated geometry
std::vector<glm::vec3> Geometry3D::get_face_normals() const {
    std::vector<glm::vec3> normals;
    for (const auto& face : faces) {
        const glm::vec3& p0 = vertices[face[0].vertex_id];
        const glm::vec3& p1 = vertices[face[1].vertex_id];
        const glm::vec3& p2 = vertices[face[2].vertex_id];
        normals.push_back(glm::cross(p1 - p0, p2 - p0));
    }
    return normals;
}
std::vector<glm::vec3> Geometry3D::get_vertex_normals() const {
    std::vector<glm::vec3> face_normals = get_face_normals();
    std::vector<glm::vec3> vertex_normals(vertices.size(), glm::vec3(0.0));
    // There's surely better way to do this (accumulated mean ? Idk) but for
    // the moment I just want it to work
    for (size_t i = 0; i < faces.size(); i++) {
        for (const auto& vertex : faces[i]) {
            vertex_normals[vertex.vertex_id] += face_normals[i];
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
    colors.resize(vertices.size(), color);
}
void Geometry3D::set_color_normals_circle(float radius, const glm::vec3& center) {
    colors.clear();
    for (std::size_t i = 0; i < vertices.size(); i++) {
        glm::vec3 normal = (vertices[i] - center) / radius;
        colors.push_back(glm::vec4(normal * 0.5f + 0.5f, 1.0f));
    }
}

GPULayout Geometry3D::build_gpu_layout() const {
    GPULayout layout;
    std::unordered_map<Corner, int, CornerHash> corners_map;
    int ncorner = 0;
    for (const Face& face : faces) {
        for (const Corner& corner : face) {
            auto it = corners_map.find(corner);
            if (it == corners_map.end()) {
                corners_map[corner] = ncorner++;
                layout.corners.push_back(corner);
            }
            layout.indices.push_back(corners_map[corner]);
        }
    }
    return layout;
}
std::vector<float> Geometry3D::get_gpu_vertices(const GPULayout& layout, std::uint8_t attribute) const {
    std::vector<float> gpu_vertices;

    bool add_vertex = attribute & GPUA_POSITION;
    bool add_normal = attribute & GPUA_NORMAL;
    bool add_color  = attribute & GPUA_COLOR;
    bool add_uv     = attribute & GPUA_UV;

    int vertex_offset     = 0;
    int normal_offset     = add_vertex * 3;
    int color_offset      = normal_offset + add_normal * 3;
    int uv_offset         = color_offset + add_color * 4;
    const int vertex_size = add_vertex * 3 + add_normal * 3 + add_color * 4 + add_uv * 2;
    std::vector<glm::vec3> vertex_normals;
    if (add_normal)
        vertex_normals = get_vertex_normals();
    gpu_vertices.resize(layout.corners.size() * vertex_size);
    for (int i = 0; i < layout.corners.size(); i++) {
        const Corner& corner = layout.corners[i];
        const int id         = i * vertex_size;
        if (add_vertex) {
            glm::vec3 vertex = vertices[corner.vertex_id];
            std::copy(&vertex[0], &vertex[0] + 3, gpu_vertices.begin() + id + vertex_offset);
        }

        if (add_normal) {
            bool valid       = corner.normal_id != -1 && corner.normal_id < normals.size();
            glm::vec3 normal = valid ? normals[corner.normal_id] : vertex_normals[corner.vertex_id];
            std::copy(&normal[0], &normal[0] + 3, gpu_vertices.begin() + id + normal_offset);
        }

        if (add_color) {
            bool valid      = corner.vertex_id < colors.size();
            glm::vec4 color = valid ? colors[corner.vertex_id] : glm::vec4(1.0);
            std::copy(&color[0], &color[0] + 4, gpu_vertices.begin() + id + color_offset);
        }

        if (add_uv) {
            bool valid   = corner.uv_id != -1 && corner.uv_id < uvs.size();
            glm::vec2 uv = valid ? uvs[corner.uv_id] : glm::vec2(0.0);
            std::copy(&uv[0], &uv[0] + 2, gpu_vertices.begin() + id + uv_offset);
        }
    }

    return gpu_vertices;
}

// Assume a triangulated geometry
bool Geometry3D::get_face_hit(const Ray& ray, int& face, int& edge, int& vertex, float& t) const {
    int best_face   = -1;
    int best_edge   = -1;
    int best_vertex = -1;
    float best_t    = std::numeric_limits<float>::max();

    for (int i = 0; i < faces.size(); i++) {
        const glm::vec3 trig[] = {
            vertices[faces[i][0].vertex_id],
            vertices[faces[i][1].vertex_id],
            vertices[faces[i][2].vertex_id]};
        float _t;
        if (ray.hit_triangle(trig[0], trig[1], trig[2], _t)) {
            if (_t < best_t) {
                best_t      = _t;
                best_face   = i;
                glm::vec3 P = ray.origin + _t * ray.direction;

                // Find closest edge
                float best_edge_dist = std::numeric_limits<float>::max();
                for (int e = 0; e < 3; e++) {
                    const glm::vec3 edge = trig[(e + 1) % 3] - trig[e];
                    const float len      = glm::dot(edge, edge);
                    const float dot      = glm::clamp(glm::dot(P - trig[e], edge) / len, 0.0f, 1.0f);
                    const glm::vec3 proj = trig[e] + dot * edge;
                    const float dist     = glm::distance(P, proj);
                    if (dist < best_edge_dist) {
                        best_edge_dist = dist;
                        best_edge      = e;
                    }
                }

                // Find closest vertex
                float best_vertex_dist = std::numeric_limits<float>::max();
                for (int v = 0; v < 3; v++) {
                    const float dist = glm::distance(P, trig[v]);
                    if (dist < best_vertex_dist) {
                        best_vertex_dist = dist;
                        best_vertex      = v;
                    }
                }
            }
        }
    }
    if (best_face != -1) {
        face   = best_face;
        edge   = best_edge;
        vertex = best_vertex;
        t      = best_t;
        return true;
    }
    return false;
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
            // vertices
            double phi   = stack * phi_offset;
            double theta = slice * theta_offset;
            glm::vec3 p(
                radius * std::sin(phi) * std::cos(theta),
                radius * std::cos(phi),
                radius * std::sin(phi) * std::sin(theta));
            geometry.vertices.push_back(p);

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
            int a = i * width + j;
            int b = i * width + j + 1;
            int c = (i + 1) * width + j + 1;
            int d = (i + 1) * width + j;
            geometry.faces.push_back({{a, a, a},
                                      {b, b, b},
                                      {d, d, d}});
            geometry.faces.push_back({{b, b, b},
                                      {c, c, c},
                                      {d, d, d}});
        }
    }
    return geometry;
}
Geometry3D get_geometry_background(std::vector<glm::vec4> colors) {
    Geometry3D geometry;

    geometry.vertices = {
        {-1, 1, 0},
        {1, 1, 0},
        {1, -1, 0},
        {-1, -1, 0}};
    geometry.faces = {
        {
            {1, 1, 1},
            {0, 0, 0},
            {3, 3, 3},
        },
        {
            {1, 1, 1},
            {3, 3, 3},
            {2, 2, 2},
        },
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
            int start_index = geometry.vertices.size();
            for (int i = 0; i < divs[u] + 1; i++) {
                for (int j = 0; j < divs[v] + 1; j++) {
                    glm::vec3 point;
                    point[ax] = face * (dims[ax] / 2.0f);
                    point[u]  = -dims[u] / 2.0f + float(i) * nu;
                    point[v]  = -dims[v] / 2.0f + float(j) * nv;
                    geometry.vertices.push_back(point);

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
                    geometry.faces.push_back({{b, b, b},
                                              {a, a, a},
                                              {d, d, d}});
                    geometry.faces.push_back({
                        {b, b, b},
                        {d, d, d},
                        {c, c, c},
                    });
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
            geometry.vertices.push_back(p);
            geometry.uvs.push_back({
                j / (float) divs.x,
                i / (float) divs.y,
            });
        }
    }
    int width = divs[1] + 1;
    for (int i = 0; i < divs[0]; i++) {
        for (int j = 0; j < divs[1]; j++) {
            int a = i * width + j;
            int b = i * width + j + 1;
            int c = (i + 1) * width + j + 1;
            int d = (i + 1) * width + j;
            geometry.faces.push_back({
                {b, b, b},
                {a, a, a},
                {d, d, d},
            });
            geometry.faces.push_back({
                {b, b, b},
                {d, d, d},
                {c, c, c},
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
            geometry.vertices.push_back(glm::vec3(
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
            int a = i * width + j;
            int b = i * width + j + 1;
            int c = (i + 1) * width + j + 1;
            int d = (i + 1) * width + j;
            geometry.faces.push_back({
                {b, b, b},
                {a, a, a},
                {d, d, d},
            });
            geometry.faces.push_back({
                {b, b, b},
                {d, d, d},
                {c, c, c},
            });
        }
    }
    if (!open) {
        geometry.vertices.push_back(glm::vec3(0.0, 0.0, len / 2.f));
        geometry.vertices.push_back(glm::vec3(0.0, 0.0, -len / 2.f));
        // Not sure about the uv but oh well
        geometry.uvs.push_back({0.5f, 0.f});
        geometry.uvs.push_back({0.5f, 1.f});

        int center_front_id   = geometry.vertices.size() - 2;
        int center_back_id    = geometry.vertices.size() - 1;
        int back_circle_start = stacks * width;
        for (int i = 0; i <= slices; i++) {
            // Front
            int a = i + 1;
            int b = center_front_id;
            int c = i;
            geometry.faces.push_back({{a, a, a},
                                      {b, b, b},
                                      {c, c, c}});
            // Back
            a = back_circle_start + i;
            b = center_back_id;
            c = back_circle_start + i + 1;
            geometry.faces.push_back({{a, a, a},
                                      {b, b, b},
                                      {c, c, c}});
        }
    }

    return geometry;
}
