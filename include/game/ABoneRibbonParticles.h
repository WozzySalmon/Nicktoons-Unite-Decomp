#ifndef GAME_ABONERIBBONPARTICLES_H
#define GAME_ABONERIBBONPARTICLES_H

#include "game/AInterpRibbonParticles.h"

class AModelInstance;

// "bone_ribbon_particles" (0xC0 bytes, vtable lbl_800A5FE0): follows a bone
// of a model.
class ABoneRibbonParticles : public AInterpRibbonParticles {
public:
    ABoneRibbonParticles();
    virtual ~ABoneRibbonParticles();

    virtual void InitParticles();                         // slot 12
    virtual void Reset();                         // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime);     // slot 14
    // In-class like the base's: the original pools "bone_ribbon_particles" with the header
    // strings and writes these three last.
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("bone_ribbon_particles") == 0; }
    virtual AParticleSystemBase *Create() { return new ABoneRibbonParticles(); }
    virtual TINT GetType() { return 10; }

    void SetBone(AModelInstance *a_pModel, TINT a_iBone);

    AModelInstance *m_pModel;     // 0xB0
    TINT m_iBone;                 // 0xB4
    TUINT8 m_aUnkB8[0x8];         // 0xB8
};

#endif
