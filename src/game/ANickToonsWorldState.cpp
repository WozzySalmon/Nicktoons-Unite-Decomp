// game/ANickToonsWorldState.cpp (0x7F06D6E0-0x7F06F144, was
// game/Unk7F06D6E0.cpp): ANickToonsWorldState (include/game/ANickToonsWorldState.h).
// The level-table functions before it are src/game/Unk7F06D3C0.cpp.

#define ANICKTOONSWORLDSTATE_SOURCE 1

#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIScreen.h"
#include "game/ANickToonsWorldState.h"
#include "game/AGameLoader.h"
#include "game/AApplication.h"
#include "game/AGoddardSaveState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195670.h"
#include "game/TUnk801956B4.h"
#include "game/TUnk801956B8.h"
#include "game/ALetterBoxHudElement.h"
#include "game/APlayerEntity.h"
#include "game/AFlyThroughState.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AInGameMainMenuState.h"
#include "game/ASSeqState.h"
#include "game/ACamera.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk80195710.h"
#include "game/TUnk80195958.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195C50.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195F00.h"
#include "game/TUnk80195918.h"
#include "toshi/T2Locale.h"
#include "game/TLevelEntry.h"


// Other units' functions, with their addresses as names.
extern TPString8 s_strUnk80196B8C __asm__("lbl_80196B8C");
extern TINT lbl_80195F34;
extern TINT lbl_80195DE4;

TINT Unk7F006238(void *a_pUnk) __asm__("fn_7F006238");
// TUnk801959B8's constructor (game/AFloatHudElement.cpp).
void *Unk7F01A1A0(void) __asm__("__12TUnk801959B8");
// TUnk7F01CC28's constructor (game/ACamera.cpp).
void *Unk7F01CC28(void) __asm__("__12TUnk7F01CC28");
// TUnk7F01D5E0's constructor (game/ACamera.cpp).
void *Unk7F01D5E0(TVector4 *a_pVec, TFLOAT a_f1, TFLOAT a_f2) __asm__("__12TUnk7F01D5E0P8TVector4ff");
void Unk7F03E060(void *a_pUnk, const TPString8 &a_rName, TINT a_iUnk) __asm__("Unk7F03E060__13ASoundManagerRC9TPString8i");
// The message box's Unk7F218080 (game/Unk7F202744.cpp). Its header can't be
// included here: game/ACamera.h still has a stand-in of TUnk7F038C88.
void Unk7F218080(TUnk7F215A70 *a_pMessageBox, TUnkGUIElement *a_pElement)
    __asm__("Unk7F218080__12TUnk7F215A70P14TUnkGUIElement");
void Unk7F2AF2A4(const TFLOAT *a_pValue, TFLOAT a_fValue) __asm__("Rotate__14T2GUITransformf");
TUnk7F071634 *Unk7F06FB78(void *a_pWorld) __asm__("fn_7F06FB78");
void Unk7F070F60(TUnk7F071634 *a_pObject, AFreeCamera *a_pCamera) __asm__("Unk7F070F60__12TUnk80195960P7ACamera");
void Unk7F0710C4(TUnk7F071634 *a_pObject, APlayerEntity **a_pPlayers) __asm__("Unk7F0710C4__12TUnk80195960i");
void Unk7F0710F4(TFLOAT a_fValue) __asm__("fn_7F0710F4");
void Unk7F071384(TFLOAT a_fValue) __asm__("fn_7F071384");

TDEFINE_CLASS(ANickToonsWorldState, ANTWorldGameState, 0x10000, 4);

// The singleton pointer is lbl_80195958 (TUnk80195958 in other units).
template <> ANickToonsWorldState *TSingleton<ANickToonsWorldState>::ms_pSingleton = TNULL;

ANickToonsWorldState::ANickToonsWorldState()
    : m_pUnk60(TNULL), m_pUnk64(TNULL), m_iUnk68(0), m_fUnk6C(0.0f), m_fUnk70(0.0f), m_iUnk74(0),
      m_fUnk7C(0.0f), m_iUnk80(0), m_fUnk84(5.0f), m_iUnk88(0), m_iUnk8C(0), m_iUnk90(1), m_iUnk94(0),
      m_iUnk98(0), m_fUnk9C(0.0f), m_iUnkA0(0), m_iUnkA4(0), m_iUnkA8(0xC2), m_pUnkAC(TNULL), m_pUnkB0(TNULL)
{
    m_iUnk124 = 5;
    m_pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(s_strUnk80196B8C);
    if (g_oTheApp.m_unk70 == -1)
        g_oTheApp.m_unk70 = 0;
}

ANickToonsWorldState::~ANickToonsWorldState()
{
}

void ANickToonsWorldState::OnActivate()
{
    g_oTheApp.SetUnk74(1);
    Unk7F070F60(m_pUnk64, g_oTheApp.m_pUnk34->GetUnk4());
    if (m_iUnk88 == 0 && m_iUnk8C == 0) {
        m_HUDParams.SetFlags(m_iUnkA8);
        TUnk801956D8::ms_pSingleton->m_iUnkD0 = 1;
    } else {
        m_HUDParams.SetFlags(0);
        TUnk801956D8::ms_pSingleton->m_iUnkD0 = 2;
    }
    ((TGUIScreen *)TUnk801956D8::ms_pSingleton->m_pUnk4)->SetPointerVisible(TFALSE);
    m_iUnk78 = 0;
    if (Unk7F006238(&TUnk801956B4::ms_pSingleton->m_oUnk04) == 1)
        TUnk801956B4::ms_pSingleton->Unk7F02EB94(0);
}

void ANickToonsWorldState::OnDeactivate()
{
    for (TINT i = 0; i <= 3; i++) {
        TUnk7F01D234 *pUnk = (TUnk7F01D234 *)TUnk80195D14::ms_pSingleton->GetPlayer(i)->m_iUnk310;
        if (pUnk != TNULL)
            pUnk->Unk7F01D4C0();
    }

    TUnk801956D8::ms_pSingleton->m_iUnkD0 = 2;
    TUnk801956B8::ms_pSingleton->Unk7F02F654();
    AGameState *pState = TUnk7F0115C4::ms_pSingleton->m_pCurrentState;
    if (pState != TNULL) {
        // Leaving for anything but a fly-through (or the in-game menu in
        // kinds 7 and 8) clears the music value and pauses the "Music"
        // channel; otherwise the players' HUD elements are hidden.
        TBOOL bLeaving = !pState->IsA(&AFlyThroughState::ms_oClass);
        if (bLeaving == TTRUE && pState->IsA(&AInGameMainMenuState::ms_oClass) &&
            (TUINT32)(static_cast<AInGameMainMenuState *>(pState)->m_iKind - 7) <= 1)
            bLeaving = TFALSE;
        if (bLeaving) {
            TUnk80195710::ms_pSingleton->m_iUnk44 = 0;
            ASoundManager::ms_pSingleton->Unk7F03E060(
                TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music", TNULL), 1);
        } else if (TUnk80195D14::IsSingletonCreated() == TTRUE) {
            for (TUINT i = 0; i <= 3; i++) {
                APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
                if (pPlayer != TNULL && pPlayer->m_iUnk310 != 0)
                    pPlayer->m_pUnk458->Hide();
            }
        }
        if (TUnk80195D14::IsSingletonCreated() == TTRUE)
            TUnk80195D14::ms_pSingleton->Unk7F1C7568();
    }

    m_iUnkA8 = m_HUDParams.m_uiFlags;
    if (IsMessageShown() == TTRUE) {
        TUINT32 uiFlags = m_iUnkA8;
        TBOOL bInMenu6 = TFALSE;
        if (pState != TNULL && pState->IsA(&AInGameMainMenuState::ms_oClass) == TTRUE)
            bInMenu6 = static_cast<AInGameMainMenuState *>(pState)->m_iKind == 6;
        if (!bInMenu6) {
            uiFlags |= 2;
            m_iUnkA8 = uiFlags;
        }
    }
    m_HUDParams.SetFlags(0);
}

void ANickToonsWorldState::OnInsertion()
{
    g_oTheApp.SetUnk74(1);
    TMalloc(0x560, TNULL, TNULL, -1);
    m_pUnk64 = Unk7F06FB78(m_pUnk58);
    TUnk80195F00::ms_pSingleton->Unk7F23B15C();
    Unk7F0710C4(m_pUnk64, TUnk80195D14::ms_pSingleton->m_apPlayers.GetArray());
    Unk7F070F60(m_pUnk64, g_oTheApp.m_pUnk34->GetUnk4());
    Unk7F06EFF8();
    Unk7F06EA30();
    Unk7F06EABC();
    TMalloc(0xF4, TNULL, TNULL, -1);
    m_pUnk60 = (AHudElement *)Unk7F01A1A0();
    TUnk7F0154C0::ms_pSingleton->AddMessageBox(m_pUnk60);
    m_pUnk60->Hide();
    Unk7F06E820();
    ((TUnk80195958 *)this)->Unk7F06E780();
    AGameState::OnInsertion();
    g_oTheApp.SetUnk74(1);
    lbl_80195F34 = 1;
    TUnk80195D14::ms_pSingleton->m_vecUnk2F0 = TUnk80195D14::ms_pSingleton->Unk7F1C7134();
    Unk7F06EB10();
    TUnk801956B4::ms_pSingleton->m_iUnkEC = 0;
    Unk7F06EF64();
    m_oUnkB4.m_iUnk2C = 3;
    m_oUnkB4.m_iUnk30 = 6;
    Unk7F2AF2A4((const TFLOAT *)&m_oUnkB4.m_oTransform, 90.0f * 0.01745329424738884f);
    Unk7F218080(m_pMessageBox, &m_oUnkB4);
    m_oUnkB4.m_uiFlags &= ~1U;
    if (TUnk80195C40::ms_pSingleton->m_iUnk518 == 1)
        TUnk80195C40::ms_pSingleton->Unk7F196138();
}

void ANickToonsWorldState::OnRemoval()
{
    TUnk80195710::ms_pSingleton->Unk7F03A2AC(0.0f);
    TUnk801956B8::ms_pSingleton->Unk7F02F654();
    TUnk801956B4::ms_pSingleton->m_iUnkEC = 2;
    lbl_80195F34 = 0;
    g_oTheApp.SetUnk74(0);
    TUnk7F0154C0::ms_pSingleton->RemoveMessageBox(m_pUnk60);
    delete m_pUnk60;
    m_pUnk60 = TNULL;
    delete m_pUnk64;
    m_pUnk64 = TNULL;
    if (m_pUnkAC != TNULL) {
        TUnk7F0154C0::ms_pSingleton->RemoveMessageBox((AHudElement *)m_pUnkAC);
        delete (AHudElement *)m_pUnkAC;
    }
    if (m_pUnkB0 != TNULL) {
        TUnk7F0154C0::ms_pSingleton->RemoveMessageBox((AHudElement *)m_pUnkB0);
        delete (AHudElement *)m_pUnkB0;
    }
    AGameState::OnRemoval();
}

void ANickToonsWorldState::OnResume(AGameState *a_pPreviousState)
{
    ASoundManager::ms_pSingleton->Unk7F03E060(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music", TNULL), 0);
    TUnk80195710::ms_pSingleton->m_iUnk44 = 1;
    AGameState::OnResume(a_pPreviousState);
    if (m_iUnk88 == 0) {
        m_HUDParams.SetFlags(m_iUnkA8);
        TUnk801956D8::ms_pSingleton->m_iUnkD0 = 1;
    } else {
        m_HUDParams.SetFlags(0);
        TUnk801956D8::ms_pSingleton->m_iUnkD0 = 2;
    }
    if (m_pUnk64 != TNULL)
        m_pUnk64->m_iUnk178 = 1;
}

TBOOL ANickToonsWorldState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk9C <= 0.0f)) {
        m_fUnk9C -= a_fDeltaTime;
        if (!(m_fUnk9C > 0.0f)) {
            if (m_pUnk58->m_uiUnk08 == 0xC) {
                g_oTheApp.SetUnk74(0);
                AGameLoader::Unk7F00FE58(0x12, 1);
                return TTRUE;
            }
            m_iUnk88 = 1;
        }
    }

    if (m_iUnk88 != 0) {
        if (m_iUnkA4 == 0) {
            TUnk7F0115C4::ms_pSingleton->GetUnk()->Unk13();
            AInGameMainMenuState *pMenu = new AInGameMainMenuState(6);
            pMenu->SetInputEvent(TUnk801956A0::ms_pSingleton->Unk7F0279E0());
            TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMenu);
            m_iUnkA4 = 1;
            return TTRUE;
        }
        TINT iCmd = Unk7F06D3D4(m_pUnk58->m_uiUnk08);
        if (m_iUnkA0 == 0) {
            g_oTheApp.m_pUnk6C->Unk7F24091C(iCmd);
            if (m_iUnk90 != 0)
                TUnk7F0115C4::ms_pSingleton->Unk7F011918(new AWeaponUpgradeState());
            m_iUnkA0 = 1;
        } else {
            g_oTheApp.SetUnk74(0);
            AGameLoader::Unk7F00FE58(iCmd, 0);
            m_iUnkA0 = 0;
        }
        return TTRUE;
    }
    if (m_iUnk8C != 0) {
        TINT iLevel = m_pUnk58->m_uiUnk08;
        g_oTheApp.SetUnk74(0);
        AGameLoader::Unk7F00FE58(iLevel, 0);
        m_iUnkA0 = 0;
        return TTRUE;
    }
    if (m_iUnk74 != 0) {
        g_oTheApp.SetUnk74(0);
        AGameLoader::Unk7F00FE58(0x12, 0);
        return TTRUE;
    }
    if (m_iUnk68 != 0)
        return TTRUE;

    m_pUnk58->Unk2(a_fDeltaTime);
    m_fUnk6C += a_fDeltaTime;
    Unk7F06E2DC(a_fDeltaTime);
    switch (m_iUnk80) {
    case 2: Unk7F06E900(a_fDeltaTime); break;
    case 1: Unk7F06E96C(a_fDeltaTime); break;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

TBOOL ANickToonsWorldState::Unk7(void *a_pUnk)
{
    return TTRUE;
}

TBOOL ANickToonsWorldState::Unk8(void *a_pUnk)
{
    return TTRUE;
}

void ANickToonsWorldState::Unk7F06E2DC(TFLOAT a_fDeltaTime)
{
    m_pUnk64->Unk7F0705A8(a_fDeltaTime);
}

TBOOL ANickToonsWorldState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    TINT iUnk = 1;
    if (m_iUnk98 <= 0)
        iUnk = 0;
    if (iUnk != 0)
        return TTRUE;

    TINT iResult = 0;
    if (m_pUnk64->m_iUnk160 == 0)
        iResult = Unk7F06F2A4(a_pInputEvent);
    if (iResult == 0)
        return AGameState::ProcessInput(a_pInputEvent);
    return TTRUE;
}

TBOOL ANickToonsWorldState::Unk7F06E314(TINT a_iCommand)
{
    TFLOAT fTime = g_pKernel->m_pScheduler->m_DeltaTime;
    switch (a_iCommand) {
    case 0x14:
        m_pUnk64->Unk7F07123C(fTime);
        break;
    case 0x16:
        m_pUnk64->Unk7F0710F4(fTime);
        break;
    case 0x12:
        m_pUnk64->Unk7F071384(fTime);
        break;
    case 0x13:
        m_pUnk64->Unk7F0714CC(fTime);
        break;
    default:
        return TFALSE;
    }
    return TTRUE;
}

TBOOL TUnk80195958::Unk7F06E42C(TInputDevice *a_pDevice)
{
    AInGameMainMenuState *pMenu = new AInGameMainMenuState(1);
    pMenu->SetInputEvent(a_pDevice);
    TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMenu);
    return TTRUE;
}

TBOOL ANickToonsWorldState::Unk7F06E48C(TInputDevice *a_pDevice)
{
    if (m_bUnk50 & 1) {
        TINT bUnk = 1;
        if (TUnk80195D14::ms_pSingleton == TNULL)
            bUnk = 0;
        if (bUnk == 1)
            TUnk80195D14::ms_pSingleton->Unk7F1C7568();
        TUnk7F0115C4::ms_pSingleton->GetUnk()->Unk13();
        AInGameMainMenuState *pMenu = new AInGameMainMenuState(2);
        pMenu->SetInputEvent(a_pDevice);
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMenu);
    }
    return TTRUE;
}

TBOOL ANickToonsWorldState::Unk7F06E538(TInputDevice *a_pDevice)
{
    if (m_bUnk50 & 1) {
        TINT bUnk = 1;
        if (TUnk80195D14::ms_pSingleton == TNULL)
            bUnk = 0;
        if (bUnk == 1)
            TUnk80195D14::ms_pSingleton->Unk7F1C7568();
        TUnk7F0115C4::ms_pSingleton->GetUnk()->Unk13();
        AInGameMainMenuState *pMenu = new AInGameMainMenuState(4);
        pMenu->SetInputEvent(a_pDevice);
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMenu);
    }
    return TTRUE;
}

TBOOL ANickToonsWorldState::Unk7F06E5E4(TInputDevice *a_pDevice)
{
    if (m_bUnk50 & 1) {
        TINT bUnk = 1;
        if (TUnk80195D14::ms_pSingleton == TNULL)
            bUnk = 0;
        if (bUnk == 1)
            TUnk80195D14::ms_pSingleton->Unk7F1C7568();
        TUnk7F0115C4::ms_pSingleton->GetUnk()->Unk13();
        AInGameMainMenuState *pMenu = new AInGameMainMenuState(3);
        pMenu->SetInputEvent(a_pDevice);
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMenu);
    }
    return TTRUE;
}

void TUnk80195958::Unk7F06E690(TINT a_iPlayer)
{
    if (a_iPlayer == 5) {
        for (TUINT i = 0; i <= 3; ++i) {
            APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
            if (pPlayer != TNULL) {
                TUnk7F01D234 *pUnk = (TUnk7F01D234 *)pPlayer->m_iUnk310;
                if (pUnk != TNULL) {
                    pUnk->Unk7F01D4EC();
                    pUnk->Unk7F01D4EC();
                }
            }
        }
    } else {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(a_iPlayer);
        if (pPlayer != TNULL) {
            TUnk7F01D234 *pUnk = (TUnk7F01D234 *)pPlayer->m_iUnk310;
            if (pUnk != TNULL) {
                pUnk->Unk7F01D4EC();
                pUnk->Unk7F01D4EC();
            }
        }
    }
    if (m_pUnkAC != TNULL)
        ((TUnk7F01D5E0 *)m_pUnkAC)->Unk7F01D934();
    if (m_pUnkB0 != TNULL)
        ((TUnk7F01CC28 *)m_pUnkB0)->Unk7F01D090();
}

void TUnk80195958::Unk7F06E780()
{
    TUINT i = 0;
    TUINT j = 0;
    for (; i <= 3; ++i) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
        if (pPlayer != TNULL && (void *)pPlayer->m_iUnk310 != TNULL)
            ((TUnk7F01D234 *)pPlayer->m_iUnk310)->Unk7F01D518(1);
    }
    if (m_pUnkAC != TNULL)
        ((TUnk7F01D5E0 *)m_pUnkAC)->Unk7F01D960(1);
    if (m_pUnkB0 != TNULL)
        ((TUnk7F01CC28 *)m_pUnkB0)->Unk7F01D0EC(1);
}

void ANickToonsWorldState::Unk7F06E820()
{
    for (TUINT i = 0; i <= 3; ++i) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
        if (pPlayer != TNULL && (void *)pPlayer->m_iUnk310 != TNULL)
            ((TUnk7F01D234 *)pPlayer->m_iUnk310)->Unk7F01D544(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkDC);
    }
    if (m_pUnkAC != TNULL)
        ((TUnk7F01D5E0 *)m_pUnkAC)->Unk7F01D98C(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk170);
    if (m_pUnkB0 != TNULL) {
        ((TUnk7F01CC28 *)m_pUnkB0)->Unk7F01D18C(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk1D4);
        ((TUnk7F01CC28 *)m_pUnkB0)->Unk7F01D1C4(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk1D8);
        ((TUnk7F01CC28 *)m_pUnkB0)->Unk7F01D1FC(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk1DC);
    }
}

void ANickToonsWorldState::Unk7F06E900(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = m_fUnk7C + a_fDeltaTime * 5.0f;
    m_fUnk7C = fValue;
    if (!(fValue < 1.0f)) {
        m_iUnk80 = 0;
        return;
    }
    AGameState::SetColour(1, (TINT)(fValue * 255.0f));
}

void ANickToonsWorldState::Unk7F06E96C(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = m_fUnk7C - a_fDeltaTime;
    m_fUnk7C = fValue;
    if (!(fValue > 0.0f)) {
        m_iUnk80 = 0;
        TUnk7F0115C4::ms_pSingleton->GetCurrentState()->SetColourIndex(0);
        return;
    }
    AGameState::SetColour(1, (TINT)(fValue * 255.0f));
}

TBOOL ANickToonsWorldState::Unk7F06E9E4(TINT a_iUnused)
{
    if (TUnk80195958::ms_pSingleton->m_pUnk58->m_uiUnk08 == 0xC)
        TUnk80195958::ms_pSingleton->m_fUnk9C = 0.001f;
    else
        TUnk80195958::ms_pSingleton->Unk7F06EFE8(1);
    return TTRUE;
}

void ANickToonsWorldState::Unk7F06EA30()
{
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk00;
    TVector4 oVec;
    oVec.x = pUnk->m_fUnk180;
    oVec.y = pUnk->m_fUnk184;
    m_pUnkAC = new TUnk7F01D5E0(&oVec, pUnk->m_fUnk178, pUnk->m_fUnk17C);
    TUnk7F0154C0::ms_pSingleton->AddMessageBox((AHudElement *)m_pUnkAC);
}

void ANickToonsWorldState::Unk7F06EABC()
{
    TMalloc(0x48, TNULL, TNULL, -1);
    m_pUnkB0 = (AHudElement *)Unk7F01CC28();
    TUnk7F0154C0::ms_pSingleton->AddMessageBox((AHudElement *)m_pUnkB0);
}

void ANickToonsWorldState::Unk7F06EB10()
{
    if (g_oTheApp.m_unk9C != 0)
        return;
    TINT iResult = 0;
    switch (Unk7F06D3D4(m_pUnk58->m_uiUnk08)) {
    case 0: {
        TString8 oName("L1_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 1: {
        TString8 oName("L2_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 2: {
        TString8 oName("L3_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        TUnk80195C50::ms_pSingleton->m_iUnk50 = g_oTheApp.m_unk9C;
        break;
    }
    case 3: {
        TString8 oName("L4_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 11: {
        TString8 oName("L12_CS1A");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 12: {
        TString8 oName("L14_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 8: {
        TString8 oName("L9_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 9: {
        TString8 oName("L10_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 10: {
        TString8 oName("L11_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 5: {
        TString8 oName("L6_CS_TXT1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 6: {
        TString8 oName("L7_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    case 7: {
        TString8 oName("L8_CS1");
        iResult = (TINT)new (TMalloc(0x3AC, TNULL, TNULL, -1)) ASSeqState(oName, 0);
        oName.~TString8();
        break;
    }
    }
    if (iResult != 0)
        TUnk7F0115C4::ms_pSingleton->Unk7F011918((void *)iResult);
}

void ANickToonsWorldState::Unk7F06EE14(const TCHAR *a_szName)
{
    T2SList<ANTWorldEntity>::Iterator it;
    T2SList<ANTWorldEntity>::Iterator end;
    it = ANTEntityManager::ms_pSingleton->m_oEntities.Begin();
    end = ANTEntityManager::ms_pSingleton->m_oEntities.End();
    TINT iLength = TStringManager::String8Length(a_szName);
    for (; it != end; it++) {
        ANTWorldEntity *pEntity = it;
        TINT iResult;
        {
            TPString8 strName = pEntity->m_strUnkB4;
            iResult = TStringManager::String8CompareNoCase(a_szName, strName.GetString(), iLength);
        }
        if (iResult == 0) {
            pEntity->Unk7F08461C(0);
            pEntity->Unk7F0823C4(0);
        }
    }
}

void ANickToonsWorldState::Unk7F06EF64()
{
    TINT iValue = TUnk80195918::ms_pSingleton->m_iUnk08;
    switch (iValue) {
    case 16: Unk7F06EE14("NTroom_1"); break;
    case 17: Unk7F06EE14("NTroom_2"); break;
    }
}

void ANickToonsWorldState::HideMessage()
{
    TUnk7F2AE5C0 *pUnk = &m_oUnkB4;
    pUnk->m_uiFlags &= ~1U;
    AGameState::HideMessage();
}

void TUnk80195958::Unk7F06EFE8(TINT a_iValue)
{
    m_iUnk90 = a_iValue;
    m_iUnk88 = 1;
}

void ANickToonsWorldState::Unk7F06EFF8()
{
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    if (pPlayers->Unk7F1C64D0() == 0 && lbl_80195DE4 != 0)
        pPlayers->Unk7F1C5B08((TInputDevice *)lbl_80195DE4);
}

inline TBOOL ANickToonsWorldState::Unk23() { return TTRUE; }
inline TINT ANickToonsWorldState::Unk24() { return 1; }
