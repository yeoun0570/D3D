#include "Navigation.h"
#include "Cell.h"

#include "GameInstance.h"

float4x4_t      CNavigation::m_WorldMatrix = {};

CNavigation::CNavigation(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext)
    : CComponent { pDevice, pContext }
{
}

HRESULT CNavigation::Initialize_Prototype(const wchar_t* pNavigationDataFiles)
{
    DWORD           dwByte = {};
    HANDLE          hFile = CreateFile(pNavigationDataFiles, GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (0 == hFile)
        return E_FAIL;

    while (true)
    {
        float3_t        vPoints[3] = {};

        ReadFile(hFile, vPoints, sizeof float3_t * 3, &dwByte, nullptr);
        if (0 == dwByte)
            break;

        auto        pCell = CCell::Create(m_pDevice, m_pContext, vPoints, m_Cells.size());
        if (nullptr == pCell)
            return E_FAIL;

        m_Cells.push_back(pCell);
    }

    CloseHandle(hFile);

    m_pCB = CConstantBuffer::Create(m_pDevice, m_pContext, &m_WorldMatrix, sizeof m_WorldMatrix);
    if (nullptr == m_pCB)
        return E_FAIL;

#ifdef _DEBUG
    m_pShaders[ETOUI(SHADER::VERTEX)] = CVertexShader::Create(m_pDevice, m_pContext, TEXT("../EngineSDK/hlsl/VertexShader/VS_Cell.hlsl"), VTXPOS::Elements, VTXPOS::iNumElements);
    if (nullptr == m_pShaders[ETOUI(SHADER::VERTEX)])
        return E_FAIL;

    m_pShaders[ETOUI(SHADER::PIXEL)] = CPixelShader::Create(m_pDevice, m_pContext, TEXT("../EngineSDK/hlsl/PixelShader/PS_Cell.hlsl"));
    if (nullptr == m_pShaders[ETOUI(SHADER::PIXEL)])
        return E_FAIL;
#endif

    return S_OK;
}

HRESULT CNavigation::Initialize(void* pArg)
{
    return S_OK;
}

void CNavigation::Update(fmatrix_t WorldMatrix)
{
    XMStoreFloat4x4(&m_WorldMatrix, WorldMatrix);

    m_pCB->Update(&m_WorldMatrix, sizeof m_WorldMatrix);
}

#ifdef _DEBUG

HRESULT CNavigation::Render()
{
    for (uint32_t i = 0; i < ETOUI(SHADER::END); i++)
        m_pShaders[i]->Begin();   

    m_pCB->Bind_VertexShader(0);

    for (auto& pCell : m_Cells)
    {
        if (nullptr != pCell)
            pCell->Render();
    }

    return S_OK;
}

#endif

shared_ptr<CNavigation> CNavigation::Create(ComPtr<ID3D11Device> pDevice, ComPtr<ID3D11DeviceContext> pContext, const wchar_t* pNavigationDataFiles)
{
    auto    pInstance = shared_ptr<CNavigation>(new CNavigation(pDevice, pContext));

    if (FAILED(pInstance->Initialize_Prototype(pNavigationDataFiles)))
    {
        MSG_BOX("Failed to Created : CNavigation");
        pInstance.reset();
    }

    return pInstance;
}


shared_ptr<CPrototype> CNavigation::Clone(void* pArg)
{
    auto    pInstance = shared_ptr<CNavigation>(new CNavigation(*this));

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CNavigation");
        pInstance.reset();
    }

    return pInstance;
}


