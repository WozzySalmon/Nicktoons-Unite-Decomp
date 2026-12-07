// Unit 0x7F1D517C-0x7F1D5DCC (was game/Unk7F1D517C.cpp): the info box
// TUnk7F1D517C (named after its constructor) and AWeaponUpgradeInfoState
// (include/game/AWeaponUpgradeInfoState.h).

#include <new>
// Its "[ERROR] %s is to long..." is the second string of this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "toshi/TPString8.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/TUnk80195C40.h"

// The text ids of the 16 upgrades (include/game/TUnk8009A1E8.h); the second
// pair is used when the upgrade belongs to a character the player has.
static const TUpgradeText ms_aUpgradeText[16] = {
    { 0x403, 0x77, 0x139, 0x77 }, { 0x13A, 0x76, 0x13B, 0x76 },
    { 0x13C, 0x76, 0x13D, 0x76 }, { 0x13E, 0x77, 0x13F, 0x76 },
    { 0x402, 0x78, 0x140, 0x77 }, { 0x141, 0x78, 0x142, 0x78 },
    { 0x401, 0x78, 0x143, 0x78 }, { 0x400, 0x77, 0x144, 0x76 },
    { 0x3F9, 0x77, 0x3FA, 0x77 }, { 0x3FB, 0x78, 0x145, 0x77 },
    { 0x3FC, 0x78, 0x3FD, 0x78 }, { 0x3FE, 0x77, 0x3FF, 0x76 },
    { 0x404, 0x77, 0x146, 0x77 }, { 0x147, 0x77, 0x148, 0x77 },
    { 0x406, 0x77, 0x149, 0x76 }, { 0x405, 0x78, 0x14A, 0x77 },
};

extern TCHAR lbl_800A5004[];
// The format of the wide text: "%s\n%s" as 16-bit characters.
static const TWCHAR ms_wszFormat[] = { '%', 's', '\n', '%', 's', 0 };

// The GUI element's vtable pointer is the last word of its own data (0x48).
TUnk7F1D517C::TUnk7F1D517C(void *a_pUnk, const TWCHAR *a_wszText, TINT a_iUnk1, TINT a_iUnk2)
    : TUnk7F1CEFE4(a_pUnk), m_iUnk50(1), m_iUnk54(0xD), m_iUnk68(a_iUnk1), m_iUnk6C(a_iUnk2)
{
    m_pUnk58 = TNULL;
    m_pUnk5C = TNULL;
    TUtil::MemClear(&m_pUnk60, 8);
    Create(1, a_wszText, a_iUnk1, a_iUnk2);
}

void TUnk7F1D517C::Create(TINT a_iUnk, const TWCHAR *a_wszText, TINT a_iUnk1, TINT a_iUnk2)
{
    const TWCHAR *pName = a_wszText;
    TINT iFirst = a_iUnk1;
    TINT iSecond = a_iUnk2;
    TUnk7F21A4EC *pPicture = (TUnk7F21A4EC *)TMalloc(sizeof(TUnk7F21A4EC));
    pPicture->Create(-1, 0xFF, 0, 1, &lbl_800A5004, 0.0f);
    m_pUnk58 = pPicture;
    AddChildTail(m_pUnk58);

    TUnk7F2AE940 *pText = new TUnk7F2AE940();
    m_pUnk5C = pText;
    void *pNameArg = const_cast<TWCHAR *>(pName);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    TFLOAT fWidth = pFont->GetWidth(pName, 1.0f);
    Unk7F2AE9D0(pText, pFont, fWidth);
    pText->m_pUnk4C = pNameArg;
    pText->m_iUnk5C = 1;
    m_pUnk58->m_pUnk9C->AddChildTail(pText);
    TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pUnk4C);

    if (m_iUnk50 == 1) {
        const TWCHAR *pName = T2Locale::ms_pSingleton->GetString(0x156);
        m_pUnk60 = (TUnk7F203B2C *)TMalloc(sizeof(TUnk7F203B2C));
        m_pUnk60->Create(iSecond, pName, 1.0f);
        m_pUnk60->Unk7F203D2C();
        m_pUnk58->m_pUnk9C->AddChildTail(m_pUnk60);

        pName = T2Locale::ms_pSingleton->GetString(0x157);
        m_pUnk64 = (TUnk7F203B2C *)TMalloc(sizeof(TUnk7F203B2C));
        m_pUnk64->Create(iFirst, pName, 1.0f);
        m_pUnk64->Unk7F203D2C();
        m_pUnk58->m_pUnk9C->AddChildTail(m_pUnk64);
    }

    if (m_iUnk50 == 1) {
        m_pUnk5C->m_iUnk30 = m_pUnk5C->m_iUnk2C = 4;
        m_pUnk64->m_iUnk30 = 8;
        m_pUnk64->m_iUnk2C = 7;
        m_pUnk64->Unk7F2AC944(-5.0f, 1.0f, 1.0f);
        m_pUnk60->m_iUnk30 = 6;
        m_pUnk60->m_iUnk2C = 7;
        m_pUnk60->Unk7F2AC944(5.0f, 1.0f, 1.0f);
    } else if (m_iUnk50 == 0) {
        m_pUnk5C->m_iUnk30 = m_pUnk5C->m_iUnk2C = 4;
    }
    TUnk801956AC::ms_pSingleton->Unk7F02D4A8();
}

TUnk7F1D517C::~TUnk7F1D517C()
{
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    m_pUnk5C->RemoveFromParent();
    delete m_pUnk5C;
    m_pUnk5C = TNULL;
    m_pUnk58->RemoveFromParent();
    delete m_pUnk58;
    m_pUnk58 = TNULL;
}

void TUnk7F1D517C::Unk12()
{
    TFLOAT fX, fY;
    GetDimensions(fX, fY);
    m_pUnk58->SetDimensions(fX, fY);
    TFLOAT fWidth;
    TFLOAT fUnk;
    m_pUnk58->Unk7F21AF44(fWidth, fUnk);
    TUnk7F2AE940 *pText = m_pUnk5C;
    TINT iShown = 1;
    TFLOAT fNewWidth = fX - (fWidth + fWidth);
    fX = fNewWidth;
    pText->m_fUnk34 = fNewWidth;
    pText->m_iUnk5C = iShown;
}

void TUnk7F1D517C::Tick(TFLOAT a_fDeltaTime)
{
}

TBOOL TUnk7F1D517C::Unk11(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_iUnk50 == 1) {
        if (m_iUnk68 == a_iCommand) {
            m_pUnk4C->Unk7F1D6B78(0xB);
            return TTRUE;
        }
        if (m_iUnk6C == a_iCommand) {
            m_pUnk4C->Unk7F1D6B78(0xA);
            return TTRUE;
        }
    }
    return TFALSE;
}

TINT TUnk7F1D517C::Unk13()
{
    return m_iUnk54;
}

AWeaponUpgradeInfoState::AWeaponUpgradeInfoState()
    : m_iUnk58(0), m_pUnk5C(TNULL), m_pUnk60(TNULL), m_pUnk68(TNULL)
{
    // Stored after the string is released: a local.
    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GoddardInterfaceMap"));
    m_pInputMap = pInputMap;
}

TDEFINE_CLASS(AWeaponUpgradeInfoState, ANTGameState, 0x0, 4);

// Inline functions, written out of line after the static initialiser by GCC.

AWeaponUpgradeInfoState::~AWeaponUpgradeInfoState()
{
}

TBOOL AWeaponUpgradeInfoState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iUnk58 != 0) {
        Unk7F0111E8();
        return TTRUE;
    }

    return AGameState::OnUpdate(a_fDeltaTime);
}

void AWeaponUpgradeInfoState::Unk7F1D5854(TINT a_iIndex, const TCHAR *a_szName)
{
    m_iUnk2C4 = a_iIndex;
    m_strUnk2C8 = a_szName;
}

void AWeaponUpgradeInfoState::OnInsertion()
{
    AGameState::OnInsertion();

    TFLOAT fWidth, fHeight;
    TINT iIndex = m_iUnk2C4;
    TUnkGUIElement *pRoot = (TUnkGUIElement *)TUnk801956D8::ms_pSingleton->m_pUnkCC;
    pRoot->GetDimensions(fWidth, fHeight);
    TFLOAT fZero = 0.0f;

    m_pUnk5C = new TUnk7F2AE940();
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    TINT iId, iName;
    if (pManager->Unk7F196290(TUnk80195C40::Unk7F196500(iIndex), iIndex) == 1) {
        iId = ms_aUpgradeText[iIndex].m_iId2;
        iName = ms_aUpgradeText[iIndex].m_iName2;
    } else {
        iId = ms_aUpgradeText[iIndex].m_iId1;
        iName = ms_aUpgradeText[iIndex].m_iName1;
    }
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(iId);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(iName);
    TStringManager::String16Format(m_wszText, 0x12C, ms_wszFormat, pText1, pText2);

    Unk7F2AE9D0(m_pUnk5C, TUnk801956C0::ms_pSingleton, fWidth * 0.7f);
    m_pUnk5C->m_pUnk4C = m_wszText;
    m_pUnk5C->m_iUnk5C = 1;
    m_pUnk5C->m_iUnk30 = m_pUnk5C->m_iUnk2C = 4;
    m_pUnk5C->Unk7F2AC944(fZero, 15.0f, fZero);

    TFLOAT fWidth2, fHeight2;
    m_pUnk5C->GetDimensions(fWidth2, fHeight2);
    m_pUnk60 = new TUnk7F2AE5C0();
    Unk7F2AE640(m_pUnk60, fWidth * 0.85f, fHeight2 + 116.0f);
    m_pUnk60->m_iUnk30 = m_pUnk60->m_iUnk2C = 4;
    m_pUnk60->m_iUnk3C = -0x100;
    m_pUnk60->m_uiFlags |= 1;

    m_pUnk68 = (TUnk7F21A4EC *)TMalloc(sizeof(TUnk7F21A4EC));
    m_pUnk68->Create(-1, 0xFF, 1, 1, &lbl_800A5004, 0.0f);
    m_pUnk64 = new TUnk7F2AE5C0();
    Unk7F2AE640(m_pUnk64, 48.0f, 48.0f);
    m_pUnk64->m_iUnk30 = m_pUnk64->m_iUnk2C = 1;
    Unk7F2AE710(m_pUnk64, Unk7F2AECAC(m_strUnk2C8.m_pBuffer));
    m_pUnk64->Unk7F2AC944(fZero, 15.0f, fZero);

    m_pUnk60->AddChildTail(m_pUnk68);
    m_pUnk60->AddChildTail(m_pUnk5C);
    m_pUnk60->AddChildTail(m_pUnk64);
    pRoot->AddChildTail(m_pUnk60);
    m_pUnk68->Unk7F21B3FC();
}

void AWeaponUpgradeInfoState::OnRemoval()
{
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    AGameState::OnRemoval();
}

void AWeaponUpgradeInfoState::OnActivate()
{
}

void AWeaponUpgradeInfoState::OnDeactivate()
{
}

TBOOL AWeaponUpgradeInfoState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType == 0) {
        m_iUnk58 = TTRUE;
        return TTRUE;
    }

    return TFALSE;
}
