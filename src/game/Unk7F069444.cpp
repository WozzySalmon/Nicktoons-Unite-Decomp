// Unit 0x7F069444-0x7F069724: the collision object's box tests (no data of its own).
#include <new>
#include "game/ACameraCollisionEdge.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk7F062634.h"
#include "game/TUnk7F063540.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk801958E8.h"
#include "toshi/TMath.h"

// The mesh a_i of the list's set, with the offset first in the address
// as the original has it.
#define MESH(a_i) (*(TUnk7F06741C **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))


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

TBOOL TUnk7F068444::Unk7F069444(const TVector4 &a_rCenter, const TVector4 &a_rHalf, TFLOAT *a_pDistance,
                                TVector4 *a_pOut, TINT a_iUnk5, TINT a_iUnk6, TINT a_iUnk7, TFLOAT a_fUnk1,
                                TFLOAT a_fUnk2)
{
    TBOOL bResult;
    if (m_pList == TNULL) {
        TVector4 vHalf = m_vUnk20;
        bResult = Unk7F06878C(a_rCenter, a_fUnk1, a_rHalf, a_pDistance, a_pOut, m_vUnk10, vHalf);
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
TUnk7F0627ACRecord *Unk7F0627AC(void *a_pHits, TINT a_iUnk) __asm__("Unk7F0627AC__12TUnk7F062758i");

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
TUnk7F0649Hit *TUnk7F063540Hits::Unk7F069710()
{
    return &m_aHits[m_iCount - 1];
}
