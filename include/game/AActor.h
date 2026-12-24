#ifndef GAME_AACTOR_H
#define GAME_AACTOR_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/AAnimationBreakpointFrame.h"
class AAnimatableObject;
#include "toshi/TEvent.h"

class AActor : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AActor();
    virtual ~AActor();

    // Slots 6 and 11 of the main vtable (lbl_8008E6D0).
    virtual TBOOL SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3);
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Connects this actor to the animatable object's model and its animation
    // events. The second argument is stored at 0x4.
    TBOOL ConnectToModel(const TString8 &a_rString, TINT a_iId);
    // Called for each c_r_hand breakpoint event (the middle argument is the
    // emitter's owner and is not read here).
    void OnHandBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpointFrame *a_pBreakpoint);
    // Starts/stops the sound held in m_iUnk164.
    void SetSoundPlaying(TINT a_iEnable, TINT a_iSound);

    static TBOOL AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    static TBOOL HandleAnimationEvents(void *a_pCaller, void *a_pOwner, void *a_pData);

    TGenericListener m_oListener; // 0x150
    TINT m_iUnk164;               // 0x164: the current sound id
    TUINT8 m_aUnk168[8];          // 0x168..0x16F
};

#endif
