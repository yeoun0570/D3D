#include "Cell.h"

#include "VIBuffer_Cell.h"

CCell::CCell(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : m_pDevice { pDevice } 
    , m_pContext { pContext }
{
}

HRESULT CCell::Initialize(const float3_t* pPoints, uint32_t iIndex)
{
    m_iIndex = iIndex;

    memcpy(m_vPoints, pPoints, sizeof float3_t * POINT::POINT_END);

    vector_t        vLine = {};

    vLine = XMVector3Normalize(XMLoadFloat3(&m_vPoints[POINT::B]) - XMLoadFloat3(&m_vPoints[POINT::A]));
    XMStoreFloat3(&m_vNormals[LINE::AB],
        XMVectorSet(XMVectorGetZ(vLine) * -1.f, 0.f, XMVectorGetX(vLine), 0.f));

    vLine = XMVector3Normalize(XMLoadFloat3(&m_vPoints[POINT::C]) - XMLoadFloat3(&m_vPoints[POINT::B]));
    XMStoreFloat3(&m_vNormals[LINE::BC],
        XMVectorSet(XMVectorGetZ(vLine) * -1.f, 0.f, XMVectorGetX(vLine), 0.f));

    vLine = XMVector3Normalize(XMLoadFloat3(&m_vPoints[POINT::A]) - XMLoadFloat3(&m_vPoints[POINT::C]));
    XMStoreFloat3(&m_vNormals[LINE::CA],
        XMVectorSet(XMVectorGetZ(vLine) * -1.f, 0.f, XMVectorGetX(vLine), 0.f));

#ifdef _DEBUG
    m_pVIBuffer = CVIBuffer_Cell::Create(m_pDevice, m_pContext, m_vPoints);
    if (nullptr == m_pVIBuffer)
        return E_FAIL;
#endif

    return S_OK;
}

#ifdef _DEBUG
HRESULT CCell::Render()
{
    m_pVIBuffer->Begin();

    m_pVIBuffer->Render();

    m_pVIBuffer->End();

    return S_OK;
}
#endif

shared_ptr<CCell> CCell::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const float3_t* pPoints, uint32_t iIndex)
{
    auto    pInstance = shared_ptr<CCell>(new CCell(pDevice, pContext));

    if (FAILED(pInstance->Initialize(pPoints, iIndex)))
    {
        MSG_BOX("Failed to Created : CCell");
        pInstance.reset();
    }

    return pInstance;
}
