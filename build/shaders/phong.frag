#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 matAmbient;
uniform vec3 matDiffuse;
uniform vec3 matSpecular;
uniform float matShininess;
uniform float time;   // untuk efek kreatif

void main() {
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    
    // Ambient
    vec3 ambient = matAmbient * lightColor;
    
    // Diffuse
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * matDiffuse * lightColor;
    
    // Specular (standar Phong)
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), matShininess);
    vec3 specular = spec * matSpecular * lightColor;
    
    // KREATIVITAS FRAGMENT: Rim Lighting (cahaya tepi) dengan warna sian yang berdenyut
    float rim = 1.0 - max(dot(viewDir, norm), 0.0);
    rim = pow(rim, 2.0);
    vec3 rimColor = vec3(0.2, 0.6, 1.0) * (0.8 + 0.4 * sin(time * 2.0));
    vec3 rimLight = rim * rimColor;
    
    // KREATIVITAS: Specular sedikit berubah warna mengikuti waktu
    vec3 animatedSpecular = specular * (0.8 + 0.2 * sin(time * 3.0));
    
    vec3 result = ambient + diffuse + animatedSpecular + rimLight;
    FragColor = vec4(result, 1.0);
}