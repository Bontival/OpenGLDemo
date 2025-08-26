#include "../Headers/Dependencies.h"
#include "../Headers/GeometryGenerator.h"
#include "../Headers/gTimer.h"
#include "../Headers/InternalLogic.h"

class Renderer
{
public:
    Renderer();
    Renderer(GLFWwindow* winInstance);
    ~Renderer();
    bool BuildShaders();
    void BuildGeometry();
    void BuildGameObjects();
    void BuildBuffers();
    
    void RenderLoop();
    std::string OpenShaderFile(const char *shaderPath);
    void ProcessInput();
    void ShowFrameRate();
    void SetUniforms(GameObject &object);
    static void MouseCallback(GLFWwindow* window, double xPos, double yPos);
    static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
   
private:
    gTimer globalTimer;

    static glm::vec3 cameraPos;
    static glm::vec3 cameraFront;
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    std::unordered_map<std::string, std::unique_ptr<MeshData>> geometries;
    std::vector<MeshData> allMesh;
    // std::unordered_map<std::string, GameObject> gameObjectsList;
    InternalLogic internalLogic;
    
    static bool firstMouse;
    static float yaw;
    static float fov;
    static float pitch;
    static float lastX;
    static float lastY;

    static bool isPressed;

    int SCR_WIDTH = 800;
    int SCR_HEIGHT = 600;
    // unsigned int *indices;
    // float *vertices;
    unsigned int indicesSize;
    unsigned int verticesSize;
    std::vector<uint> VBOs, VAOs, EBOs;

    // unsigned int VBO, VAO;
    // unsigned int EBO;
    GLFWwindow* windowInstance;
    std::unordered_map<std::string, uint> shaderPrograms;
    
    const char *vertexShaderPath = "../Shaders/GenericVertexShader.vert.glsl";
    const char *fragmentShaderPath = "../Shaders/GenericFragmentShader.frag.glsl";
};