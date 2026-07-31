#include "App.h"
#include "MeshGenerator.h"
#include <iostream>
#include <algorithm>
#include <fstream>

static bool fileExists(const std::string& path) {
    return std::ifstream(path).good();
}

App::App() : winWidth(800), winHeight(600) {}

App::~App() {
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    glfwTerminate();
}

bool App::init(int width, int height, const std::string& dataFolder) {
    winWidth = width;
    winHeight = height;

    if (!glfwInit()) {
        std::cerr << "[App] glfwInit falló" << std::endl;
        return false;
    }

    // Intentar OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, "Visor Arqueológico", nullptr, nullptr);
    if (!window) {
        std::cerr << "[App] No se pudo crear la ventana" << std::endl;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "[App] Falló gladLoadGLLoader" << std::endl;
        return false;
    }

    std::cout << "[App] OpenGL " << glGetString(GL_VERSION) << std::endl;

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.15f, 0.15f, 0.15f, 1.0f);

    // Calcular las esquinas del volumen
    glm::vec3 minCorner(0.0f, 0.0f, 0.0f);
    glm::vec3 maxCorner(volume.getWidth(), volume.getHeight(), volume.getDepth());

    // Ajustar cámara para que todo quepa
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    float aspect = (h > 0) ? (float)w / h : 1.0f;
    camera.fitToBox(minCorner, maxCorner, aspect);

    // Cargar volumen
    if (!volume.loadFromFolder(dataFolder)) {
        std::cerr << "[App] No se pudo cargar el volumen" << std::endl;
        return false;
    }

    // Inicializar malla (cubo)
    mesh.initCube();

    // Configurar cámara
    glm::vec3 center(volume.getWidth()/2.0f, volume.getHeight()/2.0f, volume.getDepth()/2.0f);
    camera.setCenter(center);
    float maxDim = std::max({volume.getWidth(), volume.getHeight(), volume.getDepth()});
    camera.zoom(-maxDim * 0.6f);

    // Cargar shaders
    if (!fileExists("shaders/vertex.glsl") || !fileExists("shaders/fragment.glsl")) {
        std::cerr << "[App] Faltan shaders" << std::endl;
        return false;
    }
    if (!shader.load("shaders/vertex.glsl", "shaders/fragment.glsl")) {
        return false;
    }

    updateInstances();
    updateProjection();

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetKeyCallback(window, keyCallback);

    return true;
}

void App::run() {
    while (!glfwWindowShouldClose(window)) {
        processInput();
        render();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void App::updateInstances() {
    auto positions = MeshGenerator::generate(volume, cutEnabled, cutAxis, cutPosition);
    mesh.updateInstances(positions);
    std::cout << "[App] Instancias actualizadas: " << positions.size() << std::endl;
}

void App::updateProjection() {
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    if (w == 0 || h == 0) return;
    projection = camera.getProjectionMatrix(static_cast<float>(w) / h);
    glViewport(0, 0, w, h);
}

void App::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader.use();

    // Matrices
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = camera.getViewMatrix();
    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    // Luz direccional fija en el mundo
    glm::vec3 lightDirWorld = glm::normalize(glm::vec3(1.0f, 2.0f, 1.0f));
    // Transformar al espacio de vista (solo rotación, sin traslación)
    glm::vec3 lightDirView = glm::normalize(glm::vec3(view * glm::vec4(lightDirWorld, 0.0f)));
    shader.setVec3("lightDir", lightDirView);
    shader.setVec3("lightColor", glm::vec3(1.0f, 0.95f, 0.85f));
    shader.setVec3("objectColor", glm::vec3(0.9f, 0.85f, 0.75f));

    mesh.draw();
}

void App::processInput() {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// -------- Callbacks estáticos --------

void App::framebufferSizeCallback(GLFWwindow* window, int w, int h) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (app) app->updateProjection();
}

void App::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (!app) return;
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            app->mouseDragging = true;
            glfwGetCursorPos(window, &app->lastMouseX, &app->lastMouseY);
        } else {
            app->mouseDragging = false;
        }
    }
}

void App::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (!app || !app->mouseDragging) return;
    double dx = xpos - app->lastMouseX;
    double dy = ypos - app->lastMouseY;
    app->lastMouseX = xpos;
    app->lastMouseY = ypos;
    app->camera.rotate(-dy * 0.2f, dx * 0.2f);
}

void App::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (app) app->camera.zoom(yoffset * 0.5f);
}

void App::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (!app || action != GLFW_PRESS) return;

    switch (key) {
        case GLFW_KEY_C:
            app->cutEnabled = !app->cutEnabled;
            std::cout << "[App] Corte " << (app->cutEnabled ? "activado" : "desactivado") << std::endl;
            app->updateInstances();
            break;
        case GLFW_KEY_X:
            app->cutAxis = 'X';
            std::cout << "[App] Eje X" << std::endl;
            if (app->cutEnabled) app->updateInstances();
            break;
        case GLFW_KEY_Y:
            app->cutAxis = 'Y';
            std::cout << "[App] Eje Y" << std::endl;
            if (app->cutEnabled) app->updateInstances();
            break;
        case GLFW_KEY_Z:
            app->cutAxis = 'Z';
            std::cout << "[App] Eje Z" << std::endl;
            if (app->cutEnabled) app->updateInstances();
            break;
        case GLFW_KEY_Q:
            app->cutPosition = std::max(0.0f, app->cutPosition - 0.05f);
            std::cout << "[App] Posición corte: " << app->cutPosition << std::endl;
            if (app->cutEnabled) app->updateInstances();
            break;
        case GLFW_KEY_E:
            app->cutPosition = std::min(1.0f, app->cutPosition + 0.05f);
            std::cout << "[App] Posición corte: " << app->cutPosition << std::endl;
            if (app->cutEnabled) app->updateInstances();
            break;
        case GLFW_KEY_R:  // Resetear vista
            {
                glm::vec3 minCorner(0,0,0);
                glm::vec3 maxCorner(app->volume.getWidth(), app->volume.getHeight(), app->volume.getDepth());
                int w, h;
                glfwGetFramebufferSize(window, &w, &h);
                float aspect = (h > 0) ? (float)w / h : 1.0f;
                app->camera.fitToBox(minCorner, maxCorner, aspect);
                std::cout << "[App] Vista reseteada" << std::endl;
            }
            break;
        default: break;
    }
}