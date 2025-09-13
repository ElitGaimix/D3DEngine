////////////////////////////////////////////////////////////////////////////////
// Filename: modelclass.cpp
////////////////////////////////////////////////////////////////////////////////
#include "modelclass.h"


ModelClass::ModelClass()
{
	m_positionX = 0.0f;
	m_positionY = 0.0f;
	m_positionZ = 0.0f;
	m_scaleX = 1.0f;
	m_scaleY = 1.0f;
	m_scaleZ = 1.0f;
	m_rotationX = 0.0f;
	m_rotationY = 0.0f;
	m_rotationZ = 0.0f;
	m_rotation = 0.0f;
	m_vertexBuffer = 0;
	m_indexBuffer = 0;
	m_Texture = 0;
	m_model = 0;
	frameBehavior = nullptr;
}


ModelClass::ModelClass(const ModelClass& other)
{
}


ModelClass::~ModelClass()
{
}


bool ModelClass::Initialize(ID3D11Device* device, char* modelFilename, WCHAR* textureFilename)
{
	bool result;


	// Load in the model data,
	result = LoadModel(modelFilename);
	if(!result)
	{
		return false;
	}

	// Initialize the vertex and index buffers.
	result = InitializeBuffers(device);
	if(!result)
	{
		return false;
	}

	// Load the texture for this model.
	result = LoadTexture(device, textureFilename);
	if(!result)
	{
		return false;
	}

	return true;
}

bool ModelClass::Initialize(ID3D11Device* device, char* modelFilename, float r, float g, float b, float a)
{
	bool result;


	// Load in the model data,
	result = LoadModel(modelFilename);
	if (!result)
	{
		return false;
	}

	// Initialize the vertex and index buffers.
	result = InitializeBuffers(device);
	if (!result)
	{
		return false;
	}

	// Load the texture for this model.
	result = LoadColor(device, r, g, b, a);
	if (!result)
	{
		return false;
	}

	return true;
}

void ModelClass::Shutdown()
{
	// Release the model texture.
	ReleaseTexture();

	// Shutdown the vertex and index buffers.
	ShutdownBuffers();

	// Release the model data.
	ReleaseModel();

	frameBehavior = nullptr;

	return;
}


void ModelClass::Render(ID3D11DeviceContext* deviceContext)
{
	if (frameBehavior) {
		frameBehavior();
	}
	// Put the vertex and index buffers on the graphics pipeline to prepare them for drawing.
	RenderBuffers(deviceContext);

	return;
}


int ModelClass::GetIndexCount()
{
	return m_indexCount;
}


ID3D11ShaderResourceView* ModelClass::GetTexture()
{
	return m_Texture->GetTexture();
}

void ModelClass::SetPosition(float x, float y, float z)
{
	m_positionX = x;
	m_positionY = y;
	m_positionZ = z;
	return;
}

float ModelClass::GetPositionX()
{
	return m_positionX;
}

float ModelClass::GetPositionY()
{
	return m_positionY;
}

float ModelClass::GetPositionZ()
{
	return m_positionZ;
}


bool ModelClass::InitializeBuffers(ID3D11Device* device)
{
	VertexType* vertices;
	unsigned long* indices;
	D3D11_BUFFER_DESC vertexBufferDesc, indexBufferDesc;
    D3D11_SUBRESOURCE_DATA vertexData, indexData;
	HRESULT result;
	int i;


	// Create the vertex array.
	vertices = new VertexType[m_vertexCount];
	if(!vertices)
	{
		return false;
	}

	// Load the vertex array and index array with data.
	for(i=0; i<m_vertexCount; i++)
	{
		vertices[i].position = D3DXVECTOR3(m_model[i].x, m_model[i].y, m_model[i].z);
		vertices[i].texture = D3DXVECTOR2(m_model[i].tu, m_model[i].tv);
		vertices[i].normal = D3DXVECTOR3(m_model[i].nx, m_model[i].ny, m_model[i].nz);
	}

	// Set up the description of the static vertex buffer.
    vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vertexBufferDesc.CPUAccessFlags = 0;
    vertexBufferDesc.MiscFlags = 0;
	vertexBufferDesc.StructureByteStride = 0;

	// Give the subresource structure a pointer to the vertex data.
    vertexData.pSysMem = vertices;
	vertexData.SysMemPitch = 0;
	vertexData.SysMemSlicePitch = 0;

	// Now create the vertex buffer.
    result = device->CreateBuffer(&vertexBufferDesc, &vertexData, &m_vertexBuffer);
	if(FAILED(result))
	{
		return false;
	}

	// Set up the description of the static index buffer.
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    indexBufferDesc.CPUAccessFlags = 0;
    indexBufferDesc.MiscFlags = 0;
	indexBufferDesc.StructureByteStride = 0;

	indices = new unsigned long[m_indexCount];
	if (!indices)
	{
		return false;
	}

	for (int i = 0; i < m_indexCount; i++)
		indices[i] = m_index[i];

	// Give the subresource structure a pointer to the index data.
    indexData.pSysMem = indices;
	indexData.SysMemPitch = 0;
	indexData.SysMemSlicePitch = 0;

	// Create the index buffer.
	result = device->CreateBuffer(&indexBufferDesc, &indexData, &m_indexBuffer);
	if(FAILED(result))
	{
		return false;
	}

	// Release the arrays now that the vertex and index buffers have been created and loaded.
	delete [] vertices;
	vertices = 0;

	delete [] indices;
	indices = 0;

	return true;
}


void ModelClass::ShutdownBuffers()
{
	// Release the index buffer.
	if(m_indexBuffer)
	{
		m_indexBuffer->Release();
		m_indexBuffer = 0;
	}

	// Release the vertex buffer.
	if(m_vertexBuffer)
	{
		m_vertexBuffer->Release();
		m_vertexBuffer = 0;
	}

	return;
}


void ModelClass::RenderBuffers(ID3D11DeviceContext* deviceContext)
{
	unsigned int stride;
	unsigned int offset;


	// Set vertex buffer stride and offset.
	stride = sizeof(VertexType); 
	offset = 0;
    
	// Set the vertex buffer to active in the input assembler so it can be rendered.
	deviceContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);

    // Set the index buffer to active in the input assembler so it can be rendered.
	deviceContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);

    // Set the type of primitive that should be rendered from this vertex buffer, in this case triangles.
	deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	return;
}


bool ModelClass::LoadTexture(ID3D11Device* device, WCHAR* filename)
{
	bool result;


	// Create the texture object.
	m_Texture = new TextureClass;
	if(!m_Texture)
	{
		return false;
	}

	// Initialize the texture object.
	result = m_Texture->Initialize(device, filename);
	if(!result)
	{
		return false;
	}

	return true;
}

bool ModelClass::LoadColor(ID3D11Device* device, float r, float g, float b, float a)
{
	bool result;


	// Create the texture object.
	m_Texture = new TextureClass;
	if (!m_Texture)
	{
		return false;
	}

	// Initialize the texture object.
	result = m_Texture->Initialize(device, r, g, b, a);
	if (!result)
	{
		return false;
	}

	return true;
}


void ModelClass::ReleaseTexture()
{
	// Release the texture object.
	if(m_Texture)
	{
		m_Texture->Shutdown();
		delete m_Texture;
		m_Texture = 0;
	}

	return;
}

bool ModelClass::LoadModel(char* filename)
{
	std::ifstream file(filename);
	if (!file.is_open()) return false;

	std::string line;

	std::vector<Vec3> positions;
	std::vector<Vec3> normals;
	std::vector<Vec2> texcoords;
	std::vector<std::vector<FaceIndex>> faces;

	int totalVerticesInFaces = 0;

	//Lecture du fichier
	while (std::getline(file, line)) {
		std::istringstream iss(line);
		std::string type;
		iss >> type;

		if (type == "v") {
			Vec3 v;
			iss >> v.x >> v.y >> v.z;
			positions.push_back(v);
		}
		else if (type == "vn") {
			Vec3 n;
			iss >> n.x >> n.y >> n.z;
			normals.push_back(n);
		}
		else if (type == "vt") {
			Vec2 t;
			iss >> t.u >> t.v;
			texcoords.push_back(t);
		}
		else if (type == "f") {
			std::vector<FaceIndex> face;
			std::string vert;
			while (iss >> vert) {
				FaceIndex fi{};
				sscanf(vert.c_str(), "%d/%d/%d", &fi.v, &fi.vt, &fi.vn);
				face.push_back(fi);
				totalVerticesInFaces++; // compteur total de sommets utilisés
			}
			faces.push_back(face);
		}
	}

	//Construction des sommets uniques et index buffer
	struct Triplet { int v, vt, vn; bool operator==(const Triplet& o) const { return v == o.v && vt == o.vt && vn == o.vn; } };
	std::vector<Triplet> uniqueTriplets;
	std::vector<unsigned long> indices;
	m_vertexCount = 0;

	std::vector<ModelType> tempModel; // utilisation vector temporaire pour éviter sur-allocation

	for (auto& face : faces) {
		for (auto& fi : face) {
			Triplet t{ fi.v, fi.vt, fi.vn };

			auto it = std::find(uniqueTriplets.begin(), uniqueTriplets.end(), t);
			if (it != uniqueTriplets.end()) {
				int index = std::distance(uniqueTriplets.begin(), it);
				indices.push_back(index);
			}
			else {
				// Vérification des bornes pour éviter crash
				if (fi.v - 1 < 0 || fi.v - 1 >= (int)positions.size()) continue;
				if (fi.vt - 1 < 0 || fi.vt - 1 >= (int)texcoords.size()) continue;
				if (fi.vn - 1 < 0 || fi.vn - 1 >= (int)normals.size()) continue;

				ModelType vert;
				auto pos = positions[fi.v - 1];
				auto tex = texcoords[fi.vt - 1];
				auto norm = normals[fi.vn - 1];

				vert.x = pos.x; vert.y = pos.y; vert.z = pos.z;
				vert.tu = tex.u; vert.tv = tex.v;
				vert.nx = norm.x; vert.ny = norm.y; vert.nz = norm.z;

				tempModel.push_back(vert);
				uniqueTriplets.push_back(t);
				indices.push_back((unsigned int)tempModel.size() - 1);
			}
		}
	}

	//Copier dans m_model et mettre à jour m_vertexCount
	m_vertexCount = (int)tempModel.size();
	m_model = new ModelType[m_vertexCount];
	for (int i = 0; i < m_vertexCount; i++)
		m_model[i] = tempModel[i];

	// Ici tu peux aussi stocker `indices` dans un index buffer DirectX
	m_index = indices;
	m_indexCount = indices.size();
	return true;
}


void ModelClass::ReleaseModel()
{
	if(m_model)
	{
		delete [] m_model;
		m_model = 0;
	}

	return;
}

void ModelClass::setScale(float x, float y, float z)
{
	m_scaleX = x;
	m_scaleY = y;
	m_scaleZ = z;
}

float ModelClass::GetScaleX()
{
	return m_scaleX;
}

float ModelClass::GetScaleY()
{
	return m_scaleY;
}

float ModelClass::GetScaleZ()
{
	return m_scaleZ;
}

void ModelClass::setRotation(float x, float y, float z,float rotation)
{
	m_rotationX = x;
	m_rotationY = y;
	m_rotationZ = z;
	m_rotation = rotation;
}

float ModelClass::GetRotationX()
{
	return m_rotationX;
}

float ModelClass::GetRotationY()
{
	return m_rotationY;
}

float ModelClass::GetRotationZ()
{
	return m_rotationZ;
}

float ModelClass::GetRotation()
{
	return m_rotation;
}

void ModelClass::setFrameBehavior(std::function<void()> behavior)
{
	frameBehavior = behavior;
}
