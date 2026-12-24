// Unit 0x7F026E40-0x7F0274D8: ACheatManager, the button sequence reader, and
// the functions its sequences run (include/game/ACheatManager.h).
#include <new>
#include "game/AGUIMenu.h"
#include "game/AInputMap.h"
#include "game/AGoddardSaveState.h"
#include "game/AApplication.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk7F028174.h"
#include "game/ACheatManager.h"
#include "game/AVibratorManager.h"
#include "game/AVibratorManager.h"
#include "game/AGUISystemView.h"
#include "game/AWeaponManager.h"
#include "game/ALivesManager.h"
#include "game/ATokenManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TUtil.h"

// The cheat that opens every level (game/ALevelSelectScreen.cpp).
void OpenAllLevels();
void ToggleInfiniteEnergy(TINT a_iValue) __asm__("ToggleInfiniteEnergy__Fv");

void GiveTokens();
void UnlockDannyWeapons();
void UnlockTimmyWeapons();
void UnlockJimmyWeapons();
void UnlockBobWeapons();
void UnlockAllWeapons();
void SetAllWeapons0();
void SetAllWeapons1();
void SetAllWeapons2();
void CheatInfiniteEnergy();
void CheatSkipLevel();
void CheatExtraLife();
void CheatOpenLevels();

static const TUnk80195698Sequence s_aTUnk80195698Sequences[] = {
    {{16, 17, 17, 17, 2, 2, 0, 0, 0, 0}, 6, GiveTokens},
    {{2, 17, 18, 18, 33, 1, 0, 0, 0, 0}, 6, UnlockDannyWeapons},
    {{2, 17, 18, 18, 31, 1, 0, 0, 0, 0}, 6, UnlockJimmyWeapons},
    {{2, 17, 18, 18, 2, 1, 0, 0, 0, 0}, 6, UnlockTimmyWeapons},
    {{2, 17, 18, 18, 1, 1, 0, 0, 0, 0}, 6, UnlockBobWeapons},
    {{16, 16, 16, 2, 2, 33, 0, 0, 0, 0}, 6, UnlockAllWeapons},
    {{2, 16, 16, 17, 33, 2, 0, 0, 0, 0}, 6, SetAllWeapons0},
    {{2, 16, 16, 17, 31, 2, 0, 0, 0, 0}, 6, SetAllWeapons1},
    {{2, 16, 16, 17, 1, 2, 0, 0, 0, 0}, 6, SetAllWeapons2},
    {{2, 2, 16, 17, 16, 2, 0, 0, 0, 0}, 6, CheatInfiniteEnergy},
    {{2, 2, 18, 19, 17, 31, 0, 0, 0, 0}, 6, CheatSkipLevel},
    {{2, 18, 2, 19, 2, 18, 0, 0, 0, 0}, 6, CheatExtraLife},
};

static const TUnk80195698Sequence s_aTUnk80195698Sequence = {
    {2, 2, 2, 16, 16, 16, 0, 0, 0, 0}, 6, CheatOpenLevels
};

ACheatManager *ACheatManager::ms_pSingleton = TNULL;

ACheatManager::ACheatManager()
{
    ms_pSingleton = this;
    m_iSequenceLength = 0;
    m_iEnabled = 0;
    m_iMode = 1;
    ClearSequence();
}

ACheatManager::~ACheatManager()
{
    ms_pSingleton = TNULL;
}

void ACheatManager::SetEnabled(TINT a_iEnabled, TINT a_iMode)
{
    if (m_iEnabled == 0 && a_iEnabled != 0)
        ClearSequence();
    m_iEnabled = a_iEnabled;
    m_iMode = a_iMode;
}

void ACheatManager::OnButton(const TInputInterface::InputEvent &a_rEvent)
{
    if (m_iEnabled == 0)
        return;
    TINT iType = a_rEvent.m_eEventType;
    if (iType != TInputInterface::EVENT_TYPE_GONE_DOWN)
        return;

    TINT iDoodad = GetButtonCode(a_rEvent.m_iDoodad);
    TINT iIndex = m_iSequenceLength++;
    m_aSequence[iIndex] = iDoodad;
    if (m_iSequenceLength > 9)
        m_iSequenceLength = iType;
    CheckSequences();
}

TINT ACheatManager::GetButtonCode(const TInputDevice::Doodad &a_rDoodad)
{
    switch (a_rDoodad) {
    case TInputDeviceController::BUTTON_DPAD_UP: return 16;
    case TInputDeviceController::BUTTON_DPAD_DOWN: return 17;
    case TInputDeviceController::BUTTON_DPAD_LEFT: return 18;
    case TInputDeviceController::BUTTON_DPAD_RIGHT: return 19;
    case TInputDeviceController::BUTTON_CONTEXT_1: return 31;
    case TInputDeviceController::BUTTON_CONTEXT_2: return 2;
    case TInputDeviceController::BUTTON_CONTEXT_3: return 1;
    case TInputDeviceController::BUTTON_CONTEXT_4: return 33;
    default: return -1;
    }
}

void ACheatManager::CheckSequences()
{
    const TUnk80195698Sequence *pSequences = s_aTUnk80195698Sequences;
    TINT iNumSequences = 12;
    if (m_iMode == 0) {
        pSequences = &s_aTUnk80195698Sequence;
        iNumSequences = 1;
    }

    for (TINT i = 0; i < iNumSequences; i++) {
        TINT iHistory = m_iSequenceLength - 1;
        TINT iButton = pSequences[i].m_iCount - 1;
        TINT iMatches = 1;
        while (iHistory != m_iSequenceLength && iButton >= 0) {
            if (iHistory < 0)
                iHistory = 9;
            if (m_aSequence[iHistory] != pSequences[i].m_aDoodads[iButton]) {
                iMatches = 0;
                break;
            } else {
                iHistory--;
                iButton--;
            }
        }
        if (iMatches) {
            pSequences[i].m_pCallback();
            ClearSequence();
            return;
        }
    }
}

void ACheatManager::ClearSequence()
{
    TUtil::MemSet(m_aSequence.GetArray(), 0, sizeof(m_aSequence));
    m_iSequenceLength = 0;
}

void GiveTokens()
{
    ATokenManager *pSingleton = ATokenManager::ms_pSingleton;
    TBOOL bCreated = TTRUE;
    if (pSingleton == TNULL)
        bCreated = TFALSE;
    if (bCreated) {
        ATokenManager::ms_pSingleton->AddTokens(0, 999);
        ATokenManager::ms_pSingleton->AddTokens(1, 999);
        ATokenManager::ms_pSingleton->AddTokens(2, 999);
        ATokenManager::ms_pSingleton->AddTokens(3, 999);
    }
}

void UnlockDannyWeapons()
{
    AWeaponManager::ms_pSingleton->SetUnlocked(1, 3, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(2, 3, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(3, 3, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(0, 3, 1);
}

void UnlockTimmyWeapons()
{
    AWeaponManager::ms_pSingleton->SetUnlocked(14, 1, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(15, 1, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(13, 1, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(6, 1, 1);
}

void UnlockJimmyWeapons()
{
    AWeaponManager::ms_pSingleton->SetUnlocked(9, 0, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(10, 0, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(11, 0, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(8, 0, 1);
}

void UnlockBobWeapons()
{
    AWeaponManager::ms_pSingleton->SetUnlocked(5, 2, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(6, 2, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(7, 2, 1);
    AWeaponManager::ms_pSingleton->SetUnlocked(4, 2, 1);
}

void UnlockAllWeapons() { AWeaponManager::ms_pSingleton->UnlockAll(); }
void SetAllWeapons0() { AWeaponManager::ms_pSingleton->SetAllLevels(0); }
void SetAllWeapons1() { AWeaponManager::ms_pSingleton->SetAllLevels(1); }
void SetAllWeapons2() { AWeaponManager::ms_pSingleton->SetAllLevels(2); }
void CheatInfiniteEnergy() { ToggleInfiniteEnergy(0); }
void CheatSkipLevel() { ANickToonsWorldState::EndLevelCommand(0); }
void CheatExtraLife() { ALivesManager::ms_pSingleton->AddLives(1); }
void CheatOpenLevels() { OpenAllLevels(); }
