// Unit 0x7F15E5FC-0x7F15FB5C (was game/ADeathZone.cpp): ADeathZone.
#include <new>
// Nothing here uses these, but the original's .rodata has their strings
// after "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"

#include "game/ADeathZone.h"
#include "game/AAnimatableObject.h"
#include "game/ACalamitousCollisionEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/APropInteractable.h"
#include "game/APropPickupable.h"
#include "game/APlayerInputComponent.h"
#include "game/AEntityParams.h"
#include "game/ACameraController.h"
#include "game/AGameplayData.h"
#include "game/ANTEntityManager.h"
#include "game/APlayerManager.h"
#include "game/ASSeqController.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/TMathAABBVsAABB.h"
#include "toshi/TStringManager.h"
#include "toshi/TMath.h"

TDEFINE_CLASS(ADeathZone, ANTWorldEntity, 0x10000, 16);

TVector4 s_vShrinkRate(-1.0f, -1.0f, -1.0f, 0.0f);

TDeathZoneList s_aADeathZoneFreeList80197404;

extern TINT g_iDeathZonesOff;

extern const TUINT32 g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

ADeathZone::ADeathZone()
    : m_iState1C8(3)
    , m_fDamageTime(0.5f)
{
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), 0);
    for (TINT i = 14; i >= 0; i--)
        m_apRespawnPoints[i] = TNULL;
}

ADeathZone::~ADeathZone()
{
    delete m_pCollision;
    while (!m_oList.IsEmpty()) {
        ADeathZoneEntry *pNode = m_oList.PopFront();
        s_aADeathZoneFreeList80197404.PushBack(pNode);
    }
}

// r3 is unused by the original helpers: they are static ADeathZone members.
void ADeathZone::CreateVictims()
{
    for (TINT i = 0; i < 8; i++) {
        ADeathZoneEntry *pNode = new ADeathZoneEntry;
        s_aADeathZoneFreeList80197404.PushBack(pNode);
    }
}

void ADeathZone::DeleteVictims()
{
    s_aADeathZoneFreeList80197404.DeleteAll();
}

void ADeathZone::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    TVector4 oVector;
    const char *szDimensions = "AABBDimensions";
    a_pProperties->GetValue(oVector, szDimensions);
    SetHalfSize(oVector);
    UpdateRadius();
    m_pCollision->m_vHalfSize = oVector;

    const char *szRespawn = "RespawnPoints";
    AEntityParam *pProperty = a_pProperties->FindParam(szRespawn);
    if (pProperty != TNULL) {
        if (pProperty->m_iType == 7) {
            const char **pString = pProperty->m_pNames;
            TINT i = 0;
            if (i < pProperty->m_iCount) {
                const char **p = pString;
                TString8 *pDest = m_astrRespawnPoints;
                do {
                    *pDest = *p;
                    p++;
                    i++;
                    pDest++;
                    if (i >= pProperty->m_iCount || i > 14)
                        break;
                } while (TTRUE);
            }
        } else {
            m_astrRespawnPoints[0] = (const char *)pProperty->m_pNames;
        }
    }
}

void ADeathZone::PostCreate()
{
    for (TINT i = 0; i < 15; i++) {
        TString8 &rString = m_astrRespawnPoints[i];
        if (rString.Length() == 0)
            break;
        ANTWorldEntity *pFound;
        {
            TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), m_astrRespawnPoints[i], 0);
            pFound = ANTWorldEntity::FindEntity(oName);
        }
        if (pFound)
            m_apRespawnPoints[i] = pFound;
        else
            m_apRespawnPoints[i] = TNULL;
    }
}

void ADeathZone::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (a_rObject.IsA(&ANTCharEntity::ms_oClass)) {
        ANTCharEntity *pChar = &static_cast<ANTCharEntity &>(a_rObject);
        TVector4 oVector = *a_pUnk;
        oVector.y -= pChar->GetHalfSize()->y;
        TVector4 oThisPos = GetCentre();
        TVector4 *pThisPos = GetHalfSize();
        TVector4 *pOtherPos = pChar->GetHalfSize();
        if (TMath::AABBVsAABB(oThisPos, *pThisPos, oVector, *pOtherPos, TNULL) == 0)
            return;

        TDeathZoneNodeRef oIt = m_oList.Begin();
        TDeathZoneNodeRef oEnd = m_oList.End();
        while (oIt != oEnd) {
            TINT iCompare = TPString8(pChar->m_strEntityName).GetString8().CompareNoCase(
                TPString8(oIt.m_pNode->m_pVictim->m_strEntityName).GetString8().m_pBuffer, -1);
            if (iCompare == 0) {
                if (oIt.m_pNode->m_iState != 2) {
                    oIt.m_pNode->m_fTimeLeft = m_fDamageTime;
                    oIt.m_pNode->m_iState = 0;
                    oIt.m_pNode->m_fSinkTime = 0.0f;
                    if (pChar->IsA(&APlayerEntity::ms_oClass)) {
                        pChar->m_iCollisionFlags = 0;
                        (static_cast<APlayerEntity *>(pChar))->m_uiFlags528 = 1;
                    }
                    m_ucEntityBits |= 0x40;
                }
                return;
            }
            oIt.m_pNode = oIt.m_pNode->NextEntry();
        }

        if (s_aADeathZoneFreeList80197404.IsEmpty()) {
            for (TINT i = 0; i < 4; i++) {
                ADeathZoneEntry *pFree = new ADeathZoneEntry;
                s_aADeathZoneFreeList80197404.PushBack(pFree);
            }
        }
        ADeathZoneEntry *pEntry = s_aADeathZoneFreeList80197404.PopFront();
        ANTCharEntity *pNew = &static_cast<ANTCharEntity &>(a_rObject);
        pEntry->m_pVictim = pNew;
        pEntry->m_fTimeLeft = m_fDamageTime;
        pEntry->m_fSinkTime = 0.0f;
        pEntry->m_iState = 0;
        if (a_rObject.IsA(&APlayerEntity::ms_oClass)) {
            pNew->m_iCollisionFlags = 0;
            (static_cast<APlayerEntity *>(pNew))->m_uiFlags528 = 1;
        }
        m_oList.PushBack(pEntry);
        return;
    }
    if (a_rObject.IsA(&APropInteractable::ms_oClass)
        || a_rObject.IsA(&APropPickupable::ms_oClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        rEntity.HandleMessage(static_cast<TObject *>(this), 0x68, a_pUnk);
    }
}

TVector4 ADeathZone::GetClosestRespawnPoint() const
{
    TVector4 oBest(0.0f, 0.0f, 0.0f, 1.0f);
    TFLOAT fBestSq = g_fMaxFloat;
    for (TINT i = 0; i < 15; i++) {
        if (m_apRespawnPoints[i]) {
            TVector4 vRef = ACameraController::ms_pSingleton->m_vLookAt;
            TFLOAT fDistSq = TVector4::DistanceSq(vRef, m_apRespawnPoints[i]->m_vTranslation);
            if (fDistSq < fBestSq) {
                fBestSq = fDistSq;
                oBest = m_apRespawnPoints[i]->m_vTranslation;
            }
        }
    }
    return oBest;
}

void ADeathZone::RemovePlayers()
{
    TDeathZoneNodeRef oIt = m_oList.Begin();
    while (oIt != m_oList.End()) {
        ADeathZoneEntry *pEntry = oIt.m_pNode;
        oIt.m_pNode = pEntry->NextEntry();
        if (pEntry->m_pVictim && pEntry->m_pVictim->IsA(&APlayerEntity::ms_oClass)) {
            ANTCharEntity *pChar = pEntry->m_pVictim;
            pChar->ReturnToSafePosition();
            pChar->m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
        }
    }
    while (!m_oList.IsEmpty()) {
        ADeathZoneEntry *pOld = m_oList.Front();
        pOld->Remove();
        s_aADeathZoneFreeList80197404.PushBack(pOld);
    }
    m_ucEntityBits &= ~0x40;
    g_iDeathZonesOff = 1;
}

void ADeathZone::RemoveAllVictims()
{
    while (!m_oList.IsEmpty()) {
        ADeathZoneEntry *pOld = m_oList.Front();
        pOld->Remove();
        s_aADeathZoneFreeList80197404.PushBack(pOld);
    }
    m_ucEntityBits &= (TUINT8)~0x40;
    g_iDeathZonesOff = 1;
}

void ADeathZone::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);
    TINT iUnk = ASSeqController::ms_pSingleton->IsPlaying();
    if (iUnk != 0) {
        if (g_iDeathZonesOff == 0)
            RemoveAllVictims();
        return;
    }
    g_iDeathZonesOff = iUnk;
    TDeathZoneNodeRef oIt = m_oList.Begin();
    while (oIt != m_oList.End()) {
        ADeathZoneEntry *pEntry = oIt.m_pNode;
        oIt.m_pNode = pEntry->NextEntry();
        if (pEntry->m_iState == 2)
            return;
        if (pEntry->m_pVictim->IsA(&AEnemy::ms_oClass)) {
            ANTCharEntity *pChar = pEntry->m_pVictim;
            ((AEnemy *)((TUINT8 *)pChar - 0x10))->m_oEnemyFlags2.m_Values[0] |= 4;
            pChar->HandleMessage(static_cast<TObject *>(this), 0x68, &m_vTranslation);
            pEntry->Remove();
            s_aADeathZoneFreeList80197404.PushBack(pEntry);
        }
        if (pEntry->m_iState == 0) {
            pEntry->m_fTimeLeft -= a_fDeltaTime;
            if (pEntry->m_fTimeLeft <= 0.0f) {
                pEntry->m_pVictim->HandleMessage(static_cast<TObject *>(this), 0x68, &m_vTranslation);
                if (pEntry->m_pVictim->IsA(&APlayerEntity::ms_oClass)) {
                    pEntry->m_pVictim->ReturnToSafePosition();
                    static_cast<APlayerEntity *>(pEntry->m_pVictim)->m_uiFlags528 = 0;
                    pEntry->m_pVictim->m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x108;
                } else {
                    pEntry->m_pVictim->ReturnToSafePosition();
                    if (pEntry->m_pVictim->IsA(&AEnemy::ms_oClass))
                        pEntry->m_pVictim->m_iCollisionFlags = g_uiCharacterCollisionFlags | 0xA;
                    else
                        pEntry->m_pVictim->m_iCollisionFlags = g_uiCharacterCollisionFlags | 8;
                }
                if (pEntry->m_pVictim->IsPlayerControlled()) {
                    APlayerInputComponent *pInput = pEntry->m_pVictim->FindComponent<APlayerInputComponent>();
                    if (pInput != TNULL)
                        pInput->m_fMovementTime = 0.2f;
                }
                pEntry->m_iState = 1;
                pEntry->m_pVictim->m_iInDeathZone = 1;
                pEntry->m_pVictim->m_iDeathZoneTint = 1;
            }
        } else if (pEntry->m_iState == 1) {
            UpdateVictim(pEntry, a_fDeltaTime);
        }
    }
    Unk7F15F814();
}

void ADeathZone::UpdateVictim(ADeathZoneEntry *a_pEntry, TFLOAT a_fDeltaTime)
{
    a_pEntry->m_fSinkTime += a_fDeltaTime + a_fDeltaTime;
    TFLOAT fScale = -cosf(a_pEntry->m_fSinkTime * g_fTwoPi);
    TVector4 oVector = s_vShrinkRate * fScale;
    a_pEntry->m_pVictim->m_pAnimatable->GetModelRef()->m_vHitColour = oVector;
    if (a_pEntry->m_fSinkTime >= AGameplayData::ms_pSingleton->m_pGeneral->m_fDeathZoneTime && fScale <= 0.1f && fScale >= -0.1f) {
        a_pEntry->m_pVictim->m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
        a_pEntry->m_pVictim->m_iInDeathZone = 0;
        a_pEntry->m_pVictim->m_iDeathZoneTint = 0;
        a_pEntry->Remove();
        s_aADeathZoneFreeList80197404.PushBack(a_pEntry);
        if (m_oList.Size() == 0)
            m_ucEntityBits &= ~0x40;
    }
}

// The original function is four bytes, a bare blr: there is no body.
void ADeathZone::Unk7F15F814()
{
}

void ADeathZone::SetMatrix(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::SetMatrix(a_rcTransform);
    TVector4 oPos = GetCentre();
    m_pCollision->m_vCentre = oPos;
}

void ADeathZone::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::SetPosition(a_rcPosition);
    TVector4 oPos = GetCentre();
    m_pCollision->m_vCentre = oPos;
}

TBOOL TDeathZoneList::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

ADeathZoneEntry *TDeathZoneList::PopFront()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pPrev;
    pNode->Remove();
    return static_cast<ADeathZoneEntry *>(pNode);
}

void TDeathZoneList::PushBack(ADeathZoneEntry *a_pNode)
{
    a_pNode->InsertBefore(&m_oRoot);
}

ADeathZoneEntry *TDeathZoneList::PopBack()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pNext;
    pNode->Remove();
    return static_cast<ADeathZoneEntry *>(pNode);
}

void TDeathZoneList::DeleteAll()
{
    while (!IsEmpty()) {
        ADeathZoneEntry *pNode = PopBack();
        if (pNode != TNULL)
            TFree(pNode);
    }
}

TDeathZoneNodeRef TDeathZoneList::Begin() const
{
    return TDeathZoneNodeRef(static_cast<ADeathZoneEntry *>(m_oRoot.m_pNext));
}

TDeathZoneNodeRef TDeathZoneList::End() const
{
    return TDeathZoneNodeRef(static_cast<ADeathZoneEntry *>(const_cast<T2GenericDList::Node *>(&m_oRoot)));
}

ADeathZoneEntry *TDeathZoneList::Front()
{
    return static_cast<ADeathZoneEntry *>(m_oRoot.m_pNext);
}

TUINT TDeathZoneList::Size()
{
    return T2GenericDList::Size();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT ADeathZone_StrippedConstant()
{
    return -1.0f;
}
