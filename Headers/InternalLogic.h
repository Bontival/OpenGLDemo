#include "../Headers/Dependencies.h"
#include <cstdlib>
struct GameObject {
    uint VAO;
    uint Shader;
    glm::vec3 Pos;
    MeshData* Mesh;
    glm::mat3 NormalMatrix;
    float BoundingRadius;
    glm::vec3 Direction;
    float Velocity = 10.f;

    glm::mat4 Model = glm::mat4(1.0f);
    // bool active = true;
    GameObject()
    {

    }
    GameObject( uint vao,
                uint shader,
                glm::vec3 pos,
                MeshData* mesh)
    {
        VAO = vao;
        Shader = shader;
        Pos = pos;
        Mesh = mesh;
        NormalMatrix = glm::transpose(glm::inverse(Model));
        Direction = glm::normalize(glm::vec3(float(rand()),float(rand()),float(rand())));
    }
    void Update(float dt) {
    }

    void Draw(uint shader) {
        glUniformMatrix4fv(glGetUniformLocation(shader, "model"), 1, GL_FALSE, glm::value_ptr(Model));
        // mesh->Draw();
    }
};

class InternalLogic
{
public:
    std::unordered_map<std::string, GameObject> gameObjectsList;
    float BoundingWallCoord = 10.f;
    InternalLogic();
    ~InternalLogic();
    void IncrementWithinBoundingBox(float timeStamp);
};