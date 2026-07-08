#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    Camera(glm::vec3 center = glm::vec3(0.0f), float distance = 10.0f);
    
    void rotate(float deltaPitch, float deltaYaw);//arrastre mouse
    void zoom(float delta);  //scroll
    void setCenter(const glm::vec3& c);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix(float aspect) const;

    float getDistance() const { return distance; }

private:
    glm::vec3 center;
    float pitch, yaw;
    float distance;
    glm::vec3 up;
};
