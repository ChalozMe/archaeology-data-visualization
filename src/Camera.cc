#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>

Camera::Camera(glm::vec3 center, float distance)
    : center(center), distance(distance) {}

void Camera::rotate(float deltaPitch, float deltaYaw) {
    pitch += deltaPitch;
    yaw   += deltaYaw;
    pitch = glm::clamp(pitch, -89.0f, 89.0f);
}

void Camera::zoom(float delta) {
    distance = glm::max(1.0f, distance + delta);
}

void Camera::setCenter(const glm::vec3& c) {
    center = c;
}

glm::mat4 Camera::getViewMatrix() const {
    glm::vec3 pos = center + glm::vec3(
        distance * sin(glm::radians(yaw)) * cos(glm::radians(pitch)),
        distance * sin(glm::radians(pitch)),
        distance * cos(glm::radians(yaw)) * cos(glm::radians(pitch))
    );
    return glm::lookAt(pos, center, up);
}

glm::mat4 Camera::getProjectionMatrix(float aspect) const {
    return glm::perspective(glm::radians(45.0f), aspect, 0.1f, 5000.0f);
}

void Camera::fitToBox(const glm::vec3& minPoint, const glm::vec3& maxPoint, float aspect) {
    // Calcular el centro y el radio de la esfera circunscrita
    center = (minPoint + maxPoint) * 0.5f;
    glm::vec3 diagonal = maxPoint - minPoint;
    float radius = glm::length(diagonal) * 0.5f;

    // Calcular distancia para que quepa en el viewport
    // FOV vertical = 45 grados (0.785 rad), ajustamos por aspect para el horizontal
    float fovRad = glm::radians(45.0f);
    // Distancia vertical: radius / tan(fov/2)
    float distVert = radius / tan(fovRad * 0.5f);
    // Distancia horizontal: radius / tan(fov/2 * aspect)
    float distHoriz = radius / tan(atan(tan(fovRad * 0.5f) * aspect));
    // Tomar la mayor distancia para que quepa en ambos ejes
    distance = glm::max(distVert, distHoriz) * 1.1f; // +10% de margen

    // Resetear orientación (opcional: poner vista desde arriba-frente)
    pitch = 30.0f;
    yaw = -45.0f;
}