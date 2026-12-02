// Unit 0x7F067CF8-0x7F06D3C0: the collision list and filter (TUnk7F067DE0,
// TUnk7F068444), the callback bases of the searches (TUnk7F1808E0Base), the
// property-list readers (TUnk7F069E78) and the world that loads a level
// (TUnk7F06A114, the object in lbl_80195918).
#include <new>
#include "game/AAINetwork.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "game/ASkinShader.h"
#include "game/ANTEntityManager.h"
#include "game/ASSeqController.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C50.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D30.h"
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ATerrainInterface.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F06A114.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk7F069A64.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/TUnk801958E8.h"
#include "toshi/TMath.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPlane.h"
#include "toshi/TPString8Static.h"
#include "toshi/TSkeleton.h"
#include "toshi/TStringManager.h"

// The mesh a_i of the list's set, with the offset first in the address
// as the original has it.
#define MESH(a_i) (*(TUnk7F06741C **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))

// The property names of the camera and region file (levelnfo.trb).
static TPString8Static s_strCameraControlPoints("cameracontrolpoints");
static TPString8Static s_strCameraCount("cameracount");
static TPString8Static s_strCameras("cameras");
static TPString8Static s_strCamera("camera");
static TPString8Static s_strRegionCount("regioncount");
static TPString8Static s_strRegions("regions");
static TPString8Static s_strRegion("region");
static TPString8Static s_strEye("eye");
static TPString8Static s_strTarget("target");
static TPString8Static s_strFov("fov");
static TPString8Static s_strId("id");
static TPString8Static s_strType("type");
static TPString8Static s_strCenter("center");
static TPString8Static s_strAxis0("axis0");
static TPString8Static s_strAxis1("axis1");
static TPString8Static s_strAxis2("axis2");
static TPString8Static s_strExtent0("extent0");
static TPString8Static s_strExtent1("extent1");
static TPString8Static s_strExtent2("extent2");
static TPString8Static s_strMulticam("multicam");

extern const TFLOAT lbl_8004FE64[];
extern const TFLOAT lbl_8004FE68[];
extern const TFLOAT lbl_8004FE6C[];
extern const TFLOAT lbl_8004FFA0[];
extern const TFLOAT lbl_80050094[];
extern const TFLOAT lbl_80050090[];
extern const TFLOAT lbl_801984F0;
extern const TFLOAT lbl_80050088[];
extern const TFLOAT lbl_8005008C[];
extern const TFLOAT lbl_80050420[];
void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);

// The three vertices of the triangle a hit record names: the list's mesh
// at word 1 and the triangle at word 2 (fn_7F067CF8).
void Unk7F067CF8(const TUnk7F0649Hit *a_pHit, void **a_ppVertices) __asm__("fn_7F067CF8");
void Unk7F067CF8(const TUnk7F0649Hit *a_pHit, void **a_ppVertices)
{
    ((TUnk7F067DE0 *)a_pHit->m_iUnk0)->Unk7F067E30(a_pHit->m_iUnk4)->Unk7F2A4F5C(a_pHit->m_iUnk8, a_ppVertices);
}

// The normal of the triangle a hit names, in world space.
TVector4 Unk7F067D3C(void *a_pHit)
{
    const TUnk7F0649Hit *pHit = (const TUnk7F0649Hit *)a_pHit;
    TVector3 *apVertices[3];
    Unk7F067CF8(pHit, (void **)apVertices);
    TVector4 vNormal;
    TMath::TriangleUnscaledNormalCounterClockwise(vNormal, apVertices);
    vNormal.Normalise();
    TMatrix44 oMatrix;
    TINT iBone = ((TUnk7F067DE0 *)pHit->m_iUnk0)->Unk7F067E30(pHit->m_iUnk4)->m_iBoneID;
    ((TUnk7F067DE0 *)pHit->m_iUnk0)->Unk7F068230(iBone, &oMatrix);
    TMatrix44::RotateVector(vNormal, oMatrix, vNormal);
    return vNormal;
}

TUnk7F067DE0::TUnk7F067DE0()
    : m_pSet(TNULL), m_pEntity(TNULL)
{
}

void TUnk7F067DE0::Unk7F067DFC(TINT a_iMode)
{
    if (a_iMode & 1)
        TFree(this);
}

void TUnk7F067DE0::Unk7F067E24(TUnk7F067434 *a_pSet, TUnk7F0674F8 *a_pEntity)
{
    m_pSet = a_pSet;
    m_pEntity = a_pEntity;
}

TModelCollisionData *TUnk7F067DE0::Unk7F067E30(TINT a_iIndex)
{
    TUnk7F06741C *pMesh = *(TUnk7F06741C **)(a_iIndex * 4 + (TUINT)m_pSet->GetMeshes());
    return pMesh->Unk7F06741C();
}

TBOOL TUnk7F067DE0::Unk7F067E60(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TINT iFirst = m_pSet->m_iFirstMesh8C;
    TBOOL bResult = TFALSE;
    TINT iEnd = m_pSet->Unk7F00FCC8();
    for (TINT i = iFirst; i < iEnd; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F0650D0(this, a_i1, a_i2, a_i3, a_i4, a_i5) != 0);
    return bResult;
}

TBOOL TUnk7F067DE0::Unk7F067F1C(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++) {
        if (MESH(i)->Unk7F065414(this, a_i1, a_i2, a_i3, a_i4))
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk7F067DE0::Unk7F067FB4(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F065644(this, a_i1, a_i2, a_i3, a_i4, a_i5) != 0);
    return bResult;
}

TBOOL TUnk7F067DE0::Unk7F068068(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TINT a_i6, TINT a_i7, TINT a_i8)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F066200(this, a_i1, a_i2, a_i3, a_i4, a_i5, a_f1, a_i6, a_i7, a_i8) != 0);
    return bResult;
}

TBOOL TUnk7F067DE0::Unk7F068144(TINT a_i1, TFLOAT a_f1, TINT a_i2, TINT a_i3, TINT a_i4, TFLOAT a_f2, TINT a_i5, TINT a_i6, TINT a_i7)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++) {
        bResult = (bResult != 0) | (MESH(i)->Unk7F066A50(this, a_i1, a_f1, a_i2, a_i3, a_i4, a_f2, a_i5, a_i6, a_i7) != 0);
        if (bResult)
            break;
    }
    return bResult;
}

void TUnk7F067DE0::Unk7F068230(TINT a_iBone, TMatrix44 *a_pOut)
{
    if (a_iBone == -1) {
        m_pEntity->m_oTransform.GetLocalMatrixImp(*a_pOut);
        return;
    }
    TMatrix44 oBone;
    ((TSkeletonInstance *)m_pEntity->m_pSkeleton04->m_pUnk04)->GetBoneTransformCurrent(a_iBone, oBone);
    m_pEntity->m_oTransform.GetLocalMatrixImp(*a_pOut);
    TMatrix44 oLocal = *a_pOut;
    TMatrix44 &rOut = *a_pOut;
    rOut.Multiply(oLocal, oBone);
}

TBOOL TUnk7F067DE0::Unk7F068318(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F065F5C(this, a_i1, a_i2, a_i3, a_i4) != 0);
    return bResult;
}

void TUnk7F067DE0::Unk7F0683C4(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        MESH(i)->Unk7F065CCC(this, a_i1, a_i2, a_i3, a_i4);
}

TUnk7F068444::TUnk7F068444(TObject *a_pOwner, TINT a_iUnk)
{
    m_vUnk10 = TVector4::VEC_ZERO;
    m_vUnk20 = TVector4::VEC_ZERO;
    m_iUnk38 = a_iUnk;
    m_pUnk34 = a_pOwner;
    m_pList = TNULL;
    if (a_pOwner->IsA(&ATerrainSection::ms_oClass) || m_pUnk34->IsA(&ACameraCollisionEdge::ms_oClass)) {
        m_iUnk3C = 0;
    } else if (m_pUnk34->IsA(&ANTCharEntity::ms_oClass)) {
        m_iUnk3C = 2;
    } else {
        TBOOL bWorld = m_pUnk34->IsA(&ANTWorldEntity::ms_oClass);
        if (bWorld)
            m_iUnk3C = 1;
        else
            m_iUnk3C = bWorld;
    }
}

TUnk7F068444::~TUnk7F068444() {}

// The box swept against the world: a plain box test, or the list's meshes
// when the entity has a list. The argument names are those of the header
// (APickup2's call); the box test reads the 2nd as the half size and the 5th
// as the normal output.
TINT TUnk7F068444::Unk7F068608(const TVector4 &a_rEnd, void *a_pUnk, const TVector4 &a_rDirection,
                               const TFLOAT *a_pDistance, const TVector4 &a_rVelocity, TFLOAT a_fUnk,
                               TVector4 *a_pOut, TINT a_iUnk, TINT a_iStack)
{
    TINT iResult;
    if (m_pList == TNULL) {
        iResult = TMath::SweptAABBVsAABB(a_rEnd, *(const TVector4 *)a_pUnk, a_rDirection, m_vUnk10, m_vUnk20,
                                         *(TFLOAT *)a_pDistance, lbl_8004FE64[0], (TVector4 *)&a_rVelocity);
    } else {
        iResult = m_pList->Unk7F068068((TINT)&a_rEnd, (TINT)a_pUnk, (TINT)&a_rDirection, (TINT)a_pDistance,
                                       (TINT)&a_rVelocity, a_fUnk, (TINT)a_pOut, a_iUnk, a_iStack);
    }
    return iResult;
}

TBOOL TUnk7F068444::Unk7F068684(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT &a_rDistance, TINT a_iUnk)
{
    TBOOL bResult;
    if (m_pList == TNULL)
        bResult = TMath::RayVsAABB(a_rOrigin, a_rDirection, m_vUnk10, m_vUnk20, a_rDistance);
    else
        bResult = m_pList->Unk7F067F1C((TINT)&a_rOrigin, (TINT)&a_rDirection, (TINT)&a_rDistance, a_iUnk);
    return bResult;
}

TUnk7F0649Hit *TUnk7F063540Hits::Unk7F069710()
{
    return &m_aHits[m_iCount - 1];
}

TBOOL TUnk7F068444::Unk7F0686D8(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT &a_rDistance,
                                void *a_pHits, TINT a_iUnk)
{
    TBOOL bResult;
    if (m_pList != TNULL) {
        bResult = m_pList->Unk7F067E60((TINT)&a_rOrigin, (TINT)&a_rDirection, (TINT)&a_rDistance, (TINT)a_pHits, a_iUnk);
        if (bResult && (TUINT)(m_iUnk3C - 1) <= 1)
            ((TUnk7F063540Hits *)a_pHits)->Unk7F069710()->m_iUnk10 = (TINT)(ANTWorldEntity *)m_pUnk34;
    } else {
        bResult = TMath::RayVsAABB(a_rOrigin, a_rDirection, m_vUnk10, m_vUnk20, a_rDistance);
        if (bResult && (TUINT)(m_iUnk3C - 1) <= 1)
            ((TUnk7F063540Hits *)a_pHits)->Unk7F00FCAC()->m_iUnk10 = (TINT)(ANTWorldEntity *)m_pUnk34;
    }
    return bResult;
}

// The swept box against the six faces' quads of this box (the big search).
TBOOL Unk7F06878C(const TVector4 &a_rCenter, const TVector4 &a_rHalf, TFLOAT *a_pDistance, TVector4 *a_pOut,
                  const TVector4 &a_rBoxCenter, const TVector4 &a_rBoxHalf, TFLOAT a_fUnk) __asm__("fn_7F06878C");

TBOOL TUnk7F068444::Unk7F069444(const TVector4 &a_rCenter, const TVector4 &a_rHalf, TFLOAT *a_pDistance,
                                TVector4 *a_pOut, TINT a_iUnk5, TINT a_iUnk6, TINT a_iUnk7, TFLOAT a_fUnk1,
                                TFLOAT a_fUnk2)
{
    TBOOL bResult;
    if (m_pList == TNULL) {
        TVector4 vHalf = m_vUnk20;
        bResult = Unk7F06878C(a_rCenter, a_rHalf, a_pDistance, a_pOut, m_vUnk10, vHalf, a_fUnk1);
    } else
        bResult = m_pList->Unk7F068144((TINT)&a_rCenter, a_fUnk1, (TINT)&a_rHalf, (TINT)a_pDistance,
                                       (TINT)a_pOut, a_fUnk2, a_iUnk5, a_iUnk7, a_iUnk6);
    return bResult;
}

TBOOL TUnk7F068444::Unk7F0694D4(const TVector4 &a_rSphere, const TVector4 &a_rCenter, const TVector4 &a_rHalf)
{
    TVector4 vDelta = a_rSphere - a_rCenter;
    TFLOAT fX = __builtin_fabsf(vDelta.x);
    TFLOAT fY = __builtin_fabsf(vDelta.y);
    TFLOAT fZ = __builtin_fabsf(vDelta.z);
    TFLOAT fDX = fX - a_rHalf.x;
    TFLOAT fDY = fY - a_rHalf.y;
    TFLOAT fDZ = fZ - a_rHalf.z;
    TFLOAT fRadius = a_rSphere.w;
    if (!(fX > a_rHalf.x)) {
        if (!(fY > a_rHalf.y)) {
            if (!(fZ > a_rHalf.z))
                return TTRUE;
            return fDZ <= fRadius;
        } else {
            if (!(fZ > a_rHalf.z))
                return fDY <= fRadius;
            return fDY * fDY + fDZ * fDZ <= fRadius * fRadius;
        }
    } else {
        if (!(fY > a_rHalf.y)) {
            if (!(fZ > a_rHalf.z))
                return fDX <= fRadius;
            return fDX * fDX + fDZ * fDZ <= fRadius * fRadius;
        } else {
            if (fZ <= a_rHalf.z)
                return fDX * fDX + fDY * fDY <= fRadius * fRadius;
            return fDX * fDX + fDY * fDY + fDZ * fDZ <= fRadius * fRadius;
        }
    }
}

TBOOL TUnk7F068444::Unk7F069604(const TVector4 &a_rSphere, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TBOOL bResult;
    if (m_pList == TNULL)
        bResult = Unk7F0694D4(a_rSphere, m_vUnk10, m_vUnk20);
    else
        bResult = m_pList->Unk7F067FB4((TINT)&a_rSphere, a_i2, a_i3, a_i4, a_i5);
    return bResult;
}

// The record the box test adds to a hit list: a box centre and half size at
// 0x10 and 0x20.
struct TUnk7F0627ACRecord {
    TUINT8 m_aUnk00[0x10];
    TVector4 m_avBox[2]; // the centre, then the half size
};
TUnk7F0627ACRecord *Unk7F0627AC(void *a_pHits, TINT a_iUnk) __asm__("fn_7F0627AC");

void TUnk7F068444::Unk7F069648(const TVector4 &a_rCenter, const TVector4 &a_rHalf, void *a_pHits, TINT a_iUnk)
{
    if (m_pList != TNULL) {
        m_pList->Unk7F0683C4((TINT)&a_rCenter, (TINT)&a_rHalf, (TINT)a_pHits, a_iUnk);
        return;
    }
    if (TMath::AABBVsAABB(a_rCenter, a_rHalf, m_vUnk10, m_vUnk20, TNULL)) {
        TUnk7F0627ACRecord *pRecord = Unk7F0627AC(a_pHits, 1);
        TVector4 *pCenter = &pRecord->m_avBox[0];
        *pCenter = m_vUnk10;
        TVector4 *pHalf = pCenter + 1;
        *pHalf = m_vUnk20;
    }
}

ANTWorldEntity *Unk7F069704(void *a_pResult)
{
    TObject &rObject = *((TUnk7F068444 *)a_pResult)->m_pUnk34;
    return &static_cast<ANTWorldEntity &>(rObject);
}

// The search callbacks. The base's trivial slots are defined here; the
// 8-byte filter below keeps the team to accept (vtable lbl_8004FEF0), and the
// ground search (vtable lbl_8004FF50) is TUnk8004FF50 in the header.
TINT TUnk7F1808E0Base::Unk1() { return 0; }
TINT TUnk7F1808E0Base::Unk2() { return 0; }
TINT TUnk7F1808E0Base::Unk3() { return 0; }
TBOOL TUnk7F1808E0Base::Unk4(const TVector4 &) { return TFALSE; }
void TUnk7F1808E0Base::Unk6() {}

// Accepts the collision objects of the characters of one team (fn_7F069724
// builds it, fn_7F069904 deletes it).
class TUnk7F069724Filter : public TUnk7F1808E0Base {
public:
    TUnk7F069724Filter() __asm__("fn_7F069724");
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit) __asm__("fn_7F06984C");
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity) __asm__("fn_7F069740");
    virtual ~TUnk7F069724Filter();

    void *m_pTeam; // 0x4
};

TUnk7F069724Filter::TUnk7F069724Filter()
{
    m_pTeam = TNULL;
}

TUnk7F069724Filter::~TUnk7F069724Filter() {}

static inline void *GetCharTeam(TObject &a_rObject)
{
    return static_cast<ANTCharEntity &>(a_rObject).Unk7F0803B8();
}

TBOOL TUnk7F069724Filter::Unk5(TUnk7F068444 *a_pHit)
{
    TBOOL bResult;
    TObject *pObject;
    if (a_pHit == TNULL || (pObject = a_pHit->m_pUnk34, !pObject->IsA(&ANTCharEntity::ms_oClass)) ||
        GetCharTeam(*pObject) != m_pTeam)
        bResult = TFALSE;
    else
        bResult = TTRUE;
    return bResult;
}

// Takes the collision object (TUnk7F068444) where the base's declaration has
// the entity: it reads the owner at 0x34.
TBOOL TUnk7F069724Filter::Unk7(ANTWorldEntity *a_pEntity)
{
    TObject &rObject = *((TUnk7F068444 *)a_pEntity)->m_pUnk34;
    if (rObject.IsA(&ANTWorldEntity::ms_oClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (!rEntity.Unk7F084614() || rObject.IsA(&APropPlatform::ms_oClass))
            return TTRUE;
        if (rObject.IsA(&ANTCharEntity::ms_oClass) && rEntity.Unk7F084688())
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk8004FF50::Unk4(const TVector4 &a_rcNormal)
{
    return a_rcNormal.Unk7F299154(TVector4::VEC_NEGY) >= lbl_8004FFA0[0];
}
TBOOL TUnk8004FF50::Unk5(TUnk7F068444 *) { return TFALSE; }
TBOOL TUnk8004FF50::Unk7(ANTWorldEntity *) { return TFALSE; }

class TUnk8004FF50Deleter : public TUnk8004FF50 {
public:
    virtual ~TUnk8004FF50Deleter();
};
TUnk8004FF50Deleter::~TUnk8004FF50Deleter() {}

// The property list's entries: 0x14 bytes each, the name and its length at
// the start, the type at 8 and the value at 0x10 (a byte at 0x13).
struct TUnk7F069E78Entry {
    const TCHAR *m_szName; // 0x0: TNULL for an empty entry
    TINT m_iLength;        // 0x4
    TINT m_iType;          // 0x8
    TINT m_iUnk0C;         // 0xC
    union {
        TINT m_iValue;
        TFLOAT m_fValue;
        const TCHAR *m_szValue;
        const TVector4 *m_pVector;
        TUnk7F069A64List *m_pList;
        TUINT8 m_ucValue13[4]; // the byte at 0x13 is the last
    };
};

// Entry a_i of the list, with the offset first in the address as the
// original has it.
#define ENTRY(a_i) (*(TUnk7F069E78Entry *)((a_i) * sizeof(TUnk7F069E78Entry) + (TUINT)m_pUnk8))

// Each reader below searches the list for the property with the name (the
// same length and the same letters, ignoring the case) and reads its value.
#define MATCHES(a_i) \
    (ENTRY(a_i).m_szName != TNULL && iLength == ENTRY(a_i).m_iLength && \
     TStringManager::String8CompareNoCase(ENTRY(a_i).m_szName, a_pName, iLength) == 0)

TUnk7F0699C0 *TUnk7F069E78::Unk7F0699C0(const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i))
            return (TUnk7F0699C0 *)&((TUnk7F069E78Entry *)m_pUnk8)[i];
    }
    return TNULL;
}

TUnk7F069A64List *TUnk7F069E78::Unk7F069A64() const
{
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (ENTRY(i).m_iType == 8)
            return ENTRY(i).m_pList;
    }
    return TNULL;
}

TBOOL TUnk7F069E78::Unk7F069AA8(TINT &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_iValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

// Reads the byte at 0x13 of the entry. The callers pass a TBOOL; only its
// low byte is written.
TBOOL TUnk7F069E78::Unk7F069B5C(TBOOL &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            *(TUINT8 *)&a_rValue = ENTRY(i).m_ucValue13[3];
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk7F069E78::Unk7F069C10(TFLOAT &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_fValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk7F069E78::Unk7F069CC4(TBOOL &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_iValue != 0;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk7F069E78::Unk7F069D88(TVector4 &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = *ENTRY(i).m_pVector;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk7F069E78::Unk7F069E58(TINT &a_rValue, const char *a_pName) const
{
    return Unk7F069AA8(a_rValue, a_pName);
}

TBOOL TUnk7F069E78::Unk7F069E78(TFLOAT &a_rValue, const char *a_pName) const
{
    return Unk7F069C10(a_rValue, a_pName);
}

TBOOL TUnk7F069E78::Unk7F069E98(TINT &a_rValue, const char *a_pName) const
{
    return Unk7F069CC4((TBOOL &)a_rValue, a_pName);
}

TBOOL TUnk7F069E78::Unk7F069EB8(TVector4 &a_rValue, const char *a_pName) const
{
    return Unk7F069D88(a_rValue, a_pName);
}

TBOOL TUnk7F069E78::Unk7F069ED8(const char *&a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_szValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk7F069E78::Unk7F06A0F4(const char *&a_rValue, const char *a_pName) const
{
    return Unk7F069ED8(a_rValue, a_pName);
}

TBOOL TUnk7F069E78::Unk7F069F8C(TPString8 &a_rString, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rString = TPString8::Create(TUnk80196050::GetTPString8Pool(), ENTRY(i).m_szValue, TNULL);
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk7F069E78::Unk7F06A0D4(TPString8 &a_rValue, const TCHAR *a_pName) const
{
    return Unk7F069F8C(a_rValue, a_pName);
}

void TUnk7F06A114Neighbours::Add(const TINT &a_rIndex)
{
    m_aIndices[m_iCount] = a_rIndex;
    m_iCount++;
}

TBOOL TUnk7F06A114Region::Unk7F06BDA4(const TVector4 &a_rPoint) const
{
    TVector4 vDelta = a_rPoint - m_vCenter;
    TINT i = 0;
    TVector4 *pDelta = &vDelta;
    for (; i <= 2; i++) {
        if (!(__builtin_fabsf(pDelta->Unk7F299154(m_avAxes[i])) <= m_afExtents[i]))
            return TFALSE;
    }
    return TTRUE;
}

TUINT TUnk7F06A114::Unk7F06BE74(const TVector4 &a_rPoint)
{
    TUINT i = 0;
    for (; i < m_uiNumRegions; i++) {
        if (m_pRegions[i].m_iCamera != -1 && m_pRegions[i].Unk7F06BDA4(a_rPoint) == TTRUE)
            return i;
    }
    return -1;
}

void TUnk7F06A114::Unk7F06BEF8()
{
    for (TUINT i = 0; i < m_uiNumRegions; i++) {
        for (TUINT j = 0; j < m_uiNumRegions; j++) {
            if (i != j && m_pRegions[i].Unk7F06B7FC(m_pRegions[j])) {
                TINT iIndex = j;
                m_pRegions[i].m_oNeighbours.Add(iIndex);
            }
        }
    }
}

TUnk7F06A114Lists::~TUnk7F06A114Lists() {}

TUnk7F06A114Phase *TUnk7F06A114::Unk7F06CDA0(TINT a_iIndex)
{
    return &m_aPhases[a_iIndex];
}

TUnk7F06A114CameraBase *TUnk7F06A114::Unk7F06CDB0(TINT a_iIndex, TINT a_iMode)
{
    if (a_iMode == 1 && m_pCameras[a_iIndex].m_pChild != TNULL)
        return m_pCameras[a_iIndex].m_pChild;
    return &m_pCameras[a_iIndex];
}

TUnk7F06A114Camera::~TUnk7F06A114Camera()
{
    delete m_pChild;
    m_pChild = TNULL;
}

// The per-frame update of the world's systems.
void Unk7F06ADE0(TFLOAT a_fDeltaTime) __asm__("fn_7F06ADE0");
void Unk7F06ADE0(TFLOAT a_fDeltaTime)
{
    TUnk80195C50 *pUnk80195C50 = TUnk80195C50::ms_pSingleton;
    pUnk80195C50->Unk7F1AC0D4(TUnk7F01FCE8::ms_pSingleton->GetUnk4());
    AAINetwork::ms_pSingleton->Unk7F1AFBB8(a_fDeltaTime);
    ANTEntityManager::ms_pSingleton->Unk7F0809E4(a_fDeltaTime);
    TUnk80195D14::ms_pSingleton->Unk7F1C63F8(a_fDeltaTime);
    TUnk80195C20::ms_pSingleton->Unk7F16D41C(a_fDeltaTime);
    TUnk80195AE0::ms_pSingleton->Unk7F0C4028(a_fDeltaTime);
    TUnk80195D30::ms_pSingleton->Unk7F1D8C40(a_fDeltaTime);
    ASSeqController::ms_pSingleton->Unk7F23A4AC(a_fDeltaTime);
}

void TUnk7F06A114::Unk7F06AE7C(const TUnk7F06A114Params *a_pParams, T2DynamicVector<TString8> *a_pNames)
{
    if (m_pTerrain != TNULL) {
        m_pTerrain->DestroyResource();
        m_pTerrain = TNULL;
    }
    TRenderInterface::GetSingleton()->FlushDyingResources();
    TUnk7F04616C oNames;
    oNames.m_apszNames00 = (const TCHAR **)a_pParams->m_iUnk14;
    oNames.m_iNumNames04 = a_pParams->m_iUnk18;
    oNames.m_pNameVector08 = a_pNames;
    TResource &rResource = *TRenderInterface::GetSingleton()->CreateResource(&ATerrainInterface::ms_oClass, TNULL, TNULL);
    m_pTerrain = &static_cast<ATerrainInterface &>(rResource);
    m_pTerrain->Unk7F046124(&oNames);
}

// The loading steps' times (the table at 0xD8 holds a time and the memory
// used for each step).
#define PRINT_STEP(a_i, a_szName) \
    TDebug_FinalPrintf("\t[%s] - time: %.2f, used mem: %d kbytes\n", a_szName, m_aSteps[a_i].m_fTime, \
                       m_aSteps[a_i].m_uiMem >> 10)

void TUnk7F06A114::Unk7F06C644()
{
    PRINT_STEP(0, "LOADINGSTATE_Collision");
    PRINT_STEP(1, "LOADINGSTATE_NTARead1a");
    PRINT_STEP(2, "LOADINGSTATE_NTARead1b");
    PRINT_STEP(3, "LOADINGSTATE_NTARead1c");
    PRINT_STEP(4, "LOADINGSTATE_NTARead1d");
    PRINT_STEP(5, "LOADINGSTATE_NTARead1e");
    PRINT_STEP(6, "LOADINGSTATE_NTARead1f");
    PRINT_STEP(7, "LOADINGSTATE_NTARead1g");
    PRINT_STEP(8, "LOADINGSTATE_NTARead1h");
    PRINT_STEP(9, "LOADINGSTATE_NTARead1i");
    PRINT_STEP(10, "LOADINGSTATE_NTARead2");
    PRINT_STEP(11, "LOADINGSTATE_NTARead3a");
    PRINT_STEP(12, "LOADINGSTATE_NTARead3b");
    PRINT_STEP(13, "LOADINGSTATE_NTARead3c");
    PRINT_STEP(14, "LOADINGSTATE_NTARead3d");
    PRINT_STEP(15, "LOADINGSTATE_NTARead3e");
    PRINT_STEP(16, "LOADINGSTATE_NTARead3f");
    PRINT_STEP(17, "LOADINGSTATE_NTARead3g");
    PRINT_STEP(18, "LOADINGSTATE_NTARead3h");
    PRINT_STEP(19, "LOADINGSTATE_NTARead3i");
    PRINT_STEP(20, "LOADINGSTATE_LoadPhaseMats");
    PRINT_STEP(21, "LOADINGSTATE_LoadWorld");
    PRINT_STEP(22, "LOADINGSTATE_LoadCameras");
    PRINT_STEP(23, "LOADINGSTATE_Particles");
    PRINT_STEP(24, "LOADINGSTATE_CommonSound");
    PRINT_STEP(25, "LOADINGSTATE_LevelSound");
    PRINT_STEP(26, "LOADINGSTATE_EntityManager");
    PRINT_STEP(31, "LOADINGSTATE_SS");
    PRINT_STEP(27, "LOADINGSTATE_PathFinding");
    PRINT_STEP(28, "LOADINGSTATE_Projectile");
    PRINT_STEP(29, "LOADINGSTATE_EnemyFactory");
    PRINT_STEP(30, "LOADINGSTATE_CreateEntities");
    PRINT_STEP(32, "LOADINGSTATE_Misc");
    TFLOAT fTotal = lbl_80050420[0];
    for (TINT i = 0; i < 33; i++)
        fTotal += m_aSteps[i].m_fTime;
    TDebug_FinalPrintf("\tTotal time: %.2f\n", fTotal);
    PrintMemInfo("IG", TNULL);
}

void TUnk7F06A114::Unk7F06CC6C()
{
    for (TINT i = 0; i < 2; i++) {
        TMaterial *pMaterialA = m_aPhases[i].m_pMaterialA;
        if (pMaterialA != TNULL) {
            pMaterialA->OnDestroy();
            delete pMaterialA;
            m_aPhases[i].m_pMaterialA = TNULL;
        }
        TMaterial *pMaterialB = m_aPhases[i].m_pMaterialB;
        if (pMaterialB != TNULL) {
            pMaterialB->OnDestroy();
            delete pMaterialB;
            m_aPhases[i].m_pMaterialB = TNULL;
        }
        TUnk7F05A510 *pTexture08 = m_aPhases[i].m_pTexture08;
        if (pTexture08 != TNULL)
            pTexture08->m_iUnk18--;
        TUnk7F05A510 *pTexture0C = m_aPhases[i].m_pTexture0C;
        if (pTexture0C != TNULL)
            pTexture0C->m_iUnk18--;
        TUnk7F05A510 *pTexture10 = m_aPhases[i].m_pTexture10;
        if (pTexture10 != TNULL)
            pTexture10->m_iUnk18--;
        m_aPhases[i].m_pTexture08 = TNULL;
        m_aPhases[i].m_pTexture0C = TNULL;
        m_aPhases[i].m_pTexture10 = TNULL;
    }
}

void TUnk7F06A114::Unk7F06B158(const PProperties *a_pCameras)
{
    TDList<PProperty>::Iterator it = a_pCameras->m_llProperties.IteratorBegin();
    TDList<PProperty>::Iterator itEnd = (PProperty *)a_pCameras->m_llProperties.End();
    TINT iOffset = 0;
    for (; it != itEnd; ++it) {
        const PProperties *pProperties = it->GetValue().GetProperties();
        TVector4 vTarget;
        TVector4 vEye;
        TFLOAT fFov;
        TPString8 strType;
        TINT iId;
        pProperties->GetOptionalPropertyValue(vTarget, s_strTarget.m_oString);
        pProperties->GetOptionalPropertyValue(vEye, s_strEye.m_oString);
        pProperties->GetOptionalPropertyValue(fFov, s_strFov.m_oString);
        pProperties->GetOptionalPropertyValue(strType, s_strType.m_oString);
        pProperties->GetOptionalPropertyValue(iId, s_strRegion.m_oString);
        TUnk7F06A114Camera *pCamera = (TUnk7F06A114Camera *)((TUINT8 *)m_pCameras + iOffset);
        pCamera->m_vTarget.Set(vTarget.x, vTarget.y, vTarget.z, lbl_80050088[0]);
        pCamera->m_vEye.Set(vEye.x, vEye.y, vEye.z, lbl_80050088[0]);
        pCamera->m_fFov = fFov * lbl_8005008C[0];
        pCamera->m_iId = iId;
        if (TStringManager::String8CompareNoCase(strType.GetString(), "fixed", -1) != 0) {
            if (TStringManager::String8CompareNoCase(strType.GetString(), "freeni", -1) == 0)
                pCamera->m_iType = 4;
            else if (TStringManager::String8CompareNoCase(strType.GetString(), "free", -1) == 0)
                pCamera->m_iType = 2;
            else if (TStringManager::String8CompareNoCase(strType.GetString(), "staticni", -1) == 0)
                pCamera->m_iType = 3;
            else {
                TINT iCompare = TStringManager::String8CompareNoCase(strType.GetString(), "static", -1);
                if (iCompare == 0)
                    pCamera->m_iType = 0;
                else if (TStringManager::String8CompareNoCase(strType.GetString(), "ni", -1) == 0)
                    pCamera->m_iType = 5;
                else
                    pCamera->m_iType = 1;
            }
        } else {
            pCamera->m_iType = 1;
        }
        if (pProperties->GetProperty(s_strMulticam.m_oString) != TNULL) {
            TUnk7F06A114CameraBase *pChild = new TUnk7F06A114CameraBase();
            const PProperties *pChildProperties = pProperties->GetProperty(s_strMulticam.m_oString)->GetProperties();
            pChildProperties->GetOptionalPropertyValue(*(TQuaternion *)&pChild->m_vTarget, s_strTarget.m_oString);
            pChildProperties->GetOptionalPropertyValue(*(TQuaternion *)&pChild->m_vEye, s_strEye.m_oString);
            pChildProperties->GetOptionalPropertyValue(fFov, s_strFov.m_oString);
            pChildProperties->GetOptionalPropertyValue(pChild->m_iType, s_strType.m_oString);
            pChild->m_fFov = fFov * lbl_8005008C[0];
            pChild->m_iId = iId;
            ((TUnk7F06A114Camera *)((TUINT8 *)m_pCameras + iOffset))->m_pChild = pChild;
        }
        iOffset += 0x40;
    }
}

// The ptr list's size, which the world's destructor loops over (fn_7F06CDE4).
template TINT T2DynamicVector<TUnk7F05A510 *>::Size() const;

// The separating-axis test of two oriented boxes: the three axes of each
// box, then the nine cross products of one axis of each. A pair of axes
// that is nearly parallel makes the cross products useless, so the test
// stops after the six face axes (the boxes then overlap).
TBOOL TUnk7F06A114Region::Unk7F06B7FC(const TUnk7F06A114Region &a_rOther) const
{
    const TUnk7F06A114Region *pA = this;
    const TUnk7F06A114Region *pB = &a_rOther;
    TFLOAT afR[3][3];
    TFLOAT afAbsR[3][3];
    TFLOAT afT[3];
    TVector4 vDelta = pA->m_vCenter - pB->m_vCenter;
    TBOOL bParallel = TFALSE;
    TFLOAT fLimit = lbl_80050094[0] - lbl_801984F0;
    TINT i;
    const TVector4 *pAxis;
    for (i = 0, pAxis = pB->m_avAxes; pAxis <= &pB->m_avAxes[2]; pAxis++, i++) {
        afR[0][i] = pA->m_avAxes[0].Unk7F299154(*pAxis);
        afAbsR[0][i] = __builtin_fabsf(afR[0][i]);
        if (!(afAbsR[0][i] <= fLimit))
            bParallel = TTRUE;
    }
    afT[0] = pA->m_avAxes[0].Unk7F299154(vDelta);
    if (__builtin_fabsf(afT[0]) > pA->m_afExtents[0] + (pB->m_afExtents[2] * afAbsR[0][2] + (pB->m_afExtents[0] * afAbsR[0][0] + pB->m_afExtents[1] * afAbsR[0][1])))
        return TFALSE;
    for (i = 0, pAxis = pB->m_avAxes; pAxis <= &pB->m_avAxes[2]; pAxis++, i++) {
        afR[1][i] = pA->m_avAxes[1].Unk7F299154(*pAxis);
        afAbsR[1][i] = __builtin_fabsf(afR[1][i]);
        if (!(afAbsR[1][i] <= fLimit))
            bParallel = TTRUE;
    }
    afT[1] = pA->m_avAxes[1].Unk7F299154(vDelta);
    if (__builtin_fabsf(afT[1]) > pA->m_afExtents[1] + (pB->m_afExtents[2] * afAbsR[1][2] + (pB->m_afExtents[0] * afAbsR[1][0] + pB->m_afExtents[1] * afAbsR[1][1])))
        return TFALSE;
    for (i = 0, pAxis = pB->m_avAxes; pAxis <= &pB->m_avAxes[2]; pAxis++, i++) {
        afR[2][i] = pA->m_avAxes[2].Unk7F299154(*pAxis);
        afAbsR[2][i] = __builtin_fabsf(afR[2][i]);
        if (!(afAbsR[2][i] <= fLimit))
            bParallel = TTRUE;
    }
    afT[2] = pA->m_avAxes[2].Unk7F299154(vDelta);
    if (__builtin_fabsf(afT[2]) > pA->m_afExtents[2] + (pB->m_afExtents[2] * afAbsR[2][2] + (pB->m_afExtents[0] * afAbsR[2][0] + pB->m_afExtents[1] * afAbsR[2][1])))
        return TFALSE;
    if (__builtin_fabsf(pB->m_avAxes[0].Unk7F299154(vDelta)) > (pA->m_afExtents[2] * afAbsR[2][0] + (pA->m_afExtents[0] * afAbsR[0][0] + pA->m_afExtents[1] * afAbsR[1][0]) + pB->m_afExtents[0]))
        return TFALSE;
    if (__builtin_fabsf(pB->m_avAxes[1].Unk7F299154(vDelta)) > (pA->m_afExtents[2] * afAbsR[2][1] + (pA->m_afExtents[0] * afAbsR[0][1] + pA->m_afExtents[1] * afAbsR[1][1]) + pB->m_afExtents[1]))
        return TFALSE;
    if (__builtin_fabsf(pB->m_avAxes[2].Unk7F299154(vDelta)) > (pA->m_afExtents[2] * afAbsR[2][2] + (pA->m_afExtents[0] * afAbsR[0][2] + pA->m_afExtents[1] * afAbsR[1][2]) + pB->m_afExtents[2]))
        return TFALSE;
    if (bParallel)
        return TTRUE;
    if (__builtin_fabsf(afT[2] * afR[1][0] - afT[1] * afR[2][0]) > (pA->m_afExtents[1] * afAbsR[2][0] + pA->m_afExtents[2] * afAbsR[1][0] + (pB->m_afExtents[1] * afAbsR[0][2] + pB->m_afExtents[2] * afAbsR[0][1])))
        return TFALSE;
    if (__builtin_fabsf(afT[2] * afR[1][1] - afT[1] * afR[2][1]) > (pA->m_afExtents[1] * afAbsR[2][1] + pA->m_afExtents[2] * afAbsR[1][1] + (pB->m_afExtents[0] * afAbsR[0][2] + pB->m_afExtents[2] * afAbsR[0][0])))
        return TFALSE;
    if (__builtin_fabsf(afT[2] * afR[1][2] - afT[1] * afR[2][2]) > (pA->m_afExtents[1] * afAbsR[2][2] + pA->m_afExtents[2] * afAbsR[1][2] + (pB->m_afExtents[0] * afAbsR[0][1] + pB->m_afExtents[1] * afAbsR[0][0])))
        return TFALSE;
    if (__builtin_fabsf(afT[0] * afR[2][0] - afT[2] * afR[0][0]) > (pA->m_afExtents[0] * afAbsR[2][0] + pA->m_afExtents[2] * afAbsR[0][0] + (pB->m_afExtents[1] * afAbsR[1][2] + pB->m_afExtents[2] * afAbsR[1][1])))
        return TFALSE;
    if (__builtin_fabsf(afT[0] * afR[2][1] - afT[2] * afR[0][1]) > (pA->m_afExtents[0] * afAbsR[2][1] + pA->m_afExtents[2] * afAbsR[0][1] + (pB->m_afExtents[0] * afAbsR[1][2] + pB->m_afExtents[2] * afAbsR[1][0])))
        return TFALSE;
    if (__builtin_fabsf(afT[0] * afR[2][2] - afT[2] * afR[0][2]) > (pA->m_afExtents[0] * afAbsR[2][2] + pA->m_afExtents[2] * afAbsR[0][2] + (pB->m_afExtents[0] * afAbsR[1][1] + pB->m_afExtents[1] * afAbsR[1][0])))
        return TFALSE;
    if (__builtin_fabsf(afT[1] * afR[0][0] - afT[0] * afR[1][0]) > (pA->m_afExtents[0] * afAbsR[1][0] + pA->m_afExtents[1] * afAbsR[0][0] + (pB->m_afExtents[1] * afAbsR[2][2] + pB->m_afExtents[2] * afAbsR[2][1])))
        return TFALSE;
    if (__builtin_fabsf(afT[1] * afR[0][1] - afT[0] * afR[1][1]) > (pA->m_afExtents[0] * afAbsR[1][1] + pA->m_afExtents[1] * afAbsR[0][1] + (pB->m_afExtents[0] * afAbsR[2][2] + pB->m_afExtents[2] * afAbsR[2][0])))
        return TFALSE;
    return __builtin_fabsf(afT[1] * afR[0][2] - afT[0] * afR[1][2]) <= (pA->m_afExtents[0] * afAbsR[1][2] + pA->m_afExtents[1] * afAbsR[0][2] + (pB->m_afExtents[0] * afAbsR[2][1] + pB->m_afExtents[1] * afAbsR[2][0]));
}

// The skin textures of the two phase materials: the names of three textures
// for each slot.
struct TUnk7F06A114PhaseNames {
    const TCHAR *m_szSkin;
    const TCHAR *m_szTable;
    const TCHAR *m_szMask;
};
extern TUnk7F06A114PhaseNames lbl_800504A0[] __asm__("lbl_800504A0");

void TUnk7F06A114::Unk7F06CAD4()
{
    TUnk7F06A114Phase *pPhase = m_aPhases;
    TUnk7F06A114PhaseNames *pNames = lbl_800504A0;
    TINT i = 0;
    do {
        pPhase->m_pTexture08 = TUnk7F05A498::ms_pSingleton->Unk7F05A510(pNames->m_szSkin);
        pPhase->m_pTexture0C = TUnk7F05A498::ms_pSingleton->Unk7F05A510(lbl_800504A0[i].m_szTable);
        i++;
        pPhase->m_pTexture10 = TUnk7F05A498::ms_pSingleton->Unk7F05A510(pNames->m_szMask);
        pNames++;
        TUnk7F05A510 *pTable = pPhase->m_pTexture0C;
        ASpriteTexture *pMaskTexture = pPhase->m_pTexture10->m_pTexture;
        ASpriteTexture *pTableTexture = pTable->m_pTexture;
        pPhase->m_pTexture08->m_iUnk18++;
        ASkinShader *pShader = ASkinShader::GetSingleton();
        ASpriteTexture *pSkinTexture = pPhase->m_pTexture08->m_pTexture;
        pPhase->m_pTexture0C->m_iUnk18++;
        pPhase->m_pTexture10->m_iUnk18++;
        pPhase->m_pMaterialA = (ASkinMaterialHAL *)pShader->CreateMaterial(TNULL);
        pPhase->m_pMaterialA->Create(7);
        pPhase->m_pMaterialA->m_iNumTex = 3;
        pPhase->m_pMaterialA->m_pTextures[0] = (TTexture *)pSkinTexture;
        pPhase->m_pMaterialA->m_pTextures[1] = TNULL;
        pPhase->m_pMaterialA->m_pTextures[2] = (TTexture *)pTableTexture;
        pPhase->m_pMaterialA->SetFlags(8, 1);
        pPhase->m_pMaterialA->m_iUnk60 = 1;
        pPhase->m_pMaterialB = (ASkinMaterialHAL *)pShader->CreateMaterial(TNULL);
        pPhase->m_pMaterialB->Create(8);
        pPhase->m_pMaterialB->m_iNumTex = 1;
        pPhase->m_pMaterialB->m_pTextures[0] = (TTexture *)pMaskTexture;
        pPhase++;
    } while (pNames <= &lbl_800504A0[1]);
}

void TUnk7F06A114::Unk7F06B528(const PProperties *a_pRegions)
{
    TDList<PProperty>::Iterator it = a_pRegions->m_llProperties.IteratorBegin();
    TDList<PProperty>::Iterator itEnd = (PProperty *)a_pRegions->m_llProperties.End();
    TINT iOffset = 0;
    TFLOAT fOne = lbl_80050090[0];
    for (; it != itEnd; ++it) {
        const PProperties *pProperties = it->GetValue().GetProperties();
        TINT iId;
        TVector4 vCenter;
        TVector4 vAxis0;
        TVector4 vAxis1;
        TVector4 vAxis2;
        TFLOAT fExtent0;
        TFLOAT fExtent1;
        TFLOAT fExtent2;
        pProperties->GetOptionalPropertyValue(iId, s_strId.m_oString);
        pProperties->GetOptionalPropertyValue(vCenter, s_strCenter.m_oString);
        pProperties->GetOptionalPropertyValue(vAxis0, s_strAxis0.m_oString);
        pProperties->GetOptionalPropertyValue(vAxis1, s_strAxis1.m_oString);
        pProperties->GetOptionalPropertyValue(vAxis2, s_strAxis2.m_oString);
        pProperties->GetOptionalPropertyValue(fExtent0, s_strExtent0.m_oString);
        pProperties->GetOptionalPropertyValue(fExtent1, s_strExtent1.m_oString);
        pProperties->GetOptionalPropertyValue(fExtent2, s_strExtent2.m_oString);
        TUnk7F06A114Region *pRegion = (TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset);
        pRegion->m_vCenter.Set(vCenter.x, vCenter.y, vCenter.z, fOne);
        pRegion = (TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset);
        pRegion->m_avAxes[0].Set(vAxis0.x, vAxis0.y, vAxis0.z, fOne);
        pRegion = (TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset);
        pRegion->m_avAxes[1].Set(vAxis1.x, vAxis1.y, vAxis1.z, fOne);
        pRegion = (TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset);
        pRegion->m_avAxes[2].Set(vAxis2.x, vAxis2.y, vAxis2.z, fOne);
        ((TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset))->m_avAxes[0].Normalise();
        ((TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset))->m_avAxes[1].Normalise();
        ((TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset))->m_avAxes[2].Normalise();
        ((TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset))->m_afExtents[0] = fExtent0;
        ((TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset))->m_afExtents[1] = fExtent1;
        ((TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset))->m_afExtents[2] = fExtent2;
        ((TUnk7F06A114Region *)((TUINT8 *)m_pRegions + iOffset))->m_iId = iId;
        iOffset += sizeof(TUnk7F06A114Region);
    }
    for (TUINT i = 0; i < m_uiNumCameras; i++) {
        if (m_pCameras[i].m_iType == 0 || m_pCameras[i].m_iType == 3) {
            for (TUINT j = 0; j < m_uiNumRegions; j++) {
                if (m_pRegions[j].m_iId == m_pCameras[i].m_iId) {
                    m_pRegions[j].m_iCamera = i;
                    break;
                }
            }
        }
    }
}

TBOOL TUnk7F06A114::Unk7F06AF1C(const TString8 &a_rcFileName)
{
    PPropertyReader *pReader = new PPropertyReader();
    PProperties oProperties;
    if (!pReader->Load(a_rcFileName, oProperties, TFALSE)) {
        if (pReader != TNULL)
            delete pReader;
        return TFALSE;
    }
    PProperties *pControlPoints = oProperties.Unk7F2862CC(s_strCameraControlPoints.m_oString);
    pControlPoints->GetOptionalPropertyValue(m_uiNumCameras, s_strCameraCount.m_oString);
    m_pCameras = new TUnk7F06A114Camera[m_uiNumCameras];
    Unk7F06B158(pControlPoints->GetProperty(s_strCameras.m_oString)->GetProperties());
    pControlPoints->GetOptionalPropertyValue(m_uiNumRegions, s_strRegionCount.m_oString);
    m_pRegions = new TUnk7F06A114Region[m_uiNumRegions];
    Unk7F06B528(pControlPoints->GetProperty(s_strRegions.m_oString)->GetProperties());
    if (pReader != TNULL)
        delete pReader;
    Unk7F06BEF8();
    return TTRUE;
}
