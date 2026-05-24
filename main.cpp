#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Model.h"
#include "Shader.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
float cameraRadius = 8.0f;
float cameraYaw = -90.0f;
float cameraPitch = 20.0f;

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;
float sensitivity = 0.1f;

glm::vec3 lightPos = glm::vec3(3.0f, 5.0f, 4.0f);

glm::mat4 OX1_Pos = glm::mat4(1.0f);
glm::mat4 OX2_Pos = glm::mat4(1.0f);
glm::mat4 OX3_Pos = glm::mat4(1.0f);
glm::mat4 OX4_Pos = glm::mat4(1.0f);
glm::mat4 OX5_Pos = glm::mat4(1.0f);

float OX3_Line = 0.0f;
float OX4_Line = 0.0f;
float OX5_Line = 0.0f;
float detalTime = 0.005f;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float maxLimitX = 0.6f;
float maxLimitZ = 0.3f;
float minLimitZ = -0.5f;
float maxLimitY = 0.2f;
float minLimitY = -0.8f;

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = (xpos - lastX) * sensitivity;
    float yoffset = (lastY - ypos) * sensitivity;
    lastX = xpos;
    lastY = ypos;

    cameraYaw += xoffset;
    cameraPitch += yoffset;

    if (cameraPitch > 89.0f) cameraPitch = 89.0f;
    if (cameraPitch < -89.0f) cameraPitch = -89.0f;
}

void processInput(GLFWwindow* window, float deltaTime) {
    float cameraSpeed = 3.0f * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraRadius -= cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraRadius += cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraYaw -= cameraSpeed * 30.0f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraYaw += cameraSpeed * 30.0f;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        cameraPitch += cameraSpeed * 20.0f;
        if (cameraPitch > 89.0f) cameraPitch = 89.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        cameraPitch -= cameraSpeed * 20.0f;
        if (cameraPitch < -89.0f) cameraPitch = -89.0f;
    }

    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) {
        OX3_Line += detalTime;
        if (OX3_Line > maxLimitX) OX3_Line = maxLimitX;
        OX3_Pos = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, OX3_Line));
    }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
        OX3_Line -= detalTime;
        if (OX3_Line < -maxLimitX) OX3_Line = -maxLimitX;
        OX3_Pos = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, OX3_Line));
    }

    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS) {
        OX4_Line += detalTime;
        if (OX4_Line > maxLimitZ) OX4_Line = maxLimitZ;
        OX4_Pos = glm::translate(glm::mat4(1.0f), glm::vec3(OX4_Line, 0.0f, 0.0f));
    }
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
        OX4_Line -= detalTime;
        if (OX4_Line < minLimitZ) OX4_Line = minLimitZ;
        OX4_Pos = glm::translate(glm::mat4(1.0f), glm::vec3(OX4_Line, 0.0f, 0.0f));
    }

    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS) {
        OX5_Line += detalTime;
        if (OX5_Line > maxLimitY) OX5_Line = maxLimitY;
        OX5_Pos = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, OX5_Line, 0.0f));
    }
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) {
        OX5_Line -= detalTime;
        if (OX5_Line < minLimitY) OX5_Line = minLimitY;
        OX5_Pos = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, OX5_Line, 0.0f));
    }
}

void drawModel(Shader& shader, Model& model, glm::mat4& modelMat, glm::vec3& viewPos) {
    shader.setVec3("viewPos", viewPos);

    for (unsigned int i = 0; i < model.meshes.size(); i++) {
        glm::mat4 transform = glm::mat4(1.0f);

        switch (i) {
        case 0:
            transform = OX1_Pos * modelMat;
            break;
        case 1:
            transform = OX1_Pos * OX2_Pos * modelMat;
            break;
        case 2:
            transform = OX1_Pos * OX2_Pos * OX3_Pos * modelMat;
            break;
        case 3:
            transform = OX1_Pos * OX2_Pos * OX3_Pos * OX4_Pos * modelMat;
            break;
        case 4:
            transform = OX1_Pos * OX2_Pos * OX3_Pos * OX4_Pos * OX5_Pos * modelMat;
            break;
        default:
            transform = modelMat;
            break;
        }

        shader.setMat4("model", transform);

        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(transform)));
        shader.setMat3("normalMatrix", normalMatrix);

        model.meshes[i].Draw();
    }
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Lab7", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    Shader shader("vertex_shader.glsl", "fragment_shader.glsl");
    Model model("model.obj");

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
    glm::mat4 modelMat = glm::mat4(1.0f);
    modelMat = glm::scale(modelMat, glm::vec3(3.0f, 3.0f, 3.0f));

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, deltaTime);

        glm::vec3 cameraPos;
        cameraPos.x = cameraTarget.x + cameraRadius * cos(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
        cameraPos.y = cameraTarget.y + cameraRadius * sin(glm::radians(cameraPitch));
        cameraPos.z = cameraTarget.z + cameraRadius * sin(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));

        glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraTarget, cameraUp);

        glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        shader.setVec3("viewPos", cameraPos);
        shader.setVec3("lightPos", lightPos);

        shader.setVec3("light.ambient", 0.2f, 0.2f, 0.2f);
        shader.setVec3("light.diffuse", 0.8f, 0.8f, 0.8f);
        shader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);

        shader.setVec3("material.ambient", 0.2f, 0.2f, 0.2f);
        shader.setVec3("material.diffuse", 0.7f, 0.7f, 0.7f);
        shader.setVec3("material.specular", 0.9f, 0.9f, 0.9f);
        shader.setFloat("material.shininess", 64.0f);

        drawModel(shader, model, modelMat, cameraPos);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}