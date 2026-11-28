// Unit 0x7F01FB44-0x7F01FCE8 (was game/Unk7F01FB44.cpp): ACameraHelper
// (include/game/ACameraHelper.h). Its .rodata has no "bad_alloc" string,
// so the unit doesn't include <new>. NonMatching: fn_7F01FB74 differs in
// its schedule only (the original stores w after the whole copy and loads
// the 1.0f last, with lis in r7; see docs/prodg_notes.md).

#include "game/ACameraHelper.h"

// The object lbl_80195670 holds (unknown) and the one its fn_7F01FEE4
// returns (the pointer at 0x4), which has a position at 0x30.
class TUnk7F01FEE4 {
public:
    TUINT8 m_aUnk0[0x30];
    TVector4 m_vPosition; // 0x30
};

class TUnk80195670 {
public:
    TUnk7F01FEE4 *GetUnk4() __asm__("fn_7F01FEE4");
};

extern TUnk80195670 *lbl_80195670;

TDEFINE_CLASS_NORUNTIME(ACameraHelper, TObject, 0x10000, 1);

void ACameraHelper::Unk7F01FB68()
{
    m_iUnk4 = 0;
}

void ACameraHelper::Unk7F01FB74(TVector4 &a_rPosition)
{
    a_rPosition = lbl_80195670->GetUnk4()->m_vPosition;
    a_rPosition.w = 1.0f;
}
