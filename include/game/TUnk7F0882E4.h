#ifndef GAME_TUNK7F0882E4_H
#define GAME_TUNK7F0882E4_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "game/AConsoleVar.h"

class ANTCharEntity;

// A 0x28-byte object with a position, a float and three ints, one entity
// pointer and a vtable (lbl_800559A8) at 0x24. Its constructor is
// fn_7F0882E4. Unk7F0883A8 scales a value between two console-variable
// limits by the distance from this position to the camera.
class TUnk7F0882E4 {
public:
    TUnk7F0882E4(ANTCharEntity *a_pEntity) __asm__("fn_7F0882E4");
    virtual ~TUnk7F0882E4();

    virtual void SetPosition(const TVector4 &a_rcPos) { m_vPos = a_rcPos; }
    virtual void SetUnk10(TFLOAT a_fUnk) { m_fUnk10 = a_fUnk; }
    virtual void SetUnk14(TINT a_iUnk) { m_iUnk14 = a_iUnk; }
    virtual void SetUnk1C(TINT a_iUnk) { m_iUnk1C = a_iUnk; }
    virtual void Reset();
    virtual void Unk7() {}
    virtual void Unk8() {}
    virtual void SetUnk18(TINT a_iUnk) { m_iUnk18 = a_iUnk; }

    TFLOAT Unk7F0883A8();

    TVector4 m_vPos;         // 0x00
    TFLOAT m_fUnk10;         // 0x10
    TINT m_iUnk14;           // 0x14
    TINT m_iUnk18;           // 0x18
    TINT m_iUnk1C;           // 0x1C
    ANTCharEntity *m_pUnk20; // 0x20

    static AConsoleVar cvIconMaxScale;
    static AConsoleVar cvIconMaxRange;
    static AConsoleVar cvIconMinScale;
    static AConsoleVar cvIconMinRange;
};

#endif
