#ifndef GAME_TUNK7F1FE5D0_H
#define GAME_TUNK7F1FE5D0_H

#include "game/AModelInstance.h"
#include "game/TUnk7F1E8F14.h"
#include "game/AParticle.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

// A 0xC0-byte rat of the eight-slot array in TUnk7F1FF8A8. The methods are
// named after their addresses: this class has no TClass and no name in a
// Toshi decompilation.
class TUnk7F1FE5D0 {
public:
    TUnk7F1FE5D0();
    void Unk7F1FE7C4(TINT a_iUnk);
    void Unk7F1FE8A4(const TVector4 &a_rPosition, const TPooledString8 *a_pName1, TINT a_iUnk2,
                     TINT a_iUnk3, const TPooledString8 *a_pUnk4, const TPooledString8 *a_pName2,
                     TINT a_iUnk6, const TVector4 *a_pDirection, TFLOAT a_fUnk);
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
    AModelInstance *m_ref10;      // 0x10
    AModelInstance *m_ref14;      // 0x14
    AModelInstance *m_ref18;      // 0x18
    const TPString8 *m_pName1C;        // 0x1C
    const TPString8 *m_pName20;        // 0x20
    TINT m_iUnk24;                     // 0x24
    TUINT8 m_aUnk28[0x8];              // 0x28..0x2F
    TUnk7F1E8F14 m_oUnk30;            // 0x30..0x9F
    TFLOAT m_fUnkA0;                   // 0xA0: timer
    TINT m_iUnkA4;                     // 0xA4: particle
    TFLOAT m_fUnkA8;                   // 0xA8
    TFLOAT m_fUnkAC;                   // 0xAC
    AParticle *m_pUnkB0;              // 0xB0: emitter
    TUINT8 m_aUnkB4[0xC];              // 0xB4..0xBF
};

#endif
