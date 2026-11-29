#ifndef GAME_ASANDYBEHAVIOURESCORT_H
#define GAME_ASANDYBEHAVIOURESCORT_H

#include "game/AAIBehaviour.h"
#include "toshi/TVector4.h"

class ANTWorldEntity;

// Sandy's escort behaviour (0x100 bytes, aligned to 16). Its unit,
// game/ASandyBehaviourEscort.cpp, overrides behaviour slots 9, 12, 14, 33
// and 35; the other functions compute the escort's next position and are
// called by ASanyEscortSchedule's overrides.
class ASandyBehaviourEscort : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    ASandyBehaviourEscort();
    virtual ~ASandyBehaviourEscort();

    virtual void Unk9(TFLOAT a_fDeltaTime); // slot 9
    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk); // slot 12
    virtual void Unk7F1B7760(); // slot 14
    virtual TBOOL Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual void Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk); // slot 35

    TBOOL Unk7F0B5194(TVector4 &a_rOut);
    TBOOL Unk7F0B53A8(TVector4 &a_rOut);
    void Unk7F0B5524();
    TBOOL Unk7F0B5534(TFLOAT a_fUnk);
    TBOOL Unk7F0B558C();
    void *Unk7F0B5594();
    void Unk7F0B559C();
    void Unk7F0B55A8();

    // Stand-ins for the removed inline members whose strings and constants
    // stay in the original's .rodata between "bad_alloc" and the vtable.
    const TCHAR *UnkStripped1() TSTRIPPED;
    const TCHAR *UnkStripped2() TSTRIPPED;
    const TCHAR *UnkStripped3() TSTRIPPED;
    const TCHAR *UnkStripped4() TSTRIPPED;
    const TCHAR *UnkStripped5() TSTRIPPED;
    TINT UnkStripped6() TSTRIPPED;

    ANTWorldEntity *m_pUnkE0; // 0xE0: the previous target
    TFLOAT m_fUnkE4;          // 0xE4: the distance along the escort path
    TFLOAT m_fUnkE8;          // 0xE8: the countdown
    TINT m_iUnkEC;            // 0xEC
    TINT m_iUnkF0;            // 0xF0
    TINT m_iUnkF4;            // 0xF4
    TUINT8 m_aUnkF8[8];       // 0xF8..0xFF: keeps the 16-byte alignment
};

inline const TCHAR *ASandyBehaviourEscort::UnkStripped1() { return ""; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped2() { return "Sandy"; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped3() { return "[ERROR] %s is to long, needs to be less then %d characters\n"; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped4() { return "TTextureFactoryHAL"; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped5() { return "TTextureResourceHAL"; }
inline TINT ASandyBehaviourEscort::UnkStripped6() { return 0; }

#endif
