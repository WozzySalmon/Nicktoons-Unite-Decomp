#ifndef GAME_AWORLDSTATEVIEW_H
#define GAME_AWORLDSTATEVIEW_H

#include "game/AGameState.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/Defines.h"

class AWorldStateView;
class ACounterHudElement;

// The end-of-level callback holder at AWorldStateView's 0x58. APropTriggerText
// reaches ShowMessage through slot 12 of the vtable at 0, the slot
// AGameState puts it in (compare ASBL1SandyEscortState).
class ALevelWorldMessageView {
public:
    TUINT8 m_aUnk00[0x8];
    TUINT m_uiLevel; // 0x08: the level
    TUINT8 m_aUnk0C[0x54];
    AWorldStateView *m_pUnk60; // 0x60: the object the callback is called on
    void (*m_pfUnk64)(void *, const TWCHAR *, TINT, TFLOAT); // 0x64
};

// The object in ANickToonsWorldState::ms_pSingleton. Only the members the decompiled units read.
class AWorldStateView : public AGameState {
public:
    ALevelWorldMessageView *m_pLevelWorld; // 0x58
    TUINT8 m_aUnk5C[4];          // 0x5C..0x5F
    ACounterHudElement *m_pCounter;      // 0x60: ATriggerCounter's counter HUD
    TUINT8 m_aUnk64[0x24];       // 0x64..0x87
    TINT m_iLevelCompleted;               // 0x88
    TUINT8 m_aUnk8C[4];          // 0x8C..0x8F
    TINT m_iShowWeaponUpgrades;               // 0x90
    TINT m_iUnk94;               // 0x94
    // APropGoddard's state 4 decrements it and the animation's state 3
    // increments it before playing.
    TINT m_iActiveGoddards;               // 0x98
    TFLOAT m_fEndDelay;             // 0x9C: ACalamitousBehaviour sets this to 1.0f
    TUINT8 m_aUnkA0[0xC];        // 0xA0..0xAB
    void *m_pLivesHud;              // 0xAC
    void *m_pScrew;              // 0xB0
    TUINT8 m_aUnkB4[0x124 - 0xB4];
    TINT m_iUnk124;              // 0x124

    void FinishLevel(TINT a_iUnk);
    TBOOL OpenPauseMenu(class TInputDevice *a_pDevice);
    void StartPlayerHudFades(TINT a_iValue);
    void ShowHUD();

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static AWorldStateView *ms_pSingleton __asm__("_t10TSingleton1Z20ANickToonsWorldState.ms_pSingleton");
};

#endif
