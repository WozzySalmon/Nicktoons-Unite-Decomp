// Unit 0x7F1CD46C-0x7F1CDE44: the menu screen TUnk7F1CD46C.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F1CBB30.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/TUnk80195710.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk80195958.h"

// --- TUnk7F1CD46C ---

TUnk7F1CD46C::TUnk7F1CD46C(AInGameMainMenuState *a_pState, TINT a_iFlag)
    : TUnk7F1CAEC0(a_pState, 0), m_iUnk124(0), m_pUnk128(TNULL), m_fUnk12C(0.0f),
      m_iUnk130(a_iFlag)
{
    m_iUnk1B4 = 5;
    m_iUnk1B8 = 0;
    m_iUnk08 = 2;
    m_pSelf = this;
    if (TUnk80195958::IsSingletonCreated() == TTRUE)
        m_iUnk1B4 = TUnk80195958::ms_pSingleton->m_iUnk124;
}

TUnk7F1CD46C::~TUnk7F1CD46C()
{
    TUnkGUIElement *pElement = m_pUnk128;
    if (pElement) {
        pElement->RemoveFromParent();
        delete m_pUnk128;
        m_pUnk128 = TNULL;
    }
}

void TUnk7F1CD46C::Unk01()
{
    TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    TINT iSound = -1;
    TUnk80195710::ms_pSingleton->Unk7F03A2AC(1.0f);

    const TWCHAR *wszName = (const TWCHAR *)L"";
    switch (m_iUnk1B4) {
    case 0:
        wszName = T2Locale::ms_pSingleton->GetString(0x62);
        iSound = 0x24;
        break;
    case 1:
        wszName = T2Locale::ms_pSingleton->GetString(0x63);
        iSound = 0x27;
        break;
    case 2:
        wszName = T2Locale::ms_pSingleton->GetString(0x64);
        iSound = 0x26;
        break;
    case 3:
        wszName = T2Locale::ms_pSingleton->GetString(0x65);
        iSound = 0x23;
        break;
    }
    Unk7F0124B0(m_wszUnk134, 0x40, 0x15E, PPropertyValue((TWCHAR *)wszName, 0));

    TUINT32 uiColour = Unk7F211480Colour(pColours->m_afUnkCC[0], pColours->m_afUnkCC[1], pColours->m_afUnkCC[2], 1.0f);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    if (m_iUnk130 == 0) {
        Unk7F1CB8A8(4);
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x15D), TNULL, &m_pSelf, pFont, 5.0f,
                             pColours->m_fUnkB4);
        m_pMenu->Unk7F210164(0, uiColour, 1);
        m_pMenu->Unk7F20F5DC(m_wszUnk134, TNULL, &m_pSelf, pFont, pColours->m_fUnkC8, pColours->m_fUnkB4);
        m_pMenu->Unk7F210164(1, uiColour, 1);
        if (iSound != -1)
            TUnk80195710::ms_pSingleton->Unk7F03A21C(iSound, 1.0f, -1.0f);
    } else if (m_iUnk130 == 2) {
        Unk7F1CB8A8(3);
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x160), TNULL, &m_pSelf, pFont, -1.0f,
                             pColours->m_fUnkB8);
        m_pMenu->Unk7F210164(0, uiColour, 1);
        TUnk80195710::ms_pSingleton->Unk7F03A21C(0x25, 1.0f, -1.0f);
    } else {
        Unk7F1CB8A8(3);
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x15F), TNULL, &m_pSelf, pFont, -1.0f,
                             pColours->m_fUnkBC);
        m_pMenu->Unk7F210164(0, uiColour, 1);
        if (iSound != -1)
            TUnk80195710::ms_pSingleton->Unk7F03A21C(iSound, 1.0f, -1.0f);
    }

    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x15A), (void (*)(void *))Unk7F1CDE2C, &m_pSelf,
                         TUnk801956C0::ms_pUnk801956C4, 10.0f, -1.0f)
        ->SetEnabled(TTRUE);
    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x11F), (void (*)(void *))Unk7F1CDE1C, &m_pSelf,
                         TUnk801956C0::ms_pUnk801956C4, -1.0f, -1.0f);
    if (m_iUnk130 == 0)
        m_pMenu->Unk7F20F970(2, pColours->m_fUnkD8, 0.0f, pColours->m_fUnkB4, 50.0f);
    else if (m_iUnk130 == 2)
        m_pMenu->Unk7F20F970(1, pColours->m_fUnkD8, 0.0f, pColours->m_fUnkB8, 50.0f);
    else
        m_pMenu->Unk7F20F970(1, pColours->m_fUnkD8, 0.0f, pColours->m_fUnkBC, 50.0f);
    m_pMenu->Unk7F210220(0);
    {
        T2GUITransform &rTransform = m_pMenu->m_pUnkC->m_oTransform;
        rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y + pColours->m_fUnkA4);
    }
    m_iUnk118 = 3;

    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(0x15B);
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TUnk801956C0 *pTextFont = TUnk801956C0::ms_pUnk801956CC;
    m_pUnk128 = new TUnk7F20E4B0();
    m_pUnk128->Unk7F20E544((TINT)pTextFont, wszText, pTextFont->GetWidth(wszText, 1.0f));
    m_pUnk128->Unk11(Unk7F211480Colour(pColours->m_afUnk84[0], pColours->m_afUnk84[1], pColours->m_afUnk84[2], 1.0f));
    m_pUnk128->m_fUnk80 = pColours->m_fUnkAC;
    m_pUnk128->m_fUnk84 = pColours->m_fUnkB0;
    m_pUnk128->m_fUnk74 = 1.0f;
    m_pUnk128->m_iUnk98 = 1;
    m_pUnk128->m_uiFlags &= ~1;
    {
        T2GUITransform &rTransform = m_pUnk128->m_oTransform;
        rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y - pColours->m_fUnkA8);
    }
    pRoot->AddChildTail(m_pUnk128);
    Unk7F1CB594(1);
    TUnk7F1CAEC0::Unk01();
}

void TUnk7F1CD46C::Unk02()
{
}

TBOOL TUnk7F1CD46C::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_iUnk124 != 4 || m_fUnk12C <= 1.0f || a_iCommand == 2)
        return TTRUE;
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void TUnk7F1CD46C::Unk08(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        TUnk80195710::ms_pSingleton->Unk7F03A2AC(1.0f);
        TUnk80195D0C::ms_pSingleton->Unk7F1C551C();
        m_pState->Unk7F1CAAB8();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
        g_oTheApp.SetUnk74(0);
        break;
    case 1:
        TUnk80195710::ms_pSingleton->Unk7F03A2AC(1.0f);
        ANickToonsWorldState::ms_pSingleton->m_iUnk8C = 1;
        TUnk80195D0C::ms_pSingleton->Unk7F1C551C();
        m_pState->Unk7F1CAAAC();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
        g_oTheApp.SetUnk74(0);
        break;
    default:
        switch (m_iUnk124) {
        case 0:
            if (m_pState->m_iUnk8C == 0) {
                m_iUnk124 = 1;
                m_pUnk128->m_uiFlags |= 1;
                m_pUnk128->m_oText.SetAlpha(0.0f);
                m_pUnk128->Unk14(1, 0, 0);
                m_pUnk128->Unk7F20E14C(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnkA0);
            }
            break;
        case 1:
            if (m_pUnk128->m_iUnk78 == 0)
                m_iUnk124 = 3;
            break;
        case 3:
            m_pMenu->Unk7F2102B8(1);
            Unk7F1CB7D0();
            {
                T2GUITransform &rTransform = m_pMenu->m_pUnk68->m_oTransform;
                rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y - TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnkA4);
            }
            m_iUnk124 = 4;
            break;
        case 4:
            m_fUnk12C += a_fDeltaTime;
            break;
        }
        break;
    }
}

void TUnk7F1CD46C::Unk09()
{
    TUnk80195958 *pObject = TUnk80195958::ms_pSingleton;
    m_iUnk1B8 = pObject->m_HUDParams.m_uiFlags;
    pObject->m_HUDParams.SetFlags(0);
    g_oTheApp.SetUnk78(1);
}

void TUnk7F1CD46C::Unk10()
{
    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(m_iUnk1B8);
}

void TUnk7F1CD46C::Unk7F1CDE1C(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 0;
}

void TUnk7F1CD46C::Unk7F1CDE2C(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 1;
}

TBOOL TUnk7F1CD46C::Unk12()
{
    return TFALSE;
}
