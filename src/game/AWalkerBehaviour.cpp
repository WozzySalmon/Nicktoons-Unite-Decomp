// Unit 0x7F0F5D60-0x7F0F69C8: AWalkerBehaviour.

#include <new>
// The two strings in this header and TTextureFactory.h's two HAL names are
// in this unit's .rodata after "bad_alloc"; no code here uses them.
#include "toshi/TTextureFactory.h"
#include "game/AWalkerBehaviour.h"
#include "game/AAINavigator.h"
#include "game/AGhostGuard.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/AWalkerSchedule.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk7F076068.h"
#include "game/TUnk7F0F5E48.h"
#include "game/ACameraCollisionEdge.h"

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

// Written out instead of TDEFINE_CLASS: the original puts the constructor
// and the other members between the create functions and the initialisers.
TClass *AWalkerBehaviour::GetClass() const { return &ms_oClass; }
TObject *AWalkerBehaviour::CreateTObject() { return new AWalkerBehaviour(); }
TObject *AWalkerBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWalkerBehaviour(); }
void AWalkerBehaviour::InitialiseClass() {}
void AWalkerBehaviour::DeinitialiseClass() {}

AWalkerBehaviour::AWalkerBehaviour()
{
    m_fUnk124 = -1.0f;
}

TClass AWalkerBehaviour::ms_oClass("AWalkerBehaviour", &AEnemyBehaviour::ms_oClass,
                                   AWalkerBehaviour::CreateTObject,
                                   AWalkerBehaviour::CreateTObjectInPlace,
                                   AWalkerBehaviour::InitialiseClass,
                                   AWalkerBehaviour::DeinitialiseClass, 0x10000,
                                   sizeof(AWalkerBehaviour), 16);

void AWalkerBehaviour::Unk9(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk124 <= 0.0f))
        m_fUnk124 -= a_fDeltaTime;
    AEnemyBehaviour::Unk9(a_fDeltaTime);
}

void AWalkerBehaviour::Unk7F1B7760()
{
    if (m_fUnk18 > 0.0f)
        return;

    if (((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk15() == 0) {
        m_fUnk18 = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() == 0x83 ||
        ((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pUnk14->m_iUnk10 == 1)
        return;

    TINT iTask = 1;
    Unk7F1B8028();
    Unk7F1B9C64(Unk7F1B9C6C());

    switch (((TUnk7F0F5E48 *)m_pUnk0C)->m_iUnkAB8) {
    case 1:
        if (m_oFlags20.IsSet(0) && Unk7F1B9338() != TNULL) {
            TVector4 oTarget;
            Unk7F1B7F84(&oTarget);
            TFLOAT fDX = oTarget.x - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.x;
            TFLOAT fDZ = oTarget.z - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.z;
            TFLOAT fDistSq = fDX * fDX + fDZ * fDZ;
            TFLOAT fRadius = g_pUnk80195B1C->m_pUnk8->m_fUnk00;
            if (!(fDistSq <= fRadius * fRadius)) {
                iTask = 0xD;
            } else {
                TFLOAT fFar = g_pUnk80195B1C->m_pUnk8->m_fUnk8;
                if (fDistSq < fFar * fFar || ((TUnk7F0F5E48 *)m_pUnk0C)->IsUnk864() || !Unk7F0F6200()) {
                    iTask = 0x56;
                } else {
                    iTask = 0x58;
                    if (((TUnk7F0F5E48 *)m_pUnk0C)->m_iUnkA5C >= g_pUnk80195B1C->m_pUnkC->m_iUnk00)
                        iTask = 0x56;
                }
            }
        } else {
            iTask = 0;
        }
        break;
    case 3:
        if (Unk67() <= 2 && m_iUnk128 == 0) {
            TINT iRoll = ARandom::GetSingleton()->m_oRandom.GetInt(2);
            if (iRoll == 1) {
                iTask = 0x55;
                m_iUnk128 = iRoll;
                break;
            }
        }
        iTask = 1;
        break;
    case 2:
        iTask = 0x59;
        m_iUnk128 = 0;
        break;
    case 4:
        iTask = 0x59;
        m_iUnk128 = 0;
        break;
    case 5:
        iTask = 0x57;
        break;
    case 6:
        break;
    default:
        iTask = 1;
        break;
    }
    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AWalkerSchedule>()->Unk7F1C1548(iTask);
}

TBOOL AWalkerBehaviour::Unk7F0F6200()
{
    if (m_fUnk124 > 0.0f)
        return TFALSE;

    AWalkerBehaviour *pThis = this;
    TVector4 oDirection;
    pThis->Unk7F1B7F84(&oDirection);
    TVector4 *pDir = &oDirection;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)pThis->m_pUnk0C;
    TFLOAT fX = pDir->x;
    TFLOAT fY = pDir->y;
    TFLOAT fZ = pDir->z;
    TVector4 *pTrans = &pOwner->m_vTranslation;
    pDir->x = fX - pTrans->x;
    pDir->y = fY - pTrans->y;
    pDir->z = fZ - pTrans->z;
    pDir->NormaliseXZ();

    TVector4 oFacingCopy;
    TVector4 *pCopy = &oFacingCopy;
    TVector4 oFacing = ((ANTWorldEntity *)pThis->m_pUnk0C)->Unk7F084050();
    *pCopy = oFacing;
    pCopy->NormaliseXZ();
    TFLOAT fAngle = pCopy->GetAngleBetweenVector(*pDir);
    return fAngle < DegToRad(90.0f);
}

TVector4 AWalkerBehaviour::Unk7F1B7858(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    TVector4 oStep;
    TVector4 oDirection = pOwner->Unk7F084050();
    oStep = oDirection;
    oStep.NormaliseXZ();
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    oStep.Multiply(a_fDeltaTime * pRandom->GetFloat());
    TFLOAT fMax = lbl_801984CC * 0.5f;
    TFLOAT fMin = -lbl_801984CC * 0.5f;
    oStep.RotateY(pRandom->GetFloatMinMax(fMin, fMax));
    TVector4 oPos = pOwner->m_vTranslation;
    return TVector4(oPos.x + oStep.x, oPos.y + oStep.y, oPos.z + oStep.z, oPos.w);
}

TBOOL AWalkerBehaviour::Unk7F1B7F64(TFLOAT *a_pf1, TFLOAT *a_pf2)
{
    *a_pf1 = g_pUnk80195B1C->m_pUnk8->m_fUnk8;
    *a_pf2 = g_pUnk80195B1C->m_pUnk8->m_fUnk04;
    return TTRUE;
}

TFLOAT AWalkerBehaviour::Unk7F1B9C14()
{
    return g_pUnk80195B1C->m_pUnk4->m_fUnk04;
}

void AWalkerBehaviour::Unk68(TFLOAT a_fMin, TFLOAT a_fMax)
{
    AWalkerBehaviour *pThis = this;
    TVector4 oTarget;
    if (!pThis->Unk7F1B7F84(&oTarget))
        return;

    ANTWorldEntity *pOwner = (ANTWorldEntity *)pThis->m_pUnk0C;
    TVector4 oDelta(oTarget.x - pOwner->m_vTranslation.x, oTarget.y - pOwner->m_vTranslation.y,
                    oTarget.z - pOwner->m_vTranslation.z, oTarget.w);
    TVector4 oDirection(oDelta.x, 0.0f, oDelta.z, oDelta.w);
    TVector4 *pDir = &oDirection;
    pDir->NormaliseXZ();
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    pDir->Multiply((a_fMax - a_fMin) * pRandom->GetFloat() + a_fMin);
    TFLOAT fMax = lbl_801984CC * 0.5f;
    TFLOAT fMin = -lbl_801984CC * 0.5f;
    pDir->RotateY(pRandom->GetFloatMinMax(fMin, fMax));
    TVector4 oGoal(pOwner->m_vTranslation.x - pDir->x, pOwner->m_vTranslation.y - pDir->y,
                   pOwner->m_vTranslation.z - pDir->z, pOwner->m_vTranslation.w);
    pOwner->m_oComponents.m_pNavigator->Unk7F1BD1FC(oGoal, 0, 0.01f, 0);
}

TINT AWalkerBehaviour::Unk67()
{
    TINT iCount = 0;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    TUnk7F076068 oCallback(pOwner);
    TUINT32 uiCount;
    AEntityHash *pHash = AEntityHash::ms_pSingleton;
    const TVector4 *pPos = &pOwner->m_vTranslation;
    TFLOAT fRange = Unk7F1B9C14() + 4.0f;
    AEntityHashResult *apFound = pHash->Unk7F075B94(pPos, &uiCount, &oCallback, 0, 0x1F4, 0, fRange);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->GetClass()->IsA(&AGhostGuard::ms_oClass))
            iCount++;
    }
    return iCount;
}
