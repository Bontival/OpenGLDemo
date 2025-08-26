#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#define GLM_SWIZZLE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <unordered_map>
#include <chrono>
// #include <glm/gtx/vector_angle.hpp>
#include <cmath>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <iostream>
#include <fstream>

struct Vertex
{
	glm::vec3 Pos;
	glm::vec4 Color;
	glm::vec3 Normal;
	uint32_t numElements()
	{
		return Pos.length() + Color.length() + Normal.length();
	}
};

struct MeshData
	{
		uint VAO;
		bool EBOrender = true;
		std::vector<Vertex> Vertices;
		std::vector<uint32_t> Indices;
		std::vector<float>& GetVertices()
		{
			if (mVertices.empty())
			{
				uint32_t vertexSize = Vertices.data()->numElements();
				uint32_t vecSize = Vertices.size() * vertexSize;
				mVertices.resize(vecSize);
				for (size_t i = 0; i < Vertices.size(); ++i)
				{
					mVertices[i * vertexSize    ] = Vertices[i].Pos.x;
					mVertices[i * vertexSize + 1] = Vertices[i].Pos.y;
					mVertices[i * vertexSize + 2] = Vertices[i].Pos.z;
					mVertices[i * vertexSize + 3] = Vertices[i].Color.x;
					mVertices[i * vertexSize + 4] = Vertices[i].Color.y;
					mVertices[i * vertexSize + 5] = Vertices[i].Color.z;
					mVertices[i * vertexSize + 6] = Vertices[i].Color.w;
					mVertices[i * vertexSize + 7] = Vertices[i].Normal.x;
					mVertices[i * vertexSize + 8] = Vertices[i].Normal.y;
					mVertices[i * vertexSize + 9] = Vertices[i].Normal.z;
				}
			}

			return mVertices;
		}
		std::vector<uint16_t>& GetIndices16()
		{
			if (mIndices16.empty())
			{
				mIndices16.resize(Indices.size());
				for (size_t i = 0; i < Indices.size(); ++i)
					mIndices16[i] = static_cast<uint16_t>(Indices[i]);
			}

			return mIndices16;
		}
        void DrawArgs()
        {
            
        }

	private:
		std::vector<uint16_t> mIndices16;
		std::vector<float> mVertices;
	};

   