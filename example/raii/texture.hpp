#pragma once

#include <GL/gl.h>

class Texture2D {
public:
    Texture2D(GLsizei width, GLsizei height, const GLubyte* pixels);
    ~Texture2D();
    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;

    void bind(GLuint unit) const;
    void setLinearFiltering(bool linear);

private:
    Texture2D() = default;
    GLuint id_ = 0;
    GLint filter_ = 0;
};
