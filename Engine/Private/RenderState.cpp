#include "RenderState.h"

CRenderState::CRenderState(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : m_pDevice { pDevice }
    , m_pContext { pContext } 
{
}

HRESULT CRenderState::Initialize()
{


    return S_OK;
}

HRESULT CRenderState::Add_RasterizerState(const wstring_t& strRenderStateTag, const D3D11_RASTERIZER_DESC& Desc)
{
    if (nullptr != Find_RenderState(strRenderStateTag))
        return E_FAIL;

    ComPtr<ID3D11RasterizerState>       pRS = { nullptr };

    if (FAILED(m_pDevice->CreateRasterizerState(&Desc, &pRS)))
        return E_FAIL;

    m_RenderStates.emplace(strRenderStateTag, pRS);

    return S_OK;
}

HRESULT CRenderState::Add_DepthStencilState()
{
    return S_OK;
}

HRESULT CRenderState::Add_Blend()
{
    return S_OK;
}

HRESULT CRenderState::Bind_RenderState(RENDERSTATE eState, const wstring_t& strRenderStateTag)
{   
    auto    pRenderState = Find_RenderState(strRenderStateTag);


    switch (eState)
    {
    case RENDERSTATE::RASTERIZER: 
    {
        auto  pState = dynamic_cast<ID3D11RasterizerState*>(pRenderState.Get());
        if (nullptr == pState)
            return E_FAIL;
        m_pContext->RSSetState(pState);
    
        break;
    }
    case RENDERSTATE::DEPTH_STENCIL:
        break;
    case RENDERSTATE::BLEND:
        break;
    }


    return S_OK;
}

ComPtr<IUnknown> CRenderState::Find_RenderState(const wstring_t& strRenderStateTag)
{
    return ComPtr<IUnknown>();
}

unique_ptr<CRenderState> CRenderState::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
{
    auto    pInstance = unique_ptr<CRenderState>(new CRenderState(pDevice, pContext));

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX("Failed to Created : CRenderState");
        pInstance.reset();
    }

    return pInstance;
}
