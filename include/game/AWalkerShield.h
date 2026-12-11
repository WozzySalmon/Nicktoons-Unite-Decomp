#ifndef GAME_AWALKERSHIELD_H
#define GAME_AWALKERSHIELD_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F1F6E64.h"
#include "game/TUnk7F1F8024.h"
#include "toshi/TRef.h"

// The walker's shield (0x1C0 bytes), a world entity with two models, three
// bone-named sub-objects and an animated value. Its main vtable is
// lbl_800A08B0 and its TObject vtable is lbl_800A0B40.
class AWalkerShield : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AWalkerShield();
    virtual ~AWalkerShield(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F08461C(TINT a_iUnk); // slot 18

    void BuildAnimation(); // fn_7F1F7738
    void Unk7F1F7B64();
    void Unk7F1F7BE0();
    // True while the shield is up (AWalker's death drops it).
    TBOOL IsActive() const TSTRIPPED; // inline below; no copy in the original

    TINT m_iUnk150;                  // 0x150
    TUnk7F022F6C *m_pAnimation154;   // 0x154
    TFLOAT m_fUnk158;                // 0x158
    TRef<AModelInstance> m_oModel15C; // 0x15C
    TUnk7F1F6E64 m_oValue160;        // 0x160
    TFLOAT m_fUnk174;                // 0x174
    TRef<AModelInstance> m_oModel178; // 0x178
    TUnk7F1F8024 m_aObjects17C[3];   // 0x17C..0x19F
    TINT m_aiIndices1A0[3];          // 0x1A0
    TFLOAT m_fUnk1AC;                // 0x1AC
    TINT m_iSound1B0;                // 0x1B0
    TUINT8 m_aUnk1B4[0xC];           // 0x1B4..0x1BF
};

inline TBOOL AWalkerShield::IsActive() const { return m_iUnk150 != 0; }

#endif
