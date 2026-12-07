// Unit 0x7F1D5DCC-0x7F1D7108: AWeaponUpgradeState
// (include/game/AWeaponUpgradeState.h).

#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc";
// the four player names come from the stripped inline functions in the
// class header, then TTextureFactory.h's two HAL names.
#include "toshi/TRenderName.h"
#include "game/AWeaponUpgradeState.h"
#include "game/TUnk7F1D4124.h"
#include "game/AGameLoader.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "toshi/TTextureFactory.h"

TDEFINE_CLASS(AWeaponUpgradeState, ANTGameState, 0, 4);

AWeaponUpgradeState::AWeaponUpgradeState()
    : m_pUnk58(TNULL), m_pUnk5C(TNULL), m_pUnk60(TNULL), m_iUnk64(0), m_iUnk68(2), m_fUnk6C(0.0f), m_iUnk70(2), m_iUnk74(0)
{
    TBOOL bCreated = TTRUE;
    if (TUnk80195D14::ms_pSingleton == TNULL)
        bCreated = TFALSE;
    if (bCreated == TTRUE)
        TUnk80195D14::ms_pSingleton->Unk7F1C7568();

    TUnk801956AC *pInput = TUnk801956AC::ms_pSingleton;
    void *pMap;
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "GoddardInterfaceMap");
        pMap = pInput->GetInputMap(oName);
    }
    m_pInputMap = pMap;
}

AWeaponUpgradeState::~AWeaponUpgradeState()
{
}

TBOOL AWeaponUpgradeState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iUnk68 != 2) {
        if (m_iUnk68 == 1)
            AGameLoader::Unk7F00FE58(0x12, 0);
        else {
            g_oTheApp.SetUnk74(1);
            Unk7F0111E8();
        }
        return TTRUE;
    }

    if (m_pUnk5C != TNULL) {
        m_fUnk6C += 2.0f * a_fDeltaTime;
        Unk7F28FBE8(&m_fUnk6C);

        TFLOAT fValue = (Unk7F312390(m_fUnk6C) + 1.0f) * 0.5f;
        TFLOAT fFloor = 0.2f;
        // Near miss: the original schedules `slwi r9,r9,8` before the `oris`.
        fValue = TMath::Max(fFloor, fValue);
        TINT iColour = (TINT)(fValue * 255.0f);
        m_pUnk5C->m_iUnk3C = (iColour << 24) | ((iColour << 8) | 0xFF00FF);
    }

    return AGameState::OnUpdate(a_fDeltaTime);
}

void AWeaponUpgradeState::OnInsertion()
{
    AGameState::OnInsertion();
    TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pInputMap);

    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);

    m_pUnk58 = new TUnk7F2AE338();
    m_pUnk58->Unk7F1D6DC8();
    lbl_80196140->m_pRootElement->AddChildHead(m_pUnk58);

    m_pUnk5C = new TUnk7F2AE338();
    m_pUnk5C->Unk7F1D6ED8(&m_fUnk6C);
    lbl_80196140->m_pRootElement->Unk7F2AC3C0(m_pUnk5C, m_pUnk58);

    m_pUnk60 = new TUnk7F1D06E4(this);

    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight);
    m_pUnk60->Unk12();

    m_iUnk74 = (TINT)TUnk80195958::ms_pSingleton->m_HUDParams.m_uiFlags;
    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(0);

    TUnk80195710::ms_pSingleton->m_iUnk44 = 0;
    ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"), 1);
    ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 1);

    if (TUnk80195678::IsSingletonCreated())
        TUnk80195678::ms_pSingleton->m_iUnk14 = 1;

    TUnk801956AC::ms_pSingleton->Unk7F02D4A8();
    TUnk80195C40::ms_pSingleton->Unk7F194F14();

    TUnk80195D1C::ms_pSingleton->m_aiNew = TUnk80195D1C::ms_pSingleton->m_aiOld;
}

void AWeaponUpgradeState::OnRemoval()
{
    if (m_pUnk58 != TNULL) {
        m_pUnk58->RemoveFromParent();
        delete m_pUnk58;
        m_pUnk58 = TNULL;
    }

    if (m_pUnk5C != TNULL) {
        m_pUnk5C->RemoveFromParent();
        delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }

    if (m_pUnk60 != TNULL) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
        m_pUnk60 = TNULL;
    }

    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(m_iUnk74);

    TUnk80195710::ms_pSingleton->m_iUnk44 = 1;
    ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"), 0);
    ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 0);

    if (TUnk80195678::IsSingletonCreated())
        TUnk80195678::ms_pSingleton->m_iUnk14 = 0;

    AGameState::OnRemoval();
}

void AWeaponUpgradeState::OnActivate()
{
    TUnk801956D8::ms_pSingleton->m_iUnkD0 = 2;
    AGameState::OnActivate();
    g_oTheApp.SetUnk74(0);
}

void AWeaponUpgradeState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

void AWeaponUpgradeState::Unk7F1D65A8()
{
    if (m_pUnk60 != TNULL) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
    }

    m_pUnk60 = new TUnk7F1D41B4(this);

    TFLOAT fWidth, fHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight);
    m_pUnk60->Unk12();
    m_pUnk58->m_iUnk3C = -1;
    m_iUnk70 = 2;
}

void AWeaponUpgradeState::Unk7F1D66C0()
{
    if (m_pUnk60 != TNULL) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
    }

    m_pUnk60 = new TUnk7F1D517C(this, T2Locale::ms_pSingleton->GetString(0x152), 2, 0xA);

    TFLOAT fWidth, fHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight * 0.5f);
    m_pUnk60->Unk12();
    m_iUnk70 = 0;
}

void AWeaponUpgradeState::Unk7F1D67F8()
{
    if (m_pUnk60 != TNULL) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
    }

    m_pUnk60 = new TUnk7F1D517C(this, T2Locale::ms_pSingleton->GetString(0x153), 2, 0xA);

    TFLOAT fWidth, fHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight * 0.5f);
    m_pUnk60->Unk12();
    m_iUnk70 = 1;
}

void AWeaponUpgradeState::Unk7F1D6930()
{
    if (m_pUnk60 != TNULL) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
    }

    m_pUnk60 = new TUnk7F1D0704(this);

    TFLOAT fWidth, fHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight);
    m_pUnk60->Unk12();
    m_pUnk58->m_iUnk3C = -1;
    m_iUnk70 = 2;
}

void AWeaponUpgradeState::Unk7F1D6A58(TINT a_iUnk)
{
    if (m_pUnk60 != TNULL) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
    }
    m_pUnk60 = new TUnk7F1D0750(this, a_iUnk);

    TFLOAT fWidth, fHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight);
    m_pUnk60->Unk12();
    m_pUnk58->m_iUnk3C = -1;
    m_iUnk70 = 2;
}

void AWeaponUpgradeState::Unk7F1D6B78(TINT a_iUnk)
{
    TINT iPage = m_iUnk68;
    if (iPage != 2)
        return;

    switch (a_iUnk) {
    case 0:
        Unk7F1D66C0();
        break;
    case 1:
        Unk7F1D67F8();
        break;
    case 10:
        if (m_iUnk70 == 1) {
            TUnk80195C40::ms_pSingleton->Unk7F194F3C();
            TUnk80195D1C::ms_pSingleton->m_aiOld = TUnk80195D1C::ms_pSingleton->m_aiNew;
            TUnk80195D1C::ms_pSingleton->Unk7F1C7934();
        } else if (m_iUnk70 == 0) {
            TUnk80195C40::ms_pSingleton->Unk7F194F14();
            TUnk80195D1C::ms_pSingleton->m_aiNew = TUnk80195D1C::ms_pSingleton->m_aiOld;
        }
    case 7:
    case 8:
    case 9:
        Unk7F1D6930();
        break;
    case 2:
    case 11:
        Unk7F1D65A8();
        break;
    case 3:
    case 4:
        Unk7F1D6A58(a_iUnk == 4);
        break;
    case 5:
        m_pUnk58->m_iUnk3C = -1;
        g_oTheApp.SetUnk78(0);
        m_iUnk70 = iPage;
        g_oTheApp.SetUnk74(1);
        Unk7F0111E8();
        break;
    case 6:
        m_pUnk58->m_iUnk3C = 0xFF;
        m_iUnk68 = 1;
        g_oTheApp.SetUnk78(0);
        g_oTheApp.SetUnk74(0);
        m_iUnk70 = 2;
        break;
    }
}

TBOOL AWeaponUpgradeState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_pUnk60 != TNULL && m_pUnk60->Unk11(a_iCommand, a_pEvent) != 0) {
        Unk7F1D6B78(m_pUnk60->Unk13());
        return TTRUE;
    }
    return TFALSE;
}

void TUnk7F2AE338::Unk7F1D6DC8()
{
    TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    TUnk7F2AECAC *pEntry = Unk7F2AECAC("MetalChunk");
    pEntry->m_pUnk18->Unk7(6);
    this->Unk7F2AE3F0(4);
    this->m_pUnk4C = pEntry->m_pUnk18;
    this->m_iUnk3C = -1;
    TVector2 *pPositions = (TVector2 *)this->m_pFloats54;
    pPositions[0].Set(0.0f, 0.0f);
    pPositions[1].Set(fWidth, 0.0f);
    pPositions[2].Set(0.0f, fHeight);
    pPositions[3].Set(fWidth, fHeight);
    TVector2 *pUVs = (TVector2 *)this->m_pFloats58;
    pUVs[0].Set(0.0f, 0.0f);
    pUVs[1].Set(4.0f, 0.0f);
    pUVs[2].Set(0.0f, 4.0f);
    pUVs[3].Set(4.0f, 4.0f);

    this->m_iUnk2C = 0;
    this->m_iUnk30 = 0;
}

void TUnk7F2AE338::Unk7F1D6ED8(TFLOAT *a_pfValue)
{
    TUnk7F2AECAC *pEntry;
    TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    pEntry = Unk7F2AECAC("MetalOverlay");
    this->Unk7F2AE3F0(4);
    this->m_pUnk4C = pEntry->m_pUnk18;
    *a_pfValue = 0.0f;
    TINT iColour = (TINT)(255.0f * Unk7F312390(0.0f));
    this->m_iUnk3C = (iColour << 24) | (iColour << 16) | (iColour << 8) | 0xFF;

    TFLOAT fX = fWidth * 0.5f;
    TFLOAT fY = fHeight * 0.5f;
    TVector2 *pPositions = (TVector2 *)this->m_pFloats54;
    pPositions[0].Set(-fX, -fY);
    pPositions[1].Set(fX, -fY);
    pPositions[2].Set(-fX, fY);
    pPositions[3].Set(fX, fY);
    TVector2 *pUVs = (TVector2 *)this->m_pFloats58;
    pUVs[0].Set(0.0f, 0.0f);
    pUVs[1].Set(1.0f, 0.0f);
    pUVs[2].Set(0.0f, 1.0f);
    pUVs[3].Set(1.0f, 1.0f);
}
