#include "../Headers/Dependencies.h"



class GeometryGenerator
{
public:
	
	
	MeshData GenerateSphere(unsigned int horizSubDiv, unsigned int vertSubDiv, float radius);
	MeshData GenerateGeosphere(float radius, unsigned int depth);
	MeshData GenerateLandscape(int seed, glm::vec4 rectangleCoord, float pointStep);
	MeshData GenerateBox(float size);
	MeshData GenerateTriangle();
	// float perlinNoiseForPoint(int seed, float x, float y);
	// XMVECTOR GeometryGenerator::GenerateRandomGradient(int seed, int x, int y);
	// float DotProdGrid(int seed, DirectX::FXMVECTOR samplePoint, DirectX::XMFLOAT2 gridPoint);
	glm::vec4 ChangeVertexColor(double colorPos);
private:
	void Subdivide(MeshData& meshData);
	Vertex MidPoint(const Vertex& v0, const Vertex& v1);
	
};

