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

// The travelator's three "TriggerBy" names (the table after
// APropMiniGameTrigger's), defined below Unk7F0828CC: its strings follow
// that function's constants.
extern const TCHAR *lbl_800B81C0[3];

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

APropTravelator::~APropTravelator()
{
    m_oClasses.Clear();
    m_oEntries.Clear();
}

void APropTravelator::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("Direction");
    if (pProperty != TNULL) {
        TUnk7F1538B0Vector oPoints(&lbl_80197624, 2, 0);
        const TFLOAT *pData = (const TFLOAT *)pProperty->m_pUnk10;
        for (TINT i = 0; i < pProperty->m_iUnk0C; i += 7) {
            TVector4 oValue;
            TVector4 oPoint;
            oPoint.x = pData[i];
            oPoint.y = pData[i + 1];
            oPoint.z = pData[i + 2];
            oPoint.w = 1.0f;
            oValue = oPoint;
            oPoints.PushBack(oValue);
        }
        oPoints.Size();
        TVector4 oDirection = oPoints.Data()[1] - oPoints.Data()[0];
        m_vecUnk100 = oDirection;
    }
    a_pProperties->Unk7F069C10(m_fUnk110, "Speed");
    m_vecUnk100.Normalise();
    m_vecUnk120 = m_vecUnk100 * m_fUnk110;

    TPString8 oTriggerBy;
    a_pProperties->Unk7F069F8C(oTriggerBy, "TriggerBy");
    m_iUnk130 = Unk7F1528A0(oTriggerBy.GetString8().m_pBuffer);
    if (m_iUnk130 == 0)
        m_iUnk134 = 1;

    pProperty = a_pProperties->Unk7F0699C0("CanTrigger");
    if (pProperty != TNULL) {
        if (pProperty->m_iUnk08 == 7) {
            const char **ppNames = pProperty->m_pUnk10;
            for (TINT i = 0; i < pProperty->m_iUnk0C; i++) {
                const TClass *pClass = TClass::Find(ppNames[i], TNULL);
                if (pClass != TNULL)
                    m_oClasses.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find((const char *)pProperty->m_pUnk10, TNULL);
            if (pClass != TNULL)
                m_oClasses.PushBack(pClass);
        }
    }
    APropTrigger::Unk7F0828CC(a_pProperties);
}

TINT APropTravelator::Unk7F1528A0(const TCHAR *a_szName) const
{
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(lbl_800B81C0[i], a_szName, -1) == 0)
            return i;
    }
    return 0;
}

void APropTravelator::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropTrigger::Unk7F082B5C(a_fDeltaTime);
    for (TINT i = 0; i < m_oEntries.Size(); i++) {
        if (Unk7F153140(m_oEntries.At(i).m_pEntity) == 0) {
            if (m_oEntries.At(i).m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_oComponents.m_pMotor->Unk13(m_oEntries.At(i).m_afUnk20[3]);
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_fUnk15C = m_oEntries.At(i).m_afUnk20[3];
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_fUnk158 = m_oEntries.At(i).m_afUnk20[5];
            }
            m_oEntries.Erase(m_oEntries.Find(m_oEntries[i]));
        }
    }

    TUnk7F1537D0Vector::Iterator it = m_oEntries.Begin();
    TUnk7F1537D0Vector::Iterator oEnd = m_oEntries.End();
    while (it != oEnd) {
        it.Value().m_fUnk04 += a_fDeltaTime;
        it.Value().m_vecUnk10 = m_vecUnk120 * it.Value().m_fUnk04;
        ++it;
    }
    switch (m_iUnk134) {
    case 0:
        break;
    case 1:
        Unk7F152DD4(a_fDeltaTime);
        break;
    }
}

const TCHAR *lbl_800B81C0[3] = { "alwaysMove", "trigger", "touch" };

void APropTravelator::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (Unk7F153320(a_rObject) != 1)
        return;
    if (m_iUnk130 == 2)
        m_iUnk134 = 1;

    TUnk7F1537D0Vector::Iterator it = m_oEntries.Begin();
    TUnk7F1537D0Vector::Iterator oEnd = m_oEntries.End();
    while (it != oEnd) {
        if (*a_rObject.GetClass() == *it.Value().m_pEntity->GetClass())
            return;
        ++it;
    }

    if (a_rObject.IsA(&ANTWorldEntity::ms_oClass) == TFALSE)
        return;

    // The constructor already clears these two; the original sets them again.
    TUnk7F153668Entry oEntry(static_cast<ANTWorldEntity *>(&a_rObject));
    oEntry.m_vecUnk10 = TVector4::VEC_ZERO;
    oEntry.m_afUnk20[0] = 0.0f;
    if (oEntry.m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
        oEntry.m_afUnk20[1] = static_cast<ANTCharEntity *>(oEntry.m_pEntity)->m_oComponents.m_pMotor->Unk12();
        oEntry.m_afUnk20[3] = static_cast<ANTCharEntity *>(oEntry.m_pEntity)->m_fUnk15C;
        oEntry.m_afUnk20[5] = static_cast<ANTCharEntity *>(oEntry.m_pEntity)->m_fUnk158;
        // The largest of the three: each arm compares its own value with
        // [5] (the original picks [3] when [1] and [3] are equal).
        const TFLOAT &rMax = !(oEntry.m_afUnk20[1] <= oEntry.m_afUnk20[3])
                                 ? TMath::Max(oEntry.m_afUnk20[1], oEntry.m_afUnk20[5])
                                 : TMath::Max(oEntry.m_afUnk20[3], oEntry.m_afUnk20[5]);
        oEntry.m_afUnk20[2] = rMax + m_fUnk110;
    }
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
        TVector4 oPosition = m_oEntries.At(i).m_pEntity->m_vTranslation + m_oEntries.At(i).m_vecUnk10;

        if (m_oEntries.At(i).m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            TUnk7F074AB4 *pMotor = static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_oComponents.m_pMotor;
            TVector4 oDirection = m_oEntries.At(i).m_vecUnk10 / m_oEntries.At(i).m_fUnk04;
            pMotor->Unk7F0BB154(m_oEntries[i].m_vecUnk10, m_oEntries[i].m_fUnk04, -15.0f);
            if (!(m_oEntries.At(i).m_afUnk20[0] <= 0.0f)) {
                m_oEntries.At(i).m_afUnk20[0] -= a_fDeltaTime;
            } else {
                m_oEntries.At(i).m_afUnk20[0] = m_oEntries.At(i).m_fUnk04;
                TVector4 oVelocity;
                pMotor->Unk17(oVelocity);
                TVector4 oSum = oVelocity + m_vecUnk120;
                if (!(oSum.Magnitude() <= m_oEntries.At(i).m_afUnk20[2])) {
                    oSum.Normalise();
                    oSum.Multiply(m_oEntries.At(i).m_afUnk20[2]);
                }
                TFLOAT fSpeed = TMath::Abs(oSum.Magnitude());
                TMath::Clip(fSpeed, 0.0f, m_oEntries.At(i).m_afUnk20[2]);
                pMotor->Unk13(fSpeed);
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_fUnk15C = fSpeed;
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_fUnk158 = fSpeed * 0.66f;
                pMotor->Unk18(oSum);
            }
            // Each branch clears the time itself: the original keeps the
            // 0.0f in a register for the whole loop and shares the two
            // branches' last virtual call.
            m_oEntries.At(i).m_fUnk04 = 0.0f;
        } else {
            TVector4 oNextPosition = oPosition;
            if (Unk7F1531BC(m_oEntries.At(i).m_pEntity, oNextPosition) == 1)
                m_oEntries.At(i).m_pEntity->Unk7F084118(oPosition);
            m_oEntries.At(i).m_fUnk04 = 0.0f;
        }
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
    TFLOAT fMagnitude = (a_rVec - a_pEntity->GetTranslation()).Magnitude();
    TINT iOut2;
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    TUnk7F068444 *pResult = (TUnk7F068444 *)pWorld->Unk7F063110(
        a_pEntity->Unk7F0847A8(), *a_pEntity->Unk7F084640(), oStart, &fMagnitude, &oOut1, 0.0f, &iOut2, m_pUnk20,
        0, 2, -0xB1, 0x27);
    if (pResult != TNULL && (TUINT)(pResult->m_iUnk3C - 1) <= 1)
        return TFALSE;
    return TTRUE;
}

TBOOL APropTravelator::Unk7F153320(TObject &a_rObject)
{
    for (TINT i = 0; i < m_oClasses.Size(); i++) {
        const TClass *pClass = m_oClasses.At(i);
        if (a_rObject.GetClass() == pClass)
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
    Iterator it;
    for (it = Begin(); it != End(); ++it) {
        if (it.Value() == a_rValue)
            return it;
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

// A stripped function's constant (-1.0) after the last function's.
static TSTRIPPED TFLOAT APropTravelator_StrippedMinusOne() { return -1.0f; }
