#ifndef GAME_AWALKERSHOCKWAVE_H
#define GAME_AWALKERSHOCKWAVE_H

#include "game/ANTWorldEntityAnimated.h"
#include "toshi/TRef.h"

class AModelInstance;
class AShield;
class ANTWorldEntity;
class ANamedAnimation;

// A walking shockwave (0x170 bytes): it is made for a shield effect, keeps
// the model at 0x15C and animates it while it searches the players for a
// shield of the type given at 0x160. The code is in
// src/game/AWalkerShockwave.cpp (was game/AWalkerShockwave.cpp). Its main vtable
// is lbl_8009C928 and its TObject vtable lbl_8009CBB8.
class AWalkerShockwave : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AWalkerShockwave();
    virtual ~AWalkerShockwave(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11: fn_7F1EB830
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12: fn_7F1EBFE4
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14: fn_7F1EC020
    virtual void SetVisible(TINT a_iUnk); // slot 18: fn_7F1EBFA8

    // Makes the wave's named animation (fn_7F1EB470).
    void CreateAnimations();
    // Called while the wave is being placed: its owner, position and shield type.
    void StartWave(ANTWorldEntity *a_pOwner, const TVector4 &a_rVec, TINT a_iUnk);

    ANamedAnimation *m_pAnim;       // 0x150: the named animation
    ANTWorldEntity *m_pOwner154; // 0x154: the entity the wave is aimed at
    TFLOAT m_fTime; // 0x158: time since it started, -1 while inactive
    TRef<AModelInstance> m_pModel; // 0x15C: "fx_walkershockwaveadd"
    TINT m_iPhase; // 0x160: the phase it hits (players and shields)
    TUINT8 m_aUnk164[0xC];       // 0x164..0x16F

    // Stand-in for the empty string the original keeps after "bad_alloc".
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AWalkerShockwave::UnkStripped() { return ""; }

#endif
