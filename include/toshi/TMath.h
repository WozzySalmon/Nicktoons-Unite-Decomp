#ifndef TOSHI_TMATH_H
#define TOSHI_TMATH_H

#include "toshi/Defines.h"

class TPlane;
class TVector2;
class TVector3;
class TVector4;

// Toshi's maths helpers, as in OpenToshi's (de Blob) TMath.cpp and
// TMathInline.h. The out-of-line functions are in game/Unk7F28F5D8.cpp, in
// the order of the declarations below.
namespace TMath {

const TFLOAT PI = 3.1415927f;

// Returns a when both are equal. OpenBarnyard has (b < a) ? b : a; the
// compare and the branches in AParticleDrag::Apply (a <= b jumps to a)
// need this form.
template <class T>
inline const T &Min(const T &a, const T &b)
{
    if (!(a <= b))
        return b;
    return a;
}

// The other clamp, used with the bounds first (ASBL1SandyEscortState).
template <class T>
inline const T &Max(const T &a, const T &b)
{
    if (!(a >= b))
        return b;
    return a;
}

// The smallest of three: the smaller of a and b is compared with c in each
// branch (SweptAABBVsTriangle's triangle box).
template <class T>
inline const T &Min(const T &a, const T &b, const T &c)
{
    return !(a >= b) ? Min(a, c) : Min(b, c);
}

// The largest of three, in the same shape.
template <class T>
inline const T &Max(const T &a, const T &b, const T &c)
{
    return !(a <= b) ? Max(a, c) : Max(b, c);
}

inline TFLOAT Abs(TFLOAT a_fValue) { return __builtin_fabsf(a_fValue); }

// Casts the ray from a_rcRayOrigin along a_rcRayDir against the sphere
// around a_rcCenter: 2 and the two distances if it hits it, else 0.
TINT RayVsCircle3D(const TVector3 &a_rcRayOrigin, const TVector3 &a_rcRayDir, const TVector3 &a_rcCenter,
                   TFLOAT a_fRadius, TFLOAT &a_rfNear, TFLOAT &a_rfFar) __asm__("RayVsCircle3D__5TMathRC8TVector3N21fRfT5");

// TTRUE if the line from a_rcStart1 to a_rcEnd1 crosses the one from
// a_rcStart2 to a_rcEnd2 (not parallel); a_rfT is where, along the first.
TBOOL LineVsLine2D(const TVector2 &a_rcStart1, const TVector2 &a_rcEnd1, const TVector2 &a_rcStart2,
                   const TVector2 &a_rcEnd2, TFLOAT &a_rfT);

// The squared distance from a_rcPoint to the line through a_rcStart and
// a_rcEnd; a_rfT is the closest point's place along the line.
TFLOAT DistancePointToLineSq(const TVector3 &a_rcPoint, const TVector3 &a_rcStart, const TVector3 &a_rcEnd,
                             TFLOAT &a_rfT) __asm__("fn_7F28F824");

// How far along the segment from a_rcStart to a_rcEnd the point closest to
// a_rcPoint is, clamped to the segment.
TFLOAT DistanceAlongSegment(const TVector4 &a_rcPoint, const TVector4 &a_rcStart, const TVector4 &a_rcEnd)
    __asm__("fn_7F28F958");

// TTRUE if the segment from a_rcStart to a_rcEnd crosses the plane;
// a_rOut is where.
TBOOL LineIntersectsPlane3D(const TPlane &a_rcPlane, const TVector3 &a_rcStart, const TVector3 &a_rcEnd,
                            TVector3 &a_rOut) __asm__("LineIntersectsPlane3D__5TMathRC6TPlaneRC8TVector3T2R8TVector3");

// a_fA + (a_fB - a_fA) * a_fT.
TFLOAT Lerp(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fT) __asm__("fn_7F28FBDC");
// Wraps an angle into [-PI, PI].
void NormaliseAngle(TFLOAT &a_rfValue) __asm__("fn_7F28FBE8");
// Clamps the value into [a_Min, a_Max] in place (OpenToshi's template
// Clip<TFLOAT> and Clip<TINT>).
void Clip(TFLOAT &a_rfValue, TFLOAT a_fMin, TFLOAT a_fMax) __asm__("fn_7F28FC74");
void Clip(TINT &a_riValue, TINT a_iMin, TINT a_iMax) __asm__("fn_7F28FCA0");
// Above a_iMax becomes a_iMin, below a_iMin becomes a_iMax (Wrap<TINT>).
void Wrap(TINT &a_riValue, TINT a_iMin, TINT a_iMax) __asm__("fn_7F28FCC4");
// 1.0f, -1.0f or 0.0f.
TFLOAT Sign(TFLOAT a_fVal) __asm__("fn_7F28FCE8");
// 1, -1 or 0 (sorts by a float difference).
TINT Compare(TFLOAT a_fVal) __asm__("fn_7F28FD20");
// Rounds to the nearest integer (adds 0.5 or -0.5, then truncates).
TINT Round(TFLOAT a_fVal) __asm__("fn_7F28FD48");
TINT FloorToInt(TFLOAT a_fVal) __asm__("fn_7F28FD88");
TINT CeilToInt(TFLOAT a_fVal) __asm__("fn_7F28FDF0");
// Writes the sine and the cosine of a_fAngle.
void SinCos(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos) __asm__("fn_7F28FE58");
// Signed angle in the XZ plane between two vectors.
TFLOAT AngleBetweenXZ(const TVector4 &a_rcA, const TVector4 &a_rcB) __asm__("fn_7F28FEA4");

// The point at a_fT (0 to 1) of the Hermite curve from a_rvStart to a_rvEnd.
void HermitePosition(TVector4 &a_rvOut, const TVector4 &a_rvStart, const TVector4 &a_rvStartTangent,
                     const TVector4 &a_rvEnd, const TVector4 &a_rvEndTangent, TFLOAT a_fT) __asm__("fn_7F28FEE8");
// The length of that curve, from 11 points on it.
TFLOAT HermiteLength(const TVector4 &a_rvStart, const TVector4 &a_rvStartTangent, const TVector4 &a_rvEnd,
                     const TVector4 &a_rvEndTangent) __asm__("HermiteLength__5TMathRC8TVector4N31");

// Casts the ray from a_rcStart along a_rcDirection against the box of half
// size a_rcHalfSize around a_rcCentre: TTRUE if it hits it within
// a_rfDistance (the AI network editor picks its nodes with it).
TBOOL RayVsAABB(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, const TVector4 &a_rcCenter,
                const TVector4 &a_rcHalfExtents, TFLOAT &a_rfDistance) __asm__("RayVsAABB__5TMathRC8TVector4N31Rf");

// TTRUE if the ray from a_rcOrigin along a_rcDirection hits the front of
// the triangle a_ppVertices; a_rfDistance is where.
TBOOL RayVsTriangle(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, const TVector3 *const *a_ppVertices,
                    TFLOAT &a_rfDistance) __asm__("RayVsTriangle__5TMathRC8TVector4T1PCPC8TVector3Rf");

// TTRUE if the two boxes overlap. If not, *a_pCenter1Inside (when given)
// says whether the first box's centre is inside the second box.
TBOOL AABBVsAABB(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfExtents1, const TVector4 &a_rcCenter2,
                 const TVector4 &a_rcHalfExtents2, TBOOL *a_pCenter1Inside) __asm__("AABBVsAABB__5TMathRC8TVector4N31Pi");
// The directions (normalised) of the triangle's three edges.
void GetSweptSegmentTriangleEdgeDirs(const TVector3 *const *a_ppVertices, TVector3 *a_pOutEdgeDirs) __asm__("fn_7F290E74");
// The triangle's normal (counter-clockwise), normalised.
void TriangleNormalCounterClockwise(TVector3 &a_rNormal, const TVector3 &a_rcVertex1, const TVector3 &a_rcVertex2,
                                    const TVector3 &a_rcVertex3) __asm__("fn_7F291778");
// The same, not normalised.
void TriangleUnscaledNormalCounterClockwise(TVector4 &a_rNormal, const TVector3 *const *a_ppVertices) __asm__("fn_7F291824");

// The box a_rcCenter1 +- a_rcHalfExtents1 moving along a_rcDirection
// against the box a_rcCenter2 +- a_rcHalfExtents2: TTRUE if they meet
// before a_rfDistance (then the distance) and the boxes don't separate
// before a_fMinExit; a_pOutNormal gets the axis of the hit.
TBOOL SweptAABBVsAABB(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfExtents1, const TVector4 &a_rcDirection,
                      const TVector4 &a_rcCenter2, const TVector4 &a_rcHalfExtents2, TFLOAT &a_rfDistance,
                      TFLOAT a_fMinExit, TVector4 *a_pOutNormal) __asm__("fn_7F291528");

// TTRUE if a_rcPoint is inside the triangle (by its barycentric
// coordinates).
TBOOL IsPointInTriangle(const TVector4 &a_rcVertex1, const TVector4 &a_rcVertex2, const TVector4 &a_rcVertex3,
                        const TVector4 &a_rcPoint);

// The sphere against the line through a_rcLineStart and a_rcLineEnd:
// TTRUE if they meet, with the number of hits and where (as parts of the
// line).
TBOOL SphereVsLine(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcLineStart,
                   const TVector4 &a_rcLineEnd, TINT *a_pNumHits, TFLOAT *a_pNearIntersection,
                   TFLOAT *a_pFarIntersection) __asm__("fn_7F291AC4");

// The squared distance from a_rcPoint to the line through a_rcLineStart
// and a_rcLineEnd; a_rClosestPoint gets the closest point of the line.
TFLOAT DistancePointToLineSq(const TVector4 &a_rcPoint, const TVector4 &a_rcLineStart, const TVector4 &a_rcLineEnd,
                             TVector4 &a_rClosestPoint) __asm__("fn_7F291C90");

// The sphere at a_rcCenter moving along a_rcDirection against the triangle
// (on a_rcPlane): non-zero if it hits it before a_rfDistance (then the
// distance and the normal); 1 for the face, plus 2 per vertex and 16 per
// edge hit.
TINT SweptSphereVsTriangle(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                           const TVector3 *const *a_ppVertices, TFLOAT &a_rfDistance, const TPlane &a_rcPlane,
                           TVector4 &a_rNormal) __asm__("fn_7F291E64");
TINT SweptSphereVsTriangle(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                           const TVector4 *const *a_ppVertices, TFLOAT &a_rfDistance, const TPlane &a_rcPlane,
                           TVector4 &a_rNormal) __asm__("fn_7F291F40");

// The segment from a_rcStart to a_rcEnd (a_fLength long) moving along
// a_rcDirection against the triangle (a_ppEdgeDirs are its edges'
// directions, from GetSweptSegmentTriangleEdgeDirs): TTRUE if it hits it
// before a_rfDistance (then the distance).
TBOOL SweptSegmentVsTriangle(const TVector4 &a_rcStart, const TVector4 &a_rcEnd, TFLOAT a_fLength,
                             const TVector4 &a_rcDirection, const TVector3 *const *a_ppVertices,
                             const TVector3 *const *a_ppEdgeDirs, TFLOAT &a_rfDistance) __asm__("fn_7F290F14");

// The box a_rcCenter +- a_rcHalfExtents moving along a_rcDirection against
// the triangle: TTRUE if it hits it before a_rfDistance (then the
// distance). a_pOutNormal (when given) gets the triangle's vertex that hit
// the box.
TBOOL SweptAABBVsTriangle(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfExtents, const TVector4 &a_rcDirection,
                          const TVector3 *const *a_ppVertices, TFLOAT &a_rfDistance, TVector4 *a_pOutNormal)
    __asm__("fn_7F2905D0");

} // namespace TMath

#endif
