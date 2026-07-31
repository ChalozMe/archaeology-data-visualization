#include "Shader.h"
#include <iostream>
#include <fstream>
#include <sstream>

Shader::~Shader() {
    if (programID) glDeleteProgram(programID);
}

bool Shader::load(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertexCode, fragmentCode;
    std::ifstream vFile(vertexPath), fFile(fragmentPath);
    if (!vFile.is_open() || !fFile.is_open()) {
        std::cerr << "[Shader] No se pudieron abrir los archivos." << std::endl;
        return false;
    }
    std::stringstream vss, fss;
    vss << vFile.rdbuf();
    fss << fFile.rdbuf();
    vertexCode = vss.str();
    fragmentCode = fss.str();

    GLuint vertex = glCreateShader(GL_VERTEX_SHADER);
    const char* vSrc = vertexCode.c_str();
    glShaderSource(vertex, 1, &vSrc, nullptr);
    glCompileShader(vertex);
    if (!checkCompileErrors(vertex, "VERTEX")) return false;

    GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);
    const char* fSrc = fragmentCode.c_str();
    glShaderSource(fragment, 1, &fSrc, nullptr);
    glCompileShader(fragment);
    if (!checkCompileErrors(fragment, "FRAGMENT")) return false;

    programID = glCreateProgram();
    glAttachShader(programID, vertex);
    glAttachShader(programID, fragment);
    glLinkProgram(programID);
    GLint success;
    glGetProgramiv(programID, GL_LINK_STATUS, &success);
    if (!success) {
        char info[512];
        glGetProgramInfoLog(programID, 512, nullptr, info);
        std::cerr << "[Shader] Error de enlace: " << info << std::endl;
        return false;
    }
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return true;
}

void Shader::use() const { glUseProgram(programID); }

void Shader::setMat4(const std::string& name, const glm::mat4& mat) const {
    glUniformMatrix4fv(glGetUniformLocation(programID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setVec3(const std::string& name, const glm::vec3& vec) const {
    glUniform3fv(glGetUniformLocation(programID, name.c_str()), 1, &vec[0]);
}

void Shader::setFloat(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setInt(const std::string& name, int value) const {
    glUniform1i(glGetUniformLocation(programID, name.c_str()), value);
}

bool Shader::checkCompileErrors(GLuint shader, const std::string& type) {
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512];
        glGetShaderInfoLog(shader, 512, nullptr, info);
        std::cerr << "[Shader] Error compilando " << type << ": " << info << std::endl;
        return false;
    }
    return true;
}