// Unit 0x7F0091A0-0x7F009F24 (was game/ALoadingScreenState.cpp): ALoadingScreenState
// (include/game/ALoadingScreenState.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AApplication.h"
#include "game/ALoadingScreenState.h"
#include "game/AGUISystem.h"
#include "game/ALevelWorld.h"
#include "game/AFonts.h"
#include "game/AGameStateController.h"
#include "game/ANTWorldGameState.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIFont.h"
#include "toshi/TMath.h"
#include "game/ALocaleString.h"

TDEFINE_CLASS(ALoadingScreenState, ANTGameState, 0x10000, 4);

// The four loading screens' element names and material library, one row
// per character group.
const TCHAR *const s_apszLoadingScreens[4][4] = {
    { "GaryLoading", "GaryTrailLoading", "GaryFoodLoading", "data/matlibs/gui_GaryLoading.ttl" },
    { "LoadIconDP", "LoadTrailDP", "LoadGoalDP", "data/matlibs/gui_LoadDP.ttl" },
    { "LoadIconTT", "LoadTrailTT", "LoadGoalTT", "data/matlibs/gui_LoadTT.ttl" },
    { "LoadIconJN", "LoadTrailJN", "LoadGoalJN", "data/matlibs/gui_LoadJN.ttl" },
};

ALoadingScreenState::ALoadingScreenState(void *a_pLevel, TINT a_iCreatesPlayers, TClass *a_pClass)
{
    m_pLevelWorld = TNULL;
    m_oLoadParams = *(const TLevelEntry *)a_pLevel;
    m_iCreatesPlayers = a_iCreatesPlayers;
    m_pNextClass = a_pClass;
    m_pBackdrop = TNULL;
    m_pIcon1 = TNULL;
    m_pIconBC = TNULL;
    m_pIcon2 = TNULL;
    m_iTextureLibrary = 0;
    m_pIconSection = TNULL;
    m_pEntryCC = TNULL;
    m_pNameText = TNULL;
    m_pSecondText = TNULL;
    m_iSavedFlag = 0;
    m_iSavedJoinMode = 2;
}

ALoadingScreenState::~ALoadingScreenState()
{
}

TBOOL ALoadingScreenState::ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pEvent)
{
    return AGameState::ProcessInactiveDeviceInput(a_pEvent);
}

void ALoadingScreenState::OnInsertion()
{
    AGameState::OnInsertion();

    TINT iZero = 0;
    T2GUIElement *pRoot;
    TFLOAT fHeight, fWidth;
    TINT iGroup;
    TINT iSeven;
    TINT iColour;
    m_iSavedFlag = g_oTheApp.IsDebugDisplayShown();
    g_oTheApp.ShowDebugDisplay(iZero);

    m_pLevelWorld = new ALevelWorld(&m_oLoadParams, m_iCreatesPlayers);
    AAssetStreaming::ms_pSingleton->m_iCancelled = iZero;

    pRoot = g_pT2GUI->m_pRootElement;

    AGUIBackdrop *pPicture = m_pBackdrop;
    if (pPicture) {
        pPicture->Detach();
        pPicture->m_pParent = (T2GUIElement *)iZero;
        delete m_pBackdrop;
    }

    iGroup = 0;
    m_pBackdrop = new AGUIBackdrop();
    pRoot->AddChildHead(m_pBackdrop);

    TString8 oString((T2Allocator *)TNULL);

    switch (m_oLoadParams.m_iLevel) {
    case 0:
    case 1:
    case 2:
    case 3:
        oString = "bkg_Load_DP_";
        iColour = 0xFC7D7FFF;
        iGroup = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        oString = "bkg_Load_SB_";
        iColour = 0x8A80C5FF;
        break;
    case 8:
    case 9:
    case 10:
        oString = "bkg_Load_TT_";
        iColour = 0xFCBB7DFF;
        iGroup = 2;
        break;
    default:
        oString = "bkg_Load_JN_";
        iColour = 0x6FCB74FF;
        iGroup = 3;
        break;
    }

    oString += "NTSC";
    // Read through a reference (it keeps &oString in a saved register for
    // the destructor, as in the original).
    TString8 &rString = oString;
    m_pBackdrop->SetTexture(rString.m_pBuffer);

    const TCHAR *const *pGroup = s_apszLoadingScreens[iGroup];
    pRoot->GetDimensions(fWidth, fHeight);
    m_pBackdrop->SetDimensions(fWidth, fHeight);
    m_iTextureLibrary = ATextureLibraryManager::ms_pSingleton->LoadLibrary(pGroup[3]);
    T2GUITextureSectionManager::UpdateMaterials();

    // The icons and texts go under the GUI system's root element.
    T2GUIElement *pParent = AGUISystem::ms_pSingleton->m_pRootElement;
    T2GUITextureSection *pEntry = T2GUITextureSectionManager::GetTextureSection(pGroup[0]);
    m_pEntryCC = pEntry;
    const TFLOAT fOne = 1.0f;
    m_pIcon1 = new T2GUIRectangle();
    m_pIcon1->Create(pEntry->GetWidth(), pEntry->GetHeight());
    m_pIcon1->SetMaterial(pEntry);
    m_pIcon1->m_iPivot = m_pIcon1->m_iAnchor = (iSeven = 7);

    pEntry = T2GUITextureSectionManager::GetTextureSection(pGroup[1]);
    m_pIconSection = pEntry;
    m_pIconBC = new T2GUIRectangle();
    m_pIconBC->Create(pEntry->GetWidth(), pEntry->GetHeight());
    m_pIconBC->SetMaterial(pEntry);
    m_pIconBC->m_iPivot = m_pIconBC->m_iAnchor = iSeven;

    pEntry = T2GUITextureSectionManager::GetTextureSection(pGroup[2]);
    m_pIcon2 = new T2GUIRectangle();
    m_pIcon2->Create(pEntry->GetWidth(), pEntry->GetHeight());
    m_pIcon2->SetMaterial(pEntry);
    m_pIcon2->m_iPivot = m_pIcon2->m_iAnchor = iSeven;

    pParent->AddChildTail(m_pIconBC);
    pParent->AddChildTail(m_pIcon2);
    pParent->AddChildTail(m_pIcon1);

    void *pName = GetLevelName(m_oLoadParams.m_iLevel);
    T2GUIFont *pFontCC = g_pLargeFont;
    T2GUITextBox *pText = new T2GUITextBox();
    m_pNameText = pText;
    pText->SetFont(pFontCC, pFontCC->GetTextWidth((const TWCHAR *)pName, fOne));
    m_pNameText->SetText((const TWCHAR *)pName);
    m_pNameText->SetAlignment(1);
    pParent->AddChildTail(m_pNameText);
    m_pNameText->GetDimensions(fWidth, fHeight);
    m_pNameText->m_iColour = iColour;

    TFLOAT fScale = pFontCC->GetLineHeight();
    void *pString = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_LOADING_WAIT);
    T2GUITextBox *pText2 = new T2GUITextBox();
    T2GUIFont *pFontC0 = g_pMenuFont;
    m_pSecondText = pText2;
    pText2->SetFont(pFontC0, pFontC0->GetTextWidth((const TWCHAR *)pString, fOne));
    m_pSecondText->SetText((const TWCHAR *)pString);
    m_pSecondText->SetTransform(0.0f, fScale * 0.75f, 0.0f);
    m_pSecondText->SetAlignment(1);
    pParent->AddChildTail(m_pSecondText);
    m_pSecondText->m_iColour = iColour;

    m_iSavedJoinMode = AJoinManager::ms_pSingleton->m_iJoinMode;
    AJoinManager::ms_pSingleton->m_iJoinMode = 1;
}

void ALoadingScreenState::OnRemoval()
{
    g_oTheApp.ShowDebugDisplay(m_iSavedFlag);
    AGameState::OnRemoval();

    if (m_pNameText) {
        m_pNameText->RemoveFromParent();
        delete m_pNameText;
        m_pNameText = TNULL;
    }
    if (m_pSecondText) {
        m_pSecondText->RemoveFromParent();
        delete m_pSecondText;
        m_pSecondText = TNULL;
    }
    if (m_pBackdrop) {
        m_pBackdrop->RemoveFromParent();
        delete m_pBackdrop;
        m_pBackdrop = TNULL;
    }
    if (m_pIcon1) {
        m_pIcon1->RemoveFromParent();
        delete m_pIcon1;
        m_pIcon1 = TNULL;
    }
    if (m_pIcon2) {
        m_pIcon2->RemoveFromParent();
        delete m_pIcon2;
        m_pIcon2 = TNULL;
    }
    if (m_pIconBC) {
        m_pIconBC->RemoveFromParent();
        delete m_pIconBC;
        m_pIconBC = TNULL;
    }

    ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iTextureLibrary);
    m_iTextureLibrary = 0;
    T2GUITextureSectionManager::UpdateMaterials();
    AJoinManager::ms_pSingleton->m_iJoinMode = m_iSavedJoinMode;
}

void ALoadingScreenState::SetProgress(TFLOAT a_fDeltaTime)
{
    TFLOAT fVar = a_fDeltaTime;
    TMath::Clip(fVar, 0.0f, 1.0f);
    fVar *= 0.9f;

    TFLOAT fWidth = m_pIconSection->GetWidth();
    TFLOAT fHeight = m_pIconSection->GetHeight();
    TFLOAT fNegHalfWidth = -fWidth * 0.5f;

    m_pIcon1->SetTransform(fWidth * fVar + fNegHalfWidth, 0.0f, 0.0f);
    m_pIcon2->SetTransform(fWidth * 0.5f, 0.0f, 0.0f);

    fWidth *= fVar;
    m_pIconBC->SetDimensions(fWidth, fHeight);
    m_pIconBC->SetTransform(fWidth * 0.5f + fNegHalfWidth, 0.0f, 0.0f);

    TVector2 aUV0(m_pIconSection->m_fU0, m_pIconSection->m_fV0);
    TVector2 aUV1(m_pIconSection->m_fU1, m_pIconSection->m_fV1);
    TVector2 aUV2(m_pIconSection->m_fU2, m_pIconSection->m_fV2);
    TVector2 aUV3(m_pIconSection->m_fU3, m_pIconSection->m_fV3);
    TFLOAT fCorrection = (aUV1.x - aUV0.x) * (1.0f - fVar);
    aUV1.x -= fCorrection;
    aUV2.x -= fCorrection;
    m_pIconBC->SetUV(&aUV0, &aUV1, &aUV2, &aUV3);
}

TBOOL ALoadingScreenState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TFLOAT fScale = 0.0f;
    if (m_pLevelWorld->m_iLoadingStep) {
        TINT iDivisor = 0x21;
        fScale = (TFLOAT)m_pLevelWorld->m_iLoadingStep / (TFLOAT)iDivisor;
    }

    SetProgress(fScale);

    if (m_pLevelWorld->UpdateLoading(a_fDeltaTime)) {
        m_pLevelWorld->PrintLoadingTimes();
        ANTWorldGameState *pNew = (ANTWorldGameState *)m_pNextClass->CreateObject();
        pNew->m_pLevelWorld = m_pLevelWorld;
        m_pLevelWorld = TNULL;
        AGameStateController::ms_pSingleton->Shutdown();
        AGameStateController::ms_pSingleton->PushState(pNew);
        return TFALSE;
    }

    return AGameState::OnUpdate(a_fDeltaTime);
}

void ALoadingScreenState::OnActivate()
{
    AGameState::OnActivate();
}

void ALoadingScreenState::OnDeactivate()
{
    AGameState::OnDeactivate();
}
