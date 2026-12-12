// Unit 0x7F1B6EEC-0x7F1B721C: the AI's small helpers (a yaw from a direction
// and back, two line-of-sight tests).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk801958E8.h"
#include "toshi/TMath.h"

TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

TFLOAT Unk7F1B6EEC(TVector4 &a_rvDirection) __asm__("fn_7F1B6EEC");
TVector4 &Unk7F1B6F5C(TVector4 &a_rvOut, TFLOAT a_fAngle) __asm__("fn_7F1B6F5C");
TBOOL Unk7F1B6FD8(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
                  TFLOAT a_fRadius) __asm__("fn_7F1B6FD8");

TFLOAT Unk7F1B6EEC(TVector4 &a_rvDirection)
{
    TFLOAT fAngle = TMath::AngleBetweenXZ(TVector4::VEC_POSZ, a_rvDirection) * 57.295776f;
    if (!(fAngle >= 0.0f))
        fAngle += 360.0f;
    if (!(fAngle <= 360.0f))
        fAngle -= 360.0f;
    return fAngle;
}

TVector4 &Unk7F1B6F5C(TVector4 &a_rvOut, TFLOAT a_fAngle)
{
    TFLOAT fRadians = a_fAngle * 0.017453294f;
    TFLOAT fSin = Unk7F312518(fRadians);
    TFLOAT fCos = Unk7F312390(fRadians);
    a_rvOut.Set(fSin, 0.0f, fCos, 1.0f);
    return a_rvOut;
}

// Stand-in for an inline function the original linker removed: only its
// 180.0f and 360.0f constants remain, after Unk7F1B6F5C's.
static TFLOAT UnkStrippedAngle(TFLOAT a_fAngle) TSTRIPPED;
static TFLOAT UnkStrippedAngle(TFLOAT a_fAngle)
{
    if (a_fAngle > 180.0f)
        a_fAngle -= 360.0f;
    return a_fAngle;
}

TBOOL Unk7F1B6FD8(ANTWorldEntity *a_pOwner, const TVector4 &a_rvPosition, ANTWorldEntity *a_pTarget,
                  TFLOAT a_fRadius)
{
    TVector4 vDir;
    TVector4 vTarget = a_pTarget->Unk7F082C48();
    vDir = TVector4(vTarget.x - a_rvPosition.x, vTarget.y - a_rvPosition.y, vTarget.z - a_rvPosition.z, vTarget.w);
    TFLOAT fDistance = vDir.Magnitude();
    vDir.Divide(fDistance);
    TUnk7F068444 *pHit = TNULL;
    if (!(a_fRadius > 0.0f)) {
        pHit = TUnk801958E8::ms_pSingleton->Unk7F063D0C(a_rvPosition, vDir, fDistance, a_pOwner->m_pUnk20, TNULL, 0,
                                                        -0xB1, 0x27);
    } else {
        TFLOAT fUnused;
        pHit = TUnk801958E8::ms_pSingleton->Unk7F0640D8(a_rvPosition, a_fRadius, 0.0f, &vDir, &fDistance, &vTarget,
                                                        &fUnused, TNULL, a_pOwner->m_pUnk20, -0xB1, 0, 0x27);
    }
    if (pHit == TNULL || pHit == a_pTarget->m_pUnk20)
        return TTRUE;
    return TFALSE;
}

// The hit distance is a copy of the length (the original's fmr before the
// store), and the reference taken after it puts the vector's address in the
// original's saved register.
TBOOL ANTWorldEntity::Unk7F1B713C(const TVector4 *a_pPosition)
{
    TVector4 vDir = Unk7F082C48() - *a_pPosition;
    TFLOAT fDistance = vDir.Magnitude();
    TFLOAT fHit = fDistance;
    TVector4 &rDir = vDir;
    rDir.Divide(fDistance);
    return TUnk801958E8::ms_pSingleton->Unk7F063D0C(*a_pPosition, rDir, fHit, m_pUnk20, TNULL, 0, -0xB1, 0x27) ==
           TNULL;
}

// Stand-in for another removed function: its -1.0f and 0.0f constants.
static TFLOAT UnkStrippedSign(TBOOL a_bNegative) TSTRIPPED;
static TFLOAT UnkStrippedSign(TBOOL a_bNegative)
{
    return a_bNegative ? -1.0f : 0.0f;
}
