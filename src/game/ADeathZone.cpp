// Unit 0x7F15E5FC-0x7F15FB5C (was game/Unk7F15E5FC.cpp): ADeathZone.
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
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195960.h"
#include "game/TUnk8019599C.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195F00.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(ADeathZone, ANTWorldEntity, 0x10000, 16);

TVector4 s_aADeathZoneUnk8012B260(-1.0f, -1.0f, -1.0f, 0.0f);
TDeathZoneList s_aADeathZoneFreeList80197404;

extern TINT lbl_80195C18 __asm__("lbl_80195C18");
extern const TUINT32 lbl_80197CFC __asm__("lbl_80197CFC");
TBOOL Unk7F2913C4(const TVector4 &a_rUnk0, const TVector4 *a_pUnk1, const TVector4 &a_rUnk2,
                  const TVector4 *a_pUnk3, void *a_pUnk4) __asm__("fn_7F2913C4");


ADeathZone::ADeathZone()
    : m_iState1C8(3)
    , m_fUnk1CC(0.5f)
{
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), 0);
    for (TINT i = 14; i >= 0; i--)
        m_apUnk184[i] = TNULL;
}

ADeathZone::~ADeathZone()
{
    delete m_pUnk20;
    while (!m_oList.IsEmpty()) {
        ADeathZoneEntry *pNode = m_oList.PopFront();
        s_aADeathZoneFreeList80197404.PushBack(pNode);
    }
}

// r3 is unused by the original helpers: they are static ADeathZone members.
void ADeathZone::Unk7F15E834()
{
    for (TINT i = 0; i < 8; i++) {
        ADeathZoneEntry *pNode = new ADeathZoneEntry;
        s_aADeathZoneFreeList80197404.PushBack(pNode);
    }
}

void ADeathZone::Unk7F15E88C()
{
    s_aADeathZoneFreeList80197404.Unk7F15F9A8();
}

void ADeathZone::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TVector4 oVector;
    const char *szDimensions = "AABBDimensions";
    a_pProperties->Unk7F069EB8(oVector, szDimensions);
    Unk7F082B04(oVector);
    Unk7F0827A0();
    m_pUnk20->m_vUnk20 = oVector;

    const char *szRespawn = "RespawnPoints";
    TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0(szRespawn);
    if (pProperty != TNULL) {
        if (pProperty->m_iUnk08 == 7) {
            const char **pString = pProperty->m_pUnk10;
            TINT i = 0;
            if (i < pProperty->m_iUnk0C) {
                const char **p = pString;
                TString8 *pDest = m_astrUnkD0;
                do {
                    *pDest = *p;
                    p++;
                    i++;
                    pDest++;
                    if (i >= pProperty->m_iUnk0C || i > 14)
                        break;
                } while (TTRUE);
            }
        } else {
            m_astrUnkD0[0] = (const char *)pProperty->m_pUnk10;
        }
    }
}

void ADeathZone::Unk7F084654()
{
    TINT i = 0;
    TString8 *pString = m_astrUnkD0;
    if (pString->Length() == 0)
        return;
    ANTWorldEntity **pResult = m_apUnk184;
    for (;;) {
        ANTWorldEntity *pFound;
        {
            TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), *pString, 0);
            pFound = ANTEntityManager::ms_pSingleton->Unk7F081A3C(oName);
        }
        *pResult = pFound;
        pResult++;
        pString++;
        i++;
        if (i > 14)
            break;
        if (pString->Length() == 0)
            break;
    }
}

void ADeathZone::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (a_rObject.GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
        ANTCharEntity *pChar = &static_cast<ANTCharEntity &>(a_rObject);
        TVector4 oVector = *a_pUnk;
        TVector4 oOtherPos = pChar->Unk7F0847A8();
        oVector.y -= oOtherPos.y;
        TVector4 oThisPos = Unk7F0847A8();
        TVector4 *pThisPos = Unk7F084640();
        TVector4 *pOtherPos = pChar->Unk7F084640();
        if (Unk7F2913C4(oThisPos, pThisPos, oVector, pOtherPos, 0) == 0)
            return;

        TDeathZoneNodeRef oIt = m_oList.Begin();
        TDeathZoneNodeRef oEnd = m_oList.End();
        ADeathZoneEntry *pNode = oIt.m_pNode;
        ADeathZoneEntry *pEnd = oEnd.m_pNode;
        while (pNode != pEnd) {
            ADeathZoneEntry *pEntry = pNode;
            TPString8 strChar = pChar->m_strUnkB4;
            TPString8 strEntry = pEntry->m_pUnk08->m_strUnkB4;
            TINT iCompare = strChar.GetString8().CompareNoCase(strEntry.GetString8().m_pBuffer, -1);
            if (iCompare == 0) {
                if (pEntry->m_iUnk14 != 2) {
                    pEntry->m_fUnk0C = m_fUnk1CC;
                    pEntry->m_iUnk14 = 0;
                    pEntry->m_fUnk10 = 0.0f;
                    if (pChar->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
                        pChar->m_iUnk24 = 0;
                        (static_cast<APlayerEntity *>(pChar))->m_uiFlags528 = 1;
                    }
                    m_ucUnkB8 |= 0x40;
                }
                return;
            }
            pNode = pNode->NextEntry();
        }

        if (s_aADeathZoneFreeList80197404.IsEmpty() == 0) {
            for (TINT i = 0; i < 4; i++) {
                ADeathZoneEntry *pFree = new ADeathZoneEntry;
                s_aADeathZoneFreeList80197404.PushBack(pFree);
            }
        }
        ADeathZoneEntry *pEntry = s_aADeathZoneFreeList80197404.PopFront();
        pEntry->m_pUnk08 = pChar;
        pEntry->m_fUnk0C = m_fUnk1CC;
        pEntry->m_fUnk10 = 0.0f;
        pEntry->m_iUnk14 = 0;
        if (a_rObject.GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            pChar->m_iUnk24 = 0;
            (static_cast<APlayerEntity *>(pChar))->m_uiFlags528 = 1;
        }
        m_oList.PushBack(pEntry);
        return;
    }
    if (a_rObject.GetClass()->IsA(&APropInteractable::ms_oClass)
        || a_rObject.GetClass()->IsA(&APropPickupable::ms_oClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        rEntity.Unk7F084650(static_cast<TObject *>(this), 0x68, a_pUnk);
    }
}

TVector4 ADeathZone::Unk7F15EED4() const
{
    TVector4 oBest(0.0f, 1.0f, 0.0f, 0.0f);
    TVector4 oRef = TUnk80195960::ms_pSingleton->m_vUnk1A0;
    TFLOAT fBestSq = lbl_801984EC;
    ANTWorldEntity *const *pEntity = m_apUnk184;
    for (TINT i = 15; i != 0; i--) {
        if (*pEntity == TNULL) {
            pEntity++;
            continue;
        }
        TVector4 *pPos = &(*pEntity)->m_vTranslation;
        TFLOAT fDistSq = TVector4::DistanceSq(oRef, *pPos);
        if (!(fDistSq >= fBestSq)) {
            fBestSq = fDistSq;
            oBest = *pPos;
        }
        pEntity++;
    }
    return oBest;
}

void ADeathZone::Unk7F15EFE4()
{
    TDeathZoneNodeRef oIt = m_oList.Begin();
    TDeathZoneNodeRef oEnd;
    ADeathZoneEntry *pNode = oIt.m_pNode;
    while ((oEnd = m_oList.End()), pNode != oEnd.m_pNode) {
        ADeathZoneEntry *pEntry = pNode;
        pNode = pNode->NextEntry();
        ANTCharEntity *pChar = pEntry->m_pUnk08;
        if (pChar == TNULL)
            continue;
        if (pChar->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            pChar->Unk7F080240();
            TRef<AModelInstance> oModel = pChar->m_pAnimD0->GetModelRef();
            oModel->m_vUnk50 = TVector4::VEC_ZERO;
        }
    }
    while (!m_oList.IsEmpty()) {
        ADeathZoneEntry *pOld = m_oList.Unk7F15FA10();
        pOld->Remove();
        s_aADeathZoneFreeList80197404.PushBack(pOld);
    }
    m_ucUnkB8 &= ~0x40;
    lbl_80195C18 = 1;
}

void ADeathZone::Unk7F15F1B4()
{
    while (!m_oList.IsEmpty()) {
        ADeathZoneEntry *pOld = m_oList.Unk7F15FA10();
        pOld->Remove();
        s_aADeathZoneFreeList80197404.PushBack(pOld);
    }
    m_ucUnkB8 &= (TUINT8)~0x40;
    lbl_80195C18 = 1;
}

void ADeathZone::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
    TINT iUnk = TUnk80195F00::ms_pSingleton->Unk7F23AC40();
    if (iUnk != 0) {
        if (lbl_80195C18 == 0)
            Unk7F15F1B4();
        return;
    }
    lbl_80195C18 = iUnk;
    TDeathZoneNodeRef oIt = m_oList.Begin();
    TDeathZoneNodeRef oEnd;
    ADeathZoneEntry *pNode = oIt.m_pNode;
    while ((oEnd = m_oList.End()), pNode != oEnd.m_pNode) {
        ADeathZoneEntry *pEntry = pNode;
        pNode = pNode->NextEntry();
        if (pEntry->m_iUnk14 == 2)
            continue;
        ANTCharEntity *pChar = pEntry->m_pUnk08;
        if (pChar->GetClass()->IsA(&AEnemy::ms_oClass)) {
            (static_cast<AEnemy *>(pChar))->m_iUnk3C4 |= 4;
            pChar->Unk7F084650(static_cast<TObject *>(this), 0x68, &m_vTranslation);
            m_oList.Unk7F15F974();
            s_aADeathZoneFreeList80197404.PushBack(pEntry);
            continue;
        }
        if (pEntry->m_iUnk14 == 0) {
            TFLOAT fTime = pEntry->m_fUnk0C - a_fDeltaTime;
            pEntry->m_fUnk0C = fTime;
            if (!(fTime > 0.0f)) {
                TINT iFlags;
                pChar->Unk7F084650(static_cast<TObject *>(this), 0x68, &m_vTranslation);
                pChar->Unk7F080240();
                if (pChar->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
                    (static_cast<APlayerEntity *>(pChar))->m_uiFlags528 = 0;
                    iFlags = lbl_80197CFC | 0x108;
                } else {
                    pChar->Unk7F080240();
                    if (pChar->GetClass()->IsA(&AEnemy::ms_oClass))
                        iFlags = lbl_80197CFC | 0xA;
                    else
                        iFlags = lbl_80197CFC | 8;
                }
                pChar->m_iUnk24 = iFlags;
                if (pChar->Unk7F08466C() != 0) {
                    ANTEntityComponent *pComponent = TNULL;
                    T2SList<ANTEntityComponent>::Iterator it(pChar->m_oRoot.m_pNext);
                    T2SList<ANTEntityComponent>::Iterator end(&pChar->m_oRoot);
                    while (it != end) {
                        ANTEntityComponent *pTest = it;
                        if (pTest->GetClass()->IsA(&APlayerInputComponent::ms_oClass) == 1)
                            pComponent = pTest;
                        if (pComponent != TNULL)
                            break;
                        it++;
                    }
                    if (pComponent != TNULL)
                        (static_cast<APlayerInputComponent *>(pComponent))->m_fUnk98 = 0.2f;
                }
                pEntry->m_iUnk14 = 1;
                pChar->m_iUnk22C = 1;
                pChar->m_iUnk2CC = 1;
            }
        } else if (pEntry->m_iUnk14 == 1) {
            Unk7F15F584(pEntry, a_fDeltaTime);
        }
    }
    Unk7F15F814();
}

void ADeathZone::Unk7F15F584(ADeathZoneEntry *a_pEntry, TFLOAT a_fDeltaTime)
{
    TFLOAT fDelta2 = a_fDeltaTime + a_fDeltaTime;
    TFLOAT fTime = a_pEntry->m_fUnk10 + fDelta2;
    TFLOAT fScaled = fTime * lbl_801984D0;
    a_pEntry->m_fUnk10 = fTime;
    TFLOAT fScale = -Unk7F312390(fScaled, fDelta2);
    TVector4 oCopy;
    TVector4 oVector;
    oVector.Multiply(s_aADeathZoneUnk8012B260, fScale);
    oCopy = oVector;
    TRef<AModelInstance> oModel = a_pEntry->m_pUnk08->m_pAnimD0->GetModelRef();
    oModel->m_vUnk50 = oCopy;
    if (!(a_pEntry->m_fUnk10 < TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk00)
        && !(fScale > 0.1f) && !(fScale < -0.1f)) {
        TRef<AModelInstance> oModel = a_pEntry->m_pUnk08->m_pAnimD0->GetModelRef();
        oModel->m_vUnk50 = TVector4::VEC_ZERO;
        a_pEntry->m_pUnk08->m_iUnk22C = 0;
        a_pEntry->m_pUnk08->m_iUnk2CC = 0;
        m_oList.Unk7F15F974();
        s_aADeathZoneFreeList80197404.PushBack(a_pEntry);
        if (m_oList.Unk7F15FA18() == 0)
            m_ucUnkB8 &= ~0x40;
    }
}

// The original function is four bytes, a bare blr: there is no body.
void ADeathZone::Unk7F15F814()
{
}

void ADeathZone::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::Unk7F083FF4(a_rcTransform);
    TVector4 oPos = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oPos;
}

void ADeathZone::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::Unk7F084118(a_rcPosition);
    TVector4 oPos = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oPos;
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

ADeathZoneEntry *TDeathZoneList::Unk7F15F974()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pNext;
    pNode->Remove();
    return static_cast<ADeathZoneEntry *>(pNode);
}

void TDeathZoneList::Unk7F15F9A8()
{
    while (!IsEmpty()) {
        ADeathZoneEntry *pNode = Unk7F15F974();
        if (pNode != TNULL)
            TFree(pNode);
    }
}

TDeathZoneNodeRef TDeathZoneList::Begin() const
{
    TDeathZoneNodeRef oRef;
    oRef.m_pNode = static_cast<ADeathZoneEntry *>(m_oRoot.m_pNext);
    return oRef;
}

TDeathZoneNodeRef TDeathZoneList::End() const
{
    TDeathZoneNodeRef oRef;
    T2GenericDList::Node *pRoot = const_cast<T2GenericDList::Node *>(&m_oRoot);
    oRef.m_pNode = static_cast<ADeathZoneEntry *>(pRoot);
    return oRef;
}

ADeathZoneEntry *TDeathZoneList::Unk7F15FA10()
{
    return static_cast<ADeathZoneEntry *>(m_oRoot.m_pNext);
}

TUINT TDeathZoneList::Unk7F15FA18()
{
    return Size();
}
