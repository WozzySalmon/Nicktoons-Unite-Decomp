#ifndef GAME_TUNK7F1FE5D0_H
#define GAME_TUNK7F1FE5D0_H

#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "game/TUnk7F1E8F14.h"
#include "game/AParticle.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TPString8.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

// A 0xC0-byte rat of the eight-slot array in TUnk7F1FF8A8. The methods are
// named after their addresses: this class has no TClass and no name in a
// Toshi decompilation.
class TUnk7F1FE5D0 {
public:
    TUnk7F1FE5D0();
    ~TUnk7F1FE5D0();
    // Starts the rat (TUnk80195DB8::Unk7F1FF90C passes its arguments on):
    // the two names are kept at 0x1C and 0x20, the model is loaded by
    // a_rModel1's name.
    void Unk7F1FE8A4(const TVector4 &a_rPosition, const TPString8 &a_rName1, const TPString8 &a_rName2,
                     const TString8 &a_rModel1, const TString8 &a_rModel2, TINT a_iUnk,
                     const TVector4 &a_rColour, TFLOAT a_fUnk);
    void Unk7F1FEDB0(TFLOAT a_fDeltaTime);
    void Unk7F1FEF84();
    TBOOL Unk7F1FEFCC() const;
    void Unk7F1FEFFC();
    void Unk7F1FF110(void *a_pUnk);
    void Unk7F1FF118();
    void Unk7F1FF2BC();
    void Unk7F1FF488();
    void Unk7F1FF628(TFLOAT a_fDeltaTime);
    void Unk7F1FF6C8();

    TVector4 m_vec00;                  // 0x0
    TRef<AModelInstance> m_aModels[3]; // 0x10..0x1B: the destructor releases them
    const TPString8 *m_pName1C;        // 0x1C
    const TPString8 *m_pName20;        // 0x20
    TINT m_iUnk24;                     // 0x24
    TUINT8 m_aUnk28[0x8];              // 0x28..0x2F
    TUnk7F1E8F14 m_oUnk30;            // 0x30..0x9F
    TFLOAT m_fUnkA0;                   // 0xA0: timer
    AParticle *m_pUnkA4;               // 0xA4: the shadow's particle
    TFLOAT m_fUnkA8;                   // 0xA8
    TFLOAT m_fUnkAC;                   // 0xAC
    ANTWorldEntity *m_pUnkB0;          // 0xB0: the entity it follows (the player)
    TUINT8 m_aUnkB4[0xC];              // 0xB4..0xBF
};

#endif
