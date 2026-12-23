#ifndef GAME_AWALKERSHOCKWAVE_H
#define GAME_AWALKERSHOCKWAVE_H

#include "game/ANTWorldEntityAnimated.h"
#include "toshi/TRef.h"

class AModelInstance;
class AShield;
class ANTWorldEntity;
class TUnk7F022F6C;

// A walking shockwave (0x170 bytes): it is made for a shield effect, keeps
// the model at 0x15C and animates it while it searches the players for a
// shield of the type given at 0x160. The code is in
// src/game/AWalkerShockwave.cpp (was game/Unk7F1EB0BC.cpp). Its main vtable
// is lbl_8009C928 and its TObject vtable lbl_8009CBB8.
class AWalkerShockwave : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AWalkerShockwave();
    virtual ~AWalkerShockwave(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11: fn_7F1EB830
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12: fn_7F1EBFE4
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14: fn_7F1EC020
    virtual void Unk7F08461C(TINT a_iUnk); // slot 18: fn_7F1EBFA8

    TBOOL IsActive() const TSTRIPPED; // inline below; no copy in the original

    // Makes the wave's named animation (fn_7F1EB470).
    void Unk7F1EB470();
    // Called while the wave is being placed: its owner, position and shield type.
    void Unk7F1EB610(ANTWorldEntity *a_pOwner, const TVector4 &a_rVec, TINT a_iUnk);

    TUnk7F022F6C *m_pAnim;       // 0x150: the named animation
    ANTWorldEntity *m_pOwner154; // 0x154: the entity the wave is aimed at
    TFLOAT m_fUnk158;            // 0x158: -1 while inactive
    TRef<AModelInstance> m_pModel; // 0x15C: "fx_walkershockwaveadd"
    TINT m_iUnk160;              // 0x160: the shield type to hit
    TUINT8 m_aUnk164[0xC];       // 0x164..0x16F

    // Stand-in for the empty string the original keeps after "bad_alloc".
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline TBOOL AWalkerShockwave::IsActive() const { return m_fUnk158 != -1.0f; }
inline const TCHAR *AWalkerShockwave::UnkStripped() { return ""; }

#endif
