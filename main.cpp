#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h" //  https://github.com/nothings/stb/blob/master/stb_image.h

#include <GL/glut.h>
#include <vector>
#include <string>
#include <iostream>

// Estructura para representar un Vóxel
struct Voxel {
    int x, y, z;
    unsigned char value; // 1 = Hueso, 0 = Aire
};

// Parámetros globales
std::vector<Voxel> listaVoxeles;
int clickMouseX, clickMouseY;
bool mouseIzquierdoPresionado = false;

int maxX = 0, maxY = 0, maxZ = 0;

// Variables de la Cámara
float rotacionX = 20.0f;
float rotacionY = -45.0f;
float zoom = -150.0f;

// Variables para los Planos de Corte (Corregidas a español)
bool corteXActivo = false;
bool corteYActivo = false;
bool corteZActivo = false;

int planoCorteX = 0;
int planoCorteY = 0;
int planoCorteZ = 0;

GLuint idListaRender = 0;

void actualizarListaRender();

// Carga de Secciones Tomográficas
void cargarSecuenciaTomografica(const std::string& rutaBase, int numImagenes) {
    listaVoxeles.clear();
    maxZ = numImagenes;

    std::cout << "Iniciando carga de " << numImagenes << " secciones..." << std::endl;

    for (int z = 0; z < numImagenes; ++z) {
        std::string rutaArchivo = rutaBase + std::to_string(z) + ".png";
        
        int ancho, alto, canales;
        unsigned char* datosImagen = stbi_load(rutaArchivo.c_str(), &ancho, &alto, &canales, 1);

        if (!datosImagen) {
            std::cerr << "Error al cargar: " << rutaArchivo << " (Saltando capa)" << std::endl;
            continue;
        }

        if (ancho > maxX) maxX = ancho;
        if (alto > maxY) maxY = alto;

        for (int y = 0; y < alto; ++y) {
            for (int x = 0; x < ancho; ++x) {
                unsigned char valorPixel = datosImagen[y * ancho + x];

                // Umbral para determinar si es tejido óseo sólido
                if (valorPixel > 128) {
                    Voxel v;
                    v.x = x;
                    v.y = y;
                    v.z = z;
                    v.value = 1;
                    listaVoxeles.push_back(v);
                }
            }
        }
        stbi_image_free(datosImagen);
    }

    planoCorteX = maxX / 2;
    planoCorteY = maxY / 2;
    planoCorteZ = maxZ / 2;

    std::cout << "Carga completa. Voxeles de hueso: " << listaVoxeles.size() << std::endl;
    actualizarListaRender();
}

// Configuración de Iluminación y Materiales
void configurarIluminacion() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    GLfloat posLuz0[] = { 100.0f, 200.0f, 100.0f, 1.0f };
    GLfloat difusaLuz0[] = { 1.0f, 1.0f, 0.9f, 1.0f };
    GLfloat especularLuz0[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    
    glLightfv(GL_LIGHT0, GL_POSITION, posLuz0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusaLuz0);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especularLuz0);

    GLfloat posLuz1[] = { -100.0f, -100.0f, -50.0f, 1.0f };
    GLfloat difusaLuz1[] = { 0.3f, 0.3f, 0.4f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, posLuz1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, difusaLuz1);

    // Material tipo Hueso / Marfil
    GLfloat matAmbient[]   = { 0.55f, 0.52f, 0.45f, 1.0f };
    GLfloat matDiffuse[]   = { 0.85f, 0.82f, 0.73f, 1.0f };
    GLfloat matSpecular[]  = { 0.25f, 0.25f, 0.20f, 1.0f };
    GLfloat matShininess[] = { 15.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT, matAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
    glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);
}

// Renderizado con Filtros de Corte Activos
void actualizarListaRender() {
    if (idListaRender != 0) {
        glDeleteLists(idListaRender, 1);
    }

    idListaRender = glGenLists(1);
    glNewList(idListaRender, GL_COMPILE);

    for (const auto& voxel : listaVoxeles) {
        // Validación de cortes dinámicos (Corregido)
        if (corteXActivo && voxel.x > planoCorteX) continue;
        if (corteYActivo && voxel.y > planoCorteY) continue;
        if (corteZActivo && voxel.z > planoCorteZ) continue;

        glPushMatrix();
        glTranslatef((float)voxel.x, (float)voxel.y, (float)voxel.z);
        glutSolidCube(1.0f);
        glPopMatrix();
    }

    glEndList();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    glTranslatef(0.0f, 0.0f, zoom);
    glRotatef(rotacionX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotacionY, 0.0f, 1.0f, 0.0f);

    // Centrar el volumen en el origen de la pantalla
    glTranslatef(-maxX / 2.0f, -maxY / 2.0f, -maxZ / 2.0f);

    glCallList(idListaRender);

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 1000.0);
    glMatrixMode(GL_MODELVIEW);
}

void mouse(int boton, int estado, int x, int y) {
    if (boton == GLUT_LEFT_BUTTON) {
        if (estado == GLUT_DOWN) {
            mouseIzquierdoPresionado = true;
            clickMouseX = x;
            clickMouseY = y;
        } else if (estado == GLUT_UP) {
            mouseIzquierdoPresionado = false;
        }
    }
}

void motion(int x, int y) {
    if (mouseIzquierdoPresionado) {
        rotacionY += (x - clickMouseX) * 0.5f;
        rotacionX += (y - clickMouseY) * 0.5f;
        clickMouseX = x;
        clickMouseY = y;
        glutPostRedisplay();
    }
}

// Control por Teclado (Estructura de llaves corregida)
void keyboard(unsigned char key, int x, int y) {
    bool cambioRequerido = false;

    switch (key) {
        case '+': zoom += 5.0f; break;
        case '-': zoom -= 5.0f; break;

        // Alternar estados de corte (Corregido)
        case '1': corteXActivo = !corteXActivo; cambioRequerido = true; break;
        case '2': corteYActivo = !corteYActivo; cambioRequerido = true; break;
        case '3': corteZActivo = !corteZActivo; cambioRequerido = true; break;

        // Modificar planos de corte
        case 'q': if(planoCorteX < maxX) { planoCorteX++; cambioRequerido = true; } break;
        case 'a': if(planoCorteX > 0)    { planoCorteX--; cambioRequerido = true; } break;

        case 'w': if(planoCorteY < maxY) { planoCorteY++; cambioRequerido = true; } break;
        case 's': if(planoCorteY > 0)    { planoCorteY--; cambioRequerido = true; } break;

        case 'e': if(planoCorteZ < maxZ) { planoCorteZ++; cambioRequerido = true; } break;
        case 'd': if(planoCorteZ > 0)    { planoCorteZ--; cambioRequerido = true; } break;
        
        case 27: exit(0); break; // ESC
    }

    if (cambioRequerido) {
        actualizarListaRender();
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1024, 768);
    glutCreateWindow("Visualizador de Tomografias Arqueologicas 3D - UNSA");

    // Asegúrate de cambiar esto según la ruta y cantidad real de tus imágenes
    cargarSecuenciaTomografica("datos/slice_", 50);

    configurarIluminacion();

    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    glClearColor(0.15f, 0.15f, 0.15f, 1.0f);

    glutMainLoop();
    return 0;
}