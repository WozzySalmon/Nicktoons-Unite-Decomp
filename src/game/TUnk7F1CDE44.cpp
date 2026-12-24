// Unit 0x7F1CDE44-0x7F1CE4A4: the menu screen TUnk7F1CDE44.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F1CBB30.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F1D08E0.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195710.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F20BF94.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195698.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/T2GUITextureSection.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk801956A0.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F02FA7C.h"
#include "game/AControllerRemovedState.h"

// --- TUnk7F1CDE44 ---

TUnk7F1CDE44::TUnk7F1CDE44(AInGameMainMenuState *a_pState)
    : TUnk7F1CAEC0(a_pState, 5), m_pUnk124(TNULL)
{
    m_iUnk08 = 3;
    m_pSelf = this;
}

TUnk7F1CDE44::~TUnk7F1CDE44()
{
    T2GUIElement *pElement = m_pUnk124;
    if (pElement) {
        pElement->RemoveFromParent();
        delete m_pUnk124;
        m_pUnk124 = TNULL;
    }
}

void TUnk7F1CDE44::Open()
{
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(0x168));
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x169), (void (*)(void *))Unk7F1CE474, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x163), (void (*)(void *))Unk7F1CE484, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x16A), (void (*)(void *))Unk7F1CE494, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->AddTextEntry(m_wszName, TNULL, &m_pSelf, TUnk801956C0::ms_pSingleton, 0.0f, -1.0f);
    m_pMenu->AddTextEntry(m_wszUnk98, TNULL, &m_pSelf, TUnk801956C0::ms_pSingleton, 0.0f, -1.0f);
    m_pMenu->SetEntryColour(3, -1, 1);
    m_pMenu->SetEntryColour(4, -1, 1);
    TUnk8019565C38 *pLayout = TUnk8019565C::ms_pSingleton->m_pUnk38;
    m_pMenu->LayOut(-1, pLayout->m_fUnk2C, pLayout->m_fUnk30, pLayout->m_fUnk34, 50.0f);

    m_pUnk124 = new TUnk7F20BF94(TUnk8019565C::ms_pSingleton->m_pUnk38->m_fSpacing);
    m_pUnk124->m_iUnk30 = m_pUnk124->m_iUnk2C = 4;
    m_pMenu->m_pUnkC->AddChildTail(m_pUnk124);
    TFLOAT fWidth, fHeight;
    m_pMenu->m_pUnkC->GetDimensions(fWidth, fHeight);
    m_pUnk124->SetTransform(0.0f, fHeight * TUnk8019565C::ms_pSingleton->m_pUnk38->m_fUnk28, 0.0f);

    SetMenuMusic(1);
    SetMenuPaused(1);
    TUnk80195698::ms_pSingleton->SetEnabled(1, 1);
    TUnk7F1CAEC0::Open();
}

void TUnk7F1CDE44::Close()
{
    TUnk80195698::ms_pSingleton->SetEnabled(0, 1);
}

void TUnk7F1CDE44::OnInputEvent(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(0x1000D) == TTRUE || a_pEvent->m_pSource->IsDown(0x2002D)) {
        if (a_pEvent->m_eEventType == 0)
            TUnk80195698::ms_pSingleton->OnButton(*a_pEvent);
    }
}

TBOOL TUnk7F1CDE44::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(0x1000D) == TTRUE || a_pEvent->m_pSource->IsDown(0x2002D))
        return TTRUE;
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource) {
        if (a_iCommand == 7)
            m_iUnk08 = 0;
        return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
    }
    return TFALSE;
}

void TUnk7F1CDE44::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        SetMenuMusic(0);
        SetMenuPaused(0);
        TUnk80195710::ms_pSingleton->Unk7F03A5C8();
        m_pState->Unk7F1CAAAC();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
        break;
    case 1: {
        TUnk7F1CBB30 *pScreen = new TUnk7F1CBB30(m_pState, 1);
        pScreen->SetDevice(m_pDevice);
        SwitchTo(pScreen);
        break;
    }
    case 2: {
        TUnk7F1C86F0 *pScreen = new TUnk7F1C86F0(m_pState);
        pScreen->SetDevice(m_pDevice);
        SwitchTo(pScreen);
        break;
    }
    }
}

void TUnk7F1CDE44::OnActivate()
{
    g_oTheApp.SetUnk78(1);
}

void TUnk7F1CDE44::OnDeactivate()
{
}

void TUnk7F1CDE44::Unk7F1CE474(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 0;
}

void TUnk7F1CDE44::Unk7F1CE484(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 1;
}

void TUnk7F1CDE44::Unk7F1CE494(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 2;
}

TFLOAT TUnk7F1CDE44::UnkStripped(TFLOAT a_fValue)
{
    return a_fValue == 1.0f ? 0.0f : a_fValue;
}
