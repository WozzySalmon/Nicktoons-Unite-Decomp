#ifndef GAME_AINTERPRIBBONPARTICLES_H
#define GAME_AINTERPRIBBONPARTICLES_H

#include "game/ARibbonParticles.h"

// "interp_ribbon_particles" (0xB0 bytes, vtable lbl_800A6170): adds a point
// every m_fInterval seconds, filling the gap since the last one.
class AInterpRibbonParticles : public ARibbonParticles {
public:
    AInterpRibbonParticles();
    virtual ~AInterpRibbonParticles();

    virtual void InitParticles();                         // slot 12
    virtual void Reset();                         // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime);     // slot 14
    // In-class like the base's: the original pools "interp_ribbon_particles" with the header
    // strings and writes these three last.
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("interp_ribbon_particles") == 0; }
    virtual AParticleSystemBase *Create() { return new AInterpRibbonParticles(); }
    virtual TINT GetType() { return 30; }
    virtual void Finish();                        // slot 21

    void SetInterval(TFLOAT a_fInterval);
    void SetInterpFlag(TINT a_usFlag, TBOOL a_bSet);

    TVector4 m_vDirection;        // 0x90
    TFLOAT m_fInterval;           // 0xA0
    TFLOAT m_fTime;               // 0xA4
    TINT m_iLastPoint;            // 0xA8
    TUINT16 m_usInterpFlags;      // 0xAC
};

#endif
