#ifndef GAME_AMILKPARTICLES_H
#define GAME_AMILKPARTICLES_H

#include "game/ASplashParticles.h"

// "milk_particles": a splash particle system that also fades its quads along
// a curve between two corner sets.
class AMilkParticles : public ASplashParticles {
public:
    AMilkParticles();
    virtual ~AMilkParticles();

    virtual void SetCount(TINT a_iCount);       // slot 5
    virtual void InitParticles();                          // slot 11
    virtual void Reset();                          // slot 12
    virtual TBOOL Update(TFLOAT a_fDelta);          // slot 13
    virtual void Render();                          // slot 14
    virtual TBOOL IsType(const TString8 &a_rName); // slot 15
    virtual AParticleSystemBase *Create();          // slot 16
    virtual TINT GetType();                                  // slot 17

    // Copies the view's four corner vectors and normalises them.
    void CopyViewCorners();
    // Moves a_rBase along the curve at a_fTime (clamped to m_fUnk140).
    TVector4 GetCurvePosition(TFLOAT a_fTime, const TVector4 &a_rAxis, const TVector4 &a_rBase);

    TVector4 m_vStartCurve;      // 0x120
    TVector4 m_vEndCurve;      // 0x130
    TFLOAT m_fCurveTime;        // 0x140
    TFLOAT m_fStartScale;        // 0x144
    TFLOAT m_fEndScale;        // 0x148
    TINT m_iCurved;          // 0x14C
    TINT m_iLastCount;          // 0x150
    TUINT8 m_aUnk154[0xC];   // 0x154
    TVector4 m_vCornerAxis2;      // 0x160
    TVector4 m_vCornerAxis0;      // 0x170
    TVector4 m_vCornerAxis3;      // 0x180
    TVector4 m_vCornerAxis1;      // 0x190
    TFLOAT m_fUnk1A0;        // 0x1A0
    TUnkFloatPages m_oSpawnTimes; // 0x1A4
    TUINT8 m_aUnk1B4[0xC];   // 0x1B4
};

#endif
