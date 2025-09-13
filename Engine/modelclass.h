////////////////////////////////////////////////////////////////////////////////
// Filename: modelclass.h
////////////////////////////////////////////////////////////////////////////////
#ifndef _MODELCLASS_H_
#define _MODELCLASS_H_


//////////////
// INCLUDES //
//////////////
#include <d3d11.h>
#include <d3dx10math.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <functional>
using namespace std;


///////////////////////
// MY CLASS INCLUDES //
///////////////////////
#include "textureclass.h"


////////////////////////////////////////////////////////////////////////////////
// Class name: ModelClass
////////////////////////////////////////////////////////////////////////////////
class ModelClass
{
private:
	struct VertexType
	{
		D3DXVECTOR3 position;
	    D3DXVECTOR2 texture;
		D3DXVECTOR3 normal;
	};

	struct ModelType
	{
		float x, y, z;
		float tu, tv;
		float nx, ny, nz;
	};

	// Clé pour éviter les doublons (v/vt/vn)
	struct Triplet {
		int v, vt, vn;
		bool operator==(const Triplet& other) const {
			return v == other.v && vt == other.vt && vn == other.vn;
		}
	};

	struct Vec3 { float x, y, z; };
	struct Vec2 { float u, v; };

	struct FaceIndex {
		int v, vt, vn;
	};

public:
	ModelClass();
	ModelClass(const ModelClass&);
	~ModelClass();

	bool Initialize(ID3D11Device*, char*, WCHAR*);
	bool Initialize(ID3D11Device*, char*, float, float, float, float);
	void Shutdown();
	void Render(ID3D11DeviceContext*);

	void SetPosition(float, float, float);
	float GetPositionX();
	float GetPositionY();
	float GetPositionZ();
	void setScale(float,float,float);
	float GetScaleX();
	float GetScaleY();
	float GetScaleZ();
	void setRotation(float, float, float,float);
	float GetRotationX();
	float GetRotationY();
	float GetRotationZ();
	float GetRotation();


	void setFrameBehavior(std::function<void()> frame);


	int GetIndexCount();
	ID3D11ShaderResourceView* GetTexture();


private:
	bool InitializeBuffers(ID3D11Device*);
	void ShutdownBuffers();
	void RenderBuffers(ID3D11DeviceContext*);

	bool LoadTexture(ID3D11Device*, WCHAR*);
	bool LoadColor(ID3D11Device*, float, float, float, float);
	void ReleaseTexture();

	bool LoadModel(char*);
	void ReleaseModel();

private:
	ID3D11Buffer *m_vertexBuffer, *m_indexBuffer;
	int m_vertexCount, m_indexCount;
	float m_positionX, m_positionY, m_positionZ;
	float m_scaleX, m_scaleY, m_scaleZ;
	float m_rotationX, m_rotationY, m_rotationZ, m_rotation;
	vector<unsigned long> m_index;
	TextureClass* m_Texture;
	ModelType* m_model;

	std::function<void()> frameBehavior;
};

#endif