#ifndef GAME_TUNK80195D60_H
#define GAME_TUNK80195D60_H

#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "toshi/TRef.h"
#include "toshi/T2Array.h"

class AModelInstance;

// A water splash (0x10 bytes): an "fx_watersplash" model (or the toxic one)
// that grows and fades for 0.6 seconds. Its destructor takes the flag that
// frees it. The code is in src/game/Unk7F1E0E88.cpp.
class TUnk7F1E0E88 {
public:
    enum { KIND_WATER = 0, KIND_TOXIC = 1 };

    TUnk7F1E0E88();
    ~TUnk7F1E0E88();

    void Init(TINT a_iKind) __asm__("fn_7F1E0FB8");
    // Puts the splash at a_rPosition, facing a_rNormal, at a random turn.
    void Start(const TVector4 &a_rPosition, const TVector4 &a_rNormal, TFLOAT a_fScale);
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F1E12E8");

    TRef<AModelInstance> m_oModel; // 0x0
    TFLOAT m_fScale;               // 0x4
    TFLOAT m_fTimer;               // 0x8: 0.6 at the start, counts down
    TINT m_iKind;                  // 0xC
};

// The water splashes (0x208 bytes, in lbl_80195D60): 16 plain ones, then 16
// toxic ones when the level has toxic water. Its vtable pointer is last. The
// array is a T2Array<TUnk7F1E0E88, 32> (same layout as a plain array; the
// inlined T2Array destructor gives the original destructor's `addic.` loop).
// The code is in src/game/Unk7F1E14E0.cpp.
class TUnk80195D60 : public TSingleton<TUnk80195D60> {
public:
    enum { NUM_PER_KIND = 16, NUM_SPLASHES = 32 };

    TUnk80195D60() __asm__("fn_7F1E14E0");
    virtual ~TUnk80195D60();

    // Starts a splash of kind a_iKind (0 water, 1 toxic) when one is free.
    void Unk7F1E1590(const TVector4 &a_rPosition, const TVector4 &a_rNormal, TINT a_iKind, TFLOAT a_fScale) __asm__("fn_7F1E1590");
    void Update(TFLOAT a_fDeltaTime);
    TUnk7F1E0E88 *GetFreeSplash(TINT a_iKind);
    // Stand-in for a stripped inline whose 0.0f sits before Update's in
    // .rodata.
    static TFLOAT UnkStripped() TSTRIPPED;

    T2Array<TUnk7F1E0E88, NUM_SPLASHES> m_aSplashes; // 0x4
};

#endif
