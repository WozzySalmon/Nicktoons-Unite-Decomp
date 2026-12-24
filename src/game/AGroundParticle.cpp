// Unit 0x7F1E8EDC-0x7F1E939C: a particle laid on the ground under a point,
// AGroundParticle (include/game/AGroundParticle.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "game/AGroundParticle.h"
#include "game/AParticle.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"

extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

AGroundParticle::AGroundParticle(TFLOAT a_fRange, const TVector4 &a_rcColour, TFLOAT a_fSpinSpeed)
{
    m_pParticle = TNULL;
    Init(a_fRange, a_fSpinSpeed, a_rcColour);
}

AGroundParticle::AGroundParticle()
{
    m_pParticle = TNULL;
}

void AGroundParticle::Init(TFLOAT a_fRange, TFLOAT a_fSpinSpeed, const TVector4 &a_rcColour)
{
    m_fRange = a_fRange;
    m_fSpinSpeed = a_fSpinSpeed;
    m_vColour = a_rcColour;
}

void AGroundParticle::SetParticle(AParticle *a_pParticle)
{
    m_pParticle = a_pParticle;
    a_pParticle->m_pMatrix = &m_oMatrix;
    m_oMatrix = TMatrix44::IDENTITY;
    m_fAngle = 0.0f;
}

void AGroundParticle::ReleaseParticle()
{
    m_pParticle->Reset();
    m_pParticle = TNULL;
}

void AGroundParticle::Spin(TFLOAT a_fDeltaTime)
{
    m_fAngle = a_fDeltaTime * m_fSpinSpeed + m_fAngle;
    while (g_fTwoPi <= m_fAngle) {
        m_fAngle -= g_fTwoPi;
    }
    while (m_fAngle < 0.0f) {
        m_fAngle += g_fTwoPi;
    }
}

void AGroundParticle::UpdateAt(const TVector4 &a_rcPosition, TFLOAT a_fDeltaTime)
{
    Spin(a_fDeltaTime);
    PlaceOnFloor(a_rcPosition);
}

void AGroundParticle::PlaceOnFloor(const TVector4 &a_rcPosition)
{
    TFLOAT fAlpha = 0.0f;
    TFLOAT fDistance = m_fRange;
    ACollisionHitList oHits;
    ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
        a_rcPosition, TVector4::VEC_POSY, fDistance, &oHits, TNULL, TNULL, 1, -0xB1, 0x27);
    if (pHit != TNULL) {
        ACollisionHitList *pHits = &oHits;
        ACollisionHitListIterator oCur = pHits->Begin();
        ACollisionHitListIterator oEnd = pHits->End();
        TBOOL bHit = oCur.m_iIndex != oEnd.m_iIndex || oCur.m_pHits != oEnd.m_pHits;
        if (bHit) {
            TVector4 vGround = a_rcPosition + TVector4::VEC_POSY * fDistance;
            vGround.y += -0.04f;
            m_pParticle->SetPositionRef(vGround);
            ACollisionHitRecord *pHitData = &oCur.m_pHits->m_aHits[oCur.m_iIndex];
            TVector4 vNormal = GetHitNormal(pHitData);
            const TVector4 &rUp = TVector4::VEC_POSZ;
            if (TMath::Abs(vNormal.DotProduct3(rUp)) < 0.9f) {
                m_oMatrix.LookAtDirection(vNormal, rUp);
                m_oMatrix.RotateZ2(m_fAngle);
                fAlpha = 1.0f - fDistance / m_fRange;
            }
        }
    }
    m_pParticle->m_uiColour = ((TINT)(m_vColour.x * 255.0f) << 24) | ((TINT)(m_vColour.y * 255.0f) << 16) |
                              ((TINT)(m_vColour.z * 255.0f) << 8) | (TINT)(m_vColour.w * fAlpha * 255.0f);
}

void AGroundParticle::SetAlpha(TFLOAT a_fAlpha)
{
    m_vColour.w = a_fAlpha;
}

TVector4 *AGroundParticle::GetParticlePosition()
{
    return &m_pParticle->m_vPosition;
}

// Left out by the original linker: only its constant is left.
TSTRIPPED TFLOAT AGroundParticle_UnkStripped()
{
    return -1.0f;
}
