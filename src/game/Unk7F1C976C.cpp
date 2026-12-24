// Unit 0x7F1C976C-0x7F1C9F80: TUnk7F1C976C (include/game/TUnk7F1C84DC.h),
// the in-game menu's quit screen.

#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F218EAC.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "game/AMusicManager.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk8019565C.h"
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"

TUnk7F1C976C::TUnk7F1C976C(AInGameMainMenuState *a_pState)
    : TUnk7F1CAEC0(a_pState, 1), m_pUnk124(TNULL), m_pUnk128(TNULL), m_fUnk12C(0.0f), m_pUnk130(TNULL)
{
    m_iUnk08 = 1;
    m_pSelf = this;
}

TUnk7F1C976C::~TUnk7F1C976C()
{
    if (m_pState)
        m_pState->HideQuitPictures();
    if (m_pUnk130) {
        m_pUnk130->RemoveFromParent();
        delete m_pUnk130;
        m_pUnk130 = TNULL;
    }
    if (m_pUnk124) {
        m_pUnk124->RemoveFromParent();
        delete m_pUnk124;
        m_pUnk124 = TNULL;
    }
    if (m_pUnk128) {
        m_pUnk128->RemoveFromParent();
        delete m_pUnk128;
        m_pUnk128 = TNULL;
    }
}

void TUnk7F1C976C::Open()
{
    TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(0x173));
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C8;
    TUnk7F038B90 *pEntry = m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x162),
                                                (void (*)(void *))MessageOkCallback, &m_pSelf, pFont, -1.0f, -1.0f);
    m_pMenu->SetEntryColour(0,
                         (TINT)(pColours->m_afUnk128[0] * 255.0f) << 24 | (TINT)(pColours->m_afUnk128[1] * 255.0f) << 16 |
                             (TINT)(pColours->m_afUnk128[2] * 255.0f) << 8 | 0xFF,
                         1);
    TUINT32 uiBar = (TINT)(pColours->m_afUnk134[0] * 255.0f) << 24 | (TINT)(pColours->m_afUnk134[1] * 255.0f) << 16 |
                    (TINT)(pColours->m_afUnk134[2] * 255.0f) << 8 | (TINT)(pColours->m_afUnk134[3] * 255.0f);
    T2GUITextureSection *pBar = Unk7F2AECAC("HighlightBar");
    m_pUnk128 = new T2GUIRectangle();
    m_pUnk128->Create((TFLOAT)(pBar->m_iUnk10 - pBar->m_iUnk08), (TFLOAT)(pBar->m_iUnk14 - pBar->m_iUnk0C));
    m_pUnk128->SetMaterial(pBar);
    m_pUnk128->m_iUnk30 = m_pUnk128->m_iUnk2C = 4;
    m_pUnk128->m_iUnk3C = uiBar;

    m_pUnk124 = new TUnk7F218EAC(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk120);
    m_pUnk124->m_iUnk30 = m_pUnk124->m_iUnk2C = 1;
    TFLOAT fRowW, fRowH;
    m_pUnk124->GetDimensions(fRowW, fRowH);
    TFLOAT fEntryW, fEntryH;
    pEntry->GetDimensions(fEntryW, fEntryH);
    pEntry->m_uiFlags &= ~1;
    TINT iController = 0;
    if (TUnk80195D0C::IsSingletonCreated() == TTRUE)
        iController = TUnk80195D0C::ms_pSingleton->GetLives();
    TFLOAT fPicW, fPicH;
    m_pUnk124->GetItemSize(fPicW, fPicH);
    m_pUnk130 = new TUnk7F20E668(iController, fPicW, fPicH);
    m_pUnk130->SetAttachment(7, 1);
    m_pUnk124->AddChildTail(m_pUnk130);

    TFLOAT fMin = 0.0f;
    TFLOAT fY = fRowH + TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnkE0 - fEntryH + fPicH;
    fY = TMath::Max(fMin, fY);
    m_pMenu->LayOut(0, fMin, fY, TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnkE4, pColours->m_fUnk164);
    TFLOAT fMenuW, fMenuH;
    m_pMenu->m_pUnkC->GetDimensions(fMenuW, fMenuH);
    m_pUnk128->SetDimensions(fMenuW * pColours->m_fUnk144, fEntryH);
    pEntry->AddChildHead(m_pUnk128);
    m_pMenu->m_pUnkC->AddChildTail(m_pUnk124);
    T2GUITransform &rRow = m_pUnk124->m_oTransform;
    rRow.SetTranslation(rRow.m_aVectors[2].x, rRow.m_aVectors[2].y + pColours->m_fUnk16C);
    SetMenuMusic(1);
    SetMenuPaused(1);
    m_iUnk118 = 3;
    T2GUITransform &rMenu = m_pMenu->m_pUnkC->m_oTransform;
    rMenu.SetTranslation(rMenu.m_aVectors[2].x, rMenu.m_aVectors[2].y + pColours->m_fUnk148);
    m_pMenu->MoveHint(-pColours->m_fUnk15C);
    TUINT32 uiTitle = (TINT)(pColours->m_afUnk150[0] * 255.0f) << 24 | (TINT)(pColours->m_afUnk150[1] * 255.0f) << 16 |
                      (TINT)(pColours->m_afUnk150[2] * 255.0f) << 8 | 0xFF;
    m_pMenu->SetSubtitle(T2Locale::ms_pSingleton->GetString(0x172), uiTitle, pColours->m_fUnk160);
    m_pMenu->m_pUnkC->m_iUnkB0 = 1;
    TUnk7F1CAEC0::Open();
    if (m_pMenu->m_pUnk68)
        m_pMenu->m_pUnk68->SetAttachment(5, 2);
}

void TUnk7F1C976C::Close()
{
}

TBOOL TUnk7F1C976C::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_iCommand == 1 && m_fUnk12C > 1.0f) {
        m_iUnk08 = 0;
        return TTRUE;
    }
    return TTRUE;
}

void TUnk7F1C976C::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 0;
    if (m_iUnk08 == 0) {
        ASoundManager::ms_pSingleton->Reset();
        AMusicManager::ms_pSingleton->Unk7F03A5C8();
        m_pState->RequestClose();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
        g_oTheApp.SetUnk74(0);
    } else {
        m_fUnk12C += a_fDeltaTime;
    }
}

void TUnk7F1C976C::OnActivate()
{
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    if (TUnk80195D14::IsSingletonCreated() == TTRUE) {
        pPlayers->ReleaseAllButtons();
        pPlayers->TickPlayers();
    }
    g_oTheApp.SetUnk78(1);
}

void TUnk7F1C976C::OnDeactivate()
{
}

void TUnk7F1C976C::MessageOkCallback(TUnk7F1C976C **a_ppScreen)
{
    (*a_ppScreen)->m_iUnk08 = 0;
}
