#include "../Headers/GeometryGenerator.h"

MeshData GeometryGenerator::GenerateSphere(uint32_t horizSubDiv, uint32_t vertSubDiv, float radius)
{
	if (horizSubDiv < 1) horizSubDiv = 1;
	if (vertSubDiv < 3) vertSubDiv = 3;
	std::vector<Vertex> vertices;
	glm::vec4 currColor = ChangeVertexColor(0.f);
	vertices.push_back({ glm::vec3(0.f, radius, 0.f), currColor,glm::vec3(0.f, 1.f, 0.f) });
	float x_yAngleIncrement = M_PI / (float)(horizSubDiv + 1);
	float x_zAngleIncrement = 2 * M_PI / (float)vertSubDiv;
	for (uint32_t p = 1; p < horizSubDiv + 1; p++)
	{
		/*double colorPos = (double)p / (double)(horizSubDiv + 1);
		currColor = ChangeVertexColor(colorPos);*/
		float x_yAnlge = M_PI_2 + (float)p * x_yAngleIncrement;
		//float z_xyAnlge = f_PI_DIV_2 - p * z_xyAngleIncrement;
		for (uint32_t m = 1; m < vertSubDiv + 1; m++)
		{
			// double colorPos = (double)m / (double)vertSubDiv;
			double colorPos = (double)p / (double)horizSubDiv;
			currColor = ChangeVertexColor(colorPos);
			float x_zAngle = (float)m * x_zAngleIncrement;
			glm::vec3 vecPos = glm::vec3(
					radius * cos(x_zAngle) * cos(x_yAnlge),
					radius * sin(x_yAnlge),
					radius * sin(x_zAngle) * cos(x_yAnlge));
			glm::vec3 vecNorm = glm::normalize(vecPos);
			vertices.push_back({
				vecPos,
				currColor,
				vecNorm
				});
		}
	}
	vertices.push_back({glm::vec3(0.f, -radius, 0.f), ChangeVertexColor(1.f), glm::vec3(0.f, -1.f, 0.f)});

	std::vector<std::uint32_t> indices;
	for (uint32_t m = 1; m < vertSubDiv + 1; m++)
	{
		indices.push_back(m);
		indices.push_back(0);
		indices.push_back((m % vertSubDiv) + 1);
		// std::cout << m << " " << 0 << " " << (m % vertSubDiv) + 1 << std::endl;
	}
	for (uint32_t p = 0; p < horizSubDiv - 1; p++)
	{
		uint32_t currSubDiv1 = p * vertSubDiv;
		uint32_t currSubDiv2 = (p + 1) * vertSubDiv;
		for (uint32_t m = 1; m < vertSubDiv + 1; m++)
		{
			indices.push_back(currSubDiv2 + m);
			indices.push_back(currSubDiv1 + m);
			indices.push_back(m % vertSubDiv + 1 + currSubDiv1);
			// std::cout << currSubDiv2 + m << " " << currSubDiv1 + m << " " << m % vertSubDiv + 1 + currSubDiv1 << std::endl;
			indices.push_back(currSubDiv2 + m);
			indices.push_back(m % vertSubDiv + 1 + currSubDiv1);
			indices.push_back(m % vertSubDiv + 1 + currSubDiv2);
			// std::cout << currSubDiv2 + m << " " << m % vertSubDiv + 1 + currSubDiv1 << " " << m % vertSubDiv + 1 + currSubDiv2 << std::endl;
		}
	}
	uint32_t lastVertInd = vertices.size() - 1;
	for (uint32_t m = 1; m < vertSubDiv; m++)
	{
		indices.push_back(lastVertInd);
		indices.push_back(lastVertInd - m - 1);
		indices.push_back(lastVertInd - m);
		
	}
	indices.push_back(lastVertInd);
	indices.push_back(lastVertInd - 1);
	indices.push_back(lastVertInd - vertSubDiv);
	MeshData sphere;
	sphere.Vertices = vertices;
	sphere.Indices = indices;

	return sphere;
}
MeshData GeometryGenerator::GenerateTriangle()
{
	MeshData tri;
	std::vector<Vertex> vertices(3);
	float vertArr[] = {
		-3.f, -1.f, 3.f,
		0.f, 4.f, 3.f,
		3.f, -1.f, 3.f
	};
	for (uint32_t i = 0; i < 3; i++)
	{
		vertices[i].Pos.x = vertArr[i * 3 + 0];
		vertices[i].Pos.y = vertArr[i * 3 + 1];
		vertices[i].Pos.z = vertArr[i * 3 + 2];
		vertices[i].Color = glm::vec4(1.f,1.f,1.f,1.f);
	}
	// vertices.push_back(Vertex)
	tri.Vertices = vertices;
	tri.Indices = {0,1,2,
					0, 2,1};
	return tri;
}

MeshData GeometryGenerator::GenerateBox(float size)
{
	float d = size/2.f;
	float verticesArr[] = {
        -d, -d, -d,  0.0f,  0.0f, -1.0f,
         d, -d, -d,  0.0f,  0.0f, -1.0f,
         d,  d, -d,  0.0f,  0.0f, -1.0f,
         d,  d, -d,  0.0f,  0.0f, -1.0f,
        -d,  d, -d,  0.0f,  0.0f, -1.0f,
        -d, -d, -d,  0.0f,  0.0f, -1.0f,

        -d, -d,  d,  0.0f,  0.0f,  1.0f,
         d, -d,  d,  0.0f,  0.0f,  1.0f,
         d,  d,  d,  0.0f,  0.0f,  1.0f,
         d,  d,  d,  0.0f,  0.0f,  1.0f,
        -d,  d,  d,  0.0f,  0.0f,  1.0f,
        -d, -d,  d,  0.0f,  0.0f,  1.0f,

        -d,  d,  d, -1.0f,  0.0f,  0.0f,
        -d,  d, -d, -1.0f,  0.0f,  0.0f,
        -d, -d, -d, -1.0f,  0.0f,  0.0f,
        -d, -d, -d, -1.0f,  0.0f,  0.0f,
        -d, -d,  d, -1.0f,  0.0f,  0.0f,
        -d,  d,  d, -1.0f,  0.0f,  0.0f,

         d,  d,  d,  1.0f,  0.0f,  0.0f,
         d,  d, -d,  1.0f,  0.0f,  0.0f,
         d, -d, -d,  1.0f,  0.0f,  0.0f,
         d, -d, -d,  1.0f,  0.0f,  0.0f,
         d, -d,  d,  1.0f,  0.0f,  0.0f,
         d,  d,  d,  1.0f,  0.0f,  0.0f,

        -d, -d, -d,  0.0f, -1.0f,  0.0f,
         d, -d, -d,  0.0f, -1.0f,  0.0f,
         d, -d,  d,  0.0f, -1.0f,  0.0f,
         d, -d,  d,  0.0f, -1.0f,  0.0f,
        -d, -d,  d,  0.0f, -1.0f,  0.0f,
        -d, -d, -d,  0.0f, -1.0f,  0.0f,

        -d,  d, -d,  0.0f,  1.0f,  0.0f,
         d,  d, -d,  0.0f,  1.0f,  0.0f,
         d,  d,  d,  0.0f,  1.0f,  0.0f,
         d,  d,  d,  0.0f,  1.0f,  0.0f,
        -d,  d,  d,  0.0f,  1.0f,  0.0f,
        -d,  d, -d,  0.0f,  1.0f,  0.0f
    };
	std::vector<Vertex> vertices(216/6);
	for (uint32_t i = 0; i < 216/6; i++)
	{
		vertices[i].Pos.x = verticesArr[i * 6 + 0];
		vertices[i].Pos.y = verticesArr[i * 6 + 1];
		vertices[i].Pos.z = verticesArr[i * 6 + 2];
		vertices[i].Normal.x = verticesArr[i * 6 + 3];
		vertices[i].Normal.y = verticesArr[i * 6 + 4];
		vertices[i].Normal.z = verticesArr[i * 6 + 5];
		vertices[i].Color = glm::vec4(0.3,0.6,0.5,1.f);
	}
	
	MeshData cube;
	
	cube.Vertices = vertices;
	cube.EBOrender = false;
	return cube;
}

MeshData GeometryGenerator::GenerateGeosphere(float radius, uint32_t depth)
{
	std::vector<Vertex> vertices;
	float currColor = 0.f;
	vertices.push_back({ glm::vec3(0.f, 1.f, 0.f), ChangeVertexColor(currColor) });
	
	for (uint32_t t = 0; t < 5; t++)
	{
		float x_yAnlge = M_PI_2 + 0.35238889f * M_PI;
		float x_zAngle = t * M_2_PI / 5.f;
		currColor = (float)(t + 1) / 5.f;
		vertices.push_back({ glm::vec3(
			radius * cos(x_zAngle) * cos(x_yAnlge),
			radius * sin(x_yAnlge),
			radius * sin(x_zAngle) * cos(x_yAnlge)),
			ChangeVertexColor(currColor)
			});
	}
	for (uint32_t t = 0; t < 5; t++)
	{
		currColor = (float)(t + 1) / 5.f;
		float x_yAnlge = 1.5 * M_PI - 0.35238889f * M_PI;
		float x_zAngle = t * M_2_PI / 5.f + M_2_PI/10;
		vertices.push_back({ glm::vec3(
			radius * cos(x_zAngle) * cos(x_yAnlge),
			radius * sin(x_yAnlge),
			radius * sin(x_zAngle) * cos(x_yAnlge)),
			ChangeVertexColor(currColor)
			});
	}
	vertices.push_back({ glm::vec3(0.f, -1.f, 0.f), ChangeVertexColor(1.f) });

	uint32_t vertSubDiv = 5;
	uint32_t horizSubDiv = 2;
	std::vector<std::uint32_t> icosahedronInd;
	for (uint32_t m = 1; m < vertSubDiv + 1; m++)
	{
		icosahedronInd.push_back(m);
		icosahedronInd.push_back(0);
		icosahedronInd.push_back((m % vertSubDiv) + 1);
	}

	for (uint32_t p = 0; p < horizSubDiv - 1; p++)
	{
		uint32_t currSubDiv1 = p * vertSubDiv;
		uint32_t currSubDiv2 = (p + 1) * vertSubDiv;
		for (uint32_t m = 1; m < vertSubDiv + 1; m++)
		{
			icosahedronInd.push_back(currSubDiv2 + m);
			icosahedronInd.push_back(currSubDiv1 + m);
			icosahedronInd.push_back(m % vertSubDiv + 1 + currSubDiv1);

			icosahedronInd.push_back(currSubDiv2 + m);
			icosahedronInd.push_back(m % vertSubDiv + 1 + currSubDiv1);
			icosahedronInd.push_back(m % vertSubDiv + 1 + currSubDiv2);
		}
	}
	uint32_t lastVertInd = vertices.size() - 1;
	for (uint32_t m = 1; m < vertSubDiv; m++)
	{
		icosahedronInd.push_back(lastVertInd - m - 1);
		icosahedronInd.push_back(lastVertInd - m);
		icosahedronInd.push_back(lastVertInd);

	}
	icosahedronInd.push_back(lastVertInd);
	icosahedronInd.push_back(lastVertInd - 1);
	icosahedronInd.push_back(lastVertInd - vertSubDiv);

	MeshData geoSphere;
	geoSphere.Vertices = vertices;
	geoSphere.Indices = icosahedronInd;

	for (uint32_t t = 0; t < depth; t++)
		Subdivide(geoSphere);

	for (uint32_t t = 0; t < geoSphere.Vertices.size(); t++)
	{
		// glm::vec3 vertexNormal = glm::normalize(geoSphere.Vertices[t].Pos);
		// glm::vec3 vertexProj = radius * vertexNormal;
		geoSphere.Vertices[t].Pos = radius * glm::normalize(geoSphere.Vertices[t].Pos);
		glm::vec2 vertexProj = glm::normalize(glm::vec2(geoSphere.Vertices[t].Pos.x, geoSphere.Vertices[t].Pos.z));
		float angle = glm::dot(glm::vec2(1.f, 0.f), vertexProj);
    	angle = glm::acos(angle);
		if (geoSphere.Vertices[t].Pos.z < 0.f)
			angle = M_PI + M_PI-angle;
		currColor = angle / M_2_PI;
		geoSphere.Vertices[t].Color = ChangeVertexColor(currColor);
	}
	return geoSphere;
}

// float interpolate(float a0, float a1, float weight)
// {
// 	return (a1 - a0) * (3.f - weight * 2.f) * weight * weight + a0;
// }

// GeometryGenerator::MeshData GeometryGenerator::GenerateLandscape
// (int seed, glm::vec4 rectangleCoord, float pointStep)
// {
// 	std::vector<Vertex> vertices;
// 	uint32_t rows = 0;
// 	uint32_t cols = 0;
// 	//std::ofstream out("txt.csv");
// 	//string log;
// 	for (float y_iter = rectangleCoord.y; y_iter > rectangleCoord.w; y_iter -= pointStep)
// 	{
// 		for (float x_iter = rectangleCoord.x; x_iter < rectangleCoord.z; x_iter += pointStep)
// 		{
// 			float perlinVal = 0.f;
// 			float perlinAmp = 1.f;
// 			float perlinFreq = 1.f;
// 			for (int t = 0; t < 12; t++)
// 			{
// 				float scale = perlinFreq / 256;
// 				perlinVal += perlinNoiseForPoint(seed, x_iter * scale, y_iter * scale) * perlinAmp;
// 				perlinAmp /= 2.f;
// 				perlinFreq *= 2.f;
// 			}
// 			glm::vec4 color = ChangeVertexColor(abs(perlinVal));
// 			/*if (x_iter >= 0 && x_iter <= 2)
// 				color = glm::vec4(1.f, 1.f, 1.f, 1.f);
// 			if (y_iter >= 0 && y_iter <= 2)
// 				color = glm::vec4(0.f, 0.f, 0.f, 1.f);*/
// 			vertices.push_back({ glm::vec3(x_iter, 100.f * perlinVal, y_iter), color });
// 			//std::stringstream ss;
// 			//out << perlinVal;
// 			//if (x_iter + pointStep < rectangleCoord.z)
// 			//	out << ";";
// 			//ss << perlinVal << endl;
// 			//OutputDebugString(ss.str().c_str());
// 			if (!rows)
// 				cols++;
// 		}
// 		//out << endl;
// 		rows++;
// 	}
// 	//out.close();
// 	std::vector<uint32_t> indices;
// 	for (int y_iter = 0; y_iter < rows - 1; y_iter++)
// 	{
// 		int layer0 = y_iter * cols;
// 		int layer1 = (y_iter + 1) * cols;
// 		for (int x_iter = 0; x_iter < cols - 1; x_iter++)
// 		{
// 			indices.push_back(layer0 + x_iter);
// 			indices.push_back(layer0 + x_iter + 1);
// 			indices.push_back(layer1 + x_iter);

// 			indices.push_back(layer0 + x_iter + 1);
// 			indices.push_back(layer1 + x_iter + 1);
// 			indices.push_back(layer1 + x_iter);
// 		}
// 	}
// 	MeshData landscape;
// 	landscape.Vertices = vertices;
// 	landscape.Indices = indices;
// 	return landscape;
// }

Vertex GeometryGenerator::MidPoint(const Vertex& v0, const Vertex& v1)
{
	glm::vec3 pos0 = glm::vec3(v0.Pos);
	glm::vec3 pos1 = glm::vec3(v1.Pos);

	// XMVECTOR pos0 = XMLoadFloat3(&v0.Pos);
	// XMVECTOR pos1 = XMLoadFloat3(&v1.Pos);

	glm::vec3 midP = 0.5f * (pos0 + pos1);
	Vertex mid;
	mid.Pos = midP;
	mid.Color = v0.Color;
	
	return mid;
}

void GeometryGenerator::Subdivide(MeshData& meshData)
{
	MeshData inputCopy = meshData;
	meshData.Vertices.resize(0);
	meshData.Indices.resize(0);
	uint32_t numOfTriangles = inputCopy.Indices.size() / 3;

	for (size_t i = 0; i < numOfTriangles; i++)
	{
		Vertex v0 = inputCopy.Vertices[inputCopy.Indices[i * 3 + 0]];
		Vertex v1 = inputCopy.Vertices[inputCopy.Indices[i * 3 + 1]];
		Vertex v2 = inputCopy.Vertices[inputCopy.Indices[i * 3 + 2]];

		Vertex m0 = MidPoint(v0, v1);
		Vertex m1 = MidPoint(v1, v2);
		Vertex m2 = MidPoint(v0, v2);

		meshData.Vertices.push_back(v0); // 0
		meshData.Vertices.push_back(v1); // 1
		meshData.Vertices.push_back(v2); // 2
		meshData.Vertices.push_back(m0); // 3
		meshData.Vertices.push_back(m1); // 4
		meshData.Vertices.push_back(m2); // 5

		meshData.Indices.push_back(i * 6 + 0);
		meshData.Indices.push_back(i * 6 + 3);
		meshData.Indices.push_back(i * 6 + 5);

		meshData.Indices.push_back(i * 6 + 3);
		meshData.Indices.push_back(i * 6 + 4);
		meshData.Indices.push_back(i * 6 + 5);

		meshData.Indices.push_back(i * 6 + 5);
		meshData.Indices.push_back(i * 6 + 4);
		meshData.Indices.push_back(i * 6 + 2);

		meshData.Indices.push_back(i * 6 + 3);
		meshData.Indices.push_back(i * 6 + 1);
		meshData.Indices.push_back(i * 6 + 4);
	}
}

// float GeometryGenerator::perlinNoiseForPoint(int seed, float x, float y)
// {
// 	int cornerX0 = (int)x;
// 	int cornerY0 = (int)y;
// 	int cornerX1 = cornerX0 + 1;
// 	int cornerY1 = cornerY0 + 1;
	
// 	float weightX = x - (float)cornerX0;
// 	float weightY = y - (float)cornerY0;

// 	XMVECTOR xy = XMVectorSet(x, y, 0.f, 0.f);

// 	float corner0 = DotProdGrid(seed, xy, XMFLOAT2(cornerX0, cornerY0));
// 	float corner1 = DotProdGrid(seed, xy, XMFLOAT2(cornerX1, cornerY0));
// 	float interpolation0 = interpolate(corner0, corner1, weightX);

// 	corner0 = DotProdGrid(seed, xy, XMFLOAT2(cornerX0, cornerY1));
// 	corner1 = DotProdGrid(seed, xy, XMFLOAT2(cornerX1, cornerY1));
// 	float interpolation1 = interpolate(corner0, corner1, weightX);
// 	float value = interpolate(interpolation0, interpolation1, weightY);

// 	return value;
// }

// unsigned hashuint(unsigned x) {
// 	//found this on stack overflow
// 	x = ((x >> 16) ^ x) * 0x45d9f3b;
// 	x = ((x >> 16) ^ x) * 0x45d9f3b;
// 	x = ((x >> 16) ^ x);
// 	return x;
// }
// XMVECTOR GeometryGenerator::GenerateRandomGradient(int seed, int x, int y)
// {
// 	if (!seed) seed = 211268;
// 	if (!x) x = 21795;
// 	if (!y) y = 8081991;
// 	//these arguments result in interference
// 	seed = hashuint((x + 1096 + y / 2) ^ (y + 20000 + x / 3) ^ seed);
// 	x = hashuint(x + 1096 + y / 2);
// 	y = hashuint(y + 20000 + x / 3);
// 	//return a single value by XOR
// 	float number = XM_2PI * (float)(seed ^ x ^ y)/ 2147483647.f;
// 	return DirectX::XMVectorSet(sin(number), cos(number), 0.f, 0.f);
// }

// float GeometryGenerator::DotProdGrid
// (int seed, DirectX::FXMVECTOR samplePoint, DirectX::XMFLOAT2 gridPoint)
// {
// 	DirectX::XMVECTOR gradient = GenerateRandomGradient(seed, (int)gridPoint.x, (int)gridPoint.y);
// 	DirectX::XMVECTOR gridPointVec = XMLoadFloat2(&gridPoint);
// 	XMVECTOR distVec = samplePoint - gridPointVec;
// 	XMFLOAT2 dist;
// 	XMStoreFloat2(&dist, distVec);
// 	XMFLOAT2 dotProd;
// 	XMStoreFloat2(&dotProd, DirectX::XMVector2Dot(distVec, gradient));
// 	return dotProd.x;
// }

glm::vec4 GeometryGenerator::ChangeVertexColor(double colorPos)
{
	float x = 0.5f + 0.5f * cos(2 * M_PI * (colorPos + 0.f));
	float y = 0.5f + 0.5f * cos(2 * M_PI * (colorPos + 1.f / 3.f));
	float z = 0.5f + 0.5f * cos(2 * M_PI * (colorPos + 2.f / 3.f));
	return glm::vec4(x, y, z, 1.f);
}