#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CCell final
{
public:
	enum POINT { A, B, C, POINT_END };
	enum LINE { AB, BC, CA, LINE_END };
private:
	CCell(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	~CCell() = default;

public:
	HRESULT Initialize(const float3_t* pPoints, uint32_t iIndex);
#ifdef _DEBUG
public:
	HRESULT Render();
#endif

private:
	ComPtr<ID3D11Device>			m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext>		m_pContext = { nullptr };

private:
	float3_t			m_vPoints[POINT::POINT_END] = {};
	float3_t			m_vNormals[LINE::LINE_END] = {};
	uint32_t			m_iIndex = {};
	int32_t				m_iNeighborIndices[3] = { -1, -1, -1 };

#ifdef _DEBUG
private:
	shared_ptr<class CVIBuffer_Cell>			m_pVIBuffer = { nullptr };

#endif

public:
	static shared_ptr<CCell> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const float3_t* pPoints, uint32_t iIndex);


};

NS_END