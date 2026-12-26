// Unit 0x7F1D5DCC-0x7F1D7108: AWeaponUpgradeState
// (include/game/AWeaponUpgradeState.h).

#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc";
// the four player names come from the stripped inline functions in the
// class header, then TTextureFactory.h's two HAL names.
#include "toshi/TRenderName.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AGUIPictureEntry.h"
#include "game/AWeaponUpgradeInfoStripped.h"
#include "game/AGameLoader.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "toshi/TTextureFactory.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ALocaleString.h"

TDEFINE_CLASS(AWeaponUpgradeState, ANTGameState, 0, 4);

AWeaponUpgradeState::AWeaponUpgradeState()
    : m_pMetalBackground(TNULL), m_pBackground(TNULL), m_pPanel(TNULL), m_iUnk64(0), m_iPage(2), m_fUpgradeMeter(0.0f), m_iLastPage(2), m_iSavedHudFlags(0)
{
    TBOOL bCreated = TTRUE;
    if (APlayerManager::ms_pSingleton == TNULL)
        bCreated = TFALSE;
    if (bCreated == TTRUE)
        APlayerManager::ms_pSingleton->ReleaseAllButtons();

    AInputMapManager *pInput = AInputMapManager::ms_pSingleton;
    AInputMap *pMap;
    {
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), "GoddardInterfaceMap");
        pMap = pInput->FindMap(oName);
    }
    m_pInputMap = pMap;
}

AWeaponUpgradeState::~AWeaponUpgradeState()
{
}

TBOOL AWeaponUpgradeState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iPage != 2) {
        if (m_iPage == 1)
            AGameLoader::EndLevel(0x12, 0);
        else {
            g_oTheApp.SetInGame(1);
            RemoveSelf();
        }
        return TTRUE;
    }

    if (m_pBackground != TNULL) {
        m_fUpgradeMeter += 2.0f * a_fDeltaTime;
        TMath::NormaliseAngle(m_fUpgradeMeter);

        TFLOAT fValue = (cosf(m_fUpgradeMeter) + 1.0f) * 0.5f;
        TFLOAT fFloor = 0.2f;
        fValue = TMath::Max(fFloor, fValue);
        m_pBackground->m_iColour = MakeColourFromFloats(fValue, 1.0f, fValue, 1.0f);
    }

    return AGameState::OnUpdate(a_fDeltaTime);
}

void AWeaponUpgradeState::OnInsertion()
{
    AGameState::OnInsertion();
    AInputMapManager::ms_pSingleton->PushInputMap(m_pInputMap);

    TFLOAT fWidth, fHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fWidth, fHeight);

    m_pMetalBackground = new T2GUIPolygon();
    m_pMetalBackground->CreateMetalBackground();
    g_pT2GUI->m_pRootElement->AddChildHead(m_pMetalBackground);

    m_pBackground = new T2GUIPolygon();
    m_pBackground->CreateMetalOverlay(&m_fUpgradeMeter);
    g_pT2GUI->m_pRootElement->InsertChildAfter(m_pBackground, m_pMetalBackground);

    m_pPanel = new AUpgradeMainPanel(this);

    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    AGUISystem::ms_pSingleton->m_pRootElement->AddChildTail(m_pPanel);
    m_pPanel->SetDimensions(fWidth, fHeight);
    m_pPanel->Layout();

    m_iSavedHudFlags = (TINT)ANickToonsWorldState::ms_pSingleton->m_HUDParams.m_uiFlags;
    ANickToonsWorldState::ms_pSingleton->m_HUDParams.SetFlags(0);

    AMusicManager::ms_pSingleton->m_iPlaysNext = 0;
    ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame"), 1);
    ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"), 1);

    if (AAnimatableObjectManager::IsSingletonCreated())
        AAnimatableObjectManager::ms_pSingleton->m_iPaused = 1;

    AInputMapManager::ms_pSingleton->PopInputMap();
    AWeaponManager::ms_pSingleton->SaveState();

    ATokenManager::ms_pSingleton->m_aiNew = ATokenManager::ms_pSingleton->m_aiOld;
}

void AWeaponUpgradeState::OnRemoval()
{
    if (m_pMetalBackground != TNULL) {
        m_pMetalBackground->RemoveFromParent();
        delete m_pMetalBackground;
        m_pMetalBackground = TNULL;
    }

    if (m_pBackground != TNULL) {
        m_pBackground->RemoveFromParent();
        delete m_pBackground;
        m_pBackground = TNULL;
    }

    if (m_pPanel != TNULL) {
        m_pPanel->RemoveFromParent();
        delete m_pPanel;
        m_pPanel = TNULL;
    }

    ANickToonsWorldState::ms_pSingleton->m_HUDParams.SetFlags(m_iSavedHudFlags);

    AMusicManager::ms_pSingleton->m_iPlaysNext = 1;
    ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame"), 0);
    ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"), 0);

    if (AAnimatableObjectManager::IsSingletonCreated())
        AAnimatableObjectManager::ms_pSingleton->m_iPaused = 0;

    AGameState::OnRemoval();
}

void AWeaponUpgradeState::OnActivate()
{
    AGUISystem::ms_pSingleton->m_uiVisibleMask = 2;
    AGameState::OnActivate();
    g_oTheApp.SetInGame(0);
}

void AWeaponUpgradeState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

void AWeaponUpgradeState::ShowUpgradePage()
{
    if (m_pPanel != TNULL) {
        m_pPanel->RemoveFromParent();
        delete m_pPanel;
    }

    m_pPanel = new AUpgradeListsPanel(this);

    TFLOAT fWidth, fHeight;
    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    AGUISystem::ms_pSingleton->m_pRootElement->AddChildTail(m_pPanel);
    m_pPanel->SetDimensions(fWidth, fHeight);
    m_pPanel->Layout();
    m_pMetalBackground->m_iColour = -1;
    m_iLastPage = 2;
}

void AWeaponUpgradeState::ShowUndoQuestion()
{
    if (m_pPanel != TNULL) {
        m_pPanel->RemoveFromParent();
        delete m_pPanel;
    }

    m_pPanel = new AUpgradeQuestionPanel(this, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_GODDARD_CONFIRM_UPGRADE), 2, 0xA);

    TFLOAT fWidth, fHeight;
    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    AGUISystem::ms_pSingleton->m_pRootElement->AddChildTail(m_pPanel);
    m_pPanel->SetDimensions(fWidth, fHeight * 0.5f);
    m_pPanel->Layout();
    m_iLastPage = 0;
}

void AWeaponUpgradeState::ShowKeepQuestion()
{
    if (m_pPanel != TNULL) {
        m_pPanel->RemoveFromParent();
        delete m_pPanel;
    }

    m_pPanel = new AUpgradeQuestionPanel(this, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_GODDARD_CONFIRM_CANCELUPGRADE), 2, 0xA);

    TFLOAT fWidth, fHeight;
    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    AGUISystem::ms_pSingleton->m_pRootElement->AddChildTail(m_pPanel);
    m_pPanel->SetDimensions(fWidth, fHeight * 0.5f);
    m_pPanel->Layout();
    m_iLastPage = 1;
}

void AWeaponUpgradeState::ShowSavingPage()
{
    if (m_pPanel != TNULL) {
        m_pPanel->RemoveFromParent();
        delete m_pPanel;
    }

    m_pPanel = new AUpgradeSavingPanel(this);

    TFLOAT fWidth, fHeight;
    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    AGUISystem::ms_pSingleton->m_pRootElement->AddChildTail(m_pPanel);
    m_pPanel->SetDimensions(fWidth, fHeight);
    m_pPanel->Layout();
    m_pMetalBackground->m_iColour = -1;
    m_iLastPage = 2;
}

void AWeaponUpgradeState::ShowGoddardPage(TINT a_iSucceeded)
{
    if (m_pPanel != TNULL) {
        m_pPanel->RemoveFromParent();
        delete m_pPanel;
    }
    m_pPanel = new AUpgradeSavePanel(this, a_iSucceeded);

    TFLOAT fWidth, fHeight;
    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    AGUISystem::ms_pSingleton->m_pRootElement->AddChildTail(m_pPanel);
    m_pPanel->SetDimensions(fWidth, fHeight);
    m_pPanel->Layout();
    m_pMetalBackground->m_iColour = -1;
    m_iLastPage = 2;
}

void AWeaponUpgradeState::OnAnswer(TINT a_iUnk)
{
    TINT iPage = m_iPage;
    if (iPage != 2)
        return;

    switch (a_iUnk) {
    case 0:
        ShowUndoQuestion();
        break;
    case 1:
        ShowKeepQuestion();
        break;
    case 10:
        if (m_iLastPage == 1) {
            AWeaponManager::ms_pSingleton->RestoreState();
            ATokenManager::ms_pSingleton->m_aiOld = ATokenManager::ms_pSingleton->m_aiNew;
            ATokenManager::ms_pSingleton->StoreToSave();
        } else if (m_iLastPage == 0) {
            AWeaponManager::ms_pSingleton->SaveState();
            ATokenManager::ms_pSingleton->m_aiNew = ATokenManager::ms_pSingleton->m_aiOld;
        }
    case 7:
    case 8:
    case 9:
        ShowSavingPage();
        break;
    case 2:
    case 11:
        ShowUpgradePage();
        break;
    case 3:
    case 4:
        ShowGoddardPage(a_iUnk == 4);
        break;
    case 5:
        m_pMetalBackground->m_iColour = -1;
        g_oTheApp.SetPaused(0);
        m_iLastPage = iPage;
        g_oTheApp.SetInGame(1);
        RemoveSelf();
        break;
    case 6:
        m_pMetalBackground->m_iColour = 0xFF;
        m_iPage = 1;
        g_oTheApp.SetPaused(0);
        g_oTheApp.SetInGame(0);
        m_iLastPage = 2;
        break;
    }
}

TBOOL AWeaponUpgradeState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_pPanel != TNULL && m_pPanel->ProcessCommand(a_iCommand, a_pEvent) != 0) {
        OnAnswer(m_pPanel->GetAnswer());
        return TTRUE;
    }
    return TFALSE;
}

void T2GUIPolygon::CreateMetalBackground()
{
    T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    T2GUITextureSection *pEntry = T2GUITextureSectionManager::GetTextureSection("MetalChunk");
    pEntry->m_pMaterial->Unk7(6);
    this->CreateBuffers(4);
    this->m_pMaterial = pEntry->m_pMaterial;
    this->m_iColour = -1;
    TVector2 *pPositions = (TVector2 *)this->m_pVertices;
    pPositions[0].Set(0.0f, 0.0f);
    pPositions[1].Set(fWidth, 0.0f);
    pPositions[2].Set(0.0f, fHeight);
    pPositions[3].Set(fWidth, fHeight);
    TVector2 *pUVs = (TVector2 *)this->m_pUVs;
    pUVs[0].Set(0.0f, 0.0f);
    pUVs[1].Set(4.0f, 0.0f);
    pUVs[2].Set(0.0f, 4.0f);
    pUVs[3].Set(4.0f, 4.0f);

    this->m_iAnchor = 0;
    this->m_iPivot = 0;
}

void T2GUIPolygon::CreateMetalOverlay(TFLOAT *a_pfValue)
{
    T2GUITextureSection *pEntry;
    T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    pEntry = T2GUITextureSectionManager::GetTextureSection("MetalOverlay");
    this->CreateBuffers(4);
    this->m_pMaterial = pEntry->m_pMaterial;
    *a_pfValue = 0.0f;
    // A grey from the helper (alpha 1.0f): its 1.0f is pooled before 255.0f.
    TFLOAT fShade = cosf(0.0f);
    this->m_iColour = MakeColourFromFloats(fShade, fShade, fShade, 1.0f);

    TFLOAT fX = fWidth * 0.5f;
    TFLOAT fY = fHeight * 0.5f;
    TVector2 *pPositions = (TVector2 *)this->m_pVertices;
    pPositions[0].Set(-fX, -fY);
    pPositions[1].Set(fX, -fY);
    pPositions[2].Set(-fX, fY);
    pPositions[3].Set(fX, fY);
    TVector2 *pUVs = (TVector2 *)this->m_pUVs;
    pUVs[0].Set(0.0f, 0.0f);
    pUVs[1].Set(1.0f, 0.0f);
    pUVs[2].Set(0.0f, 1.0f);
    pUVs[3].Set(1.0f, 1.0f);
}
