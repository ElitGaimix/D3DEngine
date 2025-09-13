////////////////////////////////////////////////////////////////////////////////
// Filename: graphicsclass.cpp
////////////////////////////////////////////////////////////////////////////////
#include "graphicsclass.h"


GraphicsClass::GraphicsClass()
{
	m_D3D = 0;
	m_Camera = 0;
	m_Model = {};
	m_LightShader = 0;
	m_Light = 0;
	m_Skybox = 0;
}


GraphicsClass::GraphicsClass(const GraphicsClass& other)
{
}


GraphicsClass::~GraphicsClass()
{
}


bool GraphicsClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
	bool result;


	// Create the Direct3D object.
	m_D3D = new D3DClass;
	if(!m_D3D)
	{
		return false;
	}

	// Initialize the Direct3D object.
	result = m_D3D->Initialize(screenWidth, screenHeight, VSYNC_ENABLED, hwnd, FULL_SCREEN, SCREEN_DEPTH, SCREEN_NEAR);
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize Direct3D.", L"Error", MB_OK);
		return false;
	}

	// Create the camera object.
	m_Camera = new CameraClass;
	if(!m_Camera)
	{
		return false;
	}

	// Set the initial position of the camera.
	m_Camera->SetPosition(0.0f, 0.0f, -10.0f);
	
	// Create the model object.
	m_Model.push_back(new ModelClass);
	if(!m_Model[0])
	{
		return false;
	}

	// Initialize the model object.
	result = m_Model[0]->Initialize(m_D3D->GetDevice(), "../Engine/data/sphere.obj", 0.5f, 0.5f, 0.5f, 0.0f);
	//result = m_Model[0]->Initialize(m_D3D->GetDevice(), "../Engine/data/cube.txt", L"../Engine/data/seafloor.dds");
	m_Model[0]->SetPosition(-2.0f, 0.0f, 0.0f);
	m_Model[0]->setFrameBehavior([this]() {
		bool result;
		static float rotation = 0.0f;


		// Update the rotation variable each frame.
			rotation += (float)D3DX_PI * 0.01f;
		if (rotation > 360.0f)
		{
			rotation -= 360.0f;
		}

		m_Model[0]->setRotation(0.0f, 1.0f, 0.0f,rotation);
		});
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize the model object.", L"Error", MB_OK);
		return false;
	}

	m_Model.push_back(new ModelClass);
	if (!m_Model[1])
	{
		return false;
	}

	// Initialize the model object.
	result = m_Model[1]->Initialize(m_D3D->GetDevice(), "../Engine/data/cube.txt", 0.5f,0.5f,0.5f,0.0f);
	//result = m_Model[1]->Initialize(m_D3D->GetDevice(), "../Engine/data/cube.txt", L"../Engine/data/seafloor.dds");
	m_Model[1]->SetPosition(2.0f, 0.0f, 0.0f);
	m_Model[1]->setFrameBehavior([this]() {
		bool result;
		static float rotation = 0.0f;


		// Update the rotation variable each frame.
		rotation += (float)D3DX_PI * 0.01f;
		if (rotation > 360.0f)
		{
			rotation -= 360.0f;
		}

		m_Model[1]->setRotation(1.0f, 1.0f, 1.0f, rotation);
		});
	if (!result)
	{
		MessageBox(hwnd, L"Could not initialize the model object.", L"Error", MB_OK);
		return false;
	}


	// Create the light shader object.
	m_LightShader = new LightShaderClass;
	if(!m_LightShader)
	{
		return false;
	}

	// Initialize the light shader object.
	result = m_LightShader->Initialize(m_D3D->GetDevice(), hwnd);
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize the light shader object.", L"Error", MB_OK);
		return false;
	}

	// Create the light object.
	m_Light = new LightClass;
	if(!m_Light)
	{
		return false;
	}

	// Initialize the light object.
	m_Light->SetDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Light->SetDirection(0.0f, 0.0f, 1.0f);

	m_SkyboxShader = new SkyboxShaderClass;
	if (!m_SkyboxShader) return false;
	if (!m_SkyboxShader->Initialize(m_D3D->GetDevice(), hwnd)) return false;

	m_Skybox = new SkyboxClass;
	if (!m_Skybox) return false;
	if (!m_Skybox->Initialize(m_D3D->GetDevice(), L"../Engine/data/skybox.dds")) return false;


	return true;
}


void GraphicsClass::Shutdown()
{
	// Release the light object.
	if(m_Light)
	{
		delete m_Light;
		m_Light = 0;
	}

	// Release the light shader object.
	if(m_LightShader)
	{
		m_LightShader->Shutdown();
		delete m_LightShader;
		m_LightShader = 0;
	}

	//if (m_skybox)
	//{
	//	m_skybox->Shutdown();
	//	//delete m_skybox;
	//	//m_skybox = 0;
	//}

	// Release the model object.
	for (ModelClass* model : m_Model) {
		if (model)
		{
			model->Shutdown();
			delete model;
			model = 0;
		}
	}
	m_Model.clear();

	// Release the camera object.
	if(m_Camera)
	{
		delete m_Camera;
		m_Camera = 0;
	}

	// Release the D3D object.
	if(m_D3D)
	{
		m_D3D->Shutdown();
		delete m_D3D;
		m_D3D = 0;
	}

	return;
}

void GraphicsClass::moveCamera(float px, float py, float pz, float rx, float ry, float rz)
{
	D3DXVECTOR3 pos = m_Camera->GetPosition();
	D3DXVECTOR3 rot = m_Camera->GetRotation();
	m_Camera->SetPosition(pos[0] + px, pos[1] + py, pos[2] + pz);
	m_Camera->SetRotation(rot[0] + rx, rot[1] + ry, rot[2] + rz);
}


bool GraphicsClass::Frame()
{
	bool result;
	static float rotation = 0.0f;
	
	// Render the graphics scene.
	result = Render();
	if(!result)
	{
		return false;
	}

	return true;
}


bool GraphicsClass::Render()
{
	D3DXMATRIX viewMatrix, projectionMatrix;
	m_D3D->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);
	m_Camera->Render();
	m_Camera->GetViewMatrix(viewMatrix);
	m_D3D->GetProjectionMatrix(projectionMatrix);

	// Désactive le Z-buffer pour la skybox
	m_D3D->TurnZBufferOff();

	// Rends la skybox
	D3DXMATRIX worldMatrix;
	D3DXMatrixIdentity(&worldMatrix);
	m_Skybox->Render(m_D3D->GetDeviceContext());
	m_SkyboxShader->Render(m_D3D->GetDeviceContext(), m_Skybox->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_Skybox->GetTexture());

	// Réactive le Z-buffer pour le reste de la scène
	m_D3D->TurnZBufferOn();

	// Rends les modèles
	for (ModelClass* model : m_Model) {
		D3DXMATRIX worldMatrix;
		m_D3D->GetWorldMatrix(worldMatrix);
		D3DXMATRIX scale, rot, trans;
		D3DXMatrixScaling(&scale, model->GetScaleX(), model->GetScaleY(), model->GetScaleZ());
		D3DXMatrixRotationAxis(&rot, &D3DXVECTOR3(model->GetRotationX(), model->GetRotationY(), model->GetRotationZ()), model->GetRotation());
		D3DXMatrixTranslation(&trans, model->GetPositionX(), model->GetPositionY(), model->GetPositionZ());
		worldMatrix = scale * rot * trans;
		model->Render(m_D3D->GetDeviceContext());
		m_LightShader->Render(m_D3D->GetDeviceContext(), model->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, model->GetTexture(), m_Light->GetDirection(), m_Light->GetDiffuseColor());
	}

	m_D3D->EndScene();
	return true;
}
