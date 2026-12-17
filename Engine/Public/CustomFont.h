#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CCustomFont final
{
private:
	CCustomFont(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext);
public:
	~CCustomFont() = default;

public:
	HRESULT Initialize(const wchar_t* pFontFilePath);
	void Render(const wchar_t* pText, fvector_t vPosition, fvector_t vColor = XMVectorSet(1.f, 1.f, 1.f, 1.f), f32_t fRotation = 0.f, fvector_t vOrigin = XMVectorSet(0.f, 0.f, 0.f, 1.f), fvector_t vScale = XMVectorSet(1.f, 1.f, 1.f, 1.f));
	

private:
	ComPtr<ID3D11Device>			m_pDevice = { nullptr };
	ComPtr<ID3D11DeviceContext>		m_pContext = { nullptr };
	shared_ptr<SpriteBatch>			m_pBatch = { nullptr };
	shared_ptr<SpriteFont>			m_pFont = { nullptr };

public:
	static shared_ptr<CCustomFont> Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const wchar_t* pFontFilePath);

};

NS_END