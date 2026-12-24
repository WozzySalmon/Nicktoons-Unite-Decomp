// Unit 0x7F174AB4-0x7F175460 (was game/Unk7F174AB4.cpp):
// AProjectileVladFastAttackMissile.

#include <new>
// TTextureFactory's strings are in this unit's .rodata, before its floats.
#include "toshi/TTextureFactory.h"
#include "game/ACollisionManager2.h"
#include "game/AProjectileVladFastAttackMissile.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F1DFF10.h"


extern TPString8 lbl_80196F4C;
extern TPString8 lbl_80196F74;
extern TPString8 lbl_80196F94;
extern TPString8 lbl_8019721C;
extern TPString8 lbl_801972A4;

TDEFINE_CLASS(AProjectileVladFastAttackMissile, AProjectile, 0x10000, 16);

AProjectileVladFastAttackMissile::AProjectileVladFastAttackMissile()
    : AProjectile(0x14), m_iUnk40(0), m_iUnk44(0), m_pUnk48(TNULL), m_pUnk4C(TNULL),
      m_oUnk50(this, 0xFFD3FCFF, 5.0f),
      m_oUnk60(g_pUnk80195B1C->m_pUnk10->m_fUnk48, g_pUnk80195B1C->m_pUnk10->m_fUnk4C, 30.0f),
      m_pUnk78(TNULL),
      m_oHelper80(0, 0x51, &lbl_8019721C, &lbl_80196F4C, -0x93,
                  g_pUnk80195B1C->m_pUnk10->m_fUnk50),
      m_iUnk144(-1)
{
}

AProjectileVladFastAttackMissile::~AProjectileVladFastAttackMissile()
{
}

void AProjectileVladFastAttackMissile::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    AProjectile::Unk05(a_rUnk10, a_rUnk20);

    m_iUnk40 = 0;
    m_fUnk140 = 1.6f;

    m_pUnk4C = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196F94, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (!m_pUnk4C)
        return;

    m_pUnk48 = ((AParticleSystemGeneric *)m_pUnk4C)->GetEmitter(lbl_80196F94)->Unk7F233D80();
    if (!m_pUnk48) {
        m_pUnk4C->Unk7F22CF78();
        m_pUnk4C = TNULL;
        return;
    }

    const TVector4 *pZero = &TVector4::VEC_ZERO;
    m_pUnk48->m_vUnk10 = a_rUnk10;
    m_pUnk48->m_fUnk5C = g_pUnk80195B1C->m_pUnk10->m_fUnk44 + m_oUnk60.m_fUnk8;
    if (m_pUnk48->m_uiUnk68 & 5)
        m_pUnk48->m_vUnk30.z = pZero->z;
    else if (!(m_pUnk48->m_uiUnk68 & 4))
        m_pUnk48->m_vUnk30 = *pZero;

    m_oUnk50.Unk7F1E1740();

    m_pUnk78 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_801972A4, m_vUnk10, TVector4::VEC_POSY, TTRUE);
}

void AProjectileVladFastAttackMissile::Unk7F174E4C(TINT a_iUnk44, TINT a_iUnk144)
{
    m_iUnk144 = a_iUnk144;
    if (!m_pUnk48) {
        Unk06();
        return;
    }
    m_iUnk44 = a_iUnk44;
    m_oHelper80.Unk7F1E6A30(a_iUnk44);
}

void AProjectileVladFastAttackMissile::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;
    if (m_iUnk40)
        Unk7F174EEC(a_fDeltaTime);
    else
        Unk7F175024(a_fDeltaTime);
}

void AProjectileVladFastAttackMissile::Unk7F174EEC(TFLOAT a_fDeltaTime)
{
    TUnk7F1E6BEC *pHelper80 = &m_oHelper80;
    pHelper80->Unk7F1E6BA4(a_fDeltaTime);

    TINT iFlag = 1;
    if (pHelper80->m_pEffectAC == TNULL)
        iFlag = 0;
    if (iFlag == 0) {
        m_iUnk40 = 0;
        Unk06();
    }
}

void AProjectileVladFastAttackMissile::Unk7F174F58()
{
    if (m_pUnk48) {
        m_pUnk48->Reset();
        m_pUnk48 = TNULL;
    }
    if (m_pUnk4C) {
        m_pUnk4C->Unk7F22CF78();
        m_pUnk4C = TNULL;
    }
    m_oUnk50.Unk7F1E187C();
    if (m_pUnk78) {
        m_pUnk78->Unk7F22CF48(0, 1);
        m_pUnk78 = TNULL;
    }
    m_iUnk44 = 0;
}

void AProjectileVladFastAttackMissile::Unk07()
{
    Unk7F174F58();
    Unk06();
}

void AProjectileVladFastAttackMissile::Unk7F175024(TFLOAT a_fDeltaTime)
{
    m_fUnk140 -= a_fDeltaTime;
    if (m_fUnk140 <= 0.0f) {
        Unk7F174F58();
        Unk06();
        return;
    }

    TFLOAT fOffset = g_pUnk80195B1C->m_pUnk10->m_fUnk44 * 0.1f;
    TVector4 vOld = m_vUnk10;
    vOld.y -= fOffset;
    AProjectile::Unk03(a_fDeltaTime);

    TVector4 vCurrent = m_vUnk10;
    vCurrent.y += fOffset;
    TVector4 vDelta = vCurrent - vOld;
    TFLOAT fLength = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fLength);

    if (ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vOld, vDelta, fLength, TNULL, TNULL, 0, -0xB1, 0x27)) {
        TVector4 vHit = vOld + vDelta * fLength;
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F74, vHit, TVector4::VEC_NEGY, TTRUE);
        m_oHelper80.Unk7F1E6A38(vHit, 0, 1.0f);
        if (m_iUnk144 != -1)
            ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnk144, vHit.AsVector3(), -1.0f);
        m_iUnk40 = 1;
        Unk7F174F58();
        return;
    }

    m_pUnk48->m_vUnk10 = m_vUnk10;
    m_oUnk60.Unk7F1E6DA4(a_fDeltaTime);
    m_pUnk48->m_fUnk5C = g_pUnk80195B1C->m_pUnk10->m_fUnk44 * 1.5f + m_oUnk60.GetValue();
    m_oUnk50.Unk7F1E194C(TVector4::VEC_ZERO, -g_pUnk80195B1C->m_pUnk10->m_fUnk38);

    if (m_pUnk78)
        m_pUnk78->m_vPosition = m_vUnk10;
}

TFLOAT AProjectileVladFastAttackMissile::Unk08()
{
    return m_pUnk48->m_fUnk5C;
}

// A stand-in for a function the original linker removed: the second -1.0f
// before the vtables in this unit's .rodata is its constant.
static TFLOAT UnkStripped2() TSTRIPPED;
static TFLOAT UnkStripped2()
{
    return -1.0f;
}
