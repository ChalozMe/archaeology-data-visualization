#pragma once
#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>  

class Shader {
public:
    Shader() = default;
    bool load(const std::string& vertexPath, const std::string& fragmentPath);
    void use() const;
    void setMat4(const std::string& name, const glm::mat4& mat) const;
    void setVec3(const std::string& name, const glm::vec3& vec) const;
    void setInt(const std::string& name, int value) const;
    ~Shader();
private:
    GLuint programID;
    bool checkCompileErrors(GLuint shader, const std::string& type);
};
