#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CNavigation final : public CComponent
{
private:
	CNavigation(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CNavigation() = default; 
public:
	virtual HRESULT Initialize_Prototype(const wchar_t* pNavigationDataFiles);
	virtual HRESULT Initialize(void* pArg) override;
public:
	void Update(fmatrix_t WorldMatrix);

#ifdef _DEBUG
public:
	HRESULT Render();
#endif

private:
	vector<shared_ptr<class CCell>>			m_Cells;
	static float4x4_t						m_WorldMatrix;
	shared_ptr<class CConstantBuffer>		m_pCB = { nullptr };

#ifdef _DEBUG
private:
	shared_ptr<class CShader>				m_pShaders[ETOUI(SHADER::END)] = { nullptr };
#endif



public:
	static shared_ptr<CNavigation> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const wchar_t* pNavigationDataFiles);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END