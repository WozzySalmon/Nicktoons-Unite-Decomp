// Unit 0x7F218C84-0x7F218EAC: the chapter title of ASSeqState.

#include <new>
#include "toshi/TMemory.h"
#include "game/T2GUITextBox.h"
#include "game/AHudTimer.h"

void T2GUITextBox_SetFont(void *a_pElement, void *a_pFont, TFLOAT a_fScale) __asm__("SetFont__12T2GUITextBoxPvf");
void *T2GUIFontManager_FindFont(const TCHAR *a_szName) __asm__("FindFont__16T2GUIFontManagerPCc");
void T2GUIFontManager_ReleaseFont(void *a_pFont) __asm__("ReleaseFont__16T2GUIFontManagerP9T2GUIFont");

// ---- AHudTimer: the chapter title of ASSeqState ----

AHudTimer::AHudTimer()
{
    m_fShownTime = 0.0f;
    m_pFont = TNULL;
    m_fDuration = 0.0f;
    m_pText = TNULL;
}

AHudTimer::~AHudTimer()
{
    if (m_pFont)
        T2GUIFontManager_ReleaseFont(m_pFont);
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
    }
}

void AHudTimer::CreateText(TFLOAT a_fScale)
{
    m_pFont = T2GUIFontManager_FindFont("Rekord_16");
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pText = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pText, m_pFont, a_fScale);
    m_pText->m_iColour = -1;
    m_pText->m_iPivot = m_pText->m_iAnchor = 4;
    AddChildTail(m_pText);
}

void AHudTimer::ShowText(TINT, TFLOAT a_fUnk, const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = m_pText;
    pText->m_wszText = (void *)a_wszText;
    pText->m_iHeightDirty = 1;
    m_fDuration = a_fUnk;
}

void AHudTimer::UpdateTime(TFLOAT a_fDeltaTime)
{
    if (m_fDuration > 0.0f) {
        m_fShownTime += a_fDeltaTime;
        if (m_fShownTime > m_fDuration)
            ResetTime();
    }
}

void AHudTimer::Render() {}

void AHudTimer::ResetTime()
{
    m_fDuration = 0.0f;
    m_fShownTime = 0.0f;
}
