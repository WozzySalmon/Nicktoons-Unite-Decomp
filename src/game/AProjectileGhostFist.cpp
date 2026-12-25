// Unit 0x7F1841C4-0x7F184DDC (was game/Unk7F1841C4.cpp): AProjectileGhostFist
// (include/game/AProjectileGhostFist.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's strings, floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileGhostFist.h"

// The two 4-byte objects the effect creators take as TPString8 names.
extern TPString8 g_strGhostfistStartrail __asm__("g_strGhostfistStartrail");
extern TPString8 g_strGhostfistStartrailcharged __asm__("g_strGhostfistStartrailcharged");
extern const TFLOAT g_fPi __asm__("g_fPi");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");
extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

TDEFINE_CLASS(AProjectileGhostFist, AProjectile, 0x10000, 16);

// Stand-in for a stripped function that used "ribbon_particles" first (GCC
// shares the literal with SetUp's, so the text sits before the
// constructor's constants).
static TSTRIPPED const TCHAR *AProjectileGhostFist_StrippedRibbon() { return "ribbon_particles"; }

AProjectileGhostFist::AProjectileGhostFist()
    : AProjectile(0xD)
    , m_fTime(-1.0f)
    , m_pRibbonEffect(TNULL)
    , m_pEffect(TNULL)
    , m_iSpiralBackwards(0)
    , m_fSpiralSpeed(g_fTwoPi)
{
}

AProjectileGhostFist::~AProjectileGhostFist() {}

// Creates the particle effect named a_szName (the name is a guess).
static inline ARibbonParticlesEffectView *CreateEffect(const TCHAR *a_szName)
{
    return (ARibbonParticlesEffectView *)AParticleManager::ms_pSingleton->TakeEffect(a_szName, TFALSE);
}

// Sets an effect's rate from its duration (the name is a guess).
static inline void SetDuration(ARibbonParticlesEffectView *a_pEffect, TFLOAT a_fDuration)
{
    a_pEffect->m_fFadeSpeed = 1.0f / a_fDuration;
}

void AProjectileGhostFist::SetUp(void *a_pEntity, TINT a_iUnk1, TINT a_iUnk2)
{
    m_pVictim = a_pEntity;
    m_iUnk48 = a_iUnk1;
    m_iActive = 1;
    m_fTime = 0.0f;
    m_iKind = a_iUnk2;
    m_fSpeedScale = a_iUnk2 ? AGameplayData::ms_pSingleton->m_pEffects->m_fGhostFistSpeed : 1.0f;
    m_vVelocity.Multiply(m_fSpeedScale * 0.2f);
    ((ANTWorldEntity *)m_pVictim)->GetPosition(m_vVictimPosition);

    m_pRibbonEffect = CreateEffect("ribbon_particles");
    if (m_pRibbonEffect) {
        m_pRibbonEffect->Unk7F2218E0(AParticleManager::ms_pSingleton->FindDefinition("ghostfist_projectile"));
        m_pRibbonEffect->Unk7F22A928(0x3C);
        m_pRibbonEffect->Unk7F22B778(1, TTRUE);
        m_pRibbonEffect->Unk7F22B778(4, TTRUE);
        m_pRibbonEffect->Unk7F22B778(2, TTRUE);

        TFLOAT fHalf = 0.5f;
        SetDuration(m_pRibbonEffect, fHalf);
        m_pRibbonEffect->m_fWidth = 1.0f;
        m_pRibbonEffect->m_uUnk74 = 5;
        m_pRibbonEffect->m_uUnk76 = 5;
        m_pRibbonEffect->m_uColour = 0xFFFFFFFF;
        m_pRibbonEffect->m_vPosition = m_vPosition;

        // The ribbon's direction is the flight direction flattened onto the
        // ground plane.
        TVector4 oDir = m_vVelocity;
        oDir.y = 0.0f;
        oDir.Normalise();
        m_vSpiralOffset = oDir * fHalf;
        m_vSpiralOffset.y = m_vPosition.y + 0.1f - m_vVictimPosition.y;
        oDir.Negate3();

        m_mtx60 = TMatrix44::IDENTITY;
        m_mtx60.LookAtDirection(oDir, TVector4::VEC_POSY);

        m_fSpiralAngle = m_fSpiralStart = g_fPi * 0.25f;
        m_fSpiralEnd = g_fPi * 1.75f;
        m_fSpiralSpeed = g_fTwoPi;
    }
    AParticleSystemGeneric *pSystem;
    if (a_iUnk2 == 0)
        pSystem = AParticleManager::ms_pSingleton->StartEffect(g_strGhostfistStartrail, m_vVictimPosition, TVector4::VEC_NEGY, TTRUE);
    else
        pSystem = AParticleManager::ms_pSingleton->StartEffect(g_strGhostfistStartrailcharged, m_vVictimPosition, TVector4::VEC_NEGY, TTRUE);
    if (pSystem)
        m_pEffect = pSystem->GetEmitter(g_strGhostfistStartrail);
}

// A particle's position through a setter (the name is a guess).
static inline void SetParticlePosition(AParticle *a_pParticle, const TVector4 &a_rcPosition)
{
    a_pParticle->m_vPosition = a_rcPosition;
}

void AProjectileGhostFist::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    AProjectile::Update(a_fDeltaTime);

    TVector4 oPos;
    ((ANTWorldEntity *)m_pVictim)->GetPosition(oPos);
    m_vPosition.Add(oPos - m_vVictimPosition);
    m_vVictimPosition = oPos;
    m_fTime += a_fDeltaTime;
    if (m_fTime >= 0.4f) {
        Finish();
        return;
    }

    if (m_pRibbonEffect == TNULL || m_pEffect == TNULL)
        return;

    TFLOAT fMin = 1.0f;
    if (m_pRibbonEffect->m_uNumPoints) {
        TINT iPoint = m_pRibbonEffect->Unk7F22BF48(m_pRibbonEffect->m_uNumPoints - 1);
        fMin = m_pRibbonEffect->Unk7F22BEF8(iPoint);
    }

    oPos.Add(m_vSpiralOffset);
    m_pRibbonEffect->m_vPosition = oPos;
    ((AParticle *)m_pEffect->m_pData->m_pSystem)->m_vVelocity = oPos;

    TFLOAT fStep = g_fPi * (1.0f / 60.0f);
    TFLOAT fEnd = m_fSpiralSpeed * m_fTime * 2.5f + m_fSpiralStart;
    TINT iMax = (TINT)((fEnd - m_fSpiralAngle) / (fStep * 6.0f)) + 1;
    TINT iStep = 0;
    while (m_fSpiralAngle < m_fSpiralEnd && m_fSpiralAngle < fEnd) {
        // CONSTLOCAL: the function matches only with this constant in a local; the
        // name is a guess.
        TFLOAT fScale = 1.0f;
        for (TINT i = 0; i < 6; ++i) {
            // DEADLOCAL (vUnused1, vUnused2): the original's frame has oRot at 0x18,
            // vAxis 0x28, oQuat 0x48 and oOut 0x68, and nothing touches the 16
            // bytes at 0x38 and at 0x58; the types and names are guesses.
            TVector4 oRot;
            TVector4 vAxis;
            TVector4 vUnused1;
            TQuaternion oQuat;
            TVector4 vUnused2;
            m_mtx60.GetBasisVector4(BASISVECTOR_UP, vAxis);
            oQuat = g_oIdentityQuat;
            TFLOAT fAngle = m_fSpiralAngle;
            if (m_iSpiralBackwards == 1)
                oQuat.RotateAroundAxis(vAxis, -fAngle);
            else
                oQuat.RotateAroundAxis(vAxis, fAngle);

            m_mtx60.GetBasisVector4(BASISVECTOR_FORWARD, oRot);
            oQuat.RotateVector(oRot);
            oRot *= fScale;
            TVector4 oOut = oRot;
            if (!(m_pEffect->m_pData->m_pType->m_uiFlags & 0x10))
                oOut.Add(oPos);
            AParticle *pParticle = m_pEffect->EmitOne();
            if (pParticle)
                SetParticlePosition(pParticle, oOut);

            if (i == 5) {
                if (++iStep > iMax)
                    iStep = iMax;
                TINT iHit = m_pRibbonEffect->Unk7F22B5E0(oPos, oRot);
                if (iHit > 0)
                    m_pRibbonEffect->Unk7F22BF20(iHit, fMin + (1.0f - fMin) * (TFLOAT)iStep / (TFLOAT)iMax);
            }
            m_fSpiralAngle += fStep;
        }
    }
    for (TINT i = m_pRibbonEffect->m_uNumPoints - 1; i >= 0; --i)
        m_pRibbonEffect->Unk7F22BEB0(m_pRibbonEffect->Unk7F22BF48(i), oPos);
}

void AProjectileGhostFist::Finish()
{
    AProjectile::Finish();
    if (m_pRibbonEffect) {
        m_pRibbonEffect->Unk7F229B44();
        m_pRibbonEffect = TNULL;
    }
    if (m_pEffect) {
        m_pEffect->m_pData->m_iEndTrail = 1;
        m_pEffect = TNULL;
    }
}

void AProjectileGhostFist::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileGhostFist::SetHand(TINT a_iUnk)
{
    m_iSpiralBackwards = a_iUnk;
}

void AProjectileGhostFist::RollMatrix(TFLOAT a_fValue)
{
    m_mtx60.RotateZ2(a_fValue);
}

void AProjectileGhostFist::SetOffset(const TVector4 &a_rVec)
{
    m_vSpiralOffset = a_rVec;
    m_vSpiralOffset.z = -m_vSpiralOffset.z;
    TMatrix44::TransformVector(m_vSpiralOffset, m_mtx60, m_vSpiralOffset);
}

void AProjectileGhostFist::SetSpiral(TFLOAT a_fValue1, TFLOAT a_fValue2)
{
    m_fSpiralStart = a_fValue1;
    m_fSpiralEnd = a_fValue2;
    m_fSpiralAngle = a_fValue1;
}

void AProjectileGhostFist::Unk7F184CE4(TFLOAT a_fValue)
{
    m_fSpiralSpeed = a_fValue;
}

// Stand-in for a stripped function: its -1.0f sits after Unk03's constants,
// before the vtable.
static TSTRIPPED void AProjectileGhostFist_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
