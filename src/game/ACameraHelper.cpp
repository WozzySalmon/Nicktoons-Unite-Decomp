// Unit 0x7F01FB44-0x7F01FCE8 (was game/ACameraHelper.cpp): ACameraHelper
// (include/game/ACameraHelper.h). Its .rodata has no "bad_alloc" string,
// so the unit doesn't include <new>.

#include "game/ACameraHelper.h"
#include "game/AFreeCamera.h"
#include "game/ACameraManager.h"

TDEFINE_CLASS_NORUNTIME(ACameraHelper, TObject, 0x10000, 1);

// The original's .rodata starts with -0.9f, which no remaining function
// reads: it came from a function the linker stripped.
TFLOAT ACameraHelper::UnkStripped()
{
    return -0.9f;
}

void ACameraHelper::Unk7F01FB68()
{
    m_iUnk4 = 0;
}

// Copies a_rcSrc to a_rDst with w set to 1. Through reference parameters
// the loads of the copy stay before its stores, as in the original
// (docs/prodg_notes.md, inline helpers with reference parameters).
static inline void CopyPosition(TVector4 &a_rDst, const TVector4 &a_rcSrc)
{
    a_rDst = a_rcSrc;
    a_rDst.w = 1.0f;
}

void ACameraHelper::GetCameraPosition(TVector4 &a_rPosition)
{
    CopyPosition(a_rPosition,
                 ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD));
}
