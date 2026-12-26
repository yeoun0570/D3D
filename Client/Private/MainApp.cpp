#include "MainApp.h"

#include "GameInstance.h"
#include "Level_Loading.h"

CMainApp::CMainApp()
{
}

CMainApp::~CMainApp()
{
    CGameInstance::Get().Release_Engine();
}

HRESULT CMainApp::Initialize()
{
    ENGINE_DESC     EngineDesc
    {
        .hInstance = g_hInstance,
        .hWnd = g_hWnd,
        .eWinMode = WINMODE::WIN,
        .iWinSizeX = g_iWinSizeX,
        .iWinSizeY = g_iWinSizeY,
        .iNumLevels = ETOUI(LEVEL::END),
    };

    if (FAILED(CGameInstance::Get().Initialize_Engine(EngineDesc, m_pDevice, m_pContext)))
        return E_FAIL;

    if (FAILED(Ready_Gara()))
        return E_FAIL;

    if (FAILED(Ready_Fonts()))
        return E_FAIL;

    if (FAILED(Ready_Statics()))
        return E_FAIL;    

    if (FAILED(Start_Level(LEVEL::LOGO)))
        return E_FAIL;

    //ID3D11BlendState
    //ID3D11DepthStencilState
    //ID3D11RasterizerState

    //m_pContext->RSSetState();
    //m_pContext->OMSetDepthStencilState();
    //m_pContext->OMSetBlendState();

    return S_OK;
}

void CMainApp::Update(f32_t fTimeDelta)
{
    CGameInstance::Get().Update_Engine(fTimeDelta);

}

HRESULT CMainApp::Render()
{
    float4_t        vClearColor = float4_t(0.f, 0.f, 1.f, 1.f);

    if (FAILED(CGameInstance::Get().Draw(&vClearColor)))
        return E_FAIL;

    return S_OK;
}

HRESULT CMainApp::Start_Level(LEVEL eStartLevel)
{
    if (FAILED(CGameInstance::Get().Change_Level(ETOUI(LEVEL::LOADING),
        CLevel_Loading::Create(m_pDevice, m_pContext, eStartLevel))))
        return E_FAIL;

    return S_OK;
}

HRESULT CMainApp::Ready_Gara()
{
    DWORD           dwByte = {};
    HANDLE          hFile = CreateFile(TEXT("Bin/DataFiles/Navigation.dat"), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (0 == hFile)
        return E_FAIL;

    float3_t        vPoints[3] = {};

    vPoints[0] = float3_t(0.f, 0.f, 10.f);
    vPoints[1] = float3_t(10.f, 0.f, 0.f);
    vPoints[2] = float3_t(0.f, 0.f, 0.f);
    WriteFile(hFile, vPoints, sizeof float3_t * 3, &dwByte, nullptr);

    vPoints[0] = float3_t(0.f, 0.f, 10.f);
    vPoints[1] = float3_t(10.f, 0.f, 10.f);
    vPoints[2] = float3_t(10.f, 0.f, 0.f);
    WriteFile(hFile, vPoints, sizeof float3_t * 3, &dwByte, nullptr);

    vPoints[0] = float3_t(0.f, 0.f, 20.f);
    vPoints[1] = float3_t(10.f, 0.f, 10.f);
    vPoints[2] = float3_t(0.f, 0.f, 10.f);
    WriteFile(hFile, vPoints, sizeof float3_t * 3, &dwByte, nullptr);

    vPoints[0] = float3_t(10.f, 0.f, 10.f);
    vPoints[1] = float3_t(20.f, 0.f, 0.f);
    vPoints[2] = float3_t(10.f, 0.f, 0.f);
    WriteFile(hFile, vPoints, sizeof float3_t * 3, &dwByte, nullptr);

    CloseHandle(hFile);

    return S_OK;
}

HRESULT CMainApp::Ready_Statics()
{
    /* Prototype_Component_VIBuffer_Rect */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VIBuffer_Rect"),
        CVIBuffer_Rect::Create(m_pDevice, m_pContext))))
        return E_FAIL;
   
  
    /* Prototype_Component_VS_PosTex */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VS_PosTex"),
        CVertexShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/VertexShader/VS_PosTex.hlsl"), VTXPOSTEX::Elements, VTXPOSTEX::iNumElements))))
        return E_FAIL;

    /* Prototype_Component_VS_PosTex_Ortho */
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_VS_PosTex_Ortho"),
        CVertexShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/VertexShader/VS_PosTex.hlsl"), VTXPOSTEX::Elements, VTXPOSTEX::iNumElements, "main_ortho"))))
        return E_FAIL;

    /* Prototype_Component_PS_PosTex*/
    if (FAILED(CGameInstance::Get().Add_Prototype(ETOUI(LEVEL::STATIC), TEXT("Prototype_Component_PS_PosTex"),
        CPixelShader::Create(m_pDevice, m_pContext, TEXT("Bin/ShaderFiles/PixelShader/PS_PosTex.hlsl")))))
        return E_FAIL;
        

    return S_OK;
}

HRESULT CMainApp::Ready_Fonts()
{
    /*
    MakeSpriteFont "³Ø½¼lv1°íµñ Bold" /FontSize:20 /FastPack /CharacterRegion:0x0020-0x00FF /CharacterRegion:0x3131-0x3163 /CharacterRegion:0xAC00-0xD800 /DefaultCharacter:0xAC00 165ex.spritefont
    */


    if (FAILED(CGameInstance::Get().Add_Font(TEXT("Font_166"), TEXT("Bin/Resources/Fonts/166ex.spritefont"))))
        return E_FAIL;

    return S_OK;
}

unique_ptr<CMainApp> CMainApp::Create()
{
    // uto        pInstance = make_unique<CMainApp>();
    auto    pInstance = unique_ptr<CMainApp>(new CMainApp());

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX("Failed to Created : CMainApp");
        pInstance.reset();
    }

    return pInstance;
}
