// Unit 0x7F01FB44-0x7F01FCE8 (was game/Unk7F01FB44.cpp): ACameraHelper
// (include/game/ACameraHelper.h). Its .rodata has no "bad_alloc" string,
// so the unit doesn't include <new>. NonMatching: fn_7F01FB74 differs in
// its schedule only (the original stores w after the whole copy and loads
// the 1.0f last, with lis in r7; see docs/prodg_notes.md).

#include "game/ACameraHelper.h"
#include "game/TUnk80195670.h"

TDEFINE_CLASS_NORUNTIME(ACameraHelper, TObject, 0x10000, 1);

void ACameraHelper::Unk7F01FB68()
{
    m_iUnk4 = 0;
}

void ACameraHelper::Unk7F01FB74(TVector4 &a_rPosition)
{
    a_rPosition = TUnk80195670::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    a_rPosition.w = 1.0f;
}
