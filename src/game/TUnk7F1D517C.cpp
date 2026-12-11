// Unit 0x7F1D517C-0x7F1D56A0: TUnk7F1D517C, the upgrade info text box, split from game/AWeaponUpgradeInfoState.cpp.
#include <new>
// Its "[ERROR] %s is to long..." is the second string of this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "toshi/TPString8.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/TUnk80195C40.h"

// The GUI element's vtable pointer is the last word of its own data (0x48).
extern TCHAR lbl_800A5004[];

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
        m_pUnk60 = new TUnk7F203B2C(iSecond, pName, 1.0f);
        m_pUnk60->Unk7F203D2C();
        m_pUnk58->m_pUnk9C->AddChildTail(m_pUnk60);

        pName = T2Locale::ms_pSingleton->GetString(0x157);
        m_pUnk64 = new TUnk7F203B2C(iFirst, pName, 1.0f);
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
    m_pUnk58->RemoveFromParent();
    delete m_pUnk58;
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
