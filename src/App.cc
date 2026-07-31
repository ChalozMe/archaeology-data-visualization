#include "App.h"
#include "MeshGenerator.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <fstream>   // para verificar archivos

App::App() : window(nullptr), winWidth(800), winHeight(600),
             cutEnabled(false), cutAxis('Z'), cutPosition(0.5f),
             mouseDragging(false), lastMouseX(0.0), lastMouseY(0.0) {}

App::~App() {
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    glfwTerminate();
}

// Helper para verificar existencia de archivo
static bool fileExists(const std::string& path) {
    std::ifstream f(path.c_str());
    return f.good();
}

bool App::init(int width, int height, const std::string& dataFolder) {
    std::cout << "[DEBUG] Iniciando App::init..." << std::endl;
    winWidth = width;
    winHeight = height;

    std::cout << "[DEBUG] Inicializando GLFW..." << std::endl;
    // Forzar Wayland (GLFW 3.4+)
    //glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);
    if (!glfwInit()) {
        std::cerr << "[ERROR] glfwInit falló" << std::endl;
        return false;
    }
    std::cout << "[DEBUG] GLFW inicializado." << std::endl;

    // Intentar varias versiones
    bool windowCreated = false;
    struct GLVersion {
        int major, minor;
        int profile;
    };

    std::vector<GLVersion> attempts = {
        {3, 3, GLFW_OPENGL_CORE_PROFILE},
        {3, 0, GLFW_OPENGL_CORE_PROFILE},
        {3, 0, GLFW_OPENGL_COMPAT_PROFILE},
        {2, 1, GLFW_OPENGL_ANY_PROFILE},
    };

    for (const auto& ver : attempts) {
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, ver.major);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, ver.minor);
        if (ver.profile == GLFW_OPENGL_ANY_PROFILE) {
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_ANY_PROFILE);
        } else {
            glfwWindowHint(GLFW_OPENGL_PROFILE, ver.profile);
        }

        std::cout << "[DEBUG] Intentando OpenGL " << ver.major << "." << ver.minor << std::endl;
        window = glfwCreateWindow(width, height, "Visor Arqueológico", nullptr, nullptr);
        if (window) {
            std::cout << "[INFO] Ventana creada con OpenGL " << ver.major << "." << ver.minor;
            if (ver.profile == GLFW_OPENGL_CORE_PROFILE) std::cout << " Core Profile";
            else if (ver.profile == GLFW_OPENGL_COMPAT_PROFILE) std::cout << " Compatibility Profile";
            else std::cout << " (sin perfil específico)";
            std::cout << std::endl;
            windowCreated = true;
            break;
        } else {
            const char* desc;
            int code = glfwGetError(&desc);
            std::cerr << "[WARN] Falló OpenGL " << ver.major << "." << ver.minor
                      << " (error " << code << ": " << desc << ")" << std::endl;
        }
    }

    if (!windowCreated) {
        std::cerr << "[ERROR] No se pudo crear ventana" << std::endl;
        glfwTerminate();
        return false;
    }

    std::cout << "[DEBUG] Haciendo contexto actual..." << std::endl;
    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this);

    // Inicializar GLAD
    std::cout << "[DEBUG] Inicializando GLAD..." << std::endl;
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "[ERROR] Falló gladLoadGLLoader" << std::endl;
        return false;
    }
    std::cout << "[INFO] OpenGL version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "[INFO] GLAD cargado correctamente." << std::endl;

    // Configuración OpenGL
    std::cout << "[DEBUG] Configurando OpenGL..." << std::endl;
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    std::cout << "[DEBUG] OpenGL configurado." << std::endl;

    // Cargar volumen
    std::cout << "[DEBUG] Cargando volumen desde: " << dataFolder << std::endl;
    if (!volume.loadFromFolder(dataFolder)) {
        std::cerr << "[ERROR] No se pudo cargar el volumen desde " << dataFolder << std::endl;
        return false;
    }
    std::cout << "[DEBUG] Volumen cargado: " << volume.getWidth() << "x" 
              << volume.getHeight() << "x" << volume.getDepth() << std::endl;

    // Configurar cámara
    std::cout << "[DEBUG] Configurando cámara..." << std::endl;
    glm::vec3 center(volume.getWidth()/2.0f, volume.getHeight()/2.0f, volume.getDepth()/2.0f);
    camera.setCenter(center);
    float maxDim = std::max({volume.getWidth(), volume.getHeight(), volume.getDepth()});
    camera.zoom(-maxDim * 0.5f);
    std::cout << "[DEBUG] Cámara configurada." << std::endl;

    // Verificar existencia de shaders
    std::cout << "[DEBUG] Verificando archivos de shaders..." << std::endl;
    if (!fileExists("shaders/vertex.glsl") || !fileExists("shaders/fragment.glsl")) {
        std::cerr << "[ERROR] No se encuentran los shaders en shaders/vertex.glsl o shaders/fragment.glsl" << std::endl;
        return false;
    }
    std::cout << "[DEBUG] Shaders encontrados." << std::endl;

    // Cargar shaders
    std::cout << "[DEBUG] Cargando shaders..." << std::endl;
    if (!shader.load("shaders/vertex.glsl", "shaders/fragment.glsl")) {
        std::cerr << "[ERROR] Falló la carga de shaders" << std::endl;
        return false;
    }
    std::cout << "[INFO] Shaders cargados correctamente." << std::endl;

    // Generar malla
    std::cout << "[DEBUG] Generando malla inicial..." << std::endl;
    regenerateMesh();

    // Configurar callbacks
    std::cout << "[DEBUG] Configurando callbacks..." << std::endl;
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetKeyCallback(window, keyCallback);

    updateProjection();
    std::cout << "[DEBUG] App::init completado con éxito." << std::endl;
    return true;
}

void App::run() {
    std::cout << "[DEBUG] App::run iniciado." << std::endl;
    if (!window) {
        std::cerr << "[ERROR] run() llamado sin ventana válida" << std::endl;
        return;
    }
    while (!glfwWindowShouldClose(window)) {
        processInput();
        render();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    std::cout << "[DEBUG] App::run terminado." << std::endl;
}

void App::regenerateMesh() {
    std::cout << "[DEBUG] Regenerando malla... ";
    auto vertices = MeshGenerator::generate(volume, cutEnabled, cutAxis, cutPosition);
    std::cout << vertices.size() << " vértices generados." << std::endl;

    if (vertices.empty()) {
        std::cerr << "[WARN] No hay vértices. Creando un cubo de prueba." << std::endl;
        float cube[] = {
            -0.5f,-0.5f,-0.5f,  0.0f, 0.0f,-1.0f,
             0.5f,-0.5f,-0.5f,  0.0f, 0.0f,-1.0f,
             0.5f, 0.5f,-0.5f,  0.0f, 0.0f,-1.0f,
            -0.5f, 0.5f,-0.5f,  0.0f, 0.0f,-1.0f,
            -0.5f,-0.5f, 0.5f,  0.0f, 0.0f, 1.0f,
             0.5f,-0.5f, 0.5f,  0.0f, 0.0f, 1.0f,
             0.5f, 0.5f, 0.5f,  0.0f, 0.0f, 1.0f,
            -0.5f, 0.5f, 0.5f,  0.0f, 0.0f, 1.0f,
            -0.5f,-0.5f,-0.5f, -1.0f, 0.0f, 0.0f,
            -0.5f, 0.5f,-0.5f, -1.0f, 0.0f, 0.0f,
            -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f,
            -0.5f,-0.5f, 0.5f, -1.0f, 0.0f, 0.0f,
             0.5f,-0.5f,-0.5f,  1.0f, 0.0f, 0.0f,
             0.5f, 0.5f,-0.5f,  1.0f, 0.0f, 0.0f,
             0.5f, 0.5f, 0.5f,  1.0f, 0.0f, 0.0f,
             0.5f,-0.5f, 0.5f,  1.0f, 0.0f, 0.0f,
            -0.5f,-0.5f,-0.5f,  0.0f,-1.0f, 0.0f,
             0.5f,-0.5f,-0.5f,  0.0f,-1.0f, 0.0f,
             0.5f,-0.5f, 0.5f,  0.0f,-1.0f, 0.0f,
            -0.5f,-0.5f, 0.5f,  0.0f,-1.0f, 0.0f,
            -0.5f, 0.5f,-0.5f,  0.0f, 1.0f, 0.0f,
             0.5f, 0.5f,-0.5f,  0.0f, 1.0f, 0.0f,
             0.5f, 0.5f, 0.5f,  0.0f, 1.0f, 0.0f,
            -0.5f, 0.5f, 0.5f,  0.0f, 1.0f, 0.0f
        };
        mesh.setData(cube, sizeof(cube)/sizeof(float), GL_STATIC_DRAW);
        return;
    }

    std::vector<float> vboData;
    vboData.reserve(vertices.size() * 6);
    for (const auto& v : vertices) {
        vboData.push_back(v.position.x);
        vboData.push_back(v.position.y);
        vboData.push_back(v.position.z);
        vboData.push_back(v.normal.x);
        vboData.push_back(v.normal.y);
        vboData.push_back(v.normal.z);
    }
    std::cout << "[DEBUG] Subiendo datos al VBO..." << std::endl;
    mesh.setData(vboData.data(), vboData.size(), GL_STATIC_DRAW);
    std::cout << "[DEBUG] Malla regenerada." << std::endl;
}

void App::updateProjection() {
    if (!window) return;
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    if (w == 0 || h == 0) return;
    projection = camera.getProjectionMatrix(static_cast<float>(w) / h);
    glViewport(0, 0, w, h);
}

void App::render() {
    if (!window) return;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader.use();

    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    shader.setMat4("view", camera.getViewMatrix());
    shader.setMat4("projection", projection);

    shader.setVec3("lightPos", glm::vec3(10.0f, 20.0f, 10.0f));
    shader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));

    glm::mat4 view = camera.getViewMatrix();
    glm::vec3 camPos = glm::vec3(glm::inverse(view) * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
    shader.setVec3("viewPos", camPos);
    shader.setVec3("objectColor", glm::vec3(0.9f, 0.85f, 0.75f));

    mesh.draw();
}

void App::processInput() {
    if (!window) return;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// Callbacks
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
    app->camera.rotate(-dy * 0.3f, dx * 0.3f);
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
            std::cout << "Corte " << (app->cutEnabled ? "activado" : "desactivado") << std::endl;
            app->regenerateMesh();
            break;
        case GLFW_KEY_X:
            app->cutAxis = 'X';
            std::cout << "Eje de corte: X" << std::endl;
            if (app->cutEnabled) app->regenerateMesh();
            break;
        case GLFW_KEY_Y:
            app->cutAxis = 'Y';
            std::cout << "Eje de corte: Y" << std::endl;
            if (app->cutEnabled) app->regenerateMesh();
            break;
        case GLFW_KEY_Z:
            app->cutAxis = 'Z';
            std::cout << "Eje de corte: Z" << std::endl;
            if (app->cutEnabled) app->regenerateMesh();
            break;
        case GLFW_KEY_Q:
            app->cutPosition = std::max(0.0f, app->cutPosition - 0.05f);
            std::cout << "Posición corte: " << app->cutPosition << std::endl;
            if (app->cutEnabled) app->regenerateMesh();
            break;
        case GLFW_KEY_E:
            app->cutPosition = std::min(1.0f, app->cutPosition + 0.05f);
            std::cout << "Posición corte: " << app->cutPosition << std::endl;
            if (app->cutEnabled) app->regenerateMesh();
            break;
        default: break;
    }
}
