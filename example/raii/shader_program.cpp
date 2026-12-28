#include "shader_program.hpp"

#include <stdexcept>
#include <string>

namespace {
// A compiled stage is needed only until the program has been linked.
class Shader {
public:
    Shader(GLenum stage, const char* source) : id_(glCreateShader(stage)) {
        if (!id_) throw std::runtime_error("Could not create shader");
        glShaderSource(id_, 1, &source, nullptr);
        glCompileShader(id_);

        GLint compiled;
        glGetShaderiv(id_, GL_COMPILE_STATUS, &compiled);
        if (!compiled) {
            char log[2048]{};
            glGetShaderInfoLog(id_, sizeof(log), nullptr, log);
            glDeleteShader(id_);
            std::string name = stage == GL_VERTEX_SHADER ? "Vertex" : "Fragment";
            throw std::runtime_error(name + " shader compilation failed:\n" + log);
        }
    }

    ~Shader() { glDeleteShader(id_); }
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    GLuint id() const { return id_; }

private:
    GLuint id_;
};
} // namespace

ShaderProgram::ShaderProgram(const char* vertexSource, const char* fragmentSource) {
    Shader vertex(GL_VERTEX_SHADER, vertexSource);
    Shader fragment(GL_FRAGMENT_SHADER, fragmentSource);

    id_ = glCreateProgram();
    if (!id_) throw std::runtime_error("Could not create shader program");
    glAttachShader(id_, vertex.id());
    glAttachShader(id_, fragment.id());
    glLinkProgram(id_);
    glDetachShader(id_, vertex.id());
    glDetachShader(id_, fragment.id());

    GLint linked;
    glGetProgramiv(id_, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[2048]{};
        glGetProgramInfoLog(id_, sizeof(log), nullptr, log);
        glDeleteProgram(id_);
        throw std::runtime_error(std::string("Program link failed:\n") + log);
    }
}

ShaderProgram::~ShaderProgram() {
    glDeleteProgram(id_);
}

void ShaderProgram::use() const {
    glUseProgram(id_);
}

GLint ShaderProgram::uniformLocation(const char* name) const {
    const GLint location = glGetUniformLocation(id_, name);
    if (location == -1)
        throw std::runtime_error(std::string("No active uniform named ") + name);
    return location;
}
