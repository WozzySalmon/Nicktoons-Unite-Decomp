#ifndef GAME_TUNK7F229810_H
#define GAME_TUNK7F229810_H

#include "game/TUnk7F229A0C.h"

class AModelInstance;

// "bone_ribbon_particles" (0xC0 bytes, vtable lbl_800A5FE0): follows a bone
// of a model.
class TUnk7F229810 : public TUnk7F229A0C {
public:
    TUnk7F229810();
    virtual ~TUnk7F229810();

    virtual void InitParticles();                         // slot 12
    virtual void Reset();                         // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime);     // slot 14
    // In-class like the base's: the original pools "bone_ribbon_particles" with the header
    // strings and writes these three last.
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("bone_ribbon_particles") == 0; }
    virtual TUnk7F221854 *Create() { return new TUnk7F229810(); }
    virtual TINT GetType() { return 10; }

    void SetBone(AModelInstance *a_pModel, TINT a_iBone);

    AModelInstance *m_pModel;     // 0xB0
    TINT m_iBone;                 // 0xB4
    TUINT8 m_aUnkB8[0x8];         // 0xB8
};

#endif
