// Unit 0x7F131DDC-0x7F132904: APropPlayerTeleport
// (include/game/APropPlayerTeleport.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ADanny.h"
#include "game/APropPlayerTeleport.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"
#include "game/APlayerManager.h"
#include "game/ACameraController.h"
#include "game/TMathAABBVsAABB.h"
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"

extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

typedef T2Vector<ATeleportEntry, 8> APropPlayerTeleportList;

template <>
TINT APropPlayerTeleportList::Size() const;
template <>
ATeleportEntry *APropPlayerTeleportList::PushBack();
template <>
T2Vector<ATeleportEntry, 8>::Iterator APropPlayerTeleportList::GetIterator(TINT a_iIndex);
template <>
T2Vector<ATeleportEntry, 8>::Iterator APropPlayerTeleportList::Erase(const Iterator &a_rIterator);



TDEFINE_CLASS(APropPlayerTeleport, ANTWorldEntity, 0x0, 16);

APropPlayerTeleport::APropPlayerTeleport()
    : m_vRespawnPoint(TVector4::VEC_ZERO), m_iArmed(1), m_iTriggerOnce(0), m_iForceUnshadow(1), m_fDelay(1.0f)
{
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), 0);
}

APropPlayerTeleport::~APropPlayerTeleport()
{
    delete m_pCollision;
}

void APropPlayerTeleport::Tick(TFLOAT a_fDeltaTime)
{
    UpdateTeleports(a_fDeltaTime, 0);
    ANTWorldEntity::Tick(a_fDeltaTime);
}

void APropPlayerTeleport::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iArmed != 1)
        return;

    TClass *pTestClass = &APlayerEntity::ms_oClass;
    if (!a_rObject.GetClass()->IsA(pTestClass)) {
        TClass *pCharClass = &ANTCharEntity::ms_oClass;
        if (!a_rObject.GetClass()->IsA(pCharClass) || static_cast<ANTCharEntity &>(a_rObject).m_iPossessed == 0)
            return;
    }

    ANTCharEntity &rChar = static_cast<ANTCharEntity &>(a_rObject);
    TVector4 vPoint = *a_pUnk;
    vPoint.y -= rChar.GetHalfSize()->y;

    TVector4 vNormal = GetCentre();
    if (TMath_AABBVsAABB(&vNormal, GetHalfSize(), &vPoint, rChar.GetHalfSize(), 0) != 0) {
        AddPlayers();
        if (m_iTriggerOnce == 1)
            m_iArmed = 0;
    }
}

void APropPlayerTeleport::ProcessParams(AEntityParams *a_pProperties)
{
    TVector4 vDimensions;
    AEntityParams *pProperties = a_pProperties;

    ANTWorldEntity::ProcessParams(a_pProperties);
    a_pProperties->GetVector(vDimensions, "AABBDimensions");
    SetHalfSize(vDimensions);
    UpdateRadius();
    m_pCollision->m_vHalfSize = vDimensions;
    pProperties->GetValue(m_vRespawnPoint, "RespawnPoint");
    a_pProperties->GetIntAsBool(m_iTriggerOnce, "TriggerOnce");
    a_pProperties->GetFloat(m_fDelay, "Delay");
    if (!a_pProperties->GetIntAsBool(m_iForceUnshadow, "ForceUnshadow"))
        m_iForceUnshadow = 1;
}

TVector4 APropPlayerTeleport::GetPlayerSpot(TINT a_iIndex) const
{
    // The four respawn offsets, one for each player, read as TVector4s (the
    // original's TVector4 is 16-aligned).
    static const TFLOAT s_aOffsets[4][4] __attribute__((aligned(16))) = {
        { -0.5f, 0.0f, 0.0f, 1.0f },
        { 0.5f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, -0.5f, 1.0f },
        { 0.0f, 0.0f, 0.5f, 1.0f },
    };
    const TVector4 *pOffset = (const TVector4 *)s_aOffsets[a_iIndex];
    return *pOffset + m_vRespawnPoint;
}

void APropPlayerTeleport::PostCreate()
{
    TVector4 vDirection = GetCentre();
    m_pCollision->m_vCentre = vDirection;
    m_pCollision->m_vHalfSize = *GetHalfSize();
}

void APropPlayerTeleport::AddPlayers()
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    ATeleportEntry *pEntries = m_oPlayers.m_aItems;

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer == TNULL)
            continue;

        TBOOL bFound = TFALSE;
        for (TINT j = 0; j < m_oPlayers.Size(); j++) {
            if (pEntries[j].m_pPlayer == pPlayer) {
                bFound = TTRUE;
                break;
            }
        }
        if (bFound)
            continue;

        ATeleportEntry *pEntry = m_oPlayers.PushBack();
        if (pEntry == TNULL)
            continue;

        if (pPlayer->GetClass() == &ADanny::ms_oClass && m_iForceUnshadow == 1)
            pPlayer->EndPossession();
        pPlayer->ResetPlayerState();
        pPlayer->DropBomb();

        TFLOAT fDelay = m_fDelay;
        pEntry->m_pPlayer = pPlayer;
        pEntry->m_fDelay = fDelay;
        pPlayer->m_oComponents.m_pMotor->SetMovementLocked(1);
    }
}
void APropPlayerTeleport::UpdateTeleports(TFLOAT a_fDelta, TINT a_iArg)
{
    TINT i = 0;

    while (i < m_oPlayers.Size()) {
        ATeleportEntry *pEntry = &m_oPlayers.At(i);
        TFLOAT fDelay = pEntry->m_fDelay - a_fDelta;
        pEntry->m_fDelay = fDelay;
        if (a_iArg == 1 || fDelay <= 0.0f) {
            APlayerEntity *pPlayer = pEntry->m_pPlayer;
            pPlayer->ResetPlayerState();

            TVector4 vDestination = GetPlayerSpot(pPlayer->m_iPlayerIndex);

            AMotorComponentView *pMotor;
            if (pPlayer->m_pPossessedCharacter != TNULL) {
                pPlayer->m_pPossessedCharacter->SetPosition(vDestination);
                ANTCharEntity *pChar = pPlayer->m_pPossessedCharacter;
                pChar->SetTeleportPosition(vDestination);
                pMotor = pPlayer->m_pPossessedCharacter->m_oComponents.m_pMotor;
            } else {
                pPlayer->SetPosition(vDestination);
                pPlayer->SetTeleportPosition(vDestination);
                pMotor = pPlayer->m_oComponents.m_pMotor;
            }
            pPlayer->m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x108;
            pMotor->SetFacing(GetFacing());
            pMotor->SetMovementLocked(0);

            m_oPlayers.Erase(m_oPlayers.GetIterator(i));
            ACameraController::ms_pSingleton->m_iTeleported = 1;
        } else {
            i++;
        }
    }
}

void APropPlayerTeleport::TeleportAll()
{
    AddPlayers();
    UpdateTeleports(0.0f, 1);
}

void APropPlayerTeleport::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iArmed != 0) {
        AddPlayers();
        if (m_iTriggerOnce != 0)
            m_iArmed = 0;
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
ATeleportEntry *APropPlayerTeleportList::PushBack()
{
    return &m_aItems[m_iNumElements++];
}

template <>
T2Vector<ATeleportEntry, 8>::Iterator APropPlayerTeleportList::GetIterator(TINT a_iIndex)
{
    return Iterator(a_iIndex, this);
}

template <>
T2Vector<ATeleportEntry, 8>::Iterator APropPlayerTeleportList::Erase(const Iterator &a_rIterator)
{
    TINT i = a_rIterator.Index();
    for (; i < m_iNumElements - 1; i++)
        m_aItems[i] = m_aItems[i + 1];

    m_aItems[m_iNumElements - 1] = ATeleportEntry();
    m_iNumElements--;

    return Iterator(a_rIterator.m_iIndex, this);
}
// Stand-ins for inline members removed from the original by the linker:
// their constants stay in this unit's .rodata.
TSTRIPPED TFLOAT APropPlayerTeleport::UnkStrippedMinusOne() { return -1.0f; }
TSTRIPPED TFLOAT APropPlayerTeleport::UnkStrippedZero() { return 0.0f; }
