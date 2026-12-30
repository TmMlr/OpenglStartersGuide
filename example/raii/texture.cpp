#include "texture.hpp"

#include <stdexcept>

Texture2D::Texture2D(GLsizei width, GLsizei height, const GLubyte* pixels)
    : Texture2D() {
    // tag::upload-texture[]
    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    // end::upload-texture[]

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    setLinearFiltering(false);
    if (glGetError() != GL_NO_ERROR)
        throw std::runtime_error("Could not initialise 2D texture");
}

Texture2D::~Texture2D() {
    glDeleteTextures(1, &id_);
}

void Texture2D::bind(GLuint unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id_);
}

void Texture2D::setLinearFiltering(bool linear) {
    const GLint filter = linear ? GL_LINEAR : GL_NEAREST;
    if (filter == filter_) return;
    glBindTexture(GL_TEXTURE_2D, id_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    filter_ = filter;
}
