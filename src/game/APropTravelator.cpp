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
#include "game/AEntityParams.h"
#include "game/AMotorComponentView.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"

extern T2GlobalAllocator g_oGlobalAllocator;

// The travelator's three "TriggerBy" names (the table after
// APropMiniGameTrigger's), defined below ProcessParams: its strings follow
// that function's constants.
extern const TCHAR *g_apszTravelatorMoveKinds[3];

// OPCODE's overlap test (its owner is in another unit).
TBOOL TMath_AABBVsAABB(TVector4 *a_p1, TVector4 *a_p2, TVector4 *a_p3, TVector4 *a_p4,
                  TINT a_iUnk) __asm__("AABBVsAABB__5TMathRC8TVector4N31Pi");

TDEFINE_CLASS(APropTravelator, APropTrigger, 0x10000, 16);

APropTravelator::APropTravelator()
    : m_vDirection(TVector4::VEC_ZERO), m_fSpeed(0.0f), m_vVelocity(TVector4::VEC_ZERO),
      m_iTriggerBy(0), m_iCanTrigger(0), m_oEntries(&g_oGlobalAllocator, 8, 8),
      m_oClasses(&g_oGlobalAllocator, 8, 8)
{
}

APropTravelator::~APropTravelator()
{
    m_oClasses.Clear();
    m_oEntries.Clear();
}

void APropTravelator::ProcessParams(AEntityParams *a_pProperties)
{
    AEntityParam *pProperty = a_pProperties->FindParam("Direction");
    if (pProperty != TNULL) {
        T2DynamicVector<TVector4> oPoints(&g_oGlobalAllocator, 2, 0);
        const TFLOAT *pData = (const TFLOAT *)pProperty->m_pNames;
        for (TINT i = 0; i < pProperty->m_iCount; i += 7) {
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
        m_vDirection = oDirection;
    }
    a_pProperties->GetFloat(m_fSpeed, "Speed");
    m_vDirection.Normalise();
    m_vVelocity = m_vDirection * m_fSpeed;

    TPString8 oTriggerBy;
    a_pProperties->GetString(oTriggerBy, "TriggerBy");
    m_iTriggerBy = GetMoveKind(oTriggerBy.GetString8().m_pBuffer);
    if (m_iTriggerBy == 0)
        m_iCanTrigger = 1;

    pProperty = a_pProperties->FindParam("CanTrigger");
    if (pProperty != TNULL) {
        if (pProperty->m_iType == 7) {
            const char **ppNames = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount; i++) {
                const TClass *pClass = TClass::Find(ppNames[i], TNULL);
                if (pClass != TNULL)
                    m_oClasses.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find((const char *)pProperty->m_pNames, TNULL);
            if (pClass != TNULL)
                m_oClasses.PushBack(pClass);
        }
    }
    APropTrigger::ProcessParams(a_pProperties);
}

TINT APropTravelator::GetMoveKind(const TCHAR *a_szName) const
{
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(g_apszTravelatorMoveKinds[i], a_szName, -1) == 0)
            return i;
    }
    return 0;
}

void APropTravelator::Tick(TFLOAT a_fDeltaTime)
{
    APropTrigger::Tick(a_fDeltaTime);
    for (TINT i = 0; i < m_oEntries.Size(); i++) {
        if (IsTouching(m_oEntries.At(i).m_pEntity) == 0) {
            if (m_oEntries.At(i).m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_oComponents.m_pMotor->SetMaxSpeed(m_oEntries.At(i).m_afOldSpeeds[3]);
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_fMoveSpeed = m_oEntries.At(i).m_afOldSpeeds[3];
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_fSpeed = m_oEntries.At(i).m_afOldSpeeds[5];
            }
            m_oEntries.Erase(m_oEntries.Find(m_oEntries[i]));
        }
    }

    T2DynamicVector<ATravelatorEntry>::Iterator it = m_oEntries.Begin();
    T2DynamicVector<ATravelatorEntry>::Iterator oEnd = m_oEntries.End();
    while (it != oEnd) {
        it.Value().m_fTime += a_fDeltaTime;
        it.Value().m_vMoved = m_vVelocity * it.Value().m_fTime;
        ++it;
    }
    switch (m_iCanTrigger) {
    case 0:
        break;
    case 1:
        MoveEntities(a_fDeltaTime);
        break;
    }
}

const TCHAR *g_apszTravelatorMoveKinds[3] = { "alwaysMove", "trigger", "touch" };

void APropTravelator::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (MovesObject(a_rObject) != 1)
        return;
    if (m_iTriggerBy == 2)
        m_iCanTrigger = 1;

    T2DynamicVector<ATravelatorEntry>::Iterator it = m_oEntries.Begin();
    T2DynamicVector<ATravelatorEntry>::Iterator oEnd = m_oEntries.End();
    while (it != oEnd) {
        if (*a_rObject.GetClass() == *it.Value().m_pEntity->GetClass())
            return;
        ++it;
    }

    if (a_rObject.IsA(&ANTWorldEntity::ms_oClass) == TFALSE)
        return;

    // The constructor already clears these two; the original sets them again.
    ATravelatorEntry oEntry(static_cast<ANTWorldEntity *>(&a_rObject));
    oEntry.m_vMoved = TVector4::VEC_ZERO;
    oEntry.m_afOldSpeeds[0] = 0.0f;
    if (oEntry.m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
        oEntry.m_afOldSpeeds[1] = static_cast<ANTCharEntity *>(oEntry.m_pEntity)->m_oComponents.m_pMotor->GetMaxSpeed();
        oEntry.m_afOldSpeeds[3] = static_cast<ANTCharEntity *>(oEntry.m_pEntity)->m_fMoveSpeed;
        oEntry.m_afOldSpeeds[5] = static_cast<ANTCharEntity *>(oEntry.m_pEntity)->m_fSpeed;
        // The largest of the three: each arm compares its own value with
        // [5] (the original picks [3] when [1] and [3] are equal).
        const TFLOAT &rMax = (oEntry.m_afOldSpeeds[1] > oEntry.m_afOldSpeeds[3])
                                 ? TMath::Max(oEntry.m_afOldSpeeds[1], oEntry.m_afOldSpeeds[5])
                                 : TMath::Max(oEntry.m_afOldSpeeds[3], oEntry.m_afOldSpeeds[5]);
        oEntry.m_afOldSpeeds[2] = rMax + m_fSpeed;
    }
    m_oEntries.PushBack(oEntry);
}

void APropTravelator::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    switch (m_iCanTrigger) {
    case 0:
        m_iCanTrigger = 1;
        break;
    case 1:
        m_iCanTrigger = 0;
        break;
    }
}

void APropTravelator::MoveEntities(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < m_oEntries.Size(); i++) {
        TVector4 oPosition = m_oEntries.At(i).m_pEntity->m_vTranslation + m_oEntries.At(i).m_vMoved;

        if (m_oEntries.At(i).m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            AMotorComponentView *pMotor = static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_oComponents.m_pMotor;
            TVector4 oDirection = m_oEntries.At(i).m_vMoved / m_oEntries.At(i).m_fTime;
            pMotor->Push(m_oEntries[i].m_vMoved, m_oEntries[i].m_fTime, -15.0f);
            if (m_oEntries.At(i).m_afOldSpeeds[0] > 0.0f) {
                m_oEntries.At(i).m_afOldSpeeds[0] -= a_fDeltaTime;
            } else {
                m_oEntries.At(i).m_afOldSpeeds[0] = m_oEntries.At(i).m_fTime;
                TVector4 oVelocity;
                pMotor->GetVelocity(oVelocity);
                TVector4 oSum = oVelocity + m_vVelocity;
                if (oSum.Magnitude() > m_oEntries.At(i).m_afOldSpeeds[2]) {
                    oSum.Normalise();
                    oSum.Multiply(m_oEntries.At(i).m_afOldSpeeds[2]);
                }
                TFLOAT fSpeed = TMath::Abs(oSum.Magnitude());
                TMath::Clip(fSpeed, 0.0f, m_oEntries.At(i).m_afOldSpeeds[2]);
                pMotor->SetMaxSpeed(fSpeed);
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_fMoveSpeed = fSpeed;
                static_cast<ANTCharEntity *>(m_oEntries.At(i).m_pEntity)->m_fSpeed = fSpeed * 0.66f;
                pMotor->SetVelocity(oSum);
            }
            // Each branch clears the time itself: the original keeps the
            // 0.0f in a register for the whole loop and shares the two
            // branches' last virtual call.
            m_oEntries.At(i).m_fTime = 0.0f;
        } else {
            TVector4 oNextPosition = oPosition;
            if (IsPathBlocked(m_oEntries.At(i).m_pEntity, oNextPosition) == 1)
                m_oEntries.At(i).m_pEntity->SetPosition(oPosition);
            m_oEntries.At(i).m_fTime = 0.0f;
        }
    }
}

TBOOL APropTravelator::IsTouching(ANTWorldEntity *a_pEntity)
{
    TVector4 *pTranslationThis = &m_vTranslation;
    TVector4 *pTranslationOther = &a_pEntity->m_vTranslation;
    TVector4 *pUnkThis = GetHalfSize();
    TVector4 *pUnkOther = a_pEntity->GetHalfSize();
    return TMath_AABBVsAABB(pTranslationThis, pUnkThis, pTranslationOther, pUnkOther, 0);
}

TBOOL APropTravelator::IsPathBlocked(ANTWorldEntity *a_pEntity, const TVector4 &a_rVec)
{
    TVector4 oStart = m_vDirection;
    TVector4 oOut1;
    TFLOAT fMagnitude = (a_rVec - a_pEntity->GetTranslation()).Magnitude();
    TINT iOut2;
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    ACollisionObject *pResult = (ACollisionObject *)pWorld->CollideSweptAABB(
        a_pEntity->GetCentre(), *a_pEntity->GetHalfSize(), oStart, &fMagnitude, &oOut1, 0.0f, &iOut2, m_pCollision,
        0, 2, -0xB1, 0x27);
    if (pResult != TNULL && (TUINT)(pResult->m_iOwnerKind - 1) <= 1)
        return TFALSE;
    return TTRUE;
}

TBOOL APropTravelator::MovesObject(TObject &a_rObject)
{
    for (TINT i = 0; i < m_oClasses.Size(); i++) {
        const TClass *pClass = m_oClasses.At(i);
        if (a_rObject.GetClass() == pClass)
            return TFALSE;
    }
    return TTRUE;
}

// A stripped function's constant (-1.0) after the last function's.
static TSTRIPPED TFLOAT APropTravelator_StrippedMinusOne() { return -1.0f; }
