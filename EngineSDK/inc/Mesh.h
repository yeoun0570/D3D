#pragma once

#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CMesh final : public CVIBuffer
{
protected:
	CMesh(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	virtual ~CMesh() = default;

public:
	uint32_t Get_MaterialIndex() const {
		return m_iMaterialIndex;
	}
public:
	virtual HRESULT Initialize_Prototype(MODEL eType, const aiMesh* pAIMesh, fmatrix_t PreTransformMatrix);
	virtual HRESULT Initialize(void* pArg) override;

private:
	uint32_t			m_iMaterialIndex = {  };

private:
	HRESULT Ready_VertexBuffer_ForNonAnim(const aiMesh* pAIMesh, fmatrix_t PreTransformMatrix);
	HRESULT Ready_VertexBuffer_ForAnim(const aiMesh* pAIMesh);

public:
	static shared_ptr<CMesh> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, MODEL eType, const aiMesh* pAIMesh, fmatrix_t PreTransformMatrix);
	virtual shared_ptr<CPrototype> Clone(void* pArg) override;
};

NS_END