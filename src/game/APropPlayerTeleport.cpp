// Unit 0x7F131DDC-0x7F132904: APropPlayerTeleport
// (include/game/APropPlayerTeleport.h).

#include <new>
#include "game/ACameraCollisionEdge.h"
#include "game/ADanny.h"
#include "game/APropPlayerTeleport.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk7F0AEAF8.h"
#include "game/TUnk80195960.h"
#include "game/TUnk7F2913C4.h"
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"

extern const TINT lbl_80197CFC;

// The four respawn offsets, one for each player (Unk7F13226C).
static const TFLOAT APropPlayerTeleport_aOffsets[4][4] = {
    { -0.5f, 0.0f, 0.0f, 1.0f },
    { 0.5f, 0.0f, 0.0f, 1.0f },
    { 0.0f, -0.5f, 0.0f, 1.0f },
    { 0.0f, 0.5f, 0.0f, 1.0f },
};

typedef T2Vector<TUnk7F132398Entry, 8> APropPlayerTeleportList;

template <>
TINT APropPlayerTeleportList::Size() const;
template <>
TUnk7F132398Entry *APropPlayerTeleportList::PushBack();
template <>
T2Vector<TUnk7F132398Entry, 8>::Iterator APropPlayerTeleportList::GetIterator(TINT a_iIndex);
template <>
T2Vector<TUnk7F132398Entry, 8>::Iterator APropPlayerTeleportList::Erase(const Iterator &a_rIterator);



TDEFINE_CLASS(APropPlayerTeleport, ANTWorldEntity, 0x0, 16);

// Differs: T2Vector's constructor zeroes m_oPlayers' count with the member
// initialisers, but the original zeroes it once, late, in the body (after
// m_iUnk128), so the original's container is probably not a T2Vector.
APropPlayerTeleport::APropPlayerTeleport()
{
    m_vUnkD0 = TVector4::VEC_ZERO;
    m_iUnk128 = 0;
    m_iUnk124 = 1;
    m_iUnk12C = 1;
    m_fUnk130 = 1.0f;
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), 0);
}

APropPlayerTeleport::~APropPlayerTeleport()
{
    delete m_pUnk20;
}

void APropPlayerTeleport::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    Unk7F1324C8(0, a_fDeltaTime);
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
}

void APropPlayerTeleport::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TVector4 *pPoint = a_pUnk;
    TClass *pTestClass = &APlayerEntity::ms_oClass;
    if (m_iUnk124 != 1)
        return;

    if (a_rObject.GetClass()->IsA(pTestClass)
        || (a_rObject.GetClass()->IsA(&ANTCharEntity::ms_oClass)
            && static_cast<ANTCharEntity &>(a_rObject).m_apUnk298[1] != TNULL)) {
        ANTCharEntity &rChar = static_cast<ANTCharEntity &>(a_rObject);
        TVector4 vPoint = *pPoint;
        vPoint.y -= rChar.Unk7F084640()->y;

        TVector4 vNormal = Unk7F0847A8();
        if (Unk7F2913C4(&vNormal, Unk7F084640(), &vPoint, rChar.Unk7F084640(), 0) != 0) {
            Unk7F132398();
            if (m_iUnk128 == 1)
                m_iUnk124 = 0;
        }
    }
}

void APropPlayerTeleport::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TVector4 vDimensions;
    TUnk7F069E78 *pProperties = a_pProperties;

    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069D88(vDimensions, "AABBDimensions");
    Unk7F082B04(vDimensions);
    Unk7F0827A0();
    m_pUnk20->m_vUnk20 = vDimensions;
    pProperties->Unk7F069EB8(m_vUnkD0, "RespawnPoint");
    a_pProperties->Unk7F069CC4(m_iUnk128, "TriggerOnce");
    a_pProperties->Unk7F069C10(m_fUnk130, "Delay");
    if (!a_pProperties->Unk7F069CC4(m_iUnk12C, "ForceUnshadow"))
        m_iUnk12C = 1;
}

TVector4 APropPlayerTeleport::Unk7F13226C(TINT a_iIndex) const
{
    const TFLOAT *pOffset = APropPlayerTeleport_aOffsets[a_iIndex];
    TFLOAT fX = m_vUnkD0.x;
    TFLOAT fY = m_vUnkD0.y;
    TFLOAT fZ = m_vUnkD0.z;
    TVector4 vResult(pOffset[0] + fX, pOffset[1] + fY, pOffset[2] + fZ, pOffset[3]);
    return vResult;
}

void APropPlayerTeleport::Unk7F084654()
{
    TVector4 vDirection = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = vDirection;
    m_pUnk20->m_vUnk20 = *Unk7F084640();
}

void APropPlayerTeleport::Unk7F132398()
{
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    APropPlayerTeleportList *pList = &m_oPlayers;
    TUnk7F132398Entry *pEntries = pList->m_aItems;

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer == TNULL)
            continue;

        TBOOL bFound = TFALSE;
        for (TINT j = 0; j < pList->Size(); j++) {
            if (pEntries[j].m_pPlayer == pPlayer) {
                bFound = TTRUE;
                break;
            }
        }
        if (bFound)
            continue;

        TUnk7F132398Entry *pEntry = pList->PushBack();
        if (pEntry == TNULL)
            continue;

        if (pPlayer->GetClass() == &ADanny::ms_oClass && m_iUnk12C == 1)
            pPlayer->Unk7F0A5E1C();
        pPlayer->Unk7F0A33DC();
        pPlayer->Unk7F0A706C();

        TFLOAT fDelay = m_fUnk130;
        pEntry->m_pPlayer = pPlayer;
        pEntry->m_fDelay = fDelay;
        pPlayer->m_oComponents.m_pMotor->Unk37(1);
    }
}
void APropPlayerTeleport::Unk7F1324C8(TINT a_iArg, TFLOAT a_fDelta)
{
    TINT i = 0;

    while (i < m_oPlayers.Size()) {
        TUnk7F132398Entry *pEntry = &m_oPlayers.At(i);
        TFLOAT fDelay = pEntry->m_fDelay - a_fDelta;
        pEntry->m_fDelay = fDelay;
        if (a_iArg == 1 || !(fDelay > 0.0f)) {
            APlayerEntity *pPlayer = pEntry->m_pPlayer;
            pPlayer->Unk7F0A33DC();

            TVector4 vDestination;
            vDestination = Unk7F13226C(pPlayer->m_pUnk318);

            TUnk7F074AB4 *pMotor;
            if (pPlayer->m_pUnk44C != TNULL) {
                pPlayer->m_pUnk44C->Unk7F084118(vDestination);
                pPlayer->m_pUnk44C->m_vUnk2D0 = vDestination;
                pMotor = pPlayer->m_pUnk44C->m_oComponents.m_pMotor;
            } else {
                pPlayer->Unk7F084118(vDestination);
                pPlayer->m_vUnk2D0 = vDestination;
                pMotor = pPlayer->m_oComponents.m_pMotor;
            }
            pMotor->m_iUnk24 = lbl_80197CFC | 0x108;
            pMotor->Unk25(Unk7F084050());
            pMotor->Unk37(0);

            T2Vector<TUnk7F132398Entry, 8>::Iterator it = m_oPlayers.GetIterator(i);
            m_oPlayers.Erase(it);
            TUnk80195960::ms_pSingleton->m_iUnk178 = 1;
        }
        i++;
    }
}

void APropPlayerTeleport::Unk7F1326CC()
{
    Unk7F132398();
    Unk7F1324C8(1, 0.0f);
}

void APropPlayerTeleport::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk124 != 0) {
        Unk7F132398();
        if (m_iUnk128 != 0)
            m_iUnk124 = 0;
    }
}

// Out-of-line instances of T2Vector's helpers (their originals are at
// 0x7F132758-0x7F132790).
template <>
TINT APropPlayerTeleportList::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F132398Entry *APropPlayerTeleportList::PushBack()
{
    return &m_aItems[m_iNumElements++];
}

template <>
T2Vector<TUnk7F132398Entry, 8>::Iterator APropPlayerTeleportList::GetIterator(TINT a_iIndex)
{
    return Iterator(a_iIndex, this);
}

template <>
T2Vector<TUnk7F132398Entry, 8>::Iterator APropPlayerTeleportList::Erase(const Iterator &a_rIterator)
{
    TINT iIndex = a_rIterator.m_iIndex;
    TINT iCount = m_iNumElements;

    if (iIndex < iCount - 1) {
        TINT *pItems = (TINT *)this + iIndex * 2;
        do {
            TINT iPlayer = pItems[3];
            TINT iDelay = pItems[4];
            iIndex++;
            pItems[1] = iPlayer;
            pItems[2] = iDelay;
            pItems += 2;
        } while (iIndex < m_iNumElements - 1);
    }

    TINT *pLast = (TINT *)this + m_iNumElements * 2;
    TINT iNull = 0;
    TINT iZero = 0;
    pLast[-1] = iNull;
    pLast[0] = iZero;
    m_iNumElements--;

    return Iterator(a_rIterator.m_iIndex, this);
}
// Stand-ins for inline members removed from the original by the linker:
// their constants stay in this unit's .rodata.
TSTRIPPED TFLOAT APropPlayerTeleport::UnkStrippedMinusOne() { return -1.0f; }
TSTRIPPED TFLOAT APropPlayerTeleport::UnkStrippedZero() { return 0.0f; }
