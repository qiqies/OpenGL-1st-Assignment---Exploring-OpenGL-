#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cmath>

// Callback fungsi
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// ================== MATERIALS (Phong) ==================
// Urutan: Silver, Gold, Jade, Karet Hitam, Plastik Mengkilap, Baja Biru
struct Material
{
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;
    const char *name;
};

const int NUM_MATERIALS = 6;
Material materials[NUM_MATERIALS] = {
    // Silver
    {glm::vec3(0.19225f, 0.19225f, 0.19225f),
     glm::vec3(0.50754f, 0.50754f, 0.50754f),
     glm::vec3(0.508273f, 0.508273f, 0.508273f),
     51.2f, "Silver"},
    // Gold
    {glm::vec3(0.24725f, 0.1995f, 0.0745f),
     glm::vec3(0.75164f, 0.60648f, 0.22648f),
     glm::vec3(0.628281f, 0.555802f, 0.366065f),
     51.2f, "Gold"},
    // Jade (Giok)
    {glm::vec3(0.135f, 0.2225f, 0.1575f),
     glm::vec3(0.54f, 0.89f, 0.63f),
     glm::vec3(0.316228f, 0.316228f, 0.316228f),
     12.8f, "Jade"},
    // Karet Hitam
    {glm::vec3(0.02f, 0.02f, 0.02f),
     glm::vec3(0.1f, 0.1f, 0.1f),
     glm::vec3(0.4f, 0.4f, 0.4f),
     10.0f, "Karet Hitam"},
    // Plastik Mengkilap
    {glm::vec3(0.1f, 0.1f, 0.2f),
     glm::vec3(0.5f, 0.5f, 0.8f),
     glm::vec3(0.9f, 0.9f, 1.0f),
     200.0f, "Plastik Mengkilap"},
    // Baja Biru
    {glm::vec3(0.05f, 0.05f, 0.1f),
     glm::vec3(0.3f, 0.4f, 0.6f),
     glm::vec3(0.8f, 0.8f, 0.9f),
     80.0f, "Baja Biru"}};
int currentMaterial = 0;

// ================== KONFIGURASI ==================
int currentCamera = 0; // 0-4 (5 mode)
int currentProj = 0;   // 0-4 (5 mode)
int currentModel = 0;  // 0-7 (8 mode)

float speedFactor = 1.0f; // untuk tombol S

// ================== LOAD OBJ SEDERHANA ==================
bool loadOBJ(const char *path, std::vector<float> &out_vertices)
{
    std::vector<glm::vec3> temp_vertices, temp_normals;
    std::vector<unsigned int> vIdx, nIdx;
    std::ifstream file(path);
    if (!file.is_open())
        return false;
    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string head;
        ss >> head;
        if (head == "v")
        {
            glm::vec3 v;
            ss >> v.x >> v.y >> v.z;
            temp_vertices.push_back(v);
        }
        else if (head == "vn")
        {
            glm::vec3 n;
            ss >> n.x >> n.y >> n.z;
            temp_normals.push_back(n);
        }
        else if (head == "f")
        {
            std::vector<int> face_v, face_n;
            std::string seg;
            while (ss >> seg)
            {
                size_t first = seg.find('/');
                size_t last = seg.find_last_of('/');
                face_v.push_back(std::stoi(seg.substr(0, first)) - 1);
                face_n.push_back(std::stoi(seg.substr(last + 1)) - 1);
            }
            for (size_t i = 1; i + 1 < face_v.size(); i++)
            {
                vIdx.push_back(face_v[0]);
                nIdx.push_back(face_n[0]);
                vIdx.push_back(face_v[i]);
                nIdx.push_back(face_n[i]);
                vIdx.push_back(face_v[i + 1]);
                nIdx.push_back(face_n[i + 1]);
            }
        }
    }
    for (size_t i = 0; i < vIdx.size(); i++)
    {
        glm::vec3 v = temp_vertices[vIdx[i]];
        glm::vec3 n = temp_normals[nIdx[i]];
        out_vertices.push_back(v.x);
        out_vertices.push_back(v.y);
        out_vertices.push_back(v.z);
        out_vertices.push_back(n.x);
        out_vertices.push_back(n.y);
        out_vertices.push_back(n.z);
    }
    return true;
}

// ================== KEYBOARD CONTROL ==================
void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS)
        return;

    // Material 1-6 (tombol angka 1-6)
    if (key >= GLFW_KEY_1 && key <= GLFW_KEY_6)
    {
        currentMaterial = key - GLFW_KEY_1;
        std::cout << "Material: " << materials[currentMaterial].name << std::endl;
    }
    // Camera cycle (C)
    if (key == GLFW_KEY_C)
    {
        currentCamera = (currentCamera + 1) % 5; // 5 mode camera
        const char *names[] = {"Front-High", "Side-Low", "Top-Down", "Close-Up", "Orbit"};
        std::cout << "Camera: " << names[currentCamera] << std::endl;
    }
    // Projection cycle (P)
    if (key == GLFW_KEY_P)
    {
        currentProj = (currentProj + 1) % 5; // 5 mode projection
        const char *names[] = {"Persp 45", "Persp 90", "Ortho", "Ortho Dinamis", "Fisheye"};
        std::cout << "Projection: " << names[currentProj] << std::endl;
    }
    // Model transform cycle (M)
    if (key == GLFW_KEY_M)
    {
        currentModel = (currentModel + 1) % 8; // 8 mode model
        const char *names[] = {"Circle Walk", "Rotate Y", "Pulse Scale", "Static",
                               "Zigzag Walk", "Spiral Naik", "Bouncing", "Figure 8"};
        std::cout << "Model: " << names[currentModel] << std::endl;
    }
    // Reset (R) : set semua ke default
    if (key == GLFW_KEY_R)
    {
        currentMaterial = 0;
        currentCamera = 0;
        currentProj = 0;
        currentModel = 0;
        speedFactor = 1.0f;
        std::cout << "=== RESET semua pengaturan ke default ===" << std::endl;
        std::cout << "Material: Silver, Camera: Front-High, Projection: Persp 45, Model: Circle Walk, Speed: 1.0" << std::endl;
    }
    // Speed toggle (S) : ubah speedFactor antara 1.0 dan 2.0 (bisa juga cycle)
    if (key == GLFW_KEY_S)
    {
        if (speedFactor == 1.0f)
            speedFactor = 2.0f;
        else
            speedFactor = 1.0f;
        std::cout << "Speed factor: " << speedFactor << " (perubahan kecepatan animasi)" << std::endl;
    }
    if (key == GLFW_KEY_ESCAPE)
        glfwSetWindowShouldClose(window, true);
}

// ================== MAIN ==================
int main()
{
    // Init GLFW
    if (!glfwInit())
        return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "TVG - Phong + Animasi Kreatif", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, key_callback);

    // GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "GLEW Error\n";
        return -1;
    }
    glEnable(GL_DEPTH_TEST);

    // Shader
    Shader shader("shaders/phong.vert", "shaders/phong.frag");

    // Load model (ganti nama file sesuai dengan yang ada di folder assets)
    std::vector<float> vertices;
    if (!loadOBJ("assets/shark.obj", vertices))
    {
        std::cerr << "Gagal load OBJ! Pastikan file ada di assets/\n";
        return -1;
    }
    std::cout << "Loaded " << vertices.size() / 6 << " vertices\n";

    // VAO, VBO
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    std::cout << "\n===== CONTROL =====\n";
    std::cout << "1-6 : Ganti material (Silver,Gold,Jade,Karet Hitam,Plastik Mengkilap,Baja Biru)\n";
    std::cout << "C   : Ganti kamera (Front-High, Side-Low, Top-Down, Close-Up, Orbit)\n";
    std::cout << "P   : Ganti proyeksi (Persp 45, Persp 90, Ortho, Ortho Dinamis, Fisheye)\n";
    std::cout << "M   : Ganti animasi model (8 mode)\n";
    std::cout << "R   : Reset semua pengaturan ke default\n";
    std::cout << "S   : Ubah kecepatan animasi (1.0x / 2.0x)\n";
    std::cout << "ESC : Keluar\n==================\n";

    // Loop utama
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        float t = glfwGetTime() * speedFactor; // waktu dengan speed factor

        // ---- PROJECTION MATRIX (5 mode) ----
        glm::mat4 projection;
        float aspect = (float)SCR_WIDTH / SCR_HEIGHT;
        switch (currentProj)
        {
        case 0: // Perspective 45°
            projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
            break;
        case 1: // Perspective 90° (wide)
            projection = glm::perspective(glm::radians(90.0f), aspect, 0.1f, 100.0f);
            break;
        case 2: // Ortho static
            projection = glm::ortho(-3.0f, 3.0f, -2.25f, 2.25f, 0.1f, 100.0f);
            break;
        case 3: // Ortho Dinamis: ukuran berubah berdasarkan waktu (naik-turun)
        {
            float dynamicSize = 3.0f + sin(t * 1.2f) * 1.0f;
            projection = glm::ortho(-dynamicSize, dynamicSize, -dynamicSize * aspect, dynamicSize * aspect, 0.1f, 100.0f);
        }
        break;
        case 4: // Fisheye (FOV sangat lebar 120°)
            projection = glm::perspective(glm::radians(120.0f), aspect, 0.1f, 100.0f);
            break;
        }

        // ---- VIEW MATRIX / KAMERA (5 mode) ----
        glm::mat4 view;
        glm::vec3 camPos;
        float orbitAngle = t * 0.5f; // untuk orbit
        switch (currentCamera)
        {
        case 0: // Front-High
            camPos = glm::vec3(0.0f, 4.0f, 8.0f);
            view = glm::lookAt(camPos, glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            break;
        case 1: // Side-Low
            camPos = glm::vec3(8.0f, 1.0f, 0.0f);
            view = glm::lookAt(camPos, glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            break;
        case 2: // Top-Down
            camPos = glm::vec3(0.0f, 12.0f, 0.01f);
            view = glm::lookAt(camPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f));
            break;
        case 3: // Close-Up
            camPos = glm::vec3(0.0f, 2.0f, 3.0f);
            view = glm::lookAt(camPos, glm::vec3(0.0f, 1.2f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            break;
        case 4: // Orbit camera
        {
            float radius = 6.0f;
            float angle = t * 0.5f;
            camPos = glm::vec3(cos(angle) * radius, 2.5f, sin(angle) * radius);
            view = glm::lookAt(camPos, glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        }
        break;
        }

        // ---- MODEL MATRIX (8 mode) ----
        glm::mat4 model = glm::mat4(1.0f);
        float time = t; // sudah termasuk speedFactor
        switch (currentModel)
        {
        case 0:
        { // Circle Walk + bobbing
            float moveX = sin(time * 1.2f) * 3.5f;
            float moveZ = cos(time * 1.2f) * 3.5f;
            float bobbingY = fabs(sin(time * 4.0f)) * 0.2f;
            model = glm::translate(model, glm::vec3(moveX, bobbingY, moveZ));
            float yaw = atan2(cos(time * 1.2f), -sin(time * 1.2f));
            model = glm::rotate(model, yaw, glm::vec3(0, 1, 0));
            break;
        }
        case 1:
        { // Rotate Y
            model = glm::rotate(model, time * 1.5f, glm::vec3(0, 1, 0));
            break;
        }
        case 2:
        { // Pulse Scale
            float scale = 1.0f + 0.3f * sin(time * 2.5f);
            model = glm::scale(model, glm::vec3(scale));
            model = glm::rotate(model, time * 0.7f, glm::vec3(0, 1, 0));
            break;
        }
        case 3:
        { // Static
            model = glm::translate(model, glm::vec3(0, 0, 0));
            break;
        }
        case 4:
        { // Zigzag Walk (maju mundur di sumbu X)
            float posX = 3.0f * sin(time * 1.5f);
            float posZ = 1.5f * sin(time * 3.0f);
            model = glm::translate(model, glm::vec3(posX, 0.0f, posZ));
            break;
        }
        case 5:
        { // Spiral Naik
            float radius = 3.0f;
            float angle = time * 1.2f;
            float posX = radius * cos(angle);
            float posZ = radius * sin(angle);
            float posY = fmod(time, 6.0f) * 0.2f; // naik perlahan, ulang setelah 30 detik (time max 6)
            model = glm::translate(model, glm::vec3(posX, posY, posZ));
            model = glm::rotate(model, angle, glm::vec3(0, 1, 0));
            break;
        }
        case 6:
        { // Bouncing (memantul seperti bola)
            float bounceY = fabs(sin(time * 4.0f)) * 1.5f;
            model = glm::translate(model, glm::vec3(0.0f, bounceY, 0.0f));
            model = glm::rotate(model, time * 2.0f, glm::vec3(1, 1, 0));
            break;
        }
        case 7:
        { // Figure 8 (lintasan angka delapan)
            float posX = 3.0f * sin(time * 0.8f);
            float posZ = 2.0f * sin(time * 1.6f);
            model = glm::translate(model, glm::vec3(posX, 0.2f, posZ));
            model = glm::rotate(model, time * 0.5f, glm::vec3(0, 1, 0));
            break;
        }
        }

        // Uniforms
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        shader.setMat4("model", model);
        shader.setFloat("time", time); // kirim waktu ke shader (jika digunakan di shader)
        shader.setVec3("lightPos", glm::vec3(5.0f, 8.0f, 5.0f));
        shader.setVec3("viewPos", camPos);
        shader.setVec3("lightColor", glm::vec3(1.0f));
        Material &mat = materials[currentMaterial];
        shader.setVec3("matAmbient", mat.ambient);
        shader.setVec3("matDiffuse", mat.diffuse);
        shader.setVec3("matSpecular", mat.specular);
        shader.setFloat("matShininess", mat.shininess);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size() / 6);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}