// Unit 0x7F0777E4-0x7F078DBC: ACharCollisionHits, AVectorArray and the record finders.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ANTCharEntity.h"
#include "game/AConsoleVar.h"
#include "game/AGameplayData.h"
#include "game/AAnimationEventsView.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionFunctor.h"
#include "game/ACharCollisionHits.h"
#include "game/AModelInstance.h"
#include "game/AGlowManagerView.h"
#include "game/AFollowerEffectManager.h"
#include "game/AHudElement.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "game/AToshiAnimationRef.h"
#include "toshi/TSkeleton.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudElementManager.h"
#include "game/APowerupData.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TUtil.h"
#include "game/APropTramp.h"
#include "game/APropTrampPlatform.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TPString8Static.h"
#include "game/AAnimatableObject.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGndMotorComponent.h"
#include "game/AActorComponent.h"
#include "game/AAIPathFinder.h"
#include "game/AAIPath.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/APlayerInputComponent.h"
#include "game/ASSeq.h"
#include "game/ASSeqController.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ABarHudElement.h"
#include "game/ACameraController.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/AGroundSearchFunctorBase.h"

void PushOutOfSurface(TVector4 &a_rvMove, TVector4 a_vNormal, TFLOAT a_fScale);

// The shared 0.0f in .sdata2, reached through r13.
extern const TFLOAT lbl_80197CDC;

extern const TINT lbl_80197CF8;

extern const TFLOAT g_fMaxFloat;

extern const TFLOAT g_fPi;

extern const TFLOAT g_fTwoPi;

extern TPString8 g_strFlashSparks __asm__("g_strFlashSparks");

extern TPString8 g_strFleeLp __asm__("g_strFleeLp");

extern TPString8 g_strIdleLp __asm__("g_strIdleLp");

extern TPString8 g_strRunLp __asm__("g_strRunLp");

extern TPString8 g_strWalkLp __asm__("g_strWalkLp");

extern TPString8 g_strJumpEnd __asm__("g_strJumpEnd");

extern TPString8 g_strJumpEndKarateSTATIC __asm__("g_strJumpEndKarateSTATIC");

extern TPString8 g_strJumpEndSTATIC __asm__("g_strJumpEndSTATIC");

extern TPString8 g_strJumpUp __asm__("g_strJumpUp");

extern TPString8 g_strJumpUpKarateSTATIC __asm__("g_strJumpUpKarateSTATIC");

extern TPString8 g_strJumpUpSTATIC __asm__("g_strJumpUpSTATIC");

extern TPString8 g_strPooledKnockBack __asm__("g_strPooledKnockBack");

extern TPString8 g_strRecoil __asm__("g_strRecoil");

extern TPString8 g_strJumpDown __asm__("g_strJumpDown");

extern TPString8 g_strKnockDown __asm__("g_strKnockDown");

extern TPString8 g_strJumpDownSTATIC __asm__("g_strJumpDownSTATIC");

extern TFLOAT lbl_801959C0 __asm__("lbl_801959C0");

extern TFLOAT lbl_801959C4 __asm__("lbl_801959C4");

extern TFLOAT lbl_801959C8 __asm__("lbl_801959C8");

extern TPString8 g_strDustPuff __asm__("g_strDustPuff");

// The array of plain vectors (up to 10) the ground search callback below
// keeps (the vectors start at 0x10); the array of hit records is in
// game/ACharCollisionHits.h.
class AVectorArray {
public:
    AVectorArray() : m_iCount(0) {}
    void Clear();
    TINT GetCount();
    TINT GetCapacity();
    void Add(const TVector4 &a_rcVector);
    // The slide reads the vectors through this pointer (ANTCharEntity::SlideAlongWalls matches
    // only that way); the name is a guess.
    TVector4 *GetVectors() { return m_aVectors; }

    TINT m_iCount;                                       // 0x0
    TVector4 m_aVectors[10] __attribute__((aligned(16))); // 0x10
};

// The three collision callbacks of the move (ANTCharEntity::MoveAndCollide) and the slide
// (ANTCharEntity::SlideAlongWalls). Each adds the hits it is told about to a hit array
// (slot 5, with no normal and no group). They have no constructor of their
// own: the users set m_pHits after the declaration (a constructor with an
// argument, though inlined, is also emitted out of line, which the
// original doesn't have).
//
// Vtable lbl_800543D8: slot 1 accepts the polygons whose normal points
// down less than g_fProbeGroundCos, slot 6 keeps the group hit.
class ASteepMoveFunctor : public ACollisionFunctor {
public:
    virtual ~ASteepMoveFunctor() {}
    virtual void HitGroup(const TPString8 &a_rName) { m_strGroup = a_rName; }
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit)
    {
        if (m_pHits)
            m_pHits->AddHit(a_pHit, TVector4::VEC_ZERO, TPString8());
        return TFALSE;
    }
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
    {
        return -a_rcNormal.y < g_fProbeGroundCos;
    }

    TPString8 m_strGroup;     // 0x4
    ACharCollisionHits *m_pHits; // 0x8
};

// Vtable lbl_80054388: only collects the hits.
class AHitCollectFunctor : public ACollisionFunctor {
public:
    virtual ~AHitCollectFunctor() {}
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit)
    {
        if (m_pHits)
            m_pHits->AddHit(a_pHit, TVector4::VEC_ZERO, TPString8());
        return TFALSE;
    }

    ACharCollisionHits *m_pHits; // 0x4
};

// The collision's skin and step constants.
extern const TFLOAT g_fProbeSkin __asm__("g_fProbeSkin");

extern const TFLOAT g_fSqrt2 __asm__("g_fSqrt2");

extern TFLOAT g_fUnk801959A8 __asm__("lbl_801959A8");

void CentreToFeet(ANTCharEntity *a_pEntity, const TVector4 &a_rcCentre, TVector4 &a_rOut);

TVector4 ANTCharEntity::MoveAndCollide(TVector4 a_vMove, TVector4 &a_rvPosition, ACharCollisionHits *a_pHits)
{
    TVector4 vMove = a_vMove;
    TVector4 vStart = GetCentre();
    TVector4 vEnd;
    TVector4 vDir;
    TVector4 vNormal;
    vEnd = vStart + a_vMove;
    vDir = vEnd - vStart;
    TFLOAT fLength = vDir.Magnitude();
    if (fLength <= 0.0f) {
        CentreToFeet(this, vStart, a_rvPosition);
        return a_vMove;
    }
    TFLOAT fDist = fLength;
    vDir /= fLength;
    TINT iUnk;
    TFLOAT fRadius = GetGroundCheckRadius();
    AHitCollectFunctor oHitFilter;
    oHitFilter.m_pHits = a_pHits;
    ACollisionObject *pHit = (ACollisionObject *)ACollisionManager2::GetSingleton()->CollideSweptAABB(
        vStart, *GetHalfSize(), vDir, &fDist, &vNormal, fRadius, &iUnk, m_pCollision, &oHitFilter, 0, m_iCollisionFlags, 4);
    if (pHit == TNULL) {
        CentreToFeet(this, vEnd, a_rvPosition);
        return a_vMove;
    } else {
        TVector4 vSavedStart = vStart;
        TVector4 vSavedEnd = vEnd;
        if (vNormal.y <= -g_fProbeGroundCos) {
            TFLOAT fUp = -vNormal.y;
            TFLOAT fSlope = 0.0f;
            if (fUp < 1.0f)
                fSlope = (1.0f - fUp) / (1.0f - g_fProbeGroundCos);
            fRadius = GetGroundCheckRadius() + fSlope * g_fSqrt2;
        } else {
            fRadius = GetGroundCheckRadius();
        }
        fRadius += g_fProbeSkin;
        vStart.y -= fRadius;
        vEnd.y -= fRadius;
        fDist = fLength;
        pHit = (ACollisionObject *)ACollisionManager2::GetSingleton()->CollideSweptAABB(
            vStart, *GetHalfSize(), vDir, &fDist, &vNormal, 0.0f, &iUnk, m_pCollision, TNULL, 0, m_iCollisionFlags, 4);
        if (pHit == TNULL) {
            ASteepMoveFunctor oGroundFilter;
            oGroundFilter.m_pHits = a_pHits;
            fRadius += g_fUnk801959A8;
            pHit = (ACollisionObject *)ACollisionManager2::GetSingleton()->CollideSweptAABB(
                vEnd, *GetHalfSize(), TVector4::VEC_POSY, &fRadius, &vNormal, 0.0f, &iUnk, m_pCollision, &oGroundFilter, 0,
                m_iCollisionFlags, 4);
            if (pHit != TNULL) {
                vEnd.y += fRadius - g_cvCollisionVerticalPushback.m_fValue;
                PushOutOfSurface(vMove, vNormal, g_cvCollisionVerticalPushback.m_fValue);
                CentreToFeet(this, vEnd, a_rvPosition);
                if (a_pHits)
                    a_pHits->AddHit(pHit, vNormal, oGroundFilter.m_strGroup);
                return vMove;
            }
        }
        vStart = vSavedStart;
        vEnd = vSavedEnd;
        if (SlideAlongWalls(vStart, vMove, a_pHits)) {
            CentreToFeet(this, vStart + vMove, a_rvPosition);
            return vMove;
        }
    }
    CentreToFeet(this, GetCentre(), a_rvPosition);
    if (a_pHits)
        a_pHits->Clear();
    return TVector4::VEC_ZERO;
}

// The position for a centre: a_rcCentre raised by the box's half height.
// An inline function defined after its caller, so ANTCharEntity::MoveAndCollide calls it. The
// compiler writes inline functions last, in the order it read them: this one
// comes between the callbacks above and the one below, as in the original. It
// can't be a member: ANTCharEntity's inline members are only written in the
// unit with its vtable (game/ANTCharEntity.cpp).
inline void CentreToFeet(ANTCharEntity *a_pEntity, const TVector4 &a_rcCentre, TVector4 &a_rOut)
{
    a_rOut = a_rcCentre;
    a_rOut.y += a_pEntity->GetHalfSize()->y;
}

// Vtable lbl_80054338: slot 1 keeps the normal of every polygon hit (up to
// 10), slot 6 the group.
class ASlideFunctor : public ACollisionFunctor {
public:
    virtual ~ASlideFunctor() {}
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
    {
        if (m_oNormals.GetCount() < m_oNormals.GetCapacity())
            m_oNormals.Add(a_rcNormal);
        return TFALSE;
    }
    virtual void HitGroup(const TPString8 &a_rName) { m_strGroup = a_rName; }
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit)
    {
        if (m_pHits)
            m_pHits->AddHit(a_pHit, TVector4::VEC_ZERO, TPString8());
        return TFALSE;
    }

    AVectorArray m_oNormals; // 0x10
    TPString8 m_strGroup;       // 0xC0
    ACharCollisionHits *m_pHits;   // 0xC4
};

void ACharCollisionHits::AddHit(ACollisionObject *a_pHit, const TVector4 &a_rcNormal, const TPString8 &a_rcGroup)
{
    if (GetCount() < GetCapacity()) {
        for (TINT i = 0; i < GetCount(); i++) {
            if (m_aRecords[i].m_pHit == a_pHit)
                return;
        }
        ACharCollisionHit oRecord = { a_pHit, a_rcNormal, a_rcGroup };
        Add(oRecord);
    }
}

// Pushes a_rvMove out along a_vNormal: by its part into the surface plus
// the collision pushback (the vertical pushback on a ceiling-like face; a
// face that leans down is made vertical first), scaled by a_fScale.
void PushOutOfSurface(TVector4 &a_rvMove, TVector4 a_vNormal, TFLOAT a_fScale)
{
    TVector4 vDir = a_rvMove;
    vDir.Normalise();
    TFLOAT fPush = -TVector4::DotProduct3(a_vNormal, vDir);
    if (-a_vNormal.y < g_fProbeGroundCos) {
        if (a_vNormal.y < 0.0f) {
            a_vNormal.y = 0.0f;
            a_vNormal.Normalise();
        }
        fPush += g_cvCollisionPushback.m_fValue;
    } else {
        fPush += g_cvCollisionVerticalPushback.m_fValue;
    }
    a_rvMove.Add(a_vNormal * fPush * a_fScale);
}

TBOOL ANTCharEntity::SlideAlongWalls(const TVector4 &a_rcStart, TVector4 &a_rvMove, ACharCollisionHits *a_pHits)
{
    TVector4 vOriginal = a_rvMove;
    ASlideFunctor oFilter;
    oFilter.m_pHits = a_pHits;
    TFLOAT fDist;
    TVector4 vDir;
    TVector4 vNormal;
    TINT iUnk;
    for (TINT i = 0; i <= 3; i++) {
        TFLOAT fLength = a_rvMove.Magnitude();
        if (fLength <= 0.0f)
            return TFALSE;
        fDist = fLength;
        vDir = a_rvMove;
        vDir /= fLength;
        oFilter.m_oNormals.Clear();
        ACollisionObject *pHit = (ACollisionObject *)ACollisionManager2::GetSingleton()->CollideSweptAABB(
            a_rcStart, *GetHalfSize(), vDir, &fDist, &vNormal, 0.0f, &iUnk, m_pCollision, &oFilter, 0, m_iCollisionFlags, 4);
        if (pHit == TNULL)
            return TTRUE;
        if (oFilter.m_oNormals.GetCount() > 0) {
            TVector4 vMoveDir = a_rvMove;
            TBOOL bAllUp = TTRUE;
            vMoveDir.Normalise();
            for (TINT j = 0; j < oFilter.m_oNormals.GetCount(); j++) {
                if (-oFilter.m_oNormals.GetVectors()[j].y < g_fProbeGroundCos
                    && TVector4::DotProduct3(oFilter.m_oNormals.GetVectors()[j], vMoveDir) < 0.0f) {
                    bAllUp = TFALSE;
                    break;
                }
            }
            if (bAllUp == TTRUE) {
                TFLOAT fPush = fLength - fDist;
                PushOutOfSurface(a_rvMove, TVector4::VEC_NEGY, fPush);
            } else {
                for (TINT k = 0; k < oFilter.m_oNormals.GetCount(); k++) {
                    TVector4 &rNormal = oFilter.m_oNormals.GetVectors()[k];
                    if (-rNormal.y <= g_fProbeGroundCos && TVector4::DotProduct3(rNormal, vMoveDir) < 0.0f)
                        PushOutOfSurface(a_rvMove, rNormal, fLength - fDist);
                }
            }
        } else {
            TFLOAT fPush = fLength - fDist;
            PushOutOfSurface(a_rvMove, vNormal, fPush);
        }
        if (TVector4::DotProduct3(a_rvMove, vOriginal) <= g_cvCollisionOscillateDot.m_fValue)
            return TFALSE;
        if (a_pHits)
            a_pHits->AddHit(pHit, vNormal, oFilter.m_strGroup);
    }
    TFLOAT fLength = a_rvMove.Magnitude();
    if (fLength <= 0.0f)
        return TFALSE;
    vDir = a_rvMove;
    fDist = fLength;
    vDir /= fLength;
    return ACollisionManager2::GetSingleton()->CollideSweptAABB(a_rcStart, *GetHalfSize(), vDir, &fDist, &vNormal, 0.0f, &iUnk,
                                                     m_pCollision, &oFilter, 0, m_iCollisionFlags, 4) == TNULL;
}

void ACharCollisionHits::Clear()
{
    for (TINT i = 0; i < m_iCount; i++) {
        ACharCollisionHit oEmpty;
        m_aRecords[i] = oEmpty;
    }
    m_iCount = 0;
}

TINT ACharCollisionHits::GetCount() { return m_iCount; }

TINT ACharCollisionHits::GetCapacity() { return 5; }

void ACharCollisionHits::Add(const ACharCollisionHit &a_rcRecord)
{
    m_aRecords[m_iCount] = a_rcRecord;
    m_iCount++;
}

TINT AVectorArray::GetCount() { return m_iCount; }

TINT AVectorArray::GetCapacity() { return 10; }

void AVectorArray::Add(const TVector4 &a_rcVector)
{
    m_aVectors[m_iCount] = a_rcVector;
    m_iCount++;
}

void AVectorArray::Clear()
{
    for (TINT i = 0; i < m_iCount; i++)
        m_aVectors[i] = TVector4();
    m_iCount = 0;
}

// The original's last constant before the vtables, -1.0f, is read by no
// code: a constant of a function the linker removed (TSTRIPPED). This
// stand-in gives it.
static TSTRIPPED TFLOAT Unk7F0777E4_StrippedConstant()
{
    return -1.0f;
}
