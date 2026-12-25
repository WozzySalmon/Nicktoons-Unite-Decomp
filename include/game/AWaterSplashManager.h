#ifndef GAME_AWATERSPLASHMANAGER_H
#define GAME_AWATERSPLASHMANAGER_H

#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "toshi/TRef.h"
#include "toshi/T2Array.h"

class AModelInstance;

// A water splash (0x10 bytes): an "fx_watersplash" model (or the toxic one)
// that grows and fades for 0.6 seconds. Its destructor takes the flag that
// frees it. The code is in src/game/AWaterSplash.cpp.
class AWaterSplash {
public:
    enum { KIND_WATER = 0, KIND_TOXIC = 1 };

    AWaterSplash();
    ~AWaterSplash();

    void Init(TINT a_iKind);
    // Puts the splash at a_rPosition, facing a_rNormal, at a random turn.
    void Start(const TVector4 &a_rPosition, const TVector4 &a_rNormal, TFLOAT a_fScale);
    void Update(TFLOAT a_fDeltaTime);

    TRef<AModelInstance> m_oModel; // 0x0
    TFLOAT m_fScale;               // 0x4
    TFLOAT m_fTimer;               // 0x8: 0.6 at the start, counts down
    TINT m_iKind;                  // 0xC
};

// The water splashes (0x208 bytes, in g_pWaterSplashManager): 16 plain ones, then 16
// toxic ones when the level has toxic water. Its vtable pointer is last. The
// array is a T2Array<AWaterSplash, 32> (same layout as a plain array; the
// inlined T2Array destructor gives the original destructor's `addic.` loop).
// The code is in src/game/AWaterSplashManager.cpp.
class AWaterSplashManager : public TSingleton<AWaterSplashManager> {
public:
    enum { NUM_PER_KIND = 16, NUM_SPLASHES = 32 };

    AWaterSplashManager();
    virtual ~AWaterSplashManager();

    // Starts a splash of kind a_iKind (0 water, 1 toxic) when one is free.
    void StartSplash(const TVector4 &a_rPosition, const TVector4 &a_rNormal, TINT a_iKind, TFLOAT a_fScale);
    void Update(TFLOAT a_fDeltaTime);
    AWaterSplash *GetFreeSplash(TINT a_iKind);
    // Stand-in for a stripped inline whose 0.0f sits before Update's in
    // .rodata.
    static TFLOAT UnkStripped() TSTRIPPED;

    T2Array<AWaterSplash, NUM_SPLASHES> m_aSplashes; // 0x4
};

#endif
