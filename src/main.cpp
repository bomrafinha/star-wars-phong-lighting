#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <Shader.h>
#include <Application.h>
#include <Cube.h>
#include <TieFighter.h>
#include <Cylinder.h>
#include <TieWing.h>
#include <XWing.h>
#include <XWingClosed.h>
#include <Hexagon.h>
#include <Sphere.h>
#include <Texture.h>
#include <Skybox.h>
#include <iostream>
#include <vector>
#include <ctime>
#include <string>
#include <Plate.h>

int WIDTH = 1400;
int HEIGHT = 700;

// Variáveis da câmera
glm::vec3 cameraPos   = glm::vec3(0.0f, 0.0f,  10.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f,  0.0f);

float yaw   = -90.0f; // olhando para -Z
float pitch =  0.0f;
float lastX = 1024.0f / 2.0;
float lastY = 768.0f / 2.0;
float fov   = 45.0f;

bool firstMouse = true;
bool rightMousePressed = false;

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// lighting
glm::vec3 lightPos(5.0f, 5.0f, 5.0f);

// Intensidades da luz (ajustáveis em tempo real com teclado)
float ambientIntensity = 0.2f;   // Luz ambiente (base)
float diffuseIntensity = 0.8f;   // Luz difusa (principal)
float specularIntensity = 1.0f;  // Reflexos especulares (brilho)

// Sensibilidade do mouse (ajuste este valor para controlar a velocidade da câmera)
float mouseSensitivity = 0.1f;



void resetCam() {
    cameraPos   = glm::vec3(0.0f, 0.0f,  10.0f);
    cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    cameraUp    = glm::vec3(0.0f, 1.0f,  0.0f);
    yaw   = -90.0f;
    pitch = 0.0f;
    fov   = 45.0f;
}

void resetLighting() {
    ambientIntensity = 0.2f;
    diffuseIntensity = 0.8f;
    specularIntensity = 1.0f;
    lightPos = glm::vec3(5.0f, 5.0f, 5.0f);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    // Só move a câmera se o botão direito estiver pressionado
    if (!rightMousePressed) {
        // Atualiza a posição para evitar salto quando pressionar o botão
        lastX = xpos;
        lastY = ypos;
        return;
    }

    if (firstMouse) { // evitar salto inicial
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // invertido
    lastX = xpos;
    lastY = ypos;

    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;

    yaw   += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f)  pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            rightMousePressed = true;
            firstMouse = true; // Reset para evitar salto
        } else if (action == GLFW_RELEASE) {
            rightMousePressed = false;
        }
    }
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    // Zoom in/out com o scroll do mouse
    fov -= (float)yoffset * 2.0f;
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 90.0f)
        fov = 90.0f;
}

int main() {
    // Cria janela e inicializa OpenGL
    Application app(WIDTH, HEIGHT, "Star Wars Phong Lighting");
    if (!app.init()) return -1;

    // Cursor normal para poder clicar com botão direito
    glfwSetInputMode(app.getWindow(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    glfwSetCursorPosCallback(app.getWindow(), mouse_callback);
    glfwSetMouseButtonCallback(app.getWindow(), mouse_button_callback);
    glfwSetScrollCallback(app.getWindow(), scroll_callback);

    // Carrega shaders
    Shader shader("shaders/phong.vert", "shaders/phong.frag");
    shader.use();

    // Carrega texturas
    Texture tex1("assets/textures/Tie23.png");
    Texture tex2("assets/textures/Alpha.png");

    Texture tex3("assets/textures/star_wars.png");

    Texture tex4("assets/textures/DeathStar4.png");
    Texture tex5("assets/textures/DeathStar3.png");
    Texture tex6("assets/textures/xwing.png");

    Texture tex7("assets/textures/madeira.jpg");
    Texture tex8("assets/textures/star_wars3.png");
    Texture tex9("assets/textures/pedra-28.jpg");
    Texture tex10("assets/textures/folhas.jpg");

    shader.setInt("texture1", 0);
    shader.setInt("texture2", 1);

    // Inicializa e posiciona objetos em cena

    Sphere ob1 = Sphere(glm::vec3(0.0f, 0.0f, 0.0f));
    ob1.scale = glm::vec3(2.5f, 2.5f, 2.5f);

    XWing ob2 = XWing(glm::vec3(0.0f, 6.0f, 0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.3f, 0.3f, 0.3f), 0.0f);
    ob2.scale = glm::vec3(0.5f);

    XWing ob6 = XWing(glm::vec3(0.5f, 4.0f, 0.6f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.3f, 0.3f, 0.3f), 0.0f);
    ob6.scale = glm::vec3(0.5f);

    XWingClosed ob8 = XWingClosed(glm::vec3(3.5f, 2.0f, 0.6f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.3f, 0.3f, 0.3f), 0.0f);
    ob8.scale = glm::vec3(0.5f);

    TieFighter ob3(glm::vec3(2.0f, 0.0f, -2.5f));
    TieFighter ob4(glm::vec3(-2.0f, 1.0f, -4.0f));
    TieFighter ob5(glm::vec3(-3.0f, 0.0f, 0.0f));
    TieFighter ob7(glm::vec3(-5.0f, -0.2f, 0.0f));

    glm::vec3 scale = glm::vec3(0.9f);

    Cube cube(glm::vec3(-4.0f, -0.1f, 2.5f));
    cube.scale = scale;

    Sphere sphere(glm::vec3(-4.0f, -0.1f, -1.5f));
    sphere.scale = scale;

    Cylinder cylinder(glm::vec3(-4.0f, -0.1f, -2.5f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), 0.5f, 1.0f, 36, 90.0f);
    cylinder.scale = scale;

    Hexagon hexagon(glm::vec3(-4.0f, -0.1f, -4.5f),0.5f,1.0f, 90.0f);
    hexagon.rotation = glm::vec3(0.0f, 0.0f, 1.0f);
    hexagon.scale = scale;

    ob2.scale = scale;
    ob3.scale = scale;
    ob4.scale = scale;
    ob5.scale = scale;
    ob6.scale = scale;
    ob7.scale = scale;

    // Inicializa espaço sideral
    Skybox skybox;

    // Ativa depth test
    glEnable(GL_DEPTH_TEST);

    // Velocidades em unidades por segundo (independentes de FPS)
    const float cameraSpeedBase = 4.0f;
    const float lightSpeedBase = 6.0f;
    const float intensitySpeedBase = 0.8f;

    lastFrame = static_cast<float>(glfwGetTime());

    // Loop principal
    while (!glfwWindowShouldClose(app.getWindow())) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        float cameraSpeed = cameraSpeedBase * deltaTime;
        float lightSpeed = lightSpeedBase * deltaTime;
        float intensityStep = intensitySpeedBase * deltaTime;

        // Processa input
        if (glfwGetKey(app.getWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(app.getWindow(), true);

        // Controles da câmera
        if (glfwGetKey(app.getWindow(), GLFW_KEY_W) == GLFW_PRESS)
            cameraPos += cameraSpeed * cameraFront;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_S) == GLFW_PRESS)
            cameraPos -= cameraSpeed * cameraFront;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_A) == GLFW_PRESS)
            cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_D) == GLFW_PRESS)
            cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_E) == GLFW_PRESS) // sobe
            cameraPos += cameraSpeed * cameraUp;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_C) == GLFW_PRESS) // desce
            cameraPos -= cameraSpeed * cameraUp;

        // Reset da câmera
        if (glfwGetKey(app.getWindow(), GLFW_KEY_R) == GLFW_PRESS)
            resetCam();

        // Controles da luz
        if (glfwGetKey(app.getWindow(), GLFW_KEY_I) == GLFW_PRESS)
            lightPos.y += lightSpeed;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_K) == GLFW_PRESS)
            lightPos.y -= lightSpeed;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_J) == GLFW_PRESS)
            lightPos.x -= lightSpeed;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_L) == GLFW_PRESS)
            lightPos.x += lightSpeed;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_U) == GLFW_PRESS)
            lightPos.z += lightSpeed;
        if (glfwGetKey(app.getWindow(), GLFW_KEY_O) == GLFW_PRESS)
            lightPos.z -= lightSpeed;

        // Controles de intensidade da luz
        // Luz Ambiente (1 = diminui, 2 = aumenta)
        if (glfwGetKey(app.getWindow(), GLFW_KEY_1) == GLFW_PRESS) {
            ambientIntensity -= intensityStep;
            if (ambientIntensity < 0.0f) ambientIntensity = 0.0f;
        }
        if (glfwGetKey(app.getWindow(), GLFW_KEY_2) == GLFW_PRESS) {
            ambientIntensity += intensityStep;
            if (ambientIntensity > 1.0f) ambientIntensity = 1.0f;
        }

        // Luz Difusa (3 = diminui, 4 = aumenta)
        if (glfwGetKey(app.getWindow(), GLFW_KEY_3) == GLFW_PRESS) {
            diffuseIntensity -= intensityStep;
            if (diffuseIntensity < 0.0f) diffuseIntensity = 0.0f;
        }
        if (glfwGetKey(app.getWindow(), GLFW_KEY_4) == GLFW_PRESS) {
            diffuseIntensity += intensityStep;
            if (diffuseIntensity > 2.0f) diffuseIntensity = 2.0f;
        }

        // Luz Especular (5 = diminui, 6 = aumenta)
        if (glfwGetKey(app.getWindow(), GLFW_KEY_5) == GLFW_PRESS) {
            specularIntensity -= intensityStep;
            if (specularIntensity < 0.0f) specularIntensity = 0.0f;
        }
        if (glfwGetKey(app.getWindow(), GLFW_KEY_6) == GLFW_PRESS) {
            specularIntensity += intensityStep;
            if (specularIntensity > 3.0f) specularIntensity = 3.0f;
        }

        // Reset da iluminação
        if (glfwGetKey(app.getWindow(), GLFW_KEY_T) == GLFW_PRESS)
            resetLighting();

        // Limpa tela e depth buffer
        glClearColor(0.4f, 0.4f, 0.4f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        glm::mat4 model = glm::mat4(1.0f);
        float angle = 20.0f;
        model = glm::rotate(model, (angle * currentFrame) / 80.0f, glm::vec3(0.0f, 0.3f, 0.0f));
        shader.setMat4("model", model);

        // Atualiza aspecto da janela em tempo real (suporta redimensionamento)
        int fbWidth = WIDTH, fbHeight = HEIGHT;
        glfwGetFramebufferSize(app.getWindow(), &fbWidth, &fbHeight);
        float aspect = (fbHeight > 0) ? (static_cast<float>(fbWidth) / static_cast<float>(fbHeight)) : 1.0f;

        // Configura view e projection (usa fov dinâmico para zoom)
        glm::mat4 projection = glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);

        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

        // a skybox só precisa da rotação da câmera, não da posição
        glm::mat4 skyboxView = glm::mat4(glm::mat3(view));

        shader.setMat4("projection", projection);
        shader.setMat4("view", view);

        // Configura iluminação
        shader.setVec3("light.position", lightPos);
        shader.setVec3("viewPos", cameraPos);

        // Propriedades da luz (usando intensidades ajustáveis)
        shader.setVec3("light.ambient", ambientIntensity, ambientIntensity, ambientIntensity);
        shader.setVec3("light.diffuse", diffuseIntensity, diffuseIntensity, diffuseIntensity);
        shader.setVec3("light.specular", specularIntensity, specularIntensity, specularIntensity);

        // Propriedades do material
        shader.setVec3("material.specular", 0.5f, 0.5f, 0.5f);
        shader.setFloat("material.shininess", 32.0f);

        // Troca textura para estrela da morte
        tex4.bind(0);
        tex5.bind(1);

        ob1.draw(shader, model);


        // Troca textura para Tie-fighters (caças imperiais)
        tex1.bind(0);
        tex2.bind(1);

        model = glm::rotate(model, (angle * (float) glfwGetTime()) / 5, glm::vec3(1.5f, 4.2f, 0.1f));
        shader.setMat4("model", model);
        ob3.draw(shader, model);

        model = glm::rotate(model, (angle * (float) glfwGetTime()) / 40, glm::vec3(-0.5f, -0.2f, 1.45f));
        shader.setMat4("model", model);
        ob4.draw(shader, model);

        model = glm::mat4(1.0f);
        model = glm::rotate(model, (angle * (float) glfwGetTime()) / 30, glm::vec3(-0.1f, 0.5f, 0.0f));

        ob5.draw(shader, model);
        ob7.draw(shader, model);

        // Troca textura para X-Wings (caças rebeldes)
        tex4.bind(0);
        tex6.bind(1);

        model = glm::mat4(1.0f);
        model = glm::rotate(model, (angle * (float) glfwGetTime()) / 15, glm::vec3(-1.0f, 0.0f, -0.1f));

        ob8.draw(shader, model);

        model = glm::mat4(1.0f);
        model = glm::rotate(model, (angle * currentFrame) / 15.0f, glm::vec3(-1.0f, 1.0f, -0.1f));

        ob2.draw(shader, model);
        ob6.draw(shader, model);

        model = glm::mat4(1.0f);
        model = glm::rotate(model, (angle * (float) glfwGetTime()) / 30, glm::vec3(-0.1f, 0.5f, 0.0f));

         // Troca textura para outros objetos aleatórios
        tex10.bind(0);
        tex3.bind(1);
        cube.draw(shader, model);
        tex7.bind(0);
        tex8.bind(1);
        sphere.draw(shader, model);
        cylinder.draw(shader, model);
        tex9.bind(0);
        hexagon.draw(shader, model);

        // desenha a skybox
        skybox.draw(skyboxView, projection);

       // Swap buffers e eventos
        glfwSwapBuffers(app.getWindow());
        glfwPollEvents();
    }

    return 0;
}
