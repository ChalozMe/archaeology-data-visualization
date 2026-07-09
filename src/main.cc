#include "App.h"
#include <iostream>

int main() {
    try {
        App app;
        if (!app.init(1024, 768, "data/tomografias")) {
            std::cerr << "Fallo al inicializar la aplicación." << std::endl;
            return -1;
        }
        std::cout << "Aplicación iniciada correctamente. Ejecutando..." << std::endl;
        app.run();
        std::cout << "Aplicación terminada correctamente." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Excepción capturada: " << e.what() << std::endl;
        return -1;
    } catch (...) {
        std::cerr << "Error desconocido." << std::endl;
        return -1;
    }
    return 0;
}
