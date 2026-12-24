// Unit 0x7F1B6EEC-0x7F1B721C: the AI's small helpers (a yaw from a direction
// and back, two line-of-sight tests).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ANTWorldEntity.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"

TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

TFLOAT GetAngleDegrees(TVector4 &a_rvDirection) __asm__("fn_7F1B6EEC");
TVector4 &GetDirectionFromAngle(TVector4 &a_rvOut, TFLOAT a_fAngle) __asm__("fn_7F1B6F5C");
TBOOL HasLineOfSight(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
                  TFLOAT a_fRadius) __asm__("fn_7F1B6FD8");

TFLOAT GetAngleDegrees(TVector4 &a_rvDirection)
{
    TFLOAT fAngle = TMath::AngleBetweenXZ(TVector4::VEC_POSZ, a_rvDirection) * 57.295776f;
    if (fAngle < 0.0f)
        fAngle += 360.0f;
    if (fAngle > 360.0f)
        fAngle -= 360.0f;
    return fAngle;
}

TVector4 &GetDirectionFromAngle(TVector4 &a_rvOut, TFLOAT a_fAngle)
{
    TFLOAT fRadians = a_fAngle * 0.017453294f;
    TFLOAT fSin = Unk7F312518(fRadians);
    TFLOAT fCos = Unk7F312390(fRadians);
    a_rvOut.Set(fSin, 0.0f, fCos, 1.0f);
    return a_rvOut;
}

// Stand-in for an inline function the original linker removed: only its
// 180.0f and 360.0f constants remain, after GetDirectionFromAngle's.
static TFLOAT UnkStrippedAngle(TFLOAT a_fAngle) TSTRIPPED;
static TFLOAT UnkStrippedAngle(TFLOAT a_fAngle)
{
    if (a_fAngle > 180.0f)
        a_fAngle -= 360.0f;
    return a_fAngle;
}

TBOOL HasLineOfSight(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
                  TFLOAT a_fRadius)
{
    TVector4 vDir = a_pTarget->GetEyePosition() - a_rvPosition;
    TFLOAT fLength = vDir.Magnitude();
    // In and out: the traces write the hit's distance back.
    TFLOAT fDistance = fLength;
    vDir /= fLength;
    ACollisionObject *pHit = TNULL;
    if (a_fRadius <= 0.0f) {
        pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(a_rvPosition, vDir, fDistance, a_pOwner->m_pUnk20, TNULL, 0,
                                                        -0xB1, 0x27);
    } else {
        TVector4 vHit;
        TFLOAT fUnused;
        pHit = ACollisionManager2::ms_pSingleton->CollideSweptSphere(a_rvPosition, a_fRadius, 0.0f, &vDir, &fDistance, &vHit,
                                                        &fUnused, TNULL, a_pOwner->m_pUnk20, -0xB1, 0, 0x27);
    }
    if (pHit == TNULL || pHit == a_pTarget->m_pUnk20)
        return TTRUE;
    return TFALSE;
}

TBOOL ANTWorldEntity::CanBeSeenFrom(const TVector4 *a_pPosition)
{
    TVector4 vDir = GetEyePosition() - *a_pPosition;
    TFLOAT fLength = vDir.Magnitude();
    TFLOAT fDistance = fLength;
    vDir /= fLength;
    return ACollisionManager2::ms_pSingleton->CollideRaySolidFast(*a_pPosition, vDir, fDistance, m_pUnk20, TNULL, 0, -0xB1, 0x27) ==
           TNULL;
}

// Stand-in for another removed function: its -1.0f and 0.0f constants.
static TFLOAT UnkStrippedSign(TBOOL a_bNegative) TSTRIPPED;
static TFLOAT UnkStrippedSign(TBOOL a_bNegative)
{
    return a_bNegative ? -1.0f : 0.0f;
}
