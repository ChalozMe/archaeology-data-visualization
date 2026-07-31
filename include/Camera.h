#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    Camera(glm::vec3 center = glm::vec3(0.0f), float distance = 10.0f);
    
    void rotate(float deltaPitch, float deltaYaw);
    void zoom(float delta);
    void setCenter(const glm::vec3& c);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix(float aspect) const;

    float getDistance() const { return distance; }

    void fitToBox(const glm::vec3& minPoint, const glm::vec3& maxPoint, float aspect);

private:
    glm::vec3 center;
    float pitch = 30.0f;
    float yaw   = -45.0f;
    float distance;
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
};