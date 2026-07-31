# Visor Arqueológico

Este proyecto es un visor 3D de datos volumétricos para tomografías arqueológicas. Permite cargar una secuencia de imágenes en escala de grises y generar una malla de superficie con cortes interactivos para explorar el interior del volumen.

## Características

- Carga de volumen desde una carpeta de imágenes `.png` en `data/tomografias`
- Visualización 3D con OpenGL y GLFW
- Cámara orbital con arrastre del ratón
- Zoom con la rueda del ratón
- Corte activable y desplazable a lo largo de los ejes X, Y o Z
- Shaders personalizados para iluminación básica

## Requisitos

- CMake 3.10 o superior
- Compilador compatible con C++17
- OpenGL
- GLFW 3
- GLM
- pkg-config

## Estructura del proyecto

- `CMakeLists.txt`: configuración de compilación
- `src/`: código fuente C++
- `include/`: cabeceras
- `shaders/`: archivos GLSL para vértices y fragmentos
- `data/tomografias/`: ejemplos de volúmenes en PNG
- `third_party/`: bibliotecas de cabecera adicionales

## Compilación

Desde la raíz del proyecto:

```bash
mkdir -p build
cd build
cmake ..
make
```

Esto generará el ejecutable `visor` dentro del directorio `build`.

## Ejecución

Ejecuta el visor desde el directorio raíz del proyecto para que encuentre los recursos relativos:

```bash
./ArchaeologicalViewer --db-path ../data/Chiasmodon
./ArchaeologicalViewer -d /ruta/a/la/base
```

Si necesitas ejecutar desde otro directorio, asegúrate de que `data/tomografias`, `shaders/vertex.glsl` y `shaders/fragment.glsl` sean accesibles desde el directorio actual.

## Controles

- `Esc`: salir
- Click izquierdo + arrastrar: rotar la cámara
- Rueda del ratón: zoom
- `C`: activar/desactivar corte
- `X`: establecer eje de corte en X
- `Y`: establecer eje de corte en Y
- `Z`: establecer eje de corte en Z
- `Q`: mover el plano de corte hacia atrás
- `E`: mover el plano de corte hacia adelante

## Notas

- El volumen se carga como imágenes en escala de grises y se binariza con un umbral fijo.
- La aplicación intenta crear un contexto OpenGL compatible con diferentes versiones, comenzando por OpenGL 3.3.
- Si faltan los shaders o la carpeta de datos está vacía, la aplicación mostrará un mensaje de error y no se iniciará.


