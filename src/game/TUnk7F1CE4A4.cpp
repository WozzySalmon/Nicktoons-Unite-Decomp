// Unit 0x7F1CE4A4-0x7F1CE810: the start-up screen TUnk7F1CE4A4.
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/T2GUIRectangle.h"
#include "game/TUnk801956C0.h"

extern TCHAR lbl_800A5004[];


TUnk7F1CE4A4::TUnk7F1CE4A4(AInGameMainMenuState *a_pState)
    : TUnk7F1CEA3C(a_pState)
{
    m_pUnk138 = TNULL;
    m_pUnk13C = TNULL;
    m_pUnk140 = TNULL;
    m_iUnk120 = 0;
    TUnk7F214FF0 *pBack = new TUnk7F214FF0();
    m_pUnk138 = pBack;
    pBack->m_iUnk30 = pBack->m_iUnk2C = 4;
    m_pUnk12C->AddChildTail(m_pUnk138);
    m_pUnk13C = new TUnk7F21A4EC(-1, 0xFF, 1, 0, (const TCHAR **)lbl_800A5004);
    m_pUnk13C->m_fUnkA8 = 0.1f;
    m_pUnk140 = new T2GUIRectangle();
    m_pUnk140->m_uiFlags |= 1;
    m_pUnk140->m_iUnk3C = 0;
    m_pUnk140->SetAttachment(1, 7);
    m_pUnk140->AddChildTail(m_pUnk138);
    m_pUnk12C->AddChildTail(m_pUnk140);
}

TUnk7F1CE4A4::~TUnk7F1CE4A4()
{
    OnDeactivate();
    m_pUnk138->RemoveFromParent();
    m_pUnk140->RemoveFromParent();
    m_pUnk13C->RemoveFromParent();
    delete m_pUnk138;
    m_pUnk138 = TNULL;
    delete m_pUnk140;
    m_pUnk140 = TNULL;
    delete m_pUnk13C;
    m_pUnk13C = TNULL;
}

void TUnk7F1CE4A4::ShowMessageWithHint(const TWCHAR *a_wszText, const TWCHAR *a_wszHint)
{
    if (m_pUnk138 && m_pUnk13C && m_pUnk140 && a_wszHint) {
        TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956CC;
        m_pUnk138->SetText(pFont, pFont->GetWidth(a_wszHint, 1.0f), a_wszHint, 0.0f, 1.0f, 1.25f);
        TFLOAT fWidth, fHeight;
        m_pUnk138->GetDimensions(fWidth, fHeight);
        m_pUnk138->AddChildTail(m_pUnk13C);
        m_pUnk138->m_iUnkCC = 1;
        m_pUnk13C->SetDimensions(fWidth * 1.25f, fHeight + fHeight);
        m_pUnk13C->GetDimensions(fWidth, fHeight);
        m_pUnk140->Create(fWidth, fHeight);
    }
    ShowMessage(a_wszText);
}
