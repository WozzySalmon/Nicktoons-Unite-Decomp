// Unit 0x7F21863C-0x7F21FFD0: GUI elements of the front end and sequences
// (the chapter title, the HUD icons) followed by the particle system
// manager.

#include <new>
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/TUnk7F218C84.h"

void *Unk7F2ADD64(const TCHAR *a_szName) __asm__("fn_7F2ADD64");
void Unk7F2ADDA4(void *a_pFont) __asm__("fn_7F2ADDA4");

// ---- TUnk7F218C84: the chapter title of ASSeqState ----

TUnk7F218C84::TUnk7F218C84()
{
    m_fUnk4C = 0.0f;
    m_pFont = TNULL;
    m_fUnk50 = 0.0f;
    m_pText = TNULL;
}

TUnk7F218C84::~TUnk7F218C84()
{
    if (m_pFont)
        Unk7F2ADDA4(m_pFont);
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
    }
}

void TUnk7F218C84::Render() {}

void TUnk7F218C84::Unk7F218D74(TFLOAT a_fScale)
{
    m_pFont = Unk7F2ADD64("Rekord_16");
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pText = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pText, m_pFont, a_fScale);
    m_pText->m_iUnk3C = -1;
    m_pText->m_iUnk30 = m_pText->m_iUnk2C = 4;
    AddChildTail(m_pText);
}

void TUnk7F218C84::Unk7F218E2C(TINT, TFLOAT a_fUnk, const TWCHAR *a_wszText)
{
    TUnk7F2AE940 *pText = m_pText;
    pText->m_pUnk4C = (void *)a_wszText;
    pText->m_iUnk5C = 1;
    m_fUnk50 = a_fUnk;
}

void TUnk7F218C84::Unk7F218E44(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk50 <= 0.0f)) {
        m_fUnk4C += a_fDeltaTime;
        if (!(m_fUnk4C <= m_fUnk50))
            Unk7F218E98();
    }
}

void TUnk7F218C84::Unk7F218E98()
{
    m_fUnk50 = 0.0f;
    m_fUnk4C = 0.0f;
}

// ---- TUnk7F21A4EC: the glowing picture with eight icons ----

void Unk7F209E5C(TUnkGUIElement *a_pElement) __asm__("fn_7F209E5C");

TUnk7F21A4EC::TUnk7F21A4EC(TINT a_iIconColour, TINT a_iGlowColour, TINT a_iUnk98, TINT a_iUnkA0,
                           const TCHAR **a_ppNames)
{
    TINT iZero = 0;
    m_iUnk98 = a_iUnk98;
    m_iUnkA0 = a_iUnkA0;
    m_ppUnkA4 = a_ppNames;
    m_fUnkA8 = 1.0f;
    m_iUnkB0 = iZero;
    m_iUnkAC = 1;

    m_pUnk94 = new TUnk7F2AE338();
    m_pUnk94->Unk7F2AE3F0(4);
    m_pUnk94->m_iUnk30 = m_pUnk94->m_iUnk2C = iZero;
    m_pUnk94->m_iUnk3C = -0x81;
    TUnk7F2AECAC *pEntry = Unk7F2AECAC("GreenGlow");
    m_pUnk94->m_pUnk4C = pEntry->m_pUnk18;
    TFLOAT *pUV = m_pUnk94->m_pFloats58;
    pUV[7] = 1.0f;
    pUV[4] = 0.0f;
    pUV[0] = 0.0f;
    pUV[1] = 0.0f;
    pUV[2] = 1.0f;
    pUV[3] = 0.0f;
    pUV[5] = 1.0f;
    pUV[6] = 1.0f;
    AddChildHead(m_pUnk94);

    m_pUnk90 = new TUnk7F2AE338();
    m_pUnk90->Unk7F2AE3F0(8);
    m_pUnk90->m_iUnk3C = a_iGlowColour;
    m_pUnk90->m_iUnk30 = m_pUnk90->m_iUnk2C = iZero;
    AddChildHead(m_pUnk90);

    TINT iOffset = 0;
    TUnk7F2AE338 **ppIcon = m_apIcon;
    for (TINT n = 8; n != 0; n--) {
        ppIcon[8] = (TUnk7F2AE338 *)Unk7F2AECAC(*(const TCHAR **)((TUINT8 *)m_ppUnkA4 + iOffset));
        *ppIcon = new TUnk7F2AE338();
        (*ppIcon)->Unk7F2AE3F0(4);
        (*ppIcon)->m_pUnk4C = ((TUnk7F2AECAC *)ppIcon[8])->m_pUnk18;
        TINT *pValues = (TINT *)(m_ppUnkA4 + 8);
        (*ppIcon)->m_iUnk2C = *(TINT *)((TUINT8 *)pValues + iOffset);
        (*ppIcon)->m_iUnk30 = 4;
        iOffset += 4;
        (*ppIcon)->m_iUnk3C = a_iIconColour;
        AddChildTail(*ppIcon);
        ppIcon++;
    }

    m_pUnk9C = new TUnkGUIElement();
    AddChildTail(m_pUnk9C);
}

void TUnk7F21A4EC::SetColourA(TUINT32 a_uiColour)
{
    for (TINT i = 0; i < 8; i++)
        if (m_apIcon[i])
            m_apIcon[i]->m_iUnk3C = a_uiColour;
}

void TUnk7F21A4EC::SetColourB(TUINT32 a_uiColour)
{
    if (m_pUnk90)
        m_pUnk90->m_iUnk3C = a_uiColour;
}

void TUnk7F21A4EC::Unk7F21B3A4()
{
    if (m_pUnk90)
        Unk7F209E5C(m_pUnk90);
}

void TUnk7F21A4EC::Unk7F21B3D0()
{
    if (m_pUnk94)
        Unk7F209E5C(m_pUnk94);
}

void TUnk7F21A4EC::Unk7F21B3FC()
{
    m_pUnk94->m_uiFlags &= ~1u;
}

TUnk7F21A4EC::~TUnk7F21A4EC()
{
    m_pUnk90->RemoveFromParent();
    delete m_pUnk90;
    m_pUnk94->RemoveFromParent();
    delete m_pUnk94;
    m_pUnk9C->RemoveFromParent();
    delete m_pUnk9C;
    for (TINT i = 0; i < 8; i++) {
        m_apIcon[i]->RemoveFromParent();
        delete m_apIcon[i];
    }
}

void TUnk7F21A4EC::SetShown(TINT a_iShown)
{
    m_iUnkAC = a_iShown;
    if (m_pUnk90)
        m_pUnk90->SetFlag(1, a_iShown);
    if (m_pUnk94)
        m_pUnk94->SetFlag(1, a_iShown);
    if (m_pUnk9C)
        m_pUnk9C->SetFlag(1, a_iShown);
    for (TINT i = 0; i < 8; i++)
        if (m_apIcon[i])
            m_apIcon[i]->SetFlag(1, a_iShown);
}
