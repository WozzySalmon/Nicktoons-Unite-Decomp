// Unit 0x7F14E698-0x7F1509F8 (was game/APropPlatform.cpp): APropPlatform.

#include <new>
#include "toshi/TRenderName.h"
#include "game/APropPlatform.h"
#include "game/APropInteractable.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACollisionObject.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/ACollisionManager2.h"
#include "game/ATimmyWeapon.h"
#include "game/AEntityParams.h"
#include "game/TMathAngleBetweenXZ.h"
#include "game/ASoundManager.h"
#include "game/AAnimatableObject.h"
#include "game/APropDoor.h"
#include "game/ANTCharEntity.h"
#include "game/AShield.h"
#include "game/APropTramp.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"


TDEFINE_CLASS(APropPlatform, AWorldPropAnimated, 0x10000, 16);

APropPlatform::APropPlatform()
    : AWorldPropAnimated(),
      m_iTriggered(0), m_iLoop(1), m_iSnap(0), m_vUnk180(TVector4::VEC_ZERO),
      m_fSpeed(1.0f), m_iEntry(0), m_iMoving(0), m_vFirstPoint(TVector4::VEC_ZERO),
      m_vMoveFrom(TVector4::VEC_ZERO), m_vMoveTo(TVector4::VEC_ZERO), m_iMoveMode(0),
      m_vStep(TVector4::VEC_ZERO), m_iUnk1F0(0), m_iTurningBack(0), m_iWaiting(0),
      m_fWaypointDelay(0.0f), m_fWaitTime(0.0f), m_iTriggerOnce(1), m_iUnk20C(1),
      m_fRotated(0.0f), m_fRotationDuration(0.0f), m_fRotationAngle(0.0f), m_fRotationTime(0.0f),
      m_iRotationStarted(0), m_iRotationDone(1), m_iWaitDone(0), m_iBlocked(0),
      m_oEntries(&g_oGlobalAllocator, 0x20, 0x20), m_iSound(-1), m_iSoundCue(-1),
      m_fMaxSoundDistance(30.0f), m_fMinSoundDistance(10.0f)
{
    m_ucEntityBits |= 0x80;
}

APropPlatform::APropPlatform(const TPString8 &a_rName, TINT a_iUnk)
    : AWorldPropAnimated(a_rName),
      m_iTriggered(0), m_iLoop(1), m_iSnap(0), m_vUnk180(TVector4::VEC_ZERO),
      m_fSpeed(1.0f), m_iEntry(0), m_iMoving(0), m_vFirstPoint(TVector4::VEC_ZERO),
      m_vMoveFrom(TVector4::VEC_ZERO), m_vMoveTo(TVector4::VEC_ZERO), m_iMoveMode(0),
      m_vStep(TVector4::VEC_ZERO), m_iUnk1F0(0), m_iTurningBack(0), m_iWaiting(0),
      m_fWaypointDelay(0.0f), m_fWaitTime(0.0f), m_iTriggerOnce(1), m_iUnk20C(1),
      m_fRotated(0.0f), m_fRotationDuration(0.0f), m_fRotationAngle(0.0f), m_fRotationTime(0.0f),
      m_iRotationStarted(0), m_iRotationDone(1), m_iWaitDone(0), m_iBlocked(0),
      m_oEntries(&g_oGlobalAllocator, 0x20, 0x20), m_iSound(-1), m_iSoundCue(-1),
      m_fMaxSoundDistance(30.0f), m_fMinSoundDistance(10.0f)
{
    m_ucEntityBits |= 0x80;

    if (a_iUnk == 1) {
        m_pCollision = new ACollisionObject(this, -1);
        ACollisionModelSet *pSet = m_pAnimatable->GetModelRef()->m_pModel->m_pCollision;
        if (pSet) {
            ACollisionModelInstance *pList = new ACollisionModelInstance();
            pList->Create(pSet, (AModelInstanceView *)m_pAnimatable->GetModelRef()->m_pSceneObject);
            m_pCollision->m_pList = pList;
        }
        SetVisible(1);
        ResetComponents();
    }
}

APropPlatform::~APropPlatform()
{
    StopMoveSound();
}

extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

void APropPlatform::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    TVector4 vDimensions;
    a_pProperties->GetValue(vDimensions, "AABBDimensions");
    SetHalfSize(vDimensions);

    AEntityParam *pPath = a_pProperties->FindParam("Path");
    if (pPath != TNULL && pPath->m_iType == 7) {
        const TFLOAT *pData = (const TFLOAT *)pPath->m_pNames;
        for (TINT i = 0; i < pPath->m_iCount; i += 7) {
            APlatformStop oEntry;
            oEntry.m_iPathIndex = i;
            TVector4 vPosition;
            vPosition.x = pData[i];
            vPosition.y = pData[i + 1];
            vPosition.z = pData[i + 2];
            vPosition.w = 1.0f;
            oEntry.m_oPosition.m_oPos = vPosition;
            oEntry.m_afValues[0] = pData[i + 3];
            oEntry.m_afValues[1] = pData[i + 4];
            oEntry.m_afValues[2] = pData[i + 5];
            oEntry.m_afValues[3] = pData[i + 6];
            if (__builtin_fabsf(oEntry.m_afValues[2]) < g_fEpsilon)
                oEntry.m_afValues[2] = 0.3f;
            if (oEntry.m_afValues[1] > 0.0f && oEntry.m_afValues[1] <= oEntry.m_afValues[3])
                oEntry.m_afValues[3] = oEntry.m_afValues[1] - 0.1f;
            m_oEntries.PushBack(oEntry);
        }
        m_vFirstPoint = m_oEntries.Data()[0].m_oPosition.m_oPos;

        for (TINT j = 1; j < m_oEntries.Size() - 1; j++) {
            TVector4 vBack;
            vBack.Substract(m_oEntries.Data()[j - 1].m_oPosition.m_oPos, m_oEntries.Data()[j].m_oPosition.m_oPos);
            vBack.Normalise();
            TVector4 vForward;
            vForward.Substract(m_oEntries.Data()[j].m_oPosition.m_oPos, m_oEntries.Data()[j + 1].m_oPosition.m_oPos);
            vForward.Normalise();
            m_oEntries.Data()[j].m_afValues[4] = TMath_AngleBetweenXZ(vBack, vForward);
        }
    }

    a_pProperties->GetIntAsBool(m_iLoop, "Loop");
    a_pProperties->GetIntAsBool(m_iSnap, "Snap");
    const char *pMode;
    a_pProperties->GetString(pMode, "TriggerBy");
    m_iMoveMode = GetMoveType(pMode);
    if (m_iMoveMode == 0)
        m_iTriggered = 1;
    a_pProperties->GetIntAsBool(m_iTriggerOnce, "TriggerOnce");
    TINT iSound = -1;
    a_pProperties->GetInt(iSound, "PlatformSound");
    m_iSoundCue = iSound;
    a_pProperties->GetFloat(m_fMinSoundDistance, "MinSoundDistance");
    a_pProperties->GetFloat(m_fMaxSoundDistance, "MaxSoundDistance");

    if (TestEntityBits(2))
        m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
}

TINT APropPlatform::GetMoveType(const char *a_pName)
{
    static const char *s_apNames[] = { "alwaysMove", "trigger", "touch" };
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(s_apNames[i], a_pName, -1) == 0)
            return i;
    }
    return 0;
}

void APropPlatform::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_iTriggered == 1 && m_oEntries.Size() > 1) {
        if (m_iTurningBack == 0) {
            if (m_iMoving == 0) {
                if (m_iUnk20C == 0 && m_iEntry == 0 && m_iSnap == 0)
                    ClearTrigger();

                if (m_iEntry < m_oEntries.Size() - 1) {
                    m_vMoveFrom = m_oEntries.Data()[m_iEntry].m_oPosition.m_oPos;
                    m_vMoveTo = m_oEntries.Data()[++m_iEntry].m_oPosition.m_oPos;
                    GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                                m_oEntries.Data()[m_iEntry - 1].m_afValues[0]);
                } else {
                    m_iUnk20C = 0;
                    if (m_iLoop == 1) {
                        if (m_iSnap == 1) {
                            ClearTrigger();
                            SetPosition(m_vFirstPoint);
                            m_iEntry = 0;
                            m_vMoveFrom = m_oEntries.Data()[m_iEntry].m_oPosition.m_oPos;
                            m_vMoveTo = m_oEntries.Data()[++m_iEntry].m_oPosition.m_oPos;
                            GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                                        m_oEntries.Data()[m_iEntry - 1].m_afValues[0]);
                        } else {
                            m_vMoveFrom = m_oEntries.Data()[m_iEntry].m_oPosition.m_oPos;
                            m_vMoveTo = m_vFirstPoint;
                            GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                                        m_oEntries.Data()[m_iEntry].m_afValues[0]);
                        }
                    }
                }
            }
        } else {
            if (m_iMoving == 2) {
                m_vMoveFrom = m_vTranslation;
                m_vMoveTo = m_oEntries.Data()[--m_iEntry].m_oPosition.m_oPos;
                GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                            m_oEntries.Data()[m_iEntry].m_afValues[0]);
                ReverseRotations();
            }
            if (m_iMoving == 0) {
                if (m_iEntry > 0) {
                    m_vMoveFrom = m_oEntries.Data()[m_iEntry].m_oPosition.m_oPos;
                    m_vMoveTo = m_oEntries.Data()[--m_iEntry].m_oPosition.m_oPos;
                    GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                                m_oEntries.Data()[m_iEntry + 1].m_afValues[0]);
                } else {
                    m_iTriggered = m_iMoving;
                    m_iTurningBack = m_iMoving;
                    ReverseRotations();
                    StopMoveSound();
                }
            }
        }

        MoveTowards(m_vMoveFrom, m_vMoveTo, a_fDeltaTime);
        UpdateDelay(m_oEntries.Data()[m_iEntry], a_fDeltaTime);
        if (m_iRotationDone == 0)
            UpdateRotation(m_oEntries.Data()[m_iEntry], a_fDeltaTime);
    }

    if (m_iSound != -1)
        ASoundManager::ms_pSingleton->SetCuePosition(m_iSound, m_vTranslation, 0.0f);
}

void APropPlatform::MoveTowards(TVector4 a_vFrom, TVector4 a_vTo, TFLOAT a_fDeltaTime)
{
    if (a_vFrom.IsEqual(a_vTo) || m_vTranslation.IsEqual(a_vTo)) {
        StopMoveSound();
        return;
    }
    if (IsCameraClose() == 1)
        StartMoveSound();
    else
        StopMoveSound();

    m_iMoving = 1;
    TVector4 vPos = m_vTranslation;
    TBOOL bArrived = StepTowards(a_vFrom, a_vTo, m_vStep * a_fDeltaTime, vPos, m_vUnk180);

    TVector4 vDirection = m_vStep;
    TFLOAT fDistance = m_vStep.Magnitude();
    vDirection.Normalise();

    TVector4 vHit;
    TINT iHitCount;
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    ACollisionObject *pHit = (ACollisionObject *)pWorld->CollideSweptAABB(
        GetCentre(), *GetHalfSize(), vDirection, &fDistance, &vHit, 0.0f, &iHitCount,
        m_pCollision, TNULL, 2, -1, 0x27);
    if (pHit != TNULL && (TUINT)(pHit->m_iOwnerKind - 1) <= 1) {
        TObject &rObject = *pHit->m_pOwner;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (rObject.IsA(&APropDoor::ms_oClass)) {
            m_iMoving = 2;
            m_iTurningBack = 1;
            m_iUnk1F0 = 0;
            return;
        }
        if (!rObject.IsA(&APropTramp::ms_oClass)) {
            if (rObject.IsA(&ANTCharEntity::ms_oClass)) {
                OnSteppedOn(&rEntity);
            } else if (!rObject.IsA(&AShield::ms_oClass)) {
                m_iBlocked = 1;
                return;
            }
        }
    }

    m_iBlocked = 0;
    SetPosition(vPos);
    if (bArrived == 1) {
        m_iMoving = 3;
        if (m_vTranslation.IsEqual(m_vFirstPoint))
            m_iEntry = 0;
    }
}

void APropPlatform::UpdateRotation(APlatformStop a_oEntry, TFLOAT a_fDeltaTime)
{
    TFLOAT fUnk = fabs(m_fRotationAngle);
    m_iRotationDone = 0;
    if (fUnk < 0.0001f && m_iRotationStarted == 1) {
        m_iRotationDone = 1;
        m_iRotationStarted = 0;
        m_fRotated = 0.0f;
        m_fRotationTime = 0.0f;
        return;
    }
    if (m_iRotationStarted == 0) {
        m_fRotationDuration = a_oEntry.m_afValues[2];
        m_fRotationAngle = a_oEntry.m_afValues[4];
        m_iRotationStarted = 1;
    }
    TMatrix44 oMatrix = GetTransform();
    TFLOAT fStep = (a_fDeltaTime / m_fRotationDuration) * m_fRotationAngle;
    if (m_fRotationTime + a_fDeltaTime >= m_fRotationDuration) {
        oMatrix.RotateY2(m_fRotationAngle - m_fRotated);
        m_iRotationDone = 1;
        m_iRotationStarted = 0;
        m_fRotated = 0.0f;
        m_fRotationTime = 0.0f;
    } else {
        oMatrix.RotateY2(fStep);
        m_fRotated += fStep;
        m_fRotationTime += a_fDeltaTime;
    }
    SetMatrix(oMatrix);
}

void APropPlatform::UpdateDelay(APlatformStop a_oEntry, TFLOAT a_fDeltaTime)
{
    if (m_iMoving == 3) {
        TFLOAT fDelay = a_oEntry.m_afValues[1];
        if (fDelay == 0.0f) {
            m_iMoving = 0;
            m_iRotationDone = 0;
            return;
        }
        if (m_iWaiting == 0) {
            m_fWaypointDelay = fDelay;
            m_fWaitTime = a_oEntry.m_afValues[3];
            m_iWaiting = 1;
        }
        m_fWaypointDelay -= a_fDeltaTime;
        if (m_fWaypointDelay <= 0.0f) {
            m_iMoving = 0;
            m_iWaiting = 0;
            m_iWaitDone = 0;
            return;
        }
        m_fWaitTime -= a_fDeltaTime;
        if (m_fWaitTime <= 0.0f && m_iWaitDone == 0) {
            m_iRotationDone = 0;
            m_iWaitDone = 1;
        }
    }
}

void APropPlatform::ReverseRotations()
{
    T2DynamicVector<APlatformStop> *pVector = &m_oEntries;
    for (TINT i = 0; i < pVector->Size(); i++) {
        APlatformStop *pEntry = (APlatformStop *)(i * 0x40 + (TUINT)pVector->m_pEntries);
        pEntry->m_afValues[4] = -pEntry->m_afValues[4];
    }
}

void APropPlatform::GetStep(APlatformPosition a_oFrom, APlatformPosition a_oTo,
                                TVector4 *a_pOut, TFLOAT a_fStep)
{
    if (m_iUnk1F0 != 1) {
        const TVector4 &a_rcFrom = a_oFrom.m_oPos;
        const TVector4 &a_rcTo = a_oTo.m_oPos;
        TFLOAT fX = a_rcTo.x - a_rcFrom.x;
        TFLOAT fY = a_rcTo.y - a_rcFrom.y;
        TFLOAT fMax = fX;
        if (TMath::Abs(fY) > TMath::Abs(fMax))
            fMax = fY;
        TFLOAT fZ = a_rcTo.z - a_rcFrom.z;
        if (TMath::Abs(fZ) > TMath::Abs(fMax))
            fMax = fZ;
        m_iNumSteps = (TINT)(TMath::Abs(fMax) / a_fStep);
        if (m_iNumSteps == 0)
            m_iNumSteps = 1;
        a_pOut->x = fX / (TFLOAT)m_iNumSteps;
        a_pOut->y = fY / (TFLOAT)m_iNumSteps;
        a_pOut->z = fZ / (TFLOAT)m_iNumSteps;
        m_iUnk1F0 = 1;
    }
}


// Each step component between -0.001 and 0.001 (but not 0) is pushed out to
// -0.001 or 0.001 first.
TBOOL APropPlatform::StepTowards(TVector4 a_vFrom, TVector4 a_vTo, TVector4 a_vStep,
                                 TVector4 &a_rPos, TVector4 &a_rOffset)
{
    if (a_vStep.x > -0.001f && a_vStep.x < 0.0f)
        a_vStep.x = -0.001f;
    else if (a_vStep.x < 0.001f && a_vStep.x > 0.0f)
        a_vStep.x = 0.001f;
    if (a_vStep.y > -0.001f && a_vStep.y < 0.0f)
        a_vStep.y = -0.001f;
    else if (a_vStep.y < 0.001f && a_vStep.y > 0.0f)
        a_vStep.y = 0.001f;
    if (a_vStep.z > -0.001f && a_vStep.z < 0.0f)
        a_vStep.z = -0.001f;
    else if (a_vStep.z < 0.001f && a_vStep.z > 0.0f)
        a_vStep.z = 0.001f;

    // One difference variable for the three axes (the original keeps the
    // loaded a_vTo component apart from the difference's register).
    TFLOAT fDelta = a_vTo.x - a_vFrom.x;
    if (TMath::Abs(fDelta) > 0.0001f) {
        a_rPos.x += a_vStep.x;
        a_rOffset.x += a_vStep.x;
        if ((a_vTo.x > a_vFrom.x && a_rPos.x >= a_vTo.x) ||
            (a_vTo.x < a_vFrom.x && a_rPos.x <= a_vTo.x)) {
            a_rPos.x = a_vTo.x;
            a_rOffset.x = 0.0f;
            m_oArrived.m_iX = 1;
        }
    } else {
        m_oArrived.m_iX = 1;
    }

    fDelta = a_vTo.y - a_vFrom.y;
    if (TMath::Abs(fDelta) > 0.0001f) {
        a_rPos.y += a_vStep.y;
        a_rOffset.y += a_vStep.y;
        if ((a_vTo.y > a_vFrom.y && a_rPos.y >= a_vTo.y) ||
            (a_vTo.y < a_vFrom.y && a_rPos.y <= a_vTo.y)) {
            a_rPos.y = a_vTo.y;
            a_rOffset.y = 0.0f;
            m_oArrived.m_iY = 1;
        }
    } else {
        m_oArrived.m_iY = 1;
    }

    fDelta = a_vTo.z - a_vFrom.z;
    if (TMath::Abs(fDelta) > 0.0001f) {
        a_rPos.z += a_vStep.z;
        a_rOffset.z += a_vStep.z;
        if ((a_vTo.z > a_vFrom.z && a_rPos.z >= a_vTo.z) ||
            (a_vTo.z < a_vFrom.z && a_rPos.z <= a_vTo.z)) {
            a_rPos.z = a_vTo.z;
            a_rOffset.z = 0.0f;
            m_oArrived.m_iZ = 1;
        }
    } else {
        m_oArrived.m_iZ = 1;
    }

    if (m_oArrived.m_iX == 1 && m_oArrived.m_iY == 1 && m_oArrived.m_iZ == 1) {
        ResetArrival();
        m_iUnk1F0 = 0;
        m_vStep = TVector4::VEC_ZERO;
        return TTRUE;
    }
    return TFALSE;
}

void APropPlatform::ResetArrival()
{
    m_oArrived.m_iX = 0;
    m_oArrived.m_iY = 0;
    m_oArrived.m_iZ = 0;
}

AAxisArrival::AAxisArrival() : m_iX(0), m_iY(0), m_iZ(0) {}
void APropPlatform::SetHalfSize(const TVector4 &a_rcColour)
{
    if (m_pCollision)
        m_pCollision->m_vHalfSize = a_rcColour;
    ANTWorldEntity::SetHalfSize(a_rcColour);
    m_fEntityRadius = a_rcColour.Magnitude();
}

void APropPlatform::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iMoveMode == 2)
        m_iTriggered = 1;
    if (a_rObject.IsA(&APropInteractable::ms_oClass)) {
        APropInteractable *pObject = static_cast<APropInteractable *>(&a_rObject);
        pObject->HandleMessage(static_cast<TObject *>(this), 0x6E, &m_vTranslation);
    }
}

void APropPlatform::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iMoveMode == 1)
        m_iTriggered = 1;
}

// The dot product on the XZ plane. Through the inline's reference the
// direction's x is reused afterwards but its z is read again, as in the
// original.
static inline TFLOAT DotProductXZ(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
{
    return a_rcVec1.x * a_rcVec2.x + a_rcVec1.z * a_rcVec2.z;
}

TVector4 APropPlatform::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pUnk)
{
    TFLOAT x = 0.0f;
    TFLOAT y = 0.0f;
    TFLOAT z = 0.0f;
    TFLOAT fOne = 1.0f;
    if (m_iMoving == 1 && m_iBlocked == 0) {
        TFLOAT f = DotProductXZ(a_rcVec, m_vStep);
        if (f > 0.0f) {
            z = m_vStep.z * 3.0f;
            x = m_vStep.x * 3.0f;
        }
        if (a_rcVec.y > 0.0f) {
            x = m_vStep.x;
            z = m_vStep.z;
            y = m_vStep.y;
        }
    }
    return TVector4(x, y, z, fOne);
}

void APropPlatform::PostCreate()
{
    SetPosition(m_oEntries.m_pEntries[0].m_oPosition.m_oPos);
}

void APropPlatform::ClearTrigger()
{
    if (m_iTriggerOnce == 0)
        m_iTriggered = 0;
}

void APropPlatform::StopMoveSound()
{
    if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
}

void APropPlatform::StartMoveSound()
{
    if (m_iSoundCue != -1 && m_iSound == -1)
        m_iSound = ASoundManager::ms_pSingleton->PlayCue3D(m_iSoundCue, m_vTranslation.AsVector3(), -1.0f);
}

TBOOL APropPlatform::IsCameraClose()
{
    TBOOL bHasSingleton = (ACameraManager::ms_pSingleton != TNULL);
    if (bHasSingleton == 1) {
        AFreeCamera *pObject = ACameraManager::ms_pSingleton->GetCurrentCamera();
        TVector4 vDistance = pObject->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION) - GetTranslation();
        TFLOAT fDistance = fabs(vDistance.Magnitude());
        if (fDistance > m_fMinSoundDistance) {
            UpdateSoundVolume(fDistance);
            return TTRUE;
        }
        return (bool)(fDistance <= m_fMaxSoundDistance);
    }
    return TFALSE;
}

void APropPlatform::UpdateSoundVolume(TFLOAT a_fDistance)
{
    if (a_fDistance > m_fMinSoundDistance) {
        TFLOAT fOne = 1.0f;
        ASoundManager::ms_pSingleton->SetCueVolume(m_iSound,
            fOne - (a_fDistance - m_fMinSoundDistance) / (m_fMaxSoundDistance - m_fMinSoundDistance));
    }
}


// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APropPlatform_StrippedMinusOne() { return -1.0f; }
