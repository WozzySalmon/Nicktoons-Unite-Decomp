// Unit 0x7F218C84-0x7F218EAC: the chapter title of ASSeqState.

#include <new>
#include "toshi/TMemory.h"
#include "game/T2GUITextBox.h"
#include "game/AHudTimer.h"
#include "game/T2GUIFontManager.h"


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
        T2GUIFontManager::ReleaseFont(m_pFont);
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
    }
}

void AHudTimer::CreateText(TFLOAT a_fScale)
{
    m_pFont = T2GUIFontManager::FindFont("Rekord_16");
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pText = new T2GUITextBox();
    m_pText->SetFont(m_pFont, a_fScale);
    m_pText->m_iColour = -1;
    m_pText->m_iPivot = m_pText->m_iAnchor = 4;
    AddChildTail(m_pText);
}

void AHudTimer::ShowText(TINT, TFLOAT a_fUnk, const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = m_pText;
    pText->SetText(a_wszText);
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
