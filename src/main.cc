#include "App.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string dbPath = "./data";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if ((arg == "--db-path" || arg == "-d") && i + 1 < argc) {
            dbPath = argv[++i];
        } else if (arg == "--db-path" || arg == "-d") {
            std::cerr << "Falta el valor para " << arg << std::endl;
            return -1;
        } else {
            std::cerr << "Argumento desconocido: " << arg << std::endl;
            return -1;
        }
    }

    try {
        App app;
        if (!app.init(1024, 768, dbPath)) {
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
