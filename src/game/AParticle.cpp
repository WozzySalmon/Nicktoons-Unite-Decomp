// Unit 0x7F22C128-0x7F22C4AC (was game/Unk7F22C128.cpp): AParticle
// (include/game/AParticle.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticle.h"
#include "toshi/TColor.h"

TDEFINE_CLASS(AParticle, TObject, 0x10000, 16);

// The colour a particle starts with (white, opaque). Only this unit uses it.
// The static initialiser sets it after the TClass, so its value isn't a
// constant to GCC (a TColor here; the real expression is unknown). It is a
// plain word: read from a TColor, the load is scheduled before the float
// constants' in the constructor, which the original's isn't.
static TUINT32 s_uiStartColour __asm__("s_uiStartColour") = TColor(0xFFFFFFFF).m_uiValue;

AParticle::AParticle()
{
    m_vPosition = TVector4::VEC_ZERO;
    m_vVelocity = TVector4::VEC_ZERO;
    m_vAngularSpeed = TVector4::VEC_ZERO;
    m_vAngles = TVector4::VEC_ZERO;
    m_fAge = 0.0f;
    m_iUnk6C = 0;
    m_fSize = 2.0f;
    m_uiColour = s_uiStartColour;
    m_fLifeTime = 0.0f;
    m_iFrame = 0;
    m_uiFlags = 0;
    m_fUnk78 = 0.0f;
    m_fUnk74 = 0.0f;
    m_fUnk70 = 0.0f;
    m_fUnk6C = 0.0f;
    m_pEmitter = TNULL;
}

AParticle::~AParticle()
{
}

// GCC stores the first two in the other order.
void AParticle::Reset()
{
    m_fLifeTime = 0.0f;
    m_fAge = 0.0f;
    m_iUnk6C = 0;
    if (m_pEmitter)
        m_pEmitter = TNULL;
    OnExpired();
}

void AParticle::OnExpired()
{
}

void AParticle::SetAlpha(TFLOAT a_fAlpha)
{
    m_uiColour = (m_uiColour & ~0xFF) | (TINT)(a_fAlpha * 255.0f);
}

TFLOAT AParticle::GetAlpha()
{
    return ((TUINT8 *)&m_uiColour)[3] * (1.0f / 255.0f);
}
