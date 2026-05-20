#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float time;

out vec3 FragPos;
out vec3 Normal;

void main() {
    vec3 pos = aPos;
    
    // KREATIVITAS VERTEX: Gerakan gelombang pada sumbu Y berdasarkan posisi X dan Z
    // Efek "rumput bergoyang" atau "karakter melambai"
    float waveX = sin(time * 3.0 + aPos.x * 2.0) * 0.05;
    float waveZ = cos(time * 2.5 + aPos.z * 1.8) * 0.05;
    pos.y += (waveX + waveZ) * (1.0 - abs(aPos.y)) * 0.5; // makin ke atas makin kecil efek
    
    // Tambahan: rotasi sederhana pada bagian atas (y > 0.5) terhadap sumbu X
    if (aPos.y > 0.5) {
        float angle = sin(time * 1.2) * 0.2;
        vec3 pivot = vec3(0.0, 0.5, 0.0);
        vec3 local = pos - pivot;
        float c = cos(angle);
        float s = sin(angle);
        mat3 rotX = mat3(1.0, 0.0, 0.0,
                         0.0, c, -s,
                         0.0, s, c);
        pos = rotX * local + pivot;
    }
    
    FragPos = vec3(model * vec4(pos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}