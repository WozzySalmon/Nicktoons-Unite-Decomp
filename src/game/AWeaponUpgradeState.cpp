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

inline TUnk7F1D06E4::TUnk7F1D06E4(AWeaponUpgradeState *a_pState)
    : TUnk7F1CF054(a_pState)
{
}

inline TUnk7F1D0704::TUnk7F1D0704(AWeaponUpgradeState *a_pState)
    : TUnk7F1CF054(a_pState)
{
}

AWeaponUpgradeState::AWeaponUpgradeState()
{
    m_fUnk6C = 0.0f;
    m_iUnk70 = 2;
    m_pUnk58 = TNULL;
    m_pUnk5C = TNULL;
    m_pUnk60 = TNULL;
    m_iUnk64 = 0;
    m_iUnk74 = 0;
    m_iUnk68 = m_iUnk70;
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
        TFLOAT fColour = TMath::Max(fFloor, fValue);
        TFLOAT fCopy = fColour;
        TINT iColour = (TINT)(fCopy * 255.0f);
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

    void *pMemory = TMalloc(0xEC, TNULL, TNULL, -1);
    m_pUnk60 = new (pMemory) TUnk7F1D06E4(this);

    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight);
    m_pUnk60->Unk12();

    m_iUnk74 = (TINT)TUnk80195958::ms_pSingleton->m_HUDParams.m_uiFlags;
    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(0);

    TUnk80195710::ms_pSingleton->m_iUnk44 = 0;
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame");
        ASoundManager::ms_pSingleton->Unk7F03E060(oName, 1);
    }
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music");
        ASoundManager::ms_pSingleton->Unk7F03E060(oName, 1);
    }

    if (TUnk80195678::ms_pSingleton != TNULL)
        TUnk80195678::ms_pSingleton->m_iUnk14 = 1;

    TUnk801956AC::ms_pSingleton->Unk7F02D4A8();
    TUnk80195C40::ms_pSingleton->Unk7F194F14();

    TUnk80195D1C *pControllers = TUnk80195D1C::ms_pSingleton;
    TINT i0 = pControllers->m_aiOld[0];
    TINT i1 = pControllers->m_aiOld[1];
    TINT i2 = pControllers->m_aiOld[2];
    TINT i3 = pControllers->m_aiOld[3];
    pControllers->m_aiNew[0] = i0;
    pControllers->m_aiNew[1] = i1;
    pControllers->m_aiNew[2] = i2;
    pControllers->m_aiNew[3] = i3;
}

void AWeaponUpgradeState::OnRemoval()
{
    if (m_pUnk58 != TNULL) {
        m_pUnk58->Unk7F2AC218();
        m_pUnk58->m_pParent = TNULL;
    }
    if (m_pUnk58 != TNULL)
        delete m_pUnk58;
    m_pUnk58 = TNULL;

    if (m_pUnk5C != TNULL) {
        m_pUnk5C->Unk7F2AC218();
        m_pUnk5C->m_pParent = TNULL;
    }
    if (m_pUnk5C != TNULL)
        delete m_pUnk5C;
    m_pUnk5C = TNULL;

    if (m_pUnk60 != TNULL) {
        m_pUnk60->Unk7F2AC218();
        m_pUnk60->m_pParent = TNULL;
    }
    if (m_pUnk60 != TNULL)
        delete m_pUnk60;
    m_pUnk60 = TNULL;

    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(m_iUnk74);

    TUnk80195710::ms_pSingleton->m_iUnk44 = 1;
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame");
        ASoundManager::ms_pSingleton->Unk7F03E060(oName, 0);
    }
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music");
        ASoundManager::ms_pSingleton->Unk7F03E060(oName, 0);
    }

    if (TUnk80195678::ms_pSingleton != TNULL)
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
        m_pUnk60->Unk7F2AC218();
        m_pUnk60->m_pParent = TNULL;
        delete m_pUnk60;
    }

    m_pUnk60 = new (TMalloc(0x80, TNULL, TNULL, -1)) TUnk7F1D41B4(this);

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
        m_pUnk60->Unk7F2AC218();
        m_pUnk60->m_pParent = TNULL;
        delete m_pUnk60;
    }

    TWCHAR *pString = T2Locale::ms_pSingleton->GetString(0x152);
    m_pUnk60 = new TUnk7F1D517C(this, pString, 2, 0xA);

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
        m_pUnk60->Unk7F2AC218();
        m_pUnk60->m_pParent = TNULL;
        delete m_pUnk60;
    }

    TWCHAR *pString = T2Locale::ms_pSingleton->GetString(0x153);
    m_pUnk60 = new TUnk7F1D517C(this, pString, 2, 0xA);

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
        m_pUnk60->Unk7F2AC218();
        m_pUnk60->m_pParent = TNULL;
        delete m_pUnk60;
    }

    void *pMemory = TMalloc(0xEC, TNULL, TNULL, -1);
    m_pUnk60 = new (pMemory) TUnk7F1D0704(this);

    TUnkGUIElement *pParent = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fWidth, fHeight;
    pParent->GetDimensions(fWidth, fHeight);
    pParent->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight);
    m_pUnk60->Unk12();
    m_pUnk58->m_iUnk3C = -1;
    m_iUnk70 = 2;
}

void AWeaponUpgradeState::Unk7F1D6A58(TINT a_iUnk)
{
    if (m_pUnk60 != TNULL) {
        m_pUnk60->Unk7F2AC218();
        m_pUnk60->m_pParent = TNULL;
        delete m_pUnk60;
    }
    m_pUnk60 = new TUnk7F1D0750(this, a_iUnk);

    TUnkGUIElement *pParent = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fWidth, fHeight;
    pParent->GetDimensions(fWidth, fHeight);
    pParent->AddChildTail(m_pUnk60);
    m_pUnk60->SetDimensions(fWidth, fHeight);
    m_pUnk60->Unk12();
    m_pUnk58->m_iUnk3C = -1;
    m_iUnk70 = 2;
}

void AWeaponUpgradeState::Unk7F1D6B78(TINT a_iUnk)
{
    if (m_iUnk68 != 2)
        return;

    switch (a_iUnk) {
    case 0:
        Unk7F1D66C0();
        break;
    case 1:
        Unk7F1D67F8();
        break;
    case 2:
    case 11:
        Unk7F1D65A8();
        break;
    case 3:
    case 4:
        Unk7F1D6A58(a_iUnk);
        break;
    case 6:
    case 7:
        m_pUnk58->m_iUnk3C = 0xFF;
        m_iUnk68 = 1;
        g_oTheApp.SetUnk78(0);
        g_oTheApp.SetUnk74(0);
        m_iUnk70 = 2;
        break;
    case 5:
        m_pUnk58->m_iUnk3C = -1;
        g_oTheApp.SetUnk78(0);
        m_iUnk70 = m_iUnk68;
        g_oTheApp.SetUnk74(1);
        Unk7F0111E8();
        break;
    case 10:
        if (m_iUnk70 == 1) {
            TUnk80195C40::ms_pSingleton->Unk7F194F3C();
            TUnk80195D1C *pControllers = TUnk80195D1C::ms_pSingleton;
            TINT i0 = pControllers->m_aiNew[0];
            TINT i1 = pControllers->m_aiNew[1];
            TINT i2 = pControllers->m_aiNew[2];
            TINT i3 = pControllers->m_aiNew[3];
            pControllers->m_aiOld[0] = i0;
            pControllers->m_aiOld[1] = i1;
            pControllers->m_aiOld[2] = i2;
            pControllers->m_aiOld[3] = i3;
            pControllers->Unk7F1C7934();
        } else if (m_iUnk70 == 0) {
            TUnk80195C40::ms_pSingleton->Unk7F194F14();
            TUnk80195D1C *pControllers = TUnk80195D1C::ms_pSingleton;
            TINT i0 = pControllers->m_aiOld[0];
            TINT i1 = pControllers->m_aiOld[1];
            TINT i2 = pControllers->m_aiOld[2];
            TINT i3 = pControllers->m_aiOld[3];
            pControllers->m_aiNew[0] = i0;
            pControllers->m_aiNew[1] = i1;
            pControllers->m_aiNew[2] = i2;
            pControllers->m_aiNew[3] = i3;
        }
        Unk7F1D6930();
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
    TFLOAT *pf = this->m_pFloats54;
    TFLOAT *pf2 = this->m_pFloats58;
    this->m_pUnk4C = pEntry->m_pUnk18;
    this->m_iUnk3C = -1;

    pf[0] = 0.0f;
    pf[1] = 0.0f;
    pf[2] = fWidth;
    pf[3] = 0.0f;
    pf[4] = 0.0f;
    pf[5] = fHeight;
    pf[6] = fWidth;
    pf[7] = fHeight;

    pf2[0] = 0.0f;
    pf2[1] = 0.0f;
    pf2[2] = 4.0f;
    pf2[3] = 0.0f;
    pf2[4] = 0.0f;
    pf2[5] = 4.0f;
    pf2[6] = 4.0f;
    pf2[7] = 4.0f;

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
    TFLOAT *pf = this->m_pFloats54;
    TFLOAT *pf2 = this->m_pFloats58;
    pf[0] = -fX;
    pf[1] = -fY;
    pf[2] = fX;
    pf[3] = -fY;
    pf[4] = -fX;
    pf[5] = fY;
    pf[6] = fX;
    pf[7] = fY;

    pf2[0] = 0.0f;
    pf2[1] = 0.0f;
    pf2[2] = 1.0f;
    pf2[3] = 0.0f;
    pf2[4] = 0.0f;
    pf2[5] = 1.0f;
    pf2[6] = 1.0f;
    pf2[7] = 1.0f;
}
