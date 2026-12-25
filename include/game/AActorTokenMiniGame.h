#ifndef GAME_AACTORTOKENMINIGAME_H
#define GAME_AACTORTOKENMINIGAME_H

#include "toshi/T2Array.h"
#include "game/AWorldPropAnimated.h"
#include "toshi/TPString8.h"
#include "toshi/TString8.h"

class AMotorComponent;
class ANTEntityComponent;
class ATriggerCounter;
class AEntityParams;

// The second argument of slot 43: a word at 0 and a world entity at 4. The
// original reads both directly from the pointer it receives.
class ATokenGameMessage {
public:
    TINT m_iCommand;
    ANTWorldEntity *m_pTarget;
};

// One of the actors of the mini-games (0x4C0 bytes, 16-aligned). Its code is in
// src/game/AActorTokenMiniGame.cpp. Its main vtable is _vt.19AActorTokenMiniGame at 0x14,
// its ATriggerUtil vtable _vt.19AActorTokenMiniGame.12ATriggerUtil at 0x154 and its TObject vtable
// _vt.19AActorTokenMiniGame.7TObject at 0x18. The declarations below are tools/vtdecl.py's output
// for _vt.19AActorTokenMiniGame against _vt.18AWorldPropAnimated: overrides keep the shared
// headers' names, and slots 84-96 are new. Slot 31's return type and two
// arguments are taken from the identical code of ANTCharEntity::GetReactionForce (ANTCharEntity's
// override in the same slot): r3 is the hidden return pointer, r4 this, r5/r6
// the arguments.
class AActorTokenMiniGame : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    AActorTokenMiniGame();
    AActorTokenMiniGame(const TPString8 &a_rName);
    virtual ~AActorTokenMiniGame(); // slot 1

    void ResetTalk();
    void ShowDialog(TINT a_iString, TINT a_iUnk);
    void SetTalkingPlayer(TObject *a_pObject);
    void ClearTalkingPlayer();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual TVector4 GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor); // slot 31
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual TBOOL CanInteract(); // slot 48
    virtual void PlayTalkAnimation(); // slot 84
    virtual TBOOL HasTalkFinished(TFLOAT a_fUnk); // slot 85
    virtual void PlayIdleAnimation(); // slot 86
    virtual void Unk7F1A2284(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 87
    virtual void Unk7F1A2288(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 88
    virtual void TriggerStartTargets(); // slot 89
    virtual void TriggerCompleteTargets(); // slot 90
    virtual void OnTalkIntro(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut); // slot 91
    virtual void OnTalkInProgress(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 92
    virtual void OnTalkComplete(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut); // slot 93
    virtual void OnTalkFinished(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut); // slot 94
    virtual void OnTalkAfterwards(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 95
    virtual TINT GetPortrait(); // slot 96

    TUINT8 m_aUnk170[0x100]; // 0x170..0x26F
    TINT m_iIntroDialog;          // 0x270
    TINT m_iInProgressDialog;          // 0x274
    TINT m_iCompleteDialog;          // 0x278
    TINT m_iFinishedDialog;          // 0x27C
    TINT m_iAfterwardsDialog;          // 0x280
    TINT m_iTalkState;          // 0x284: the current target state
    TFLOAT m_fDelay;        // 0x288: the delay timer
    TFLOAT m_fStartTargetTimeDelay;        // 0x28C
    TFLOAT m_fCompletionTargetTimeDelay;        // 0x290
    T2Array<TString8, 0x21> m_aStr294; // 0x294..0x41F: the target names
    ANTWorldEntity *m_apTokens[0x21]; // 0x420..0x4A3: the named entities
    ATriggerCounter *m_pTokenCounter; // 0x4A4
    ANTWorldEntity *m_pTalkingPlayer; // 0x4A8: the player being followed
    TFLOAT m_fTalkTime;        // 0x4AC
    TINT m_iDialogActive;          // 0x4B0
    TUINT8 m_aUnk4B4[0xC];   // 0x4B4..0x4BF
};

// These four are emitted after the static initialiser in the original, like
// AActorSandy's inline functions.
inline TBOOL AActorTokenMiniGame::CanInteract() { return TTRUE; }
inline void AActorTokenMiniGame::Unk7F1A2284(ANTWorldEntity *a_pUnk, void *a_pUnk2) {}
inline void AActorTokenMiniGame::Unk7F1A2288(ANTWorldEntity *a_pUnk, void *a_pUnk2) {}
inline TINT AActorTokenMiniGame::GetPortrait() { return 0; }

#endif
