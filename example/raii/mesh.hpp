#pragma once

#include <GL/gl.h>
#include <vector>

// tag::vertex-layout[]
struct Vertex {
    float position[3];
    float colour[3];
    float uv[2];
};
// end::vertex-layout[]

class Mesh {
public:
    explicit Mesh(const std::vector<Vertex>& vertices,
                  const std::vector<GLuint>& indices = {});
    ~Mesh();
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;

private:
    Mesh() = default;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;
    GLsizei count_ = 0;
};
