#include "../Headers/Renderer.h"
#include "../Headers/Tables.h"

bool Renderer::firstMouse = true;
float Renderer::yaw;
float Renderer::fov;
float Renderer::pitch;
float Renderer::lastX;
float Renderer::lastY;

bool Renderer::isPressed;

glm::vec3 Renderer::cameraFront;
glm::vec3 Renderer::cameraPos;

Renderer::Renderer(GLFWwindow* winInstance)
{
    windowInstance = winInstance;
    glfwGetWindowSize(windowInstance, &SCR_WIDTH, &SCR_HEIGHT);

    lastX = SCR_WIDTH/ 2.f;
    lastY = SCR_HEIGHT/ 2.f;
    firstMouse = true;
    yaw = 90.0f;
    fov = 90.0f;
    pitch = 0.0f;
    cameraFront = glm::vec3(0.0f, 0.0f, 1.0f);
    cameraPos = glm::vec3(0.0f, 0.0f, 5.f);
    isPressed = false;
    // glfwSetMouseButtonCallback(windowInstance, MouseButtonCallback);
    glfwSetCursorPosCallback(windowInstance, MouseCallback);
    // glfwGetMouseButton
    // glfwSetInputMode(windowInstance, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glEnable(GL_DEPTH_TEST);
}

Renderer::~Renderer()
{
    // glDeleteVertexArrays(1, &VAO);
    // glDeleteBuffers(1, &VBO);
    // glDeleteBuffers(1, &EBO);
    // glDeleteProgram(shaderProgram[0]);
}

bool Renderer::BuildShaders()
{
    std::string vertShaderSource = OpenShaderFile(vertexShaderPath);
    const char *vertShaderSourceCStr = vertShaderSource.c_str();
    std::string fragmentShaderSource = OpenShaderFile(fragmentShaderPath);
    const char *fragmentShaderSourceCStr = fragmentShaderSource.c_str();
    
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertShaderSourceCStr, NULL);
    glCompileShader(vertexShader);
    // check for shader compile errors
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
        return false;
    }
    // fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSourceCStr, NULL);
    glCompileShader(fragmentShader);
    // check for shader compile errors
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
        return false;
    }
    // link shaders
    uint shaderId = glCreateProgram();
    std::string shaderNames[] = {"basicShader"};
    for(auto shaderName : shaderNames)
    {
        shaderPrograms[shaderName] = shaderId;
        glCreateProgram();
        if (shaderPrograms[shaderName] == 0) {
            std::cerr << "Failed to create program\n";
            return false;
        }
        glAttachShader(shaderPrograms[shaderName], vertexShader);
        glAttachShader(shaderPrograms[shaderName], fragmentShader);
        glLinkProgram(shaderPrograms[shaderName]);
        // check for linking errors
        glGetProgramiv(shaderPrograms[shaderName], GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shaderPrograms[shaderName], 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
            return false;
        }
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return true;
}

void Renderer::BuildGeometry()
{
    // allMesh.Vertices;
    GeometryGenerator geoGen;
    MeshData shape = geoGen.GenerateSphere(100,100,2.f);
    allMesh.push_back(shape);
    shape = geoGen.GenerateBox(4.f);    
    allMesh.push_back(shape);
    
    for(auto mesh : allMesh)
    {
        // std::cout << std::endl;
        std::cout << "Vertices: " << mesh.Vertices.size() << std::endl;
        std::cout << "Indices: " << mesh.Indices.size() << std::endl;
    }
}

void Renderer::BuildBuffers()
{
    VAOs.resize(allMesh.size());
    VBOs.resize(allMesh.size());
    EBOs.resize(allMesh.size());

    glGenVertexArrays(allMesh.size(), VAOs.data());
    glGenBuffers(allMesh.size(), VBOs.data());
    glGenBuffers(allMesh.size(), EBOs.data());
    for(uint i = 0; i < allMesh.size(); i++)
    {
        glBindVertexArray(VAOs[i]);
        
        glBindBuffer(GL_ARRAY_BUFFER, VBOs[i]);
        glBufferData(GL_ARRAY_BUFFER, allMesh[i].GetVertices().size() * sizeof(float), allMesh[i].GetVertices().data(), GL_STATIC_DRAW);

        uint numElements = allMesh[i].Vertices.data()->numElements();
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, numElements * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, numElements * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, numElements * sizeof(float), (void*)((3 + 4) * sizeof(float)));
        glEnableVertexAttribArray(2);
        if (allMesh[i].EBOrender)
        {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBOs[i]);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, allMesh[i].Indices.size() * sizeof(unsigned int), allMesh[i].Indices.data(), GL_STATIC_DRAW);
            glBindVertexArray(0);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        }
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
    // glEnable(GL_CULL_FACE);
    // glFrontFace(GL_CW);
    // glCullFace(GL_BACK);
}

void Renderer::BuildGameObjects()
{
    internalLogic.gameObjectsList["sphere1"] = GameObject(VAOs[0], shaderPrograms["basicShader"], glm::vec3(0.f,0.f,0.f), &allMesh[0]);
    internalLogic.gameObjectsList["sphere2"] = GameObject(VAOs[0], shaderPrograms["basicShader"], glm::vec3(0.f,8.f,0.f), &allMesh[0]);
    internalLogic.gameObjectsList["box"] = GameObject(VAOs[1], shaderPrograms["basicShader"], glm::vec3(22.f,22.f,16.f), &allMesh[1]);
    internalLogic.gameObjectsList["sphere1"].BoundingRadius = 2.f;
    internalLogic.gameObjectsList["sphere2"].BoundingRadius = 2.f;
    internalLogic.gameObjectsList["box"].BoundingRadius = 2.f;
}

void Renderer::RenderLoop()
{
    
    while (!glfwWindowShouldClose(windowInstance))
    {
        globalTimer.Tick();
        ShowFrameRate();
        ProcessInput();
        
        if (glfwGetKey(windowInstance, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(windowInstance, true);

        glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glfwGetWindowSize(windowInstance, &SCR_WIDTH, &SCR_HEIGHT);
        internalLogic.IncrementWithinBoundingBox(globalTimer.DeltaTime());
        for(auto object : internalLogic.gameObjectsList)
        {
            uint &shader = object.second.Shader;
            glUseProgram(shader);

            glm::mat4 projection = glm::perspectiveLH_ZO(glm::radians(90.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
            glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
            unsigned int projectionLoc = glGetUniformLocation(shader, "projection");
            unsigned int viewLoc  = glGetUniformLocation(shader, "view");
            glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
            glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

            glm::mat4 model = object.second.Model;
            model = glm::translate(model, object.second.Pos);
            glm::mat3 normalMatrix = object.second.NormalMatrix;
            unsigned int modelLoc = glGetUniformLocation(shader, "model");
            unsigned int normalMatrixLoc  = glGetUniformLocation(shader, "normalMatrix");
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
            glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

            glm::vec3 lightSource = glm::vec3(22.f,22.f,16.f);
            glm::vec3 lightColor = glm::vec3(1.f, 1.f, 1.f);
            unsigned int lightSourceLoc = glGetUniformLocation(shader, "lightSource");
            unsigned int cameraPosLoc = glGetUniformLocation(shader, "cameraPos");
            unsigned int lightColorLoc = glGetUniformLocation(shader, "lightColor");
            glUniform3fv(lightSourceLoc, 1, glm::value_ptr(lightSource));
            glUniform3fv(cameraPosLoc, 1, glm::value_ptr(cameraPos));
            glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));

            glBindVertexArray(object.second.VAO);
            if (object.second.Mesh->EBOrender)
            {
                uint size = object.second.Mesh->Indices.size();
                glDrawElements(GL_TRIANGLES, size, GL_UNSIGNED_INT, 0);
            }
            else
            {
                uint size = object.second.Mesh->Vertices.size();
                glDrawArrays(GL_TRIANGLES, 0, size);
            }
            glBindVertexArray(object.second.VAO);
        }

        GLenum err;
        while ((err = glGetError()) != GL_NO_ERROR)
        {
            std::cout << "OpenGL error: " << err << std::endl;
        }
        
        glfwSwapBuffers(windowInstance);
        glfwPollEvents();
    }
}

std::string Renderer::OpenShaderFile(const char *shaderPath)
{
    std::ifstream file(shaderPath);
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string shaderSourceStr = buffer.str();
    shaderSourceStr += "\n";
    return shaderSourceStr;
}

void Renderer::ProcessInput()
{
    if (glfwGetKey(windowInstance, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(windowInstance, true);
    // std::cout << timer.DeltaTime() << std::endl;
    float cameraSpeed = 2.5f * globalTimer.DeltaTime();
    if (glfwGetKey(windowInstance, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(windowInstance, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(windowInstance, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(windowInstance, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    // if (glfwGetKey(windowInstance, GLFW_KEY_Q) == GLFW_PRESS)
    //     cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    // if (glfwGetKey(windowInstance, GLFW_KEY_E) == GLFW_PRESS)
    //     cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(windowInstance, GLFW_KEY_SPACE) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraUp;
    if (glfwGetKey(windowInstance, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraUp;
}

void Renderer::ShowFrameRate()
{
    static unsigned int frameCount = 0;
    static unsigned int timeCycle = 0;
    unsigned int timeElapsed = (unsigned int)globalTimer.TotalTime();
    frameCount++;
    if (timeElapsed - timeCycle)
    {
        std::cout << frameCount << std::endl;
        frameCount = 0;
    }
    timeCycle = timeElapsed;
}

void Renderer::MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
    float xpos = static_cast<float>(xPos);
    float ypos = static_cast<float>(yPos);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    float dx = xpos - lastX;
    float dy = ypos - lastY;

    lastX = xpos;
    lastY = ypos;

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) != GLFW_PRESS)
        return;

    float sensitivity = 0.1f; // change this value to your liking
    dx *= sensitivity;
    dy *= sensitivity;

    // yaw -= dx;
    yaw = glm::mod(yaw - dx, 360.0f );
    pitch += dy;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;
    
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
    
    // std::cout << lastX << " " << lastY << " " << pitch << " " << yaw << " " << dx << " " << dy << std::endl;
}