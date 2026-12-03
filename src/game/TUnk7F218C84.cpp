// Unit 0x7F218C84-0x7F218EAC: the chapter title of ASSeqState.

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F2AE940.h"
#include "game/TUnk7F218C84.h"

void Unk7F2AE9D0(void *a_pElement, void *a_pFont, TFLOAT a_fScale) __asm__("SetFont__12TUnk7F2AE940Pvf");
void *Unk7F2ADD64(const TCHAR *a_szName) __asm__("FindFont__16T2GUIFontManagerPCc");
void Unk7F2ADDA4(void *a_pFont) __asm__("ReleaseFont__16T2GUIFontManagerP9T2GUIFont");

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

void TUnk7F218C84::Render() {}

void TUnk7F218C84::Unk7F218E98()
{
    m_fUnk50 = 0.0f;
    m_fUnk4C = 0.0f;
}
