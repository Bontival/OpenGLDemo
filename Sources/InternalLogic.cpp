#include "../Headers/InternalLogic.h"


InternalLogic::InternalLogic()
{
    
}

InternalLogic::~InternalLogic()
{
    
}

void InternalLogic::IncrementWithinBoundingBox(float timeStamp)
{
    std::string colisionList[] = {"sphere1", "sphere2"};
    for (auto t : colisionList)
    {
        glm::vec3& pos = gameObjectsList[t].Pos;
        if(pos.x >= BoundingWallCoord)
            gameObjectsList[t].Direction = glm::normalize(glm::reflect(gameObjectsList[t].Direction, glm::vec3(-1.f,0.f,0.f)));
        if(pos.x <= -BoundingWallCoord)
            gameObjectsList[t].Direction = glm::normalize(glm::reflect(gameObjectsList[t].Direction, glm::vec3(1.f,0.f,0.f)));
        if(pos.y >= BoundingWallCoord)
            gameObjectsList[t].Direction = glm::normalize(glm::reflect(gameObjectsList[t].Direction, glm::vec3(0.f,-1.f,0.f)));
        if(pos.y <= -BoundingWallCoord)
            gameObjectsList[t].Direction = glm::normalize(glm::reflect(gameObjectsList[t].Direction, glm::vec3(0.f,1.f,0.f)));
        if(pos.z >= BoundingWallCoord)
            gameObjectsList[t].Direction = glm::normalize(glm::reflect(gameObjectsList[t].Direction, glm::vec3(0.f,0.f,-1.f)));
        if(pos.z <= -BoundingWallCoord)
            gameObjectsList[t].Direction = glm::normalize(glm::reflect(gameObjectsList[t].Direction, glm::vec3(0.f,0.f,1.f)));

        gameObjectsList[t].Pos += gameObjectsList[t].Velocity * timeStamp * gameObjectsList[t].Direction;
    }
    if(glm::distance(gameObjectsList["sphere1"].Pos, gameObjectsList["sphere2"].Pos) <= gameObjectsList["sphere1"].BoundingRadius + gameObjectsList["sphere2"].BoundingRadius)
    {
        glm::vec3 dirVec = glm::normalize(gameObjectsList["sphere1"].Pos - gameObjectsList["sphere2"].Pos);
        gameObjectsList["sphere1"].Direction = glm::normalize(glm::reflect(gameObjectsList["sphere1"].Direction, dirVec));
        gameObjectsList["sphere2"].Direction = glm::normalize(glm::reflect(gameObjectsList["sphere2"].Direction, -dirVec));
    }
}