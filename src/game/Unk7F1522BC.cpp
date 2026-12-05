// Unit 0x7F1522BC-0x7F153978: APropTravelator.
#include <new>
// The original's .rodata has TRenderName's two strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "game/APropTravelator.h"
#include "game/ANTCharEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F074AB4.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F068444.h"

extern T2GlobalAllocator lbl_80197624;

// The travelator's "TriggerBy" names are entries 3..5 of the table
// declared by APropMiniGameTrigger.
extern const TCHAR *lbl_800B81B4[6];

// OPCODE's overlap test (its owner is in another unit).
TBOOL Unk7F2913C4(TVector4 *a_p1, TVector4 *a_p2, TVector4 *a_p3, TVector4 *a_p4,
                  TINT a_iUnk) __asm__("AABBVsAABB__5TMathRC8TVector4N31Pi");

TDEFINE_CLASS(APropTravelator, APropTrigger, 0x10000, 16);

APropTravelator::APropTravelator()
    : m_vecUnk100(TVector4::VEC_ZERO), m_fUnk110(0.0f), m_vecUnk120(TVector4::VEC_ZERO),
      m_iUnk130(0), m_iUnk134(0), m_oEntries(&lbl_80197624, 8, 8),
      m_oClasses(&lbl_80197624, 8, 8)
{
}

APropTravelator::~APropTravelator() {}

void APropTravelator::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TUnk7F0699C0 *pDirection = a_pProperties->Unk7F0699C0("Direction");
    if (pDirection != TNULL) {
        TUnk7F1538B0Vector oPoints(&lbl_80197624, 2, 0);
        const void *pValues = pDirection->m_pUnk10;
        const TFLOAT *pPoint = static_cast<const TFLOAT *>(pValues);
        for (TINT i = 0; i < pDirection->m_iUnk0C; i += 7) {
            TVector4 oValue(pPoint[0], pPoint[1], pPoint[2], 1.0f);
            oPoints.PushBack(oValue);
            pPoint += 7;
        }
        oPoints.Size();
        TVector4 oDirection = oPoints.Data()[1] - oPoints.Data()[0];
        m_vecUnk100 = oDirection;
    }
    a_pProperties->Unk7F069C10(m_fUnk110, "Speed");
    m_vecUnk100.Normalise();
    TVector4 oVelocity;
    oVelocity.Multiply(m_vecUnk100, m_fUnk110);
    m_vecUnk120 = oVelocity;

    TPString8 oTriggerBy;
    a_pProperties->Unk7F069F8C(oTriggerBy, "TriggerBy");
    m_iUnk130 = Unk7F1528A0(oTriggerBy.GetString8().m_pBuffer);
    if (m_iUnk130 == 0)
        m_iUnk134 = 1;

    TUnk7F0699C0 *pCanTrigger = a_pProperties->Unk7F0699C0("CanTrigger");
    if (pCanTrigger != TNULL) {
        if (pCanTrigger->m_iUnk08 == 7) {
            for (TINT i = 0; i < pCanTrigger->m_iUnk0C; i++) {
                const TClass *pClass = TClass::Find(pCanTrigger->m_pUnk10[i], TNULL);
                if (pClass != TNULL)
                    m_oClasses.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find(*pCanTrigger->m_pUnk10, TNULL);
            if (pClass != TNULL)
                m_oClasses.PushBack(pClass);
        }
    }
    APropTrigger::Unk7F0828CC(a_pProperties);
}

TINT APropTravelator::Unk7F1528A0(const TCHAR *a_szName) const
{
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(lbl_800B81B4[3 + i], a_szName, -1) == 0)
            return i;
    }
    return 0;
}

void APropTravelator::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropTrigger::Unk7F082B5C(a_fDeltaTime);
    for (TINT i = 0; i < m_oEntries.Size(); i++) {
        TUnk7F153668Entry &rEntry = m_oEntries[i];
        if (Unk7F153140(rEntry.m_pEntity) == 0) {
            if (rEntry.m_pEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
                ANTCharEntity *pChar = static_cast<ANTCharEntity *>(rEntry.m_pEntity);
                TUnk7F074AB4 *pMotor = pChar->m_oComponents.m_pMotor;
                pMotor->Unk13(rEntry.m_afUnk20[3]);
                pChar->m_fUnk15C = rEntry.m_afUnk20[3];
                pChar->m_fUnk158 = rEntry.m_afUnk20[5];
            }
            TUnk7F1537D0Vector::Iterator oFound = m_oEntries.Find(rEntry);
            TUnk7F1537D0Vector::Iterator oErased = m_oEntries.Erase(oFound);
        }
    }

    TUnk7F1537D0Vector::Iterator it = m_oEntries.Begin();
    TUnk7F1537D0Vector::Iterator oEnd = m_oEntries.End();
    while (it != oEnd) {
        TUnk7F153668Entry &rEntry = it.Value();
        rEntry.m_fUnk04 += a_fDeltaTime;
        TVector4 oOffset;
        oOffset.Multiply(rEntry.m_vecUnk10, rEntry.m_fUnk04);
        rEntry.m_vecUnk10 = oOffset;
        ++it;
    }
    if (m_iUnk134 == 1)
        Unk7F152DD4(a_fDeltaTime);
}

void APropTravelator::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (Unk7F153320(a_rObject) != 1)
        return;
    if (m_iUnk130 == 2)
        m_iUnk134 = 1;

    TClass *pClass = a_rObject.GetClass();
    TUnk7F1537D0Vector::Iterator it = m_oEntries.Begin();
    TUnk7F1537D0Vector::Iterator oEnd = m_oEntries.End();
    while (it != oEnd) {
        if (*pClass == *it.Value().m_pEntity->GetClass())
            ++it;
        else
            break;
    }
    if (it != oEnd)
        return;

    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(&a_rObject);
    if (pEntity->GetClass()->IsA(&ANTWorldEntity::ms_oClass) == TFALSE)
        return;

    TUnk7F153668Entry oEntry;
    oEntry.m_pEntity = pEntity;
    oEntry.m_fUnk04 = 0.0f;
    oEntry.m_vecUnk10 = TVector4::VEC_ZERO;
    for (TINT i = 0; i < 3; i++)
        oEntry.m_afUnk20[i] = 0.0f;
    for (TINT i = 4; i < 7; i++)
        oEntry.m_afUnk20[i] = 0.0f;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(pEntity);
    oEntry.m_afUnk20[1] = pChar->m_oComponents.m_pMotor->Unk12();
    oEntry.m_afUnk20[6] = pChar->m_fUnk15C;
    oEntry.m_afUnk20[5] = pChar->m_fUnk158;
    oEntry.m_afUnk20[2] = TMath::Max(TMath::Max(pChar->m_fUnk15C, oEntry.m_afUnk20[1]),
                                     pChar->m_fUnk158) + m_fUnk110;
    m_oEntries.PushBack(oEntry);
}

void APropTravelator::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    switch (m_iUnk134) {
    case 0:
        m_iUnk134 = 1;
        break;
    case 1:
        m_iUnk134 = 0;
        break;
    }
}

void APropTravelator::Unk7F152DD4(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < m_oEntries.Size(); i++) {
        TUnk7F153668Entry &rEntry = m_oEntries[i];
        ANTWorldEntity *pEntity = rEntry.m_pEntity;
        TVector4 oPosition;
        oPosition.x = pEntity->m_vTranslation.x + rEntry.m_vecUnk10.x;
        oPosition.y = pEntity->m_vTranslation.y + rEntry.m_vecUnk10.y;
        oPosition.z = pEntity->m_vTranslation.z + rEntry.m_vecUnk10.z;
        oPosition.w = pEntity->m_vTranslation.w;

        if (pEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
            TVector4 oDirection;
            oDirection.Divide(rEntry.m_vecUnk10, rEntry.m_fUnk04);
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(pEntity);
            TUnk7F074AB4 *pMotor = pChar->m_oComponents.m_pMotor;
            pMotor->Unk7F0BB154(oDirection, rEntry.m_fUnk04, -15.0f);
            if (rEntry.m_afUnk20[0] <= 0.0f) {
                rEntry.m_afUnk20[0] = rEntry.m_fUnk04;
                TVector4 oVelocity;
                pMotor->Unk17(oVelocity);
                TVector4 oSum = oVelocity + m_vecUnk120;
                if (oSum.Magnitude() > rEntry.m_afUnk20[2]) {
                    oSum.Normalise();
                    oSum.Multiply(rEntry.m_afUnk20[2]);
                }
                TFLOAT fSpeed = TMath::Abs(oSum.Magnitude());
                TMath::Clip(fSpeed, 0.0f, rEntry.m_afUnk20[2]);
                pMotor->Unk13(fSpeed);
                pChar->m_fUnk15C = fSpeed;
                pChar->m_fUnk158 = fSpeed * 0.66f;
                pMotor->Unk18(oSum);
            } else {
                rEntry.m_afUnk20[0] -= a_fDeltaTime;
            }
        } else {
            if (Unk7F1531BC(pEntity, oPosition) == 1)
                pEntity->Unk7F084118(oPosition);
        }
        rEntry.m_fUnk04 = 0.0f;
    }
}

TBOOL APropTravelator::Unk7F153140(ANTWorldEntity *a_pEntity)
{
    TVector4 *pTranslationThis = &m_vTranslation;
    TVector4 *pTranslationOther = &a_pEntity->m_vTranslation;
    TVector4 *pUnkThis = Unk7F084640();
    TVector4 *pUnkOther = a_pEntity->Unk7F084640();
    return Unk7F2913C4(pTranslationThis, pUnkThis, pTranslationOther, pUnkOther, 0);
}

TBOOL APropTravelator::Unk7F1531BC(ANTWorldEntity *a_pEntity, const TVector4 &a_rVec)
{
    TVector4 oStart = m_vecUnk100;
    TVector4 oOut1;
    TVector4 oDirection;
    TVector4 oRelative(a_rVec.x - a_pEntity->m_vTranslation.x, a_rVec.y - a_pEntity->m_vTranslation.y,
                       a_rVec.z - a_pEntity->m_vTranslation.z, a_rVec.w);
    oDirection = oRelative;
    TFLOAT fMagnitude = oDirection.Magnitude();
    oDirection = a_pEntity->Unk7F0847A8();
    TVector4 *pUnk = a_pEntity->Unk7F084640();
    TINT iOut2;
    void *pResult = TUnk801958E8::ms_pSingleton->Unk7F063110(
        oDirection, *pUnk, oStart, &fMagnitude, &oOut1, 0.0f, &iOut2, m_pUnk20,
        0, 0, -0xB1, 0x27);
    if (pResult == TNULL)
        return TTRUE;
    return ((TUnk7F068444 *)pResult)->m_iUnk3C - 1 > 1U;
}

TBOOL APropTravelator::Unk7F153320(TObject &a_rObject)
{
    const TClass **pEntries = m_oClasses.Data();
    for (TINT i = 0; i < m_oClasses.Size(); i++) {
        if (*a_rObject.GetClass() == *pEntries[i])
            return TFALSE;
    }
    return TTRUE;
}

void TUnk7F1537D0Vector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        (*this)[i].~TUnk7F153668Entry();
    m_iNumElements = 0;
}

void TUnk7F153840Vector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++) {
    }
    m_iNumElements = 0;
}

void TUnk7F1538B0Vector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        Data()[i].~TVector4();
    m_iNumElements = 0;
}

void TUnk7F1538B0Vector::PushBack(const TVector4 &a_rValue)
{
    Grow(1, sizeof(TVector4));
    TVector4 *pValue = (TVector4 *)(m_iNumElements * sizeof(TVector4) + (TUINT)m_poElements);
    if (pValue != TNULL)
        *pValue = a_rValue;
    m_iNumElements++;
}

TINT TUnk7F1538B0Vector::Size() const
{
    return m_iNumElements;
}

void TUnk7F153840Vector::PushBack(const TClass *const &a_rValue)
{
    Grow(1, sizeof(const TClass *));
    const TClass **pValue = (const TClass **)(m_iNumElements * sizeof(const TClass *) + (TUINT)m_poElements);
    if (pValue != TNULL)
        *pValue = a_rValue;
    m_iNumElements++;
}

TINT TUnk7F1537D0Vector::Size() const
{
    return m_iNumElements;
}

TUnk7F1537D0Vector::Iterator TUnk7F1537D0Vector::Begin()
{
    return Iterator(0, this);
}

TUnk7F1537D0Vector::Iterator TUnk7F1537D0Vector::End()
{
    return Iterator(m_iNumElements, this);
}

TUnk7F1537D0Vector::Iterator TUnk7F1537D0Vector::Find(const TUnk7F153668Entry &a_rValue)
{
    Iterator it = Begin();
    while (it != End()) {
        if (it.Value() == a_rValue)
            return it;
        ++it;
    }
    return End();
}

TUnk7F1537D0Vector::Iterator TUnk7F1537D0Vector::Erase(const Iterator &a_rIterator)
{
    TINT iIndex = a_rIterator.m_iIndex;
    TUnk7F153668Entry *pEntry = &(*this)[iIndex];
    TUtil::MemMove(pEntry, pEntry + 1, (m_iNumElements - iIndex - 1) * sizeof(TUnk7F153668Entry));
    m_iNumElements--;
    return Iterator(iIndex, this);
}

void TUnk7F1537D0Vector::PushBack(const TUnk7F153668Entry &a_rValue)
{
    Grow(1, sizeof(TUnk7F153668Entry));
    TUnk7F153668Entry *pEntry =
        (TUnk7F153668Entry *)(m_iNumElements * sizeof(TUnk7F153668Entry) + (TUINT)m_poElements);
    if (pEntry != TNULL) {
        pEntry->m_pEntity = a_rValue.m_pEntity;
        pEntry->m_fUnk04 = a_rValue.m_fUnk04;
        pEntry->m_vecUnk10 = a_rValue.m_vecUnk10;
        pEntry->m_afUnk20[0] = a_rValue.m_afUnk20[0];
        pEntry->m_afUnk20[1] = a_rValue.m_afUnk20[1];
        pEntry->m_afUnk20[2] = a_rValue.m_afUnk20[2];
        pEntry->m_afUnk20[3] = a_rValue.m_afUnk20[3];
        pEntry->m_afUnk20[4] = a_rValue.m_afUnk20[4];
        pEntry->m_afUnk20[5] = a_rValue.m_afUnk20[5];
        pEntry->m_afUnk20[6] = a_rValue.m_afUnk20[6];
    }
    m_iNumElements++;
}

TINT TUnk7F153840Vector::Size() const
{
    return m_iNumElements;
}

