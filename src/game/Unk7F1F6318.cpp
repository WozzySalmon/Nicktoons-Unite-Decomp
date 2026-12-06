#include <new>
#include "game/TUnk7F1F6434.h"

inline const TCHAR *TUnk7F1F6434::UnkStrippedHAL1() { return "TTextureFactoryHAL"; }
inline const TCHAR *TUnk7F1F6434::UnkStrippedHAL2() { return "TTextureResourceHAL"; }
#include "game/AAnimationBreakpointParticles.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

// The start effect's name (a pooled string set elsewhere).
extern TPString8 lbl_80196F98 __asm__("lbl_80196F98");

TUnk7F1F6318::TUnk7F1F6318() {}

TUnk7F1F6318::~TUnk7F1F6318() {}

void TUnk7F1F6318::Start(const TVector4 &a_rPosition)
{
    m_oRing.Start(a_rPosition);
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F98, a_rPosition, TVector4::VEC_NEGY, 1);
}

void TUnk7F1F6318::Stop()
{
    m_oRing.Stop();
}

void TUnk7F1F6318::Update(TFLOAT a_fDeltaTime)
{
    m_oRing.Update(a_fDeltaTime);
}

TBOOL TUnk7F1F6318::IsActive()
{
    return m_oRing.m_fTime != -1.0f;
}
