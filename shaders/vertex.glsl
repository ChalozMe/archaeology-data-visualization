#version 330 core

// Atributos por vértice (cubo)
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
// Atributo de instancia
layout (location = 2) in vec3 aInstancePos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;   // en espacio de vista
out vec3 Normal;    // en espacio de vista

void main() {
    // Posición del vértice en espacio mundial
    vec4 worldPos = model * vec4(aPos + aInstancePos, 1.0);
    
    // Transformar a espacio de vista
    vec4 viewPos = view * worldPos;
    FragPos = vec3(viewPos);
    
    // Normal en espacio de vista (usando la matriz de vista-modelo)
    Normal = mat3(transpose(inverse(view * model))) * aNormal;
    
    gl_Position = projection * viewPos;
}