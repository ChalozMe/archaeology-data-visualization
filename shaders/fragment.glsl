#version 330 core
out vec4 FragColor;

in vec3 FragPos;   // en espacio de vista
in vec3 Normal;    // en espacio de vista

uniform vec3 lightDir;     // en espacio de vista
uniform vec3 lightColor;
uniform vec3 objectColor;

void main() {
    // Ambient
    float ambientStrength = 0.55;
    vec3 ambient = ambientStrength * lightColor;

    // Diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDirNorm = normalize(lightDir);
    float diff = max(dot(norm, -lightDirNorm), 0.0);
    vec3 diffuse = diff * lightColor;

    // Specular (Blinn-Phong)
    float specularStrength = 1.0;
    vec3 viewDir = normalize(-FragPos);        // cámara en origen en espacio de vista
    vec3 halfDir = normalize(-lightDirNorm + viewDir);
    float spec = pow(max(dot(norm, halfDir), 0.0), 32.0);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 result = (ambient + diffuse) * objectColor + specular;
    FragColor = vec4(result, 1.0);
    //FragColor = vec4(objectColor, 1.0); 
}