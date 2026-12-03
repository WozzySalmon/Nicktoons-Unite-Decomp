// Unit 0x7F069938-0x7F0699C0: the ground search callback (lbl_8004FF50).
#include <new>
#pragma implementation "TUnk8004FF50Deleter.h"
#include "game/TUnk8004FF50Deleter.h"
#include "toshi/TVector4.h"

inline TBOOL TUnk8004FF50Deleter::Unk5(TUnk7F068444 *) { return TFALSE; }
inline TBOOL TUnk8004FF50Deleter::Unk7(ANTWorldEntity *) { return TFALSE; }
inline TUnk8004FF50Deleter::~TUnk8004FF50Deleter() {}
inline TBOOL TUnk8004FF50Deleter::Unk4(const TVector4 &a_rcNormal)
{
    return a_rcNormal.Unk7F299154(TVector4::VEC_NEGY) >= 0.7f;
}
