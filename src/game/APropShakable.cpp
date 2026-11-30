// Unit 0x7F16A238-0x7F16B3A8 (to become game/APropShakable.cpp):
// APropShakable (include/game/APropShakable.h).

#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
// The original file also had TTextureFactory.h's two stripped HAL names in
// its .rodata, between the "[ERROR]" message and the property strings.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TQuaternion.h"
#include "game/APropShakable.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F0C4380.h"
#include "game/TUnk7F14A874.h"
#include "game/Unk7F1AA84C.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F069A64.h"
#include "game/TUnk7F16B0DC.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80196F54.h"
#include "game/APlayerEntity.h"
#include "game/AModelInstance.h"
#include "toshi/TRef.h"

// Data in other units: the animation name, the identity quaternion used for
// the spawn records and the global allocator.
extern TPString8 lbl_80196E78;
extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern T2GlobalAllocator lbl_80197624;

// Helpers in other units (names from their addresses).
TINT Unk7F16C240(TINT a_iType) __asm__("fn_7F16C240");
TINT Unk7F16C368(const TCHAR *a_szName) __asm__("fn_7F16C368");
TINT Unk7F076FD0(void *a_pValue) __asm__("fn_7F076FD0");
TBOOL Unk7F0776EC(void *a_pValue) __asm__("fn_7F0776EC");
TINT Unk7F0C877C(const TClass *a_pClass) __asm__("fn_7F0C877C");

TDEFINE_CLASS(APropShakable, AWorldPropAnimated, 0x10000, 16);

APropShakable::APropShakable()
    : AWorldPropAnimated(),
      m_pUnk170(TNULL),
      m_strUnk174(TUnk80196F54::ms_pSingleton),
      m_iUnk178(0),
      m_iUnk17C(0),
      m_pUnk180(TNULL),
      m_oVector(&lbl_80197624, 4, 4)
{
    m_fUnk1A8 = 0.0f;
    m_iUnk1BC = 0;
    m_iUnk1C0 = 10;
    m_ucUnkB8 |= 0x80;
    m_iUnk1AC = 0;
    m_iUnk1B0 = 0;
    m_strUnk1B4.m_pPtr = TNULL;
    TINT i = 3;
    do {
        m_apUnk19C[--i] = TNULL;
    } while (i != 0);
}

APropShakable::~APropShakable()
{
    if (m_pAnimD0 && m_pUnk170) {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        oSet->Unk7F023B6C(m_pUnk170);
        delete m_pUnk170;
    }
}

void APropShakable::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);
    Unk7F16AE70();

    a_pProperties->Unk7F069F8C(m_strUnk174, "Type");
    a_pProperties->Unk7F069AA8(m_iUnk178, "NoOfPickups");
    a_pProperties->Unk7F069F8C(m_strUnk1B4, "ParticleSystemType");
    a_pProperties->Unk7F069CC4(m_iUnk1BC, "TriggerOnce");

    TPString8 strPickup;
    a_pProperties->Unk7F069F8C(strPickup, "PickupType");
    const TString8 *pString;
    if (!strPickup.m_pPtr)
        pString = &TPString8::ms_sEmpty;
    else
        pString = &strPickup.m_pPtr->m_oString;
    m_iUnk1C0 = Unk7F16C240(Unk7F16C368(pString->m_pBuffer));
    Unk7F16A690(a_pProperties);
}

void APropShakable::Unk7F16A690(TUnk7F069E78 *a_pProperties)
{
    TUnk7F069A64List *pTargets = a_pProperties->Unk7F069A64();
    if (!pTargets)
        return;
    for (TINT i = 0; i < pTargets->m_iCount; i++) {
        TUnk7F069E78 *pTarget = &pTargets->m_pEntries[i];
        TClass *pClass = (TClass *)TClass::Find(pTarget->m_szClassName, &ANTWorldEntity::ms_oClass);
        if (!pClass)
            continue;

        TUnk7F16B0DC record;
        record.m_iUnk0 = 0;
        record.m_iUnk8 = Unk7F0C877C(pClass);
        record.m_vUnk10 = *pTarget->m_pVector;
        record.m_qUnk20 = lbl_8012EEC0;
        TQuaternion oQuat;
        oQuat.Unk7F293890(*pTarget->m_pMatrix);
        TBOOL bMinPickups, bMaxPickups;
        pTarget->Unk7F069B5C(bMinPickups, "MinPickups");
        pTarget->Unk7F069B5C(bMaxPickups, "MaxPickups");
        pTarget->Unk7F069F8C(record.m_strUnk34, "Target");
        record.m_ucUnk30 = 1;
        record.m_ucUnk31 = 1;
        record.m_ucUnk32 = (TUINT8)(m_iUnk1C0 >> 24);
        record.m_pUnk38 = TNULL;
        m_iUnk1B0++;
        m_oVector.PushBack(record);
    }
    if (m_iUnk1B0 > 0) {
        if (m_iUnk1B0 > 3)
            m_iUnk1B0 = 3;
        ANTEntityManager::ms_pSingleton->Unk7F08186C(0x13, m_iUnk1B0, 1);
    }
}

void APropShakable::Unk7F084654()
{
    for (TINT i = 0; i < m_oVector.Size(); i++) {
        TUnk7F16B0DC *pRecord = &m_oVector[i];
        TPooledString8 *pName = pRecord->m_strUnk34.m_pPtr;
        bool bNonEmpty = false;
        if (pName)
            bNonEmpty = pName->m_oString.m_iStrLen != 0;
        if (bNonEmpty) {
            TPString8 strFound = TPString8::Create(TUnk80196050::GetTPString8Pool(), pName->m_oString.m_pBuffer, TNULL);
            pRecord->m_pUnk38 = ANTEntityManager::ms_pSingleton->Unk7F081A3C(strFound);
        } else {
            pRecord->m_pUnk38 = TNULL;
        }
    }
    AWorldPropAnimated::Unk7F084654();
}

void APropShakable::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk1A8 <= 0.0f))
        m_fUnk1A8 -= a_fDeltaTime;
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);
}

void APropShakable::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk1BC != 0 && !(m_iUnk1BC == 1 && m_iUnk1B8 == 0))
        return;
    if (m_pUnk170)
        m_pAnimD0->PlayAnimation(lbl_80196E78);
    if (m_iUnk17C == 0 && Unk7F0776EC(a_pUnk)) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(Unk7F076FD0(a_pUnk));
        TVector4 vecDir = pPlayer->m_vTranslation - m_vTranslation;
        vecDir.Normalise();
        for (TINT i = 0; i < m_iUnk178; i++) {
            TINT iType = Unk7F16C240(Unk7F16C368(m_strUnk174.GetString8().m_pBuffer));
            TVector4 vecTo(vecDir.x, vecDir.y, vecDir.z, vecDir.w);
            Unk7F1AA84C(vecTo, a_pOut, 2, 4, 4.0f, 10.0f);
            // The asm calls slot 74 on the pickup, so it is at least animated.
            ANTWorldEntityAnimated *pSpawned = static_cast<ANTWorldEntityAnimated *>(TUnk7F14A874::ms_pSingleton->Unk7F14AA28(iType));
            if (pSpawned) {
                pSpawned->Unk7F084118(m_vTranslation);
                pSpawned->Unk7F083FF4(Unk7F083F24());
                pSpawned->Unk7F0860B8();
            }
        }
        m_iUnk17C = 1;
    } else if (m_iUnk1AC < m_iUnk1B0) {
        if (m_fUnk1A8 <= 0.0f) {
            T2DynamicVector<TUnk7F16B0DC>::Iterator itStart = m_oVector.Begin();
            T2DynamicVector<TUnk7F16B0DC>::Iterator itEnd = m_oVector.End();
            TINT i = 0;
            for (;;) {
                TBOOL bDifferent = itStart.m_iIndex != itEnd.m_iIndex || itStart.m_pVector != itEnd.m_pVector;
                if (!bDifferent || i >= m_iUnk1B0 || i == m_iUnk1AC)
                    break;
                i++;
                itStart.m_iIndex++;
            }
            TUnk7F16B0DC *pRecord = &itStart.Value();
            m_apUnk19C[m_iUnk1AC] = TUnk80195AE0::ms_pSingleton->Unk7F0C4380(
                pRecord->m_iUnk0, pRecord->m_vUnk10, pRecord->m_qUnk20, (TBOOL)(TINT8)pRecord->m_ucUnk30,
                (TBOOL)(TINT8)pRecord->m_ucUnk31, pRecord->m_pUnk38, (TINT8)pRecord->m_ucUnk32);
            if (m_apUnk19C[m_iUnk1AC]) {
                m_apUnk19C[m_iUnk1AC]->m_pUnk400 = this;
                m_apUnk19C[m_iUnk1AC]->m_oUnk2F0.Unk7F13EFD0(Unk7F13F218());
                m_apUnk19C[m_iUnk1AC]->m_iUnk3D4 &= 0xFFFFFF7F;
                m_apUnk19C[m_iUnk1AC]->m_ucUnk118 &= 0xBF;
                if (m_strUnk1B4.GetString8().Compare("", -1) != 0) {
                    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                        m_strUnk1B4, m_apUnk19C[m_iUnk1AC]->m_vUnk70,
                        TVector4::VEC_NEGY, 1);
                }
                m_iUnk1AC++;
            }
            m_fUnk1A8 = 0.1f;
        }
    } else if (m_pUnk180) {
        m_pUnk180->m_iUnk24 = m_iUnk1BC;
    }
    m_iUnk1B8 = 1;
}

void APropShakable::Unk7F16AE70()
{
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
    }

    m_pUnk170 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();
    TBOOL bResult;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        bResult = m_pUnk170->Unk7F02322C(&m_pUnk170->m_oName, oModel->Unk7F05BBAC(), oVec);
    }
    if (bResult == 1) {
        m_pAnimD0->m_oUnk18.m_pNamedAnimationSet->Unk7F023B34(m_pUnk170);
    } else {
        delete m_pUnk170;
        m_pUnk170 = TNULL;
    }
}

TBOOL APropShakable::Unk7F16B02C(ANTWorldEntity *a_pTarget)
{
    if (m_pUnk180)
        return TFALSE;
    m_pUnk180 = a_pTarget;
    return TTRUE;
}
