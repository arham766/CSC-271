
#ifndef CGPROJECT_SHADERPROGRAM_H
#define CGPROJECT_SHADERPROGRAM_H
#include <string>

#include "glad/glad.h"
#include "GLFW/glfw3.h"


#endif //CGPROJECT_SHADERPROGRAM_H

class ShaderProgram {
public:
    ShaderProgram(const std:: string& vertexPath, const std:: string& fragmentPath);
    ~ShaderProgram();

    void use() const;
    GLuint getID() const;

    void destroy();

private:
    GLuint ID;
    bool isDeleted = false;

    std::string loadShaderSource(const std::string& filepath);
    static GLuint compileShader(const std::string& source, GLenum shaderType);
    void linkProgram(GLuint vertexShader, GLuint fragmentShader);
};


