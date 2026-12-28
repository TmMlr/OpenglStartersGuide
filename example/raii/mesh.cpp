#include "mesh.hpp"

#include <cstddef>
#include <limits>
#include <stdexcept>

// Delegate to the empty mesh so the destructor also runs if upload fails.
Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices)
    : Mesh() {
    const auto count = indices.empty() ? vertices.size() : indices.size();
    if (count > std::numeric_limits<GLsizei>::max())
        throw std::length_error("Too many elements for one draw call");
    for (GLuint index : indices) {
        if (index >= vertices.size())
            throw std::out_of_range("Mesh index exceeds vertex count");
    }
    count_ = static_cast<GLsizei>(count);

    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);
    glGenBuffers(1, &vbo_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex),
                 vertices.data(), GL_STATIC_DRAW);

    if (!indices.empty()) {
        glGenBuffers(1, &ebo_);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint),
                     indices.data(), GL_STATIC_DRAW);
    }

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glEnableVertexAttribArray(0);
    const auto offset = reinterpret_cast<const void*>(offsetof(Vertex, colour));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset);
    glEnableVertexAttribArray(1);
    const auto uvOffset = reinterpret_cast<const void*>(offsetof(Vertex, uv));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), uvOffset);
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
    if (glGetError() != GL_NO_ERROR)
        throw std::runtime_error("Could not upload mesh");
}

Mesh::~Mesh() {
    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &ebo_);
    glDeleteBuffers(1, &vbo_);
}

void Mesh::draw() const {
    glBindVertexArray(vao_);
    if (ebo_)
        glDrawElements(GL_TRIANGLES, count_, GL_UNSIGNED_INT, nullptr);
    else
        glDrawArrays(GL_TRIANGLES, 0, count_);
}
