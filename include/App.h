#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>
#include "Volume.h"
#include "Mesh.h"
#include "Camera.h"
#include "Shader.h"

class App {
public:
    App();
    ~App();

    bool init(int width, int height, const std::string& dataFolder);
    void run();

    static void framebufferSizeCallback(GLFWwindow* window, int w, int h);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

private:
    GLFWwindow* window = nullptr;
    int winWidth, winHeight;

    Volume volume;
    Mesh mesh;
    Camera camera;
    Shader shader;
    glm::mat4 projection;

    bool cutEnabled = false;
    char cutAxis = 'Z';
    float cutPosition = 0.5f;

    bool mouseDragging = false;
    double lastMouseX = 0.0, lastMouseY = 0.0;

    void processInput();
    void render();
    void updateInstances();
    void updateProjection();
};