// Unit 0x7F28F5D8-0x7F292AE8: Toshi's maths functions (include/toshi/TMath.h),
// as in OpenToshi's (de Blob) TMath.cpp and TMathInline.h.

#include <new>
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPlane.h"
#include "toshi/TVector2.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "toshi/TMathFunctions.h"

// Constants that other files load. This file has several of them as literals.
extern const TFLOAT g_fPi = 3.1415927f;
extern const TFLOAT g_fHalfPi = 1.5707964f;
extern const TFLOAT g_fTwoPi = 6.2831855f;
extern const TFLOAT g_fOneOverPi = 0.31830987f;
extern const TFLOAT g_fOneOverTwoPi = 0.15915494f;
extern const TFLOAT g_fE = 2.7182817f;
extern const TFLOAT g_fSqrt2 = 1.4142135f;
extern const TFLOAT g_fSqrtHalf = 0.70710677f;
extern const TFLOAT g_fMinFloat = 1.17549435e-38f;
extern const TFLOAT g_fMaxFloat = 3.40282347e+38f;
extern const TFLOAT g_fEpsilon = 1.1920929e-7f;
extern const TINT g_iMinInt = 0x80000000;
extern const TINT g_iMaxInt = 0x7FFFFFFF;
extern const TUINT g_uiMaxUInt = 0xFFFFFFFF;

// sqrtf, fmodf, sinf, cosf and atan2f, by the names of newlib\'s internal functions.
extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue);
extern "C" TFLOAT __ieee754_fmodf(TFLOAT a_fX, TFLOAT a_fY);
extern "C" TFLOAT __ieee754_atan2f(TFLOAT a_fY, TFLOAT a_fX);

static TSTRIPPED void TMath_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void TMath_Stripped02(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped03(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.1920929e-07f; a_pOut[2] = -1.0f; }
static TSTRIPPED void TMath_Stripped04(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 4.0f; a_pOut[2] = 0.5f; }

TINT TMath::RayVsCircle3D(const TVector3 &a_rcRayOrigin, const TVector3 &a_rcRayDir, const TVector3 &a_rcCenter,
                          TFLOAT a_fRadius, TFLOAT &a_rfNear, TFLOAT &a_rfFar)
{
    TFLOAT fRadiusSq = a_fRadius * a_fRadius;
    TVector3 vToCenter = a_rcCenter;
    vToCenter -= a_rcRayOrigin;
    TFLOAT fDistSq = vToCenter.MagnitudeSq();

    if (fDistSq >= fRadiusSq) {
        TFLOAT fDot = TVector3::DotProduct(vToCenter, a_rcRayDir);
        if (fDot < 0.0f)
            return 0;
        if (fDistSq - fDot * fDot > fRadiusSq)
            return 0;
    }

    vToCenter.Negate();
    TFLOAT fB = TVector3::DotProduct(vToCenter, a_rcRayDir) * 2.0f;
    TFLOAT fDisc = fB * fB - (fDistSq - fRadiusSq) * 4.0f;

    if (fDisc < 0.0f)
        return 0;

    TFLOAT fRoot = __ieee754_sqrtf(fDisc);
    a_rfNear = (-fB - fRoot) * 0.5f;
    a_rfFar = (-fB + fRoot) * 0.5f;
    return 2;
}

static TSTRIPPED void TMath_Stripped05(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = -1.0f; a_pOut[2] = 4.0f; a_pOut[3] = 0.5f; a_pOut[4] = 1.0f; }
static TSTRIPPED void TMath_Stripped06(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = -1.0f; a_pOut[2] = 4.0f; a_pOut[3] = 0.5f; }
static TSTRIPPED void TMath_Stripped07(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void TMath_Stripped08(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }

TBOOL TMath::LineVsLine2D(const TVector2 &a_rcStart1, const TVector2 &a_rcEnd1, const TVector2 &a_rcStart2,
                          const TVector2 &a_rcEnd2, TFLOAT &a_rfT)
{
    TVector2 vLine1 = a_rcEnd1;
    TVector2 vLine2 = a_rcEnd2;
    vLine1 -= a_rcStart1;
    vLine2 -= a_rcStart2;
    TFLOAT fDenom = vLine2.y * vLine1.x - vLine2.x * vLine1.y;

    if (fDenom == 0.0f)
        return TFALSE;

    TVector2 vDiff = a_rcStart1;
    vDiff -= a_rcStart2;
    a_rfT = (vLine2.x * vDiff.y - vLine2.y * vDiff.x) / fDenom;
    return TTRUE;
}

TFLOAT TMath::DistancePointToLineSq(const TVector3 &a_rcPoint, const TVector3 &a_rcStart, const TVector3 &a_rcEnd,
                                   TFLOAT &a_rfT)
{
    TVector3 vToPoint = a_rcPoint;
    TVector3 vLine = a_rcEnd;
    vToPoint -= a_rcStart;
    vLine -= a_rcStart;
    a_rfT = TVector3::DotProduct(vToPoint, vLine) / vLine.MagnitudeSq();
    TVector3 vClosest;
    vClosest = vLine;
    vClosest.Multiply(a_rfT);
    vClosest += a_rcStart;
    vClosest -= a_rcPoint;
    return vClosest.MagnitudeSq();
}

static TSTRIPPED void TMath_Stripped09(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void TMath_Stripped10(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped11(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped12(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped13(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped14(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped15(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }

TFLOAT TMath::DistanceAlongSegment(const TVector4 &a_rcPoint, const TVector4 &a_rcStart, const TVector4 &a_rcEnd)
{
    TVector4 vToPoint = a_rcPoint - a_rcStart;
    TVector4 vSegment = a_rcEnd - a_rcStart;
    TFLOAT fDot = TVector4::DotProduct3(vToPoint, vSegment);
    TFLOAT fLength = vSegment.Magnitude();
    TFLOAT fDistance = fDot / fLength;
    Clip(fDistance, 0.0f, fLength);
    return fDistance;
}

static TSTRIPPED void TMath_Stripped16(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 0.001f; a_pOut[2] = -0.001f; }

TBOOL TMath::LineIntersectsPlane3D(const TPlane &a_rcPlane, const TVector3 &a_rcStart, const TVector3 &a_rcEnd,
                                   TVector3 &a_rOut)
{
    TVector3 vPlanePoint;
    vPlanePoint.Multiply(a_rcPlane.m_Normal, a_rcPlane.m_fDistance);
    TVector3 vLine = a_rcEnd - a_rcStart;
    TFLOAT fDenom = TVector3::DotProduct(a_rcPlane.m_Normal, vLine);
    TVector3 vToPlane = a_rcStart - vPlanePoint;
    TFLOAT fNum = -TVector3::DotProduct(a_rcPlane.m_Normal, vToPlane);

    if (Abs(fDenom) < 1.1920929e-7f)
        return TFALSE;

    TFLOAT fT = fNum / fDenom;
    TFLOAT fLength = vLine.Magnitude();

    if (fT < 0.0f || fLength * fT > fLength)
        return TFALSE;

    a_rOut = a_rcStart + vLine * fT;
    return TTRUE;
}

TFLOAT TMath::Lerp(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fT)
{
    return (a_fB - a_fA) * a_fT + a_fA;
}

static TSTRIPPED void TMath_Stripped17(TFLOAT *a_pOut) { a_pOut[0] = -3.1415927f; a_pOut[1] = 3.1415927f; a_pOut[2] = 1e-06f; a_pOut[3] = 1.0f; }
static TSTRIPPED void TMath_Stripped18(TFLOAT *a_pOut) { a_pOut[0] = 3.1415927f; a_pOut[1] = 6.2831855f; }

void TMath::NormaliseAngle(TFLOAT &a_rfValue)
{
    if (a_rfValue > PI)
        a_rfValue = __ieee754_fmodf(a_rfValue + PI, PI * 2) - PI;
    else if (a_rfValue < -PI)
        a_rfValue = __ieee754_fmodf(a_rfValue - PI, PI * 2) + PI;
}

void TMath::Clip(TFLOAT &a_rfValue, TFLOAT a_fMin, TFLOAT a_fMax)
{
    if (a_rfValue > a_fMax)
        a_rfValue = a_fMax;
    else if (a_rfValue < a_fMin)
        a_rfValue = a_fMin;
}

void TMath::Clip(TINT &a_riValue, TINT a_iMin, TINT a_iMax)
{
    if (a_riValue > a_iMax)
        a_riValue = a_iMax;
    else if (a_riValue < a_iMin)
        a_riValue = a_iMin;
}

void TMath::Wrap(TINT &a_riValue, TINT a_iMin, TINT a_iMax)
{
    if (a_riValue > a_iMax)
        a_riValue = a_iMin;
    else if (a_riValue < a_iMin)
        a_riValue = a_iMax;
}

static TSTRIPPED void TMath_Stripped19(TFLOAT *a_pOut) { a_pOut[0] = 3.1415927f; a_pOut[1] = 6.2831855f; a_pOut[2] = 0.0f; }
static TSTRIPPED void TMath_Stripped20(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 6.2831855f; a_pOut[2] = 0.25f; a_pOut[3] = 0.5f; a_pOut[4] = 1.0f; a_pOut[5] = 2.0f; }
static TSTRIPPED void TMath_Stripped21(TFLOAT *a_pOut) { a_pOut[0] = 0.5f; a_pOut[1] = 1.0f; a_pOut[2] = 2.0f; }
static TSTRIPPED void TMath_Stripped22(TFLOAT *a_pOut) { a_pOut[0] = 0.5f; a_pOut[1] = 1.0f; }

TFLOAT TMath::Sign(TFLOAT a_fVal)
{
    if (a_fVal > 0.0f)
        return 1.0f;
    if (a_fVal < 0.0f)
        return -1.0f;
    return 0.0f;
}

TINT TMath::Compare(TFLOAT a_fVal)
{
    if (a_fVal > 0.0f)
        return 1;
    if (a_fVal < 0.0f)
        return -1;
    return 0;
}

TINT TMath::Round(TFLOAT a_fVal)
{
    return (TINT)(a_fVal + ((a_fVal >= 0.0f) ? 0.5f : -0.5f));
}

TINT TMath::FloorToInt(TFLOAT a_fVal)
{
    TINT iTrunc = (TINT)a_fVal;
    TFLOAT fTrunc = (TFLOAT)iTrunc;
    TINT iResult = iTrunc;
    if (a_fVal < 0.0f && a_fVal != fTrunc)
        iResult--;
    return iResult;
}

TINT TMath::CeilToInt(TFLOAT a_fVal)
{
    TINT iTrunc = (TINT)a_fVal;
    TFLOAT fTrunc = (TFLOAT)iTrunc;
    TINT iResult = iTrunc;
    if (a_fVal > 0.0f && a_fVal != fTrunc)
        iResult++;
    return iResult;
}

void TMath::SinCos(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos)
{
    a_rfSin = sinf(a_fAngle);
    a_rfCos = cosf(a_fAngle);
}

TFLOAT TMath::AngleBetweenXZ(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    TFLOAT fDot = a_rcA.x * a_rcB.x + a_rcA.z * a_rcB.z;
    TFLOAT fCross = a_rcA.x * a_rcB.z - a_rcA.z * a_rcB.x;
    return -__ieee754_atan2f(fCross, fDot);
}

static TSTRIPPED void TMath_Stripped23(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped24(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped25(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }
static TSTRIPPED void TMath_Stripped26(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void TMath_Stripped27(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1e-08f; }
static TSTRIPPED void TMath_Stripped28(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; a_pOut[2] = 1e-08f; }
static TSTRIPPED void TMath_Stripped29(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; a_pOut[2] = 2.0f; }
static TSTRIPPED void TMath_Stripped30(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; a_pOut[2] = 999999.9f; }
static TSTRIPPED void TMath_Stripped31(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 0.01f; a_pOut[2] = 1.0f; a_pOut[3] = 0.1f; }
static TSTRIPPED void TMath_Stripped32(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; }

// The Hermite basis (OpenToshi's s_mHermite), built by the file's static
// initialiser.
static TMatrix44 s_mHermite(2.0f, -2.0f, 1.0f, 1.0f, -3.0f, 3.0f, -2.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
                            0.0f, 0.0f);

// The matrix times a vector, by value.
static inline TVector4 operator*(const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVector)
{
    TVector4 vResult;
    TMatrix44::TransformVector(vResult, a_rcMatrix, a_rcVector);
    return vResult;
}

void TMath::HermitePosition(TVector4 &a_rvOut, const TVector4 &a_rvStart, const TVector4 &a_rvStartTangent,
                            const TVector4 &a_rvEnd, const TVector4 &a_rvEndTangent, TFLOAT a_fT)
{
    TVector4 vPowers;
    vPowers.x = a_fT * a_fT * a_fT;
    vPowers.y = a_fT * a_fT;
    vPowers.z = a_fT;
    vPowers.w = 1.0f;
    TVector4 vBasis = s_mHermite * vPowers;
    a_rvOut = a_rvStart * vBasis.x + a_rvEnd * vBasis.y + a_rvStartTangent * vBasis.z + a_rvEndTangent * vBasis.w;
}

TFLOAT TMath::HermiteLength(const TVector4 &a_rvStart, const TVector4 &a_rvStartTangent, const TVector4 &a_rvEnd,
                            const TVector4 &a_rvEndTangent)
{
    const TFLOAT fStep = 0.1f;
    TVector4 vPrevious = a_rvStart;
    TFLOAT fLength = 0.0f;

    for (TFLOAT fT = 0.0f; fT <= 1.0f;) {
        TVector4 vPoint;
        HermitePosition(vPoint, a_rvStart, a_rvStartTangent, a_rvEnd, a_rvEndTangent, fT);
        fT += fStep;
        fLength += TVector4::Distance(vPrevious, vPoint);
        vPrevious = vPoint;
    }

    return fLength;
}

static TSTRIPPED void TMath_Stripped33(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = -1.0f; a_pOut[2] = 1.0f; }
static TSTRIPPED void TMath_Stripped34(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; a_pOut[2] = -1.0f; }
static TSTRIPPED void TMath_Stripped35(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }

TBOOL TMath::RayVsAABB(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, const TVector4 &a_rcCenter,
                       const TVector4 &a_rcHalfExtents, TFLOAT &a_rfDistance)
{
    TFLOAT fNear = -1.0e10f;
    TFLOAT fFar = 3.4028235e38f;
    TINT iFace = -1;

    for (TINT i = 0; i < 3; i++) {
        TFLOAT fMin = (&a_rcCenter.x)[i] - (&a_rcHalfExtents.x)[i];
        TFLOAT fMax = (&a_rcCenter.x)[i] + (&a_rcHalfExtents.x)[i];
        TFLOAT fDirection = (&a_rcDirection.x)[i];

        if (fDirection > -1.1920929e-7f && fDirection < 1.1920929e-7f) {
            TFLOAT fOrigin = (&a_rcOrigin.x)[i];
            if (fOrigin < fMin || fOrigin > fMax)
                return TFALSE;
        } else {
            TFLOAT fInvDirection = 1.0f / (&a_rcDirection.x)[i];
            TFLOAT fT1 = (fMin - (&a_rcOrigin.x)[i]) * fInvDirection;
            TFLOAT fT2 = (fMax - (&a_rcOrigin.x)[i]) * fInvDirection;
            TINT iSlabFace;
            TFLOAT fTemp = fT1;

            if (fT1 > fT2) {
                fT1 = fT2;
                fT2 = fTemp;
                iSlabFace = i + 3;
            } else {
                iSlabFace = i;
            }

            if (fT1 > fNear) {
                fNear = fT1;
                iFace = iSlabFace;
            }

            if (fT2 < fFar)
                fFar = fT2;

            if (fNear > fFar || fFar < 1.1920929e-7f)
                return TFALSE;
        }
    }

    if (fNear > fFar || fFar < 1.1920929e-7f || iFace == -1)
        return TFALSE;

    a_rfDistance = fNear;
    return TTRUE;
}

TBOOL TMath::RayVsTriangle(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, const TVector3 *const *a_ppVertices,
                           TFLOAT &a_rfDistance)
{
    TVector3 vEdge1;
    TVector3 vEdge2;
    TVector3 vT;
    TVector3 vP;
    TVector3 vQ;

    vEdge1 = *a_ppVertices[1] - *a_ppVertices[0];
    vEdge2 = *a_ppVertices[2] - *a_ppVertices[0];
    vP.CrossProduct(a_rcDirection.AsVector3(), vEdge2);
    TFLOAT fDet = TVector3::DotProduct(vEdge1, vP);

    if (fDet < 1.1920929e-7f)
        return TFALSE;

    vT = a_rcOrigin.AsVector3() - *a_ppVertices[0];
    TFLOAT fU = TVector3::DotProduct(vT, vP);

    if (fU < 0.0f || fU > fDet)
        return TFALSE;

    vQ.CrossProduct(vT, vEdge1);
    TFLOAT fV = TVector3::DotProduct(a_rcDirection.AsVector3(), vQ);

    if (fV < 0.0f || fU + fV > fDet)
        return TFALSE;

    a_rfDistance = TVector3::DotProduct(vEdge2, vQ) / fDet;
    return TTRUE;
}

// The corners of the unit box, then its 12 edges (start, end); scaled by
// the half extents. Float arrays: a TVector4 array would be built by the
// static initialiser, but the tables are in .rodata.
static const TFLOAT s_afCornerDims[8][4] = {
    {-1.0f, -1.0f, 1.0f, 1.0f},  {-1.0f, 1.0f, 1.0f, 1.0f},  {1.0f, -1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f},    {-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f},
    {1.0f, -1.0f, -1.0f, 1.0f},  {1.0f, 1.0f, -1.0f, 1.0f},
};

// Pairs (start, end).
static const TFLOAT s_afEdgeDims[24][4] = {
    {-1.0f, -1.0f, -1.0f, 1.0f}, {1.0f, -1.0f, -1.0f, 1.0f},
    {-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f, 1.0f}, {1.0f, -1.0f, -1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f},
    {-1.0f, -1.0f, 1.0f, 1.0f}, {1.0f, -1.0f, 1.0f, 1.0f},
    {-1.0f, -1.0f, 1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, -1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, -1.0f, 1.0f, 1.0f},
    {-1.0f, 1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f},
    {1.0f, -1.0f, -1.0f, 1.0f}, {1.0f, -1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f},
};

TBOOL TMath::SweptAABBVsTriangle(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfExtents,
                                 const TVector4 &a_rcDirection, const TVector3 *const *a_ppVertices,
                                 TFLOAT &a_rfDistance, TVector4 *a_pOutNormal)
{
    TVector4 vecNormal;
    TriangleUnscaledNormalCounterClockwise(vecNormal, a_ppVertices);
    TBOOL bHit = TFALSE;

    // Every early exit goes to the one return of bHit (a return statement
    // there would load the constant bHit holds instead).

    // Moving away from the triangle.
    if (a_rcDirection.DotProduct3(vecNormal) >= 0.0f)
        goto done;

    {
        // The triangle's box first.
        TVector4 vecMin;
        TVector4 vecMax;
        vecMin.x = Min(a_ppVertices[0]->x, a_ppVertices[1]->x, a_ppVertices[2]->x);
        vecMin.y = Min(a_ppVertices[0]->y, a_ppVertices[1]->y, a_ppVertices[2]->y);
        vecMin.z = Min(a_ppVertices[0]->z, a_ppVertices[1]->z, a_ppVertices[2]->z);
        vecMax.x = Max(a_ppVertices[0]->x, a_ppVertices[1]->x, a_ppVertices[2]->x);
        vecMax.y = Max(a_ppVertices[0]->y, a_ppVertices[1]->y, a_ppVertices[2]->y);
        vecMax.z = Max(a_ppVertices[0]->z, a_ppVertices[1]->z, a_ppVertices[2]->z);

        TVector4 vecCenter;
        vecCenter.Add(vecMax, vecMin);
        vecCenter.Multiply(0.5f);
        TVector4 vecHalfExtents;
        vecHalfExtents.Substract(vecMax, vecMin);
        vecHalfExtents.Multiply(0.5f);
        vecHalfExtents.x += 0.01f;
        vecHalfExtents.y += 0.01f;
        vecHalfExtents.z += 0.01f;
        // Two statements: as one expression, &aEdgeDirs[1] and [2] swap
        // registers (GCSE's table size follows the instruction count).
        TFLOAT fDistance = a_rfDistance;
        fDistance += 0.01f;

        if (!SweptAABBVsAABB(a_rcCenter, a_rcHalfExtents, a_rcDirection, vecCenter, vecHalfExtents, fDistance, 0.0f,
                             TNULL))
            goto done;
    }

    // The rest is one block so the gotos above don't jump past the
    // initialisation of its locals.
    {
        TFLOAT fT;
        TVector4 vecCorner;

        // The box's leading corners against the triangle.
        for (TINT i = 0; i < 8; i++) {
            const TVector4 &rcCorner = reinterpret_cast<const TVector4 *>(s_afCornerDims)[i];

            if (rcCorner.DotProduct3(a_rcDirection) < 0.0f)
                continue;

            vecCorner = rcCorner;
            vecCorner.Multiply(a_rcHalfExtents);
            vecCorner.Add(a_rcCenter);

            if (RayVsTriangle(vecCorner, a_rcDirection, a_ppVertices, fT) && fT > -1.1920929e-7f &&
                fT < a_rfDistance) {
                a_rfDistance = fT;
                bHit = TTRUE;

                if (fT <= 0.0f)
                    goto done;
            }
        }

        // The triangle's vertices moving the other way against the box.
        TVector4 vecBackDir = a_rcDirection;
        vecBackDir.Negate3(vecBackDir);
        TVector4 vecVertex;

        for (TINT i = 0; i < 3; i++) {
            vecVertex.Set(*a_ppVertices[i]);

            if (RayVsAABB(vecVertex, vecBackDir, a_rcCenter, a_rcHalfExtents, fT) && fT > -1.1920929e-7f &&
                fT < a_rfDistance) {
                if (a_pOutNormal)
                    *a_pOutNormal = vecVertex;

                a_rfDistance = fT;
                bHit = TTRUE;

                if (fT <= 0.0f)
                    goto done;
            }
        }

        // The box's leading edges against the triangle.
        TVector3 aEdgeDirs[3];
        GetSweptSegmentTriangleEdgeDirs(a_ppVertices, aEdgeDirs);
        const TVector3 *apEdgeDirs[3] = {&aEdgeDirs[0], &aEdgeDirs[1], &aEdgeDirs[2]};

        // Never read.
        static TFLOAT s_fOneOverSqrt8 = 1.0f / __ieee754_sqrtf(8.0f);

        TVector4 vecMid;
        TVector4 vecStart;
        TVector4 vecEnd;
        TVector4 vecEdge;

        for (TINT i = 0; i < 12; i++) {
            const TVector4 &rcEdgeStart = reinterpret_cast<const TVector4 *>(s_afEdgeDims)[i * 2];
            const TVector4 &rcEdgeEnd = reinterpret_cast<const TVector4 *>(s_afEdgeDims)[i * 2 + 1];

            vecMid = rcEdgeStart + rcEdgeEnd;
            if (vecMid.DotProduct3(a_rcDirection) < 0.0f)
                continue;

            vecStart = rcEdgeStart * a_rcHalfExtents;
            vecEnd = rcEdgeEnd * a_rcHalfExtents;
            vecStart.Add(a_rcCenter);
            vecEnd.Add(a_rcCenter);

            // The edge's axis.
            vecEdge = rcEdgeEnd - rcEdgeStart;
            vecEdge.Abs4();
            TINT iAxis;

            if (vecEdge.x > vecEdge.y) {
                TBOOL bGreater = vecEdge.z > vecEdge.x;
                iAxis = bGreater * 2;
            } else {
                iAxis = (vecEdge.z > vecEdge.y) ? 2 : 1;
            }

            if (SweptSegmentVsTriangle(vecStart, vecEnd, (&a_rcHalfExtents.x)[iAxis] * 2.0f, a_rcDirection,
                                       a_ppVertices, apEdgeDirs, a_rfDistance))
                bHit = TTRUE;
        }
    }
done:
    return bHit;
}

void TMath::GetSweptSegmentTriangleEdgeDirs(const TVector3 *const *a_ppVertices, TVector3 *a_pOutEdgeDirs)
{
    for (TINT i = 0; i < 3; i++) {
        TINT iNext = (i == 2) ? 0 : i + 1;

        a_pOutEdgeDirs[i].Substract(*a_ppVertices[iNext], *a_ppVertices[i]);
        a_pOutEdgeDirs[i].Normalize();
    }
}

static TSTRIPPED void TMath_Stripped36(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = -1.1920929e-07f; a_pOut[2] = 1.1920929e-07f; }

TBOOL TMath::SweptSegmentVsTriangle(const TVector4 &a_rcStart, const TVector4 &a_rcEnd, TFLOAT a_fLength,
                                    const TVector4 &a_rcDirection, const TVector3 *const *a_ppVertices,
                                    const TVector3 *const *a_ppEdgeDirs, TFLOAT &a_rfDistance)
{
    TVector4 vecSegment = a_rcEnd - a_rcStart;
    TVector4 vecSegmentDir = vecSegment;
    vecSegmentDir /= a_fLength;

    // The segment itself crosses the triangle.
    TFLOAT fT;

    if (RayVsTriangle(a_rcStart, vecSegmentDir, a_ppVertices, fT) && fT >= 0.0f &&
        fT <= a_fLength) {
        a_rfDistance = 0.0f;
        return TTRUE;
    }

    TVector4 vecBackDir = vecSegmentDir;
    vecBackDir.Negate3(vecBackDir);

    if (RayVsTriangle(a_rcEnd, vecBackDir, a_ppVertices, fT) && fT >= 0.0f &&
        fT <= a_fLength) {
        a_rfDistance = 0.0f;
        return TTRUE;
    }

    // The plane swept by the segment.
    TVector4 vecNormal;
    vecNormal.CrossProduct(vecSegment, a_rcDirection);
    vecNormal.Normalise();
    TFLOAT fPlaneD = vecNormal.DotProduct3(a_rcStart);

    // Drops the normal's largest axis.
    TVector4 vecAbsNormal = vecNormal;
    vecAbsNormal.Abs4();
    TINT iDominantAxis;

    if (vecAbsNormal.x > vecAbsNormal.y) {
        TBOOL bGreater = vecAbsNormal.z > vecAbsNormal.x;
        iDominantAxis = bGreater * 2;
    } else {
        iDominantAxis = (vecAbsNormal.z > vecAbsNormal.y) ? 2 : 1;
    }

    TINT iAxis1 = iDominantAxis == 0;
    TINT iAxis2 = (iDominantAxis == 2) ? 1 : 2;
    TBOOL bHit = TFALSE;

    for (TINT i = 0; i < 3; i++) {
        TINT iNext = (i == 2) ? 0 : i + 1;
        const TVector3 &rcVertex = *a_ppVertices[i];
        const TVector3 &rcNextVertex = *a_ppVertices[iNext];

        TFLOAT fVertexDist = TVector3::DotProduct(vecNormal.AsVector3(), rcVertex);
        TFLOAT fNextDist = TVector3::DotProduct(vecNormal.AsVector3(), rcNextVertex);

        // The edge has to cross the plane.
        if ((fVertexDist - fPlaneD) * (fNextDist - fPlaneD) >= 0.0f)
            continue;

        const TVector3 &rcEdgeDir = *a_ppEdgeDirs[i];
        TFLOAT fEdgeDot = TVector3::DotProduct(vecNormal.AsVector3(), rcEdgeDir);

        if (fEdgeDot > -1.1920929e-7f && fEdgeDot < 1.1920929e-7f)
            continue;

        // Where the edge crosses the plane.
        TVector4 vecPoint;
        vecPoint.Set(rcVertex);
        vecPoint.Add(rcEdgeDir * ((fPlaneD - fVertexDist) / fEdgeDot));

        // The point relative to the start, in the two kept axes. Taking these
        // first computes both axis offsets before vecSegment's first operator[]
        // copies its address (the order the loop pass hoists them in).
        TFLOAT fDelta1 = vecPoint[iAxis1] - a_rcStart[iAxis1];
        TFLOAT fDelta2 = vecPoint[iAxis2] - a_rcStart[iAxis2];
        TFLOAT fDist = (vecSegment[iAxis1] * fDelta2 - vecSegment[iAxis2] * fDelta1) /
                       (vecSegment[iAxis1] * a_rcDirection[iAxis2] - vecSegment[iAxis2] * a_rcDirection[iAxis1]);

        if (fDist < 0.0f)
            continue;

        // The point moved back by fDist has to be on the segment.
        vecPoint.Substract(a_rcDirection * fDist);

        if ((a_rcStart.x - vecPoint.x) * (a_rcEnd.x - vecPoint.x) + (a_rcStart.y - vecPoint.y) * (a_rcEnd.y - vecPoint.y) +
                    (a_rcStart.z - vecPoint.z) * (a_rcEnd.z - vecPoint.z) >=
                0.0f ||
            fDist > a_rfDistance)
            continue;

        a_rfDistance = fDist;
        bHit = TTRUE;
    }

    return bHit;
}

TBOOL TMath::AABBVsAABB(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfExtents1, const TVector4 &a_rcCenter2,
                        const TVector4 &a_rcHalfExtents2, TBOOL *a_pCenter1Inside)
{
    for (TINT i = 0; i < 3; i++) {
        TFLOAT fMin1 = (&a_rcCenter1.x)[i] - (&a_rcHalfExtents1.x)[i];
        TFLOAT fMax1 = (&a_rcCenter1.x)[i] + (&a_rcHalfExtents1.x)[i];
        TFLOAT fMin2 = (&a_rcCenter2.x)[i] - (&a_rcHalfExtents2.x)[i];
        TFLOAT fMax2 = (&a_rcCenter2.x)[i] + (&a_rcHalfExtents2.x)[i];

        if (fMin1 > fMax2 || fMax1 < fMin2) {
            if (a_pCenter1Inside != TNULL) {
                TVector4 vMin = a_rcCenter2 - a_rcHalfExtents2;
                TVector4 vMax = a_rcCenter2 + a_rcHalfExtents2;
                TBOOL bInside = TFALSE;
                if (a_rcCenter1.x >= vMin.x && a_rcCenter1.y >= vMin.y && a_rcCenter1.z >= vMin.z &&
                    a_rcCenter1.x <= vMax.x && a_rcCenter1.y <= vMax.y)
                    bInside = a_rcCenter1.z <= vMax.z;
                *a_pCenter1Inside = bInside;
            }
            return TFALSE;
        }
    }

    return TTRUE;
}

TBOOL TMath::SweptAABBVsAABB(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfExtents1, const TVector4 &a_rcDirection,
                             const TVector4 &a_rcCenter2, const TVector4 &a_rcHalfExtents2, TFLOAT &a_rfDistance,
                             TFLOAT a_fMinExit, TVector4 *a_pOutNormal)
{
    TFLOAT afEnter[3];
    TFLOAT afExit[3];

    for (TINT i = 0; i < 3; i++) {
        TFLOAT fOffset = (&a_rcCenter2.x)[i] - (&a_rcCenter1.x)[i];
        TFLOAT fExtents = (&a_rcHalfExtents2.x)[i] + (&a_rcHalfExtents1.x)[i];
        TFLOAT fDir = (&a_rcDirection.x)[i];

        if (fDir < -1.1920929e-7f) {
            afEnter[i] = (fOffset + fExtents) * (1.0f / fDir);
            afExit[i] = (fOffset - fExtents) * (1.0f / fDir);
        } else if (fDir > 1.1920929e-7f) {
            afEnter[i] = (fOffset - fExtents) * (1.0f / fDir);
            afExit[i] = (fOffset + fExtents) * (1.0f / fDir);
        } else {
            const TFLOAT fEpsilon = 0.0001f;
            if (fOffset - fExtents >= -fEpsilon || fOffset + fExtents <= fEpsilon)
                return TFALSE;

            afEnter[i] = -1.0e10f;
            afExit[i] = 1.0e10f;
        }
    }

    TINT iAxis;
    if (afEnter[0] > afEnter[1])
        iAxis = (afEnter[2] > afEnter[0]) ? 2 : 0;
    else
        iAxis = (afEnter[2] > afEnter[1]) ? 2 : 1;

    TINT iNormalAxis = iAxis;
    TFLOAT fEnter = afEnter[iAxis];

    TFLOAT fExit = Min(afExit[0], afExit[1], afExit[2]);

    if (fEnter <= fExit && fExit >= a_fMinExit && fEnter <= a_rfDistance) {
        if (a_pOutNormal) {
            *a_pOutNormal = TVector4::VEC_ZERO;
            a_pOutNormal->AsVector3()[iNormalAxis] = -Sign(a_rcDirection.AsVector3()[iNormalAxis]);
        }

        a_rfDistance = Max(0.0f, fEnter);
        return TTRUE;
    }

    return TFALSE;
}

void TMath::TriangleNormalCounterClockwise(TVector3 &a_rNormal, const TVector3 &a_rcVertex1, const TVector3 &a_rcVertex2,
                                           const TVector3 &a_rcVertex3)
{
    TVector3 vEdge1;
    TVector3 vEdge2;
    vEdge1.Substract(a_rcVertex2, a_rcVertex1);
    vEdge2.Substract(a_rcVertex3, a_rcVertex1);

    a_rNormal.CrossProduct(vEdge1, vEdge2);
    a_rNormal.Normalize();
}

static TSTRIPPED void TMath_Stripped37(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; }
static TSTRIPPED void TMath_Stripped38(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; }
static TSTRIPPED void TMath_Stripped39(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; }

void TMath::TriangleUnscaledNormalCounterClockwise(TVector4 &a_rNormal, const TVector3 *const *a_ppVertices)
{
    TVector4 vEdge1;
    TVector4 vEdge2;
    TVector4 *pEdge1 = &vEdge1;
    pEdge1->x = a_ppVertices[1]->x - a_ppVertices[0]->x;
    pEdge1->y = a_ppVertices[1]->y - a_ppVertices[0]->y;
    pEdge1->z = a_ppVertices[1]->z - a_ppVertices[0]->z;
    pEdge1->w = 1.0f;
    vEdge2.x = a_ppVertices[2]->x - a_ppVertices[0]->x;
    vEdge2.y = a_ppVertices[2]->y - a_ppVertices[0]->y;
    vEdge2.z = a_ppVertices[2]->z - a_ppVertices[0]->z;
    vEdge2.w = 1.0f;

    a_rNormal.CrossProduct(vEdge1, vEdge2);
}

TBOOL TMath::IsPointInTriangle(const TVector4 &a_rcVertex1, const TVector4 &a_rcVertex2, const TVector4 &a_rcVertex3,
                               const TVector4 &a_rcPoint)
{
    TVector4 vEdge1 = a_rcVertex2 - a_rcVertex1;
    TVector4 vEdge2 = a_rcVertex3 - a_rcVertex1;
    TVector4 vPoint = a_rcPoint - a_rcVertex1;

    TFLOAT fDot11 = TVector4::DotProduct3(vEdge1, vEdge1);
    TFLOAT fDot12 = TVector4::DotProduct3(vEdge1, vEdge2);
    TFLOAT fDot22 = TVector4::DotProduct3(vEdge2, vEdge2);
    TFLOAT fDotP1 = TVector4::DotProduct3(vPoint, vEdge1);
    TFLOAT fDotP2 = TVector4::DotProduct3(vPoint, vEdge2);

    TFLOAT fInvDenom = 1.0f / (fDot12 * fDot12 - fDot11 * fDot22);
    TFLOAT fU = (fDot12 * fDotP2 - fDot22 * fDotP1) * fInvDenom;

    if (fU < 0.0f || fU > 1.0f)
        return TFALSE;

    TFLOAT fV = (fDot12 * fDotP1 - fDot11 * fDotP2) * fInvDenom;

    if (fV < 0.0f || fU + fV > 1.0f)
        return TFALSE;

    return TTRUE;
}

static TSTRIPPED void TMath_Stripped40(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; }

TBOOL TMath::SphereVsLine(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcLineStart,
                          const TVector4 &a_rcLineEnd, TINT *a_pNumHits, TFLOAT *a_pNearIntersection,
                          TFLOAT *a_pFarIntersection)
{
    TFLOAT fDX = a_rcLineEnd.x - a_rcLineStart.x;
    TFLOAT fDY = a_rcLineEnd.y - a_rcLineStart.y;
    TFLOAT fDZ = a_rcLineEnd.z - a_rcLineStart.z;
    TFLOAT fA = fDX * fDX + fDY * fDY + fDZ * fDZ;
    TFLOAT fB = (fDX * (a_rcLineStart.x - a_rcCenter.x) + fDY * (a_rcLineStart.y - a_rcCenter.y) +
                 fDZ * (a_rcLineStart.z - a_rcCenter.z)) *
                2.0f;
    // The squares are worked out before the dot product's call, the sum
    // after it.
    TFLOAT fCenterXSq = a_rcCenter.x * a_rcCenter.x;
    TFLOAT fCenterYSq = a_rcCenter.y * a_rcCenter.y;
    TFLOAT fCenterZSq = a_rcCenter.z * a_rcCenter.z;
    TFLOAT fStartXSq = a_rcLineStart.x * a_rcLineStart.x;
    TFLOAT fStartYSq = a_rcLineStart.y * a_rcLineStart.y;
    TFLOAT fStartZSq = a_rcLineStart.z * a_rcLineStart.z;
    TFLOAT fC = fCenterXSq + fCenterYSq + fCenterZSq + fStartXSq + fStartYSq + fStartZSq -
                a_rcCenter.DotProduct3(a_rcLineStart) * 2.0f - a_fRadius * a_fRadius;
    TFLOAT fDiscriminant = fB * fB - 4.0f * fA * fC;

    if (fDiscriminant < 0.0f)
        return TFALSE;

    if (fDiscriminant == 0.0f) {
        if (a_pNumHits)
            *a_pNumHits = 1;
        if (a_pNearIntersection)
            *a_pNearIntersection = -fB / (fA * 2.0f);
    } else {
        if (a_pNumHits)
            *a_pNumHits = 2;
        if (a_pNearIntersection)
            *a_pNearIntersection = (__ieee754_sqrtf(fDiscriminant) - fB) / (fA * 2.0f);
        if (a_pFarIntersection)
            *a_pFarIntersection = (-fB - __ieee754_sqrtf(fDiscriminant)) / (fA * 2.0f);
    }

    return TTRUE;
}

TFLOAT TMath::DistancePointToLineSq(const TVector4 &a_rcPoint, const TVector4 &a_rcLineStart, const TVector4 &a_rcLineEnd,
                                   TVector4 &a_rClosestPoint)
{
    TVector4 vStartToPoint = a_rcPoint - a_rcLineStart;
    TVector4 vStartToEnd = a_rcLineEnd - a_rcLineStart;

    TFLOAT fLineLengthSq = vStartToEnd.MagnitudeSq();
    TFLOAT fDot = TVector4::DotProduct3(vStartToPoint, vStartToEnd);

    TVector4 vProjection = vStartToEnd * (fDot / fLineLengthSq);
    a_rClosestPoint = a_rcLineStart + vProjection;

    vStartToPoint.Substract(vProjection);
    return vStartToPoint.MagnitudeSq();
}

// 0.001f, in .sdata (not const: the push back below is computed from it at
// run time).
static TFLOAT s_fEpsilon = 0.001f;

TINT TMath::SweptSphereVsTriangle(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                                  const TVector3 *const *a_ppVertices, TFLOAT &a_rfDistance, const TPlane &a_rcPlane,
                                  TVector4 &a_rNormal)
{
    static TVector4 s_aVertices[3];

    const TVector4 *apVertices[3];
    s_aVertices[0].Set(*a_ppVertices[0]);
    apVertices[0] = &s_aVertices[0];
    s_aVertices[1].Set(*a_ppVertices[1]);
    apVertices[1] = &s_aVertices[1];
    s_aVertices[2].Set(*a_ppVertices[2]);
    apVertices[2] = &s_aVertices[2];

    return SweptSphereVsTriangle(a_rcCenter, a_fRadius, a_rcDirection, apVertices, a_rfDistance, a_rcPlane, a_rNormal);
}

// The plane through three points. Through the references GCC forms each
// local's address again at the call instead of keeping it in a register; with
// AsVector3() in place of the casts it keeps them.
static inline void SetPlane(TPlane &a_rPlane, const TVector4 &a_rcPoint1, const TVector4 &a_rcPoint2, const TVector4 &a_rcPoint3)
{
    a_rPlane.Set((const TVector3 &)a_rcPoint1, (const TVector3 &)a_rcPoint2, (const TVector3 &)a_rcPoint3);
}

TINT TMath::SweptSphereVsTriangle(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                                  const TVector4 *const *a_ppVertices, TFLOAT &a_rfDistance, const TPlane &a_rcPlane,
                                  TVector4 &a_rNormal)
{
    static TFLOAT s_fPushBack = s_fEpsilon * 4.0f;

    TVector4 vecDirection = a_rcDirection;
    const TVector3 &rcPlaneNormal = a_rcPlane.m_Normal;

    TFLOAT fDirDot = TVector3::DotProduct(rcPlaneNormal, vecDirection.AsVector3());

    if (fDirDot >= 0.1f)
        return 0;

    TFLOAT fPlaneDist = TVector3::DotProduct(a_rcCenter.AsVector3(), rcPlaneNormal) - a_rcPlane.m_fDistance;

    if (fPlaneDist < -a_fRadius)
        return 0;

    a_rfDistance += s_fEpsilon;
    TINT iResult = 0;

    // The face.
    if (fDirDot < 0.0f && fPlaneDist > a_fRadius - s_fEpsilon) {
        fPlaneDist -= a_fRadius;
        if (fPlaneDist < 0.0f)
            fPlaneDist = 0.0f;

        TFLOAT fT = -fPlaneDist / fDirDot;
        TVector4 vecPoint = a_rcCenter + vecDirection * fT;

        if (fT < a_rfDistance && IsPointInTriangle(*a_ppVertices[0], *a_ppVertices[1], *a_ppVertices[2], vecPoint)) {
            a_rfDistance = fT;
            a_rNormal = rcPlaneNormal;
            iResult = 1;
        }
    }

    // The vertices.
    TINT i;

    for (i = 0; i < 3; i++) {
        TVector4 vecVertex = *a_ppVertices[i];
        TVector4 vecVertexEnd = vecVertex - vecDirection;
        TINT iNumHits;
        TFLOAT fHit1 = 3.4028235e38f;
        TFLOAT fHit2 = 3.4028235e38f;

        if (SphereVsLine(a_rcCenter, a_fRadius, vecVertex, vecVertexEnd, &iNumHits, &fHit1, &fHit2)) {
            TFLOAT fT;

            if (!(fHit2 < -s_fEpsilon || fHit2 >= a_rfDistance)) {
                if (!(fHit1 < -s_fEpsilon || fHit1 >= a_rfDistance))
                    fT = fHit1 > fHit2 ? fHit2 : fHit1;
                else
                    fT = fHit2;
            } else {
                fT = fHit1;
            }

            if (!(fT < -s_fEpsilon || fT >= a_rfDistance)) {
                if (fT < 0.0f)
                    fT = 0.0f;

                iResult += 2;
                TVector4 vecOffset = vecDirection * fT;
                vecOffset.Negate3(vecOffset);
                TVector4 vecPoint = vecVertex + vecOffset;
                a_rNormal = a_rcCenter - vecPoint;
                a_rfDistance = fT;
            }
        }
    }

    // The edges.
    for (i = 0; i < 3; i++) {
        TVector4 vecStart = *a_ppVertices[i];
        TINT iNext = i + 1;
        if (iNext == 3)
            iNext = 0;
        TVector4 vecEnd = *a_ppVertices[iNext];

        // The plane through the edge, along the movement.
        TPlane oEdgePlane;
        SetPlane(oEdgePlane, vecStart, vecEnd, vecEnd - vecDirection);

        TFLOAT fEdgeDist = oEdgePlane.GetDistance(a_rcCenter);

        if (fEdgeDist > a_fRadius || fEdgeDist < -a_fRadius)
            continue;

        // The circle where the sphere cuts that plane.
        TFLOAT fCircleRadius = __ieee754_sqrtf(a_fRadius * a_fRadius - fEdgeDist * fEdgeDist);
        TVector4 vecCircleCenter;
        vecCircleCenter.Set(a_rcCenter.AsVector3() - oEdgePlane.m_Normal * oEdgePlane.GetDistance(a_rcCenter));
        TVector4 vecClosest;
        DistancePointToLineSq(vecCircleCenter, vecStart, vecEnd, vecClosest);

        TVector4 vecToEdge = vecClosest - vecCircleCenter;
        vecToEdge.Normalise();
        TVector4 vecTouch = vecToEdge * fCircleRadius + vecCircleCenter;

        // Drops the normal's largest axis and crosses the lines in 2D.
        TFLOAT fAbsX = Abs(oEdgePlane.GetNormal().x);
        TFLOAT fAbsY = Abs(oEdgePlane.GetNormal().y);
        TFLOAT fAbsZ = Abs(oEdgePlane.GetNormal().z);
        TINT iAxis1 = 0;
        TINT iAxis2 = 1;

        if (fAbsX > fAbsY && fAbsX > fAbsZ) {
            iAxis1 = 1;
            iAxis2 = 2;
        } else if (fAbsY > fAbsZ) {
            iAxis1 = 0;
            iAxis2 = 2;
        }

        TVector4 vecTouchEnd = vecTouch + vecDirection;
        TFLOAT fT;

        TVector2 vecLine1Start(vecTouch[iAxis1], vecTouch[iAxis2]);
        TVector2 vecLine1End(vecTouchEnd[iAxis1], vecTouchEnd[iAxis2]);
        TBOOL bCross = LineVsLine2D(vecLine1Start, vecLine1End, TVector2(vecStart[iAxis1], vecStart[iAxis2]),
                                    TVector2(vecEnd[iAxis1], vecEnd[iAxis2]), fT);
        if (bCross && fT >= 0.0f && fT < a_rfDistance) {
            TVector4 vecHit = vecTouch + vecDirection * fT;
            TVector4 vecToStart = vecStart - vecHit;
            TVector4 vecToEnd = vecEnd - vecHit;

            // The hit is between the edge's ends.
            if (vecToStart.DotProduct3(vecToEnd) <= 0.0f) {
                iResult += 16;
                a_rfDistance = fT;
                a_rNormal = a_rcCenter - vecTouch;
            }
        }
    }

    a_rfDistance -= s_fEpsilon;

    if (iResult != 0) {
        a_rNormal.Normalise();
        a_rfDistance -= s_fPushBack;
        if (a_rfDistance < 0.0f)
            a_rfDistance = 0.0f;
    }

    return iResult;
}

static TSTRIPPED void TMath_Stripped41(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 0.01f; a_pOut[2] = 1e+04f; }
static TSTRIPPED void TMath_Stripped42(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
static TSTRIPPED void TMath_Stripped43(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1e+04f; }
// 0x50 bytes of .bss before s_mHermite that nothing left in the game reads:
// static locals of functions the original's linker removed (OpenToshi's
// SphereVsPolygon versions here keep their vertices in one). The type and the
// count are guesses.
static TSTRIPPED void TMath_StrippedStatics(const TVector4 &a_rcVector)
{
    static TVector4 s_aUnk[5];
    s_aUnk[0] = a_rcVector;
}
static TSTRIPPED void TMath_Stripped44(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; a_pOut[1] = 1.0f; a_pOut[2] = 0.1f; a_pOut[3] = 0.004f; }
static TSTRIPPED void TMath_Stripped45(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; a_pOut[1] = 0.0f; }
static TSTRIPPED void TMath_Stripped46(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; a_pOut[1] = 0.0f; }
static TSTRIPPED void TMath_Stripped47(TFLOAT *a_pOut) { a_pOut[0] = 1.0f; a_pOut[1] = 0.5f; }
