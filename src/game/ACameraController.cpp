// Unit 0x7F06FAC0-0x7F07496C: the camera controller (ACameraController), an
// ANTWorldEntityAnimated that drives the game camera and its shakes.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ACameraController.h"
#include "game/ASSeq.h"
#include "game/ACamera.h"
#include "game/AAnimatableObject.h"
#include "game/APlayerEntity.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TRef.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TTransformObject.h"
#include "game/AModelInstance.h"
#include "game/TModelSceneObjectView.h"
#include "toshi/TMemory.h"
#include "game/ARandom.h"
#include "game/AVibrationManager.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector3.h"
#include "game/AApplication.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/APlayerManager.h"
#include "game/ACollisionManager2.h"
#include "toshi/TGUIScreen.h"

extern "C" TFLOAT tanf(TFLOAT a_fValue);

// The GUI system (AGUISystem, the object in g_pGUISystem); its 0x4 is the screen.
class AGUISystemScreenView {
public:
    TUINT8 m_aUnk00[4];
    TGUIScreen *m_pScreen; // 0x4
};

extern AGUISystemScreenView *g_pGUISystem __asm__("_t10TSingleton1Z10AGUISystem.ms_pSingleton");

void TeleportAIPlayers(APlayerManager *a_pPlayers) __asm__("TeleportAIPlayers__14APlayerManager");

extern ARendererFogView *g_pRenderer;

// ANTWorldEntityAnimated's slot 5, which returns a value here.

extern T2GlobalAllocator g_oGlobalAllocator;

extern TFLOAT g_fSavedFogEnd;

extern const TFLOAT g_fEpsilon;

// The object in g_pLevelPieceManager: only the word at 0x50 is written.
class ALevelPieceManagerView {
public:
    TUINT8 m_aUnk00[0x50];
    TINT m_iUnk50;
};

extern ALevelPieceManagerView *g_pLevelPieceManager __asm__("_18ALevelPieceManager.ms_pSingleton");

TINT FindRegion(ACameraWorldView *a_pWorld, TVector4 *a_pPosition) __asm__("FindRegion__11ALevelWorldRC8TVector4");

// What AModelInstance::GetSkeleton returns: a table of names at 0x3C (a length byte, then the
// characters) and its entry count at 0x8.
class ASkeletonNamesView {
public:
    TUINT8 m_aUnk00[0x8];
    TINT16 m_iCount; // 0x8
    TUINT8 m_aUnk0A[0x3C - 0x0A];
    const TUINT8 *const *m_ppNames; // 0x3C
};

extern const TFLOAT g_fMaxFloat;

extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue);

// AVibrationManager::PlayByStrength, which returns the rumble handle.
TINT AVibrationManager_PlayByStrength(AVibrationManager *a_pThis, TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("PlayByStrength__17AVibrationManageriiiii");

// Float globals of other units.
extern TFLOAT g_fViewRadiusScale;

extern TFLOAT g_fCameraLookAbove;

extern TFLOAT g_fFarViewRadiusScale;

extern TFLOAT g_fDebugCameraSpeed;

extern const TFLOAT g_fHalfPi;

// Set by the static initialiser: two camera values from g_fHalfPi, and
// the "flythru" name.
TFLOAT g_fFlyThruAngle1 __asm__("g_fFlyThruAngle1") = g_fHalfPi;
TFLOAT g_fFlyThruAngle2 __asm__("g_fFlyThruAngle2") = g_fHalfPi * 0.75f;
TPString8Static s_strFlyThru __asm__("s_strFlyThru") = "flythru";

static inline TFLOAT Dot3(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    return a_rcA.x * a_rcB.x + a_rcA.y * a_rcB.y + a_rcA.z * a_rcB.z;
}

static inline TFLOAT DegToRad(TFLOAT a_fDegrees)
{
    return a_fDegrees * 0.017453294f;
}

static inline TBOOL IsNotId4(APlayerEntity *a_pPlayer)
{
    TBOOL bResult = 1;
    if (a_pPlayer->m_iCharacterId == 4)
        bResult = 0;
    return bResult;
}

extern TUINT8 g_oDefaultAnimationSettings[] __asm__("g_oDefaultAnimationSettings");

static inline TBOOL IsLinked(ACameraWorldView *a_pWorld, TINT a_iIndex)
{
    TBOOL bLinked = 1;
    if (a_pWorld->m_pLinks[a_iIndex].m_iLinked == 0)
        bLinked = 0;
    return bLinked;
}

static inline TFLOAT DistanceSq3(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    TFLOAT fDY = a_rcA.y - a_rcB.y;
    TFLOAT fDX = a_rcA.x - a_rcB.x;
    TFLOAT fDZ = a_rcA.z - a_rcB.z;
    return fDZ * fDZ + (fDX * fDX + fDY * fDY);
}

extern TINT g_iFollowAllPlayers;

static inline TVector4 GetRespawnPos(APlayerEntity *a_pPlayer) { return a_pPlayer->m_vTeleportPosition; }

typedef T2DList<ACameraTargetNode> TFadeList;

void ACameraShake::Init(const TVector4 &a_rcVec, TFLOAT a_fStart, TFLOAT a_fDuration, TINT a_iMode, TFLOAT a_fUnk14, TFLOAT a_fUnk18)
{
    m_vPosition = a_rcVec;
    m_fTime = 0.0f;
    m_fStart = a_fStart;
    m_fNearDistance = a_fUnk14;
    m_fDurationSq = a_fUnk18 * a_fUnk18;
    m_fDuration = a_fDuration;
    m_iMode = a_iMode;
    m_fFarDistance = a_fUnk18;
    m_fValue = 0.0f;
}

TBOOL ACameraShake::Update(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    if (m_fTime > m_fDuration)
        return 0;
    if (m_iMode != 0) {
        TFLOAT fRatio = 1.0f - m_fTime / m_fDuration;
        if (m_iMode == 2)
            fRatio = fRatio * fRatio;
        m_fValue = m_fStart * fRatio;
    } else {
        m_fValue = m_fStart;
    }
    return 1;
}

ACameraController::ACameraController(ACameraWorldView *a_pWorld)
    : m_iMode(0),
      m_pCamera(TNULL),
      m_pWorld(a_pWorld),
      m_iFreeMode(0),
      m_iTeleported(1),
      m_fUnk17C(1.0f),
      m_fUnk180(0.0f),
      m_fUnk184(4.5f),
      m_vEye(TVector4::VEC_ZERO),
      m_vLookAt(TVector4::VEC_ZERO),
      m_vPan(TVector2::VEC_ZERO),
      m_iCarriesEntity(0),
      m_pCarriedEntity(TNULL),
      m_iNumShakes(0),
      m_iNumPushDirections(0),
      m_iPreviousCamera(-1),
      m_iCurrentCamera(-1),
      m_fMoveSpeed(3.0f),
      m_iArea(-1),
      m_oConsoleVar540("time_90", 0.6f),
      m_fRegionBlend(0.0f)
{
    TPString8 oName;
    if (g_oTheApp.m_iPR == 1)
        oName = TPString8::Create(TStringPools::GetTPString8Pool(), "ss_cam_pr", TNULL);
    else
        oName = TPString8::Create(TStringPools::GetTPString8Pool(), "ss_cam", TNULL);

    AAnimatableObjectManagerView *pTable = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pTable->FindType(&oName);
    if (pFound == TNULL) {
        m_pAnimatable = pTable->CreateObjectFromModel(oName.GetString8().m_pBuffer, (TINT)this, 0);
        if (m_pAnimatable != TNULL) {
            TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
            m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
        }
    } else {
        m_pAnimatable = pTable->CreateObjectFromType(pFound, (TINT)this, 0);
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
    }
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        oModel->m_pSceneObject->SetEuler(TVector3(g_fHalfPi, 0.0f, 0.0f));
    }
    m_oListener1C0.Connect(&m_pAnimatable->m_oEventEmitter, this, AnimationEventCallback, 0);
    for (TINT i = 0; i < 20; i++) {
        ACameraTargetNode *pNode = new ACameraTargetNode();
        m_oFreeNodes.PushBack(pNode);
    }
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        m_iSequenceBone = oModel->GetBone(TString8("ss_cam", TNULL));
    }

    pFound = pTable->FindType(&s_strFlyThru.m_oString);
    if (pFound == TNULL) {
        const TString8 *pString = s_strFlyThru.m_oString.GetPtr() ? &s_strFlyThru.m_oString.GetPtr()->m_oString : &TPString8::ms_sEmpty;
        m_pCameraAnimatable = pTable->CreateObjectFromModel((const TCHAR *)*pString, (TINT)this, 0);
    } else {
        m_pCameraAnimatable = pTable->CreateObjectFromType(pFound, (TINT)this, 0);
    }
    {
        TRef<AModelInstance> oModel = m_pCameraAnimatable->GetModelRef();
        m_iCameraBone = oModel->GetBone(TString8("ss_cam", TNULL));
    }
    m_pCameraAnimatable->SetVisible(0);
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel = m_pCameraAnimatable->GetModelRef();
        oModel->GetMatrix(oMatrix);
    }
    oMatrix.RotateX2(-g_fHalfPi);
    {
        TRef<AModelInstance> oModel = m_pCameraAnimatable->GetModelRef();
        oModel->SetMatrix(oMatrix);
    }
    m_pFlyThroughAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    m_fFlyThroughTime = 0.0f;
    m_iUnk528 = 0;
    m_vCentreVelocity.Set(TVector3::VEC_ZERO);
    for (TINT i = 3; i >= 0; i--)
        m_aiVibrations[i] = -1;
}

ACameraController::~ACameraController()
{
    m_oFreeNodes.DeleteAll();
    m_oFadingOut.DeleteAll();
    m_oSeeThrough.DeleteAll();
    m_oFadingIn.DeleteAll();
    m_oListener1C0.Disconnect();
    if (m_pCameraAnimatable) {
        {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pCameraAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oSet->RemoveAnimation(m_pFlyThroughAnimation);
        }
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pCameraAnimatable);
    }
    if (m_pFlyThroughAnimation)
        delete m_pFlyThroughAnimation;
}

void ACameraController::Tick(TFLOAT a_fDeltaTime)
{
    switch (m_iMode) {
    case 1:
        UpdateAverageMode(a_fDeltaTime);
        break;
    case 0:
        UpdateCarriedEntity(a_fDeltaTime);
        // fall through
    case 2: {
        TVector4 vOldPosition = m_vLookAt;
        UpdateFollowMode(a_fDeltaTime);
        if (m_iMode == 2) {
            TVector4 vMove = m_vLookAt - vOldPosition;
            if (vMove.MagnitudeSq() >= g_fEpsilon) {
                for (TINT i = 0; i < m_iNumPushDirections; i++) {
                    TFLOAT fDot = TVector4::DotProduct3(vMove, m_aPushDirections[i]);
                    if (fDot <= 0.0f) {
                        TVector4 vPush = m_aPushDirections[i] * -fDot;
                        m_vLookAt.Add(vPush);
                    }
                }
            }
        }
        break;
    }
    case 3:
        UpdateFlyThroughMode(a_fDeltaTime);
        break;
    case 4:
        UpdateAnimationMode(a_fDeltaTime);
        break;
    case 5:
        break;
    }

    for (TINT i = 0; i < m_iNumShakes; i++) {
        if (m_aShakes[i].Update(a_fDeltaTime) == 0) {
            if (i < m_iNumShakes - 1) {
                m_aShakes[i] = m_aShakes[m_iNumShakes - 1];
                i--;
            }
            m_iNumShakes--;
        }
    }
    ApplyShakes();
    UpdateSeeThroughEntities(a_fDeltaTime);
    m_iNumPushDirections = 0;
}

void ACameraController::UpdateCarriedEntity(TFLOAT)
{
    if (m_iCarriesEntity != 0) {
        ANTWorldEntity *pEntity = m_pCarriedEntity;
        ACamera *pCamera = (ACamera *)m_pCamera;
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        pEntity->SetPosition(rPosition + pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * 4.0f);
    }
    TMatrix44 oMatrix = ((ACamera *)m_pCamera)->GetMatrix();
    oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).Normalise();
    oMatrix.AsBasisVector4(BASISVECTOR_UP).Normalise();
    oMatrix.AsBasisVector4(BASISVECTOR_FORWARD).Normalise();
    ((ACamera *)m_pCamera)->SetMatrix(oMatrix);
}

void ACameraController::UpdateAverageMode(TFLOAT)
{
    if (m_pCamera == TNULL)
        return;
    TVector4 vSum = TVector4::VEC_ZERO;
    TVector4 vTarget = TVector4::VEC_ZERO;
    TUINT iCount = 0;
    for (TUINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (pPlayer != TNULL) {
            if (pPlayer->IsPlayerControlled() != 0 || (pPlayer->IsDead() != 0 && IsNotId4(pPlayer) == 1)) {
                iCount++;
                vSum.Add(pPlayer->m_vTranslation);
            }
        }
    }
    vSum.Divide((TFLOAT)iCount);
    vTarget = vSum;
    vTarget.z -= g_fCameraLookAbove;
    vTarget.y -= g_fCameraLookAbove;
    ((ACamera *)m_pCamera)->LookAtPoint(vTarget, vSum);
}

void ACameraController::UpdateFollowMode(TFLOAT a_fDeltaTime)
{
    if (m_pCamera == TNULL)
        return;
    static TVector4 s_vPosition = ((ACamera *)m_pCamera)->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    static TFLOAT s_fFOV;
    static TFLOAT s_fCameraBlend;
    static TFLOAT s_fPlayersRadius;
    static TVector4 s_vPlayersCentre;
    static TINT s_iFirstCamera;
    static TINT s_iSecondCamera;
    TINT iResult = GetPlayersCentre(a_fDeltaTime, &s_vPlayersCentre, &s_fPlayersRadius);
    TINT iIndex = FindRegion(m_pWorld, &s_vPlayersCentre);
    if (iIndex != -1) {
        UpdateAreaBlend(a_fDeltaTime, iIndex, &s_fFOV);
    } else {
        TINT *piFirst = &s_iFirstCamera;
        TINT *piSecond = &s_iSecondCamera;
        *piFirst = iIndex;
        *piSecond = iIndex;
        m_iArea = iIndex;
        TINT iKind = FindCameras(&m_vLookAt, piFirst, &s_fCameraBlend);
        if (iKind == 2)
            UpdateBetweenPaths(a_fDeltaTime, s_fPlayersRadius, *piFirst, *piSecond, iResult, &s_fFOV, s_fCameraBlend);
        else if (iKind == 1)
            UpdateOnPath(a_fDeltaTime, s_fPlayersRadius, *piFirst, iResult, &s_fFOV);
    }
    if (m_iTeleported == 0) {
        MoveTowardsWanted(a_fDeltaTime, &s_vPosition, &s_fFOV);
    } else {
        s_vPosition = m_vEye;
        m_iTeleported = 0;
        g_pLevelPieceManager->m_iUnk50 = 0;
    }
    if (m_iMode == 2) {
        ((ACamera *)m_pCamera)->LookAtPoint(m_vEye, m_vLookAt);
        ((ACamera *)m_pCamera)->m_oMatrix.m_fFOV = s_fFOV;
    }
}

void ACameraController::UpdateFlyThroughMode(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    m_pAnimatable->GetModelRef()->GetSkeletonInstance()->UpdateState();
    TBOOL bAnimating = m_pAnimatable->m_oAnimations.GetMainAnimation() != TNULL ? 1 : 0;
    if (bAnimating) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
            oModel->GetBoneMatrix(m_iSequenceBone, oMatrix);
        }
        ((ACamera *)m_pCamera)->SetMatrix(oMatrix);
    }
}

void ACameraController::SetCamera(ACamera *a_pCamera)
{
    if (m_pCamera != TNULL) {
        m_pCamera = (ACameraView *)a_pCamera;
        return;
    }
    TVector4 vPosition(-5.0f, 0.0f, 0.0f, 1.0f);
    m_pCamera = (ACameraView *)a_pCamera;
    TVector4 vTarget(5.0f, 0.0f, 0.0f, 1.0f);
    a_pCamera->LookAtPoint(vPosition, vTarget);
}

void ACameraController::SetMode(TINT a_iMode)
{
    if (m_iMode == a_iMode)
        return;
    if (m_iMode == 0 && m_iCarriesEntity != 0) {
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        m_iCarriesEntity = m_iMode;
        m_pCarriedEntity = (ANTWorldEntity *)m_iMode;
        TeleportAIPlayers(pPlayers);
    }
    m_iMode = a_iMode;
    switch (a_iMode) {
    case 0:
    case 5:
        g_pGUISystem->m_pScreen->SetPointerVisible(0);
        break;
    case 2:
        m_iTeleported = 1;
        g_pGUISystem->m_pScreen->SetPointerVisible(1);
        break;
    default:
        g_pGUISystem->m_pScreen->SetPointerVisible(1);
        break;
    }
    if (m_iMode != 4)
        m_pCameraAnimatable->SetVisible(0);
}

void ACameraController::SetFreeMode(TINT a_iUnk)
{
    m_iFreeMode = a_iUnk;
    if (a_iUnk != 0)
        SetMode(2);
}

static inline void CopyCameraAxis(TVector4 &a_rDirection, const TVector4 &a_rAxis)
{
    a_rDirection = a_rAxis;
    a_rDirection.w = 1.0f;
}

void ACameraController::MoveBack(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pCamera;
    if (pCamera != TNULL) {
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vDirection;
        CopyCameraAxis(vDirection, pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD));
        TVector4 vNew = rPosition - (vDirection * g_fDebugCameraSpeed) * a_fValue;
        ((ACamera *)m_pCamera)->m_oMatrix.m_mMatrix.SetTranslation(vNew);
    }
}

void ACameraController::MoveForward(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pCamera;
    if (pCamera != TNULL) {
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vDirection;
        CopyCameraAxis(vDirection, pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD));
        TVector4 vNew = rPosition + (vDirection * g_fDebugCameraSpeed) * a_fValue;
        ((ACamera *)m_pCamera)->m_oMatrix.m_mMatrix.SetTranslation(vNew);
    }
}

void ACameraController::MoveLeft(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pCamera;
    if (pCamera != TNULL) {
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vDirection;
        CopyCameraAxis(vDirection, pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_RIGHT));
        TVector4 vNew = rPosition - (vDirection * g_fDebugCameraSpeed) * a_fValue;
        ((ACamera *)m_pCamera)->m_oMatrix.m_mMatrix.SetTranslation(vNew);
    }
}

void ACameraController::MoveRight(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pCamera;
    if (pCamera != TNULL) {
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vDirection;
        CopyCameraAxis(vDirection, pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_RIGHT));
        TVector4 vNew = rPosition + (vDirection * g_fDebugCameraSpeed) * a_fValue;
        ((ACamera *)m_pCamera)->m_oMatrix.m_mMatrix.SetTranslation(vNew);
    }
}

void ACameraController::SetPan(const TVector2 &a_rAxes)
{
    if (m_iMode == 0)
        m_vPan = a_rAxes;
}

void ACameraController::TurnCamera(TFLOAT a_fValue)
{
    if (m_pCamera != TNULL)
        ((ACamera *)m_pCamera)->RotateAroundWorldUp(-a_fValue);
}

void ACameraController::TiltCamera(TFLOAT a_fValue)
{
    if (m_pCamera != TNULL)
        ((ACamera *)m_pCamera)->RotateAroundRight(-a_fValue, 0.01f);
}

TBOOL ACameraController::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    static TFLOAT s_fSavedFOV = DegToRad(60.0f);
    TBOOL bResult = ANTWorldEntityAnimated::SetInSequence(a_iStart, a_pSeq, a_iActor);
    if (a_iStart != 0) {
        SetMode(3);
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.RotateY(DegToRad(180.0f));
        SetMatrix(oMatrix);
        SetVisible(0);
        ACamera *pCamera = (ACamera *)m_pCamera;
        g_fSavedFogEnd = g_pRenderer->m_fFogEnd;
        s_fSavedFOV = pCamera->m_oMatrix.m_fFOV;
        pCamera->m_oMatrix.m_fFOV = DegToRad(60.0f);
    } else {
        g_pRenderer->m_fFogEnd = g_fSavedFogEnd;
        ((ACamera *)m_pCamera)->m_oMatrix.m_fNear = 1.0f;
        SetMode(2);
        m_iTeleported = 1;
        SetVisible(0);
        ((ACamera *)m_pCamera)->m_oMatrix.m_fFOV = s_fSavedFOV;
    }
    return bResult;
}

TBOOL ACameraController::AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<ACameraController *>(a_pCaller)->HandleAnimationEvents(a_pOwner, static_cast<AAnimationEventsView *>(a_pData));
}

TBOOL ACameraController::HandleAnimationEvents(void *a_pOwner, AAnimationEventsView *a_pData)
{
    TINT iCount = a_pData->GetCount();
    for (TINT i = 0; i < iCount; i++) {
        AAnimationEventView *pEntry = &a_pData->m_aEntries[i];
        switch (pEntry->m_iType) {
        case 0:
            Unk7F07196C(a_pOwner, pEntry);
            break;
        case 1:
            Unk7F071970(a_pOwner, pEntry);
            break;
        case 2:
            Unk7F071974(a_pOwner, pEntry->m_pBreakpoint);
            break;
        }
    }
    return 1;
}

void ACameraController::Unk7F07196C(void *, void *) {}

void ACameraController::Unk7F071970(void *, void *) {}

void ACameraController::Unk7F071974(void *, void *) {}

TINT ACameraController::FindCameras(const TVector4 *a_pPosition, TINT *a_piOut, TFLOAT *a_pfOut)
{
    TFLOAT afBest[2];
    afBest[0] = g_fMaxFloat;
    TINT iResult = 0;
    afBest[1] = g_fMaxFloat;
    TUINT uiArea = 0;
    TUINT uiAreas = m_pWorld->m_uiAreaCount;
    while (uiArea < uiAreas) {
        if (m_pWorld->m_pAreas[uiArea].ContainsPoint(a_pPosition) != 0)
            break;
        uiArea++;
    }
    TINT iNodes;
    if (uiArea >= uiAreas) {
        iNodes = m_pWorld->m_iNodeCount;
        TINT j;
        for (j = 0; j < iNodes; j++) {
            if (m_pWorld->GetCamera(j, 0)->m_iCameraType != 3
                && ((m_pWorld->GetCamera(j, 0)->m_iCameraType != 4 && m_pWorld->GetCamera(j, 0)->m_iCameraType != 5)
                    || m_pWorld->GetCamera(j, 0)->m_iArea == 0)) {
                TFLOAT fD = DistanceSq3(*a_pPosition, m_pWorld->GetCamera(j, 0)->m_vTarget);
                if (fD < afBest[0]) {
                    a_piOut[0] = j;
                    iResult = 1;
                    afBest[0] = fD;
                }
            }
        }
        for (j = 0; j < iNodes; j++) {
            if (j != a_piOut[0] && m_pWorld->GetCamera(j, 0)->m_iCameraType != 3
                && ((m_pWorld->GetCamera(j, 0)->m_iCameraType != 4 && m_pWorld->GetCamera(j, 0)->m_iCameraType != 5)
                    || m_pWorld->GetCamera(j, 0)->m_iArea == 0)) {
                TFLOAT fD = DistanceSq3(*a_pPosition, m_pWorld->GetCamera(j, 0)->m_vTarget);
                if (fD < afBest[1]) {
                    a_piOut[1] = j;
                    iResult = 2;
                    afBest[1] = fD;
                }
            }
        }
    } else {
        ACameraArea *pArea = &m_pWorld->m_pAreas[uiArea];
        TINT iNeighbours = pArea->m_oNeighbours.GetCount();
        iNodes = m_pWorld->m_iNodeCount;
        TINT j;
        TINT n;
        for (j = 0; j < iNodes; j++) {
            if (m_pWorld->GetCamera(j, 0)->m_iArea == pArea->m_iArea) {
                TFLOAT fD = DistanceSq3(*a_pPosition, m_pWorld->GetCamera(j, 0)->m_vTarget);
                if (fD < afBest[0]) {
                    a_piOut[0] = j;
                    iResult = 1;
                    afBest[0] = fD;
                }
            }
        }
        for (n = 0; n < iNeighbours; n++) {
            ACameraArea *pOther = &m_pWorld->m_pAreas[pArea->m_oNeighbours.m_aiItems[n]];
            for (j = 0; j < iNodes; j++) {
                if (m_pWorld->GetCamera(j, 0)->m_iCameraType != 3 && m_pWorld->GetCamera(j, 0)->m_iArea == pOther->m_iArea) {
                    TFLOAT fD = DistanceSq3(*a_pPosition, m_pWorld->GetCamera(j, 0)->m_vTarget);
                    if (fD < afBest[0]) {
                        a_piOut[0] = j;
                        iResult = 1;
                        afBest[0] = fD;
                    }
                }
            }
        }
        for (j = 0; j < iNodes; j++) {
            if (j != a_piOut[0] && m_pWorld->GetCamera(j, 0)->m_iCameraType != 3 && m_pWorld->GetCamera(j, 0)->m_iArea == pArea->m_iArea) {
                TFLOAT fD = DistanceSq3(*a_pPosition, m_pWorld->GetCamera(j, 0)->m_vTarget);
                if (fD < afBest[1]) {
                    a_piOut[1] = j;
                    iResult = 2;
                    afBest[1] = fD;
                }
            }
        }
        for (n = 0; n < iNeighbours; n++) {
            ACameraArea *pOther = &m_pWorld->m_pAreas[pArea->m_oNeighbours.m_aiItems[n]];
            for (j = 0; j < iNodes; j++) {
                if (j != a_piOut[0] && m_pWorld->GetCamera(j, 0)->m_iCameraType != 3 && m_pWorld->GetCamera(j, 0)->m_iArea == pOther->m_iArea) {
                    TFLOAT fD = DistanceSq3(*a_pPosition, m_pWorld->GetCamera(j, 0)->m_vTarget);
                    if (fD < afBest[1]) {
                        a_piOut[1] = j;
                        iResult = 2;
                        afBest[1] = fD;
                    }
                }
            }
        }
    }
    if (iResult == 2)
        *a_pfOut = 1.0f - afBest[0] / (afBest[0] + afBest[1]);
    return iResult;
}

void ACameraController::AddShake(TINT a_iMode, TFLOAT a_fStart, TFLOAT a_fDuration)
{
    if (m_iNumShakes < 10) {
        m_aShakes[m_iNumShakes].Init(TVector4::VEC_ZERO, a_fStart, a_fDuration, a_iMode, 1.8446743e19f, 1.8446743e19f);
        m_iNumShakes++;
    }
}

void ACameraController::ApplyShakes()
{
    if (m_iNumShakes > 0) {
        TVector3 vShake;
        TVector4 vDelta;
        TFLOAT fTotal = 0.0f;
        TVector4 vCamera = ((ACamera *)m_pCamera)->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TINT i;
        for (i = 0; i < m_iNumShakes; i++) {
            ACameraShake *pShake = &m_aShakes[i];
            vDelta = pShake->m_vPosition;
            vDelta.x = vDelta.x - vCamera.x;
            vDelta.y = vDelta.y - vCamera.y;
            vDelta.z = vDelta.z - vCamera.z;
            TFLOAT fMagnitudeSq = vDelta.MagnitudeSq();
            if (fMagnitudeSq < pShake->m_fDurationSq) {
                TFLOAT fDistance = __ieee754_sqrtf(fMagnitudeSq);
                if (fDistance < pShake->m_fNearDistance)
                    fTotal += pShake->m_fValue;
                else
                    fTotal += pShake->m_fValue * __ieee754_sqrtf(1.0f - (fDistance - pShake->m_fNearDistance) / (pShake->m_fFarDistance - pShake->m_fNearDistance));
            }
        }
        TRandom &rRandom = TSingleton<ARandom>::ms_pSingleton->m_oRandom;
        vShake.z = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        vShake.x = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        vShake.y = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.RotateX2(vShake.x);
        oMatrix.RotateZ2(vShake.y);
        oMatrix.RotateY2(-vShake.z);
        ((ACamera *)m_pCamera)->SetShakeMatrix(oMatrix);
        for (TINT j = 0; j <= 3; j++) {
            if (m_aiVibrations[j] == -1)
                m_aiVibrations[j] = AVibrationManager_PlayByStrength(AVibrationManager::ms_pSingleton, j, 2, 2, 1, 1);
        }
        return;
    }
    for (TINT i = 0; i < 4; i++) {
        if (m_aiVibrations[i] != -1) {
            AVibrationManager::ms_pSingleton->Stop(m_aiVibrations[i]);
            m_aiVibrations[i] = -1;
        }
    }
}

// The entities the camera sees through are faded out: the nodes in the lists at
// 0x3C4 (touched, fading to 0.2), 0x3CC (faded) and 0x3D4 (fading back in).
void ACameraController::UpdateSeeThroughEntities(TFLOAT a_fDeltaTime)
{
    ACameraTargetNode *pNode;
    TFadeList::Iterator itNode;
    TFadeList::Iterator itEnd;
    itNode = m_oFadingOut.Begin();
    itEnd = m_oFadingOut.End();
    for (; itNode != itEnd; ++itNode)
        itNode->SetTouched(0);
    itNode = m_oSeeThrough.Begin();
    itEnd = m_oSeeThrough.End();
    for (; itNode != itEnd; ++itNode)
        itNode->SetTouched(0);

    ACollisionHitList oHits;
    ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
    TFLOAT fRange = TMath::Max(1.0f, TVector4::Distance(m_vEye, m_vLookAt));
    const TFLOAT fFade = 1.0f;
    ACamera *pCamera = (ACamera *)m_pCamera;
    pWorld->CollideRay(pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD), fRange, &oHits, TNULL, TNULL, 2, -0xB1, 0x27);
    for (TINT i = 0; i < oHits.Size(); i++) {
        ANTWorldEntity *pEntity = (ANTWorldEntity *)oHits.m_aHits[i].m_iEntity;
        if (pEntity != TNULL && pEntity->TestEntityBits(2)) {
            if (pEntity->m_pSeeThroughNode == TNULL) {
                if (m_oFreeNodes.IsEmpty())
                    pNode = new ACameraTargetNode();
                else
                    pNode = m_oFreeNodes.PopBack();
                pEntity->m_pSeeThroughNode = (AToshiAnimationInterface *)pNode;
                pNode->SetEntity(pEntity);
                pNode->SetValue(fFade);
                pNode->SetTouched(1);
                m_oFadingOut.PushBack(pNode);
            } else {
                pNode = (ACameraTargetNode *)pEntity->m_pSeeThroughNode;
                pNode->SetTouched(1);
                pNode->Remove();
                m_oFadingOut.PushBack(pNode);
            }
        }
    }

    itNode = m_oFadingOut.Begin();
    while (itNode != m_oFadingOut.End()) {
        pNode = itNode;
        ++itNode;
        if (pNode->IsTouched() != 0) {
            pNode->SetValue(pNode->GetValue() - a_fDeltaTime * 4.0f);
            if (pNode->GetValue() <= 0.2f) {
                pNode->SetValue(0.2f);
                pNode->Remove();
                m_oSeeThrough.PushBack(pNode);
            }
            pNode->GetEntity()->SetOpacity(pNode->GetValue());
        } else {
            pNode->Remove();
            m_oFadingIn.PushBack(pNode);
        }
    }

    itNode = m_oSeeThrough.Begin();
    while (itNode != m_oSeeThrough.End()) {
        pNode = itNode;
        ++itNode;
        if (pNode->IsTouched() == 0) {
            pNode->Remove();
            m_oFadingIn.PushBack(pNode);
        }
        pNode->GetEntity()->SetOpacity(pNode->GetValue());
    }

    itNode = m_oFadingIn.Begin();
    while (itNode != m_oFadingIn.End()) {
        pNode = itNode;
        ++itNode;
        pNode->SetValue(pNode->GetValue() + a_fDeltaTime);
        if (pNode->GetValue() >= 1.0f) {
            pNode->GetEntity()->SetOpacity(1.0f);
            pNode->GetEntity()->m_pSeeThroughNode = TNULL;
            pNode->Remove();
            m_oFreeNodes.PushBack(pNode);
        } else {
            pNode->GetEntity()->SetOpacity(pNode->GetValue());
        }
    }
}

TFLOAT ACameraController::GetViewRadius()
{
    TFLOAT fAngle = ((ACamera *)m_pCamera)->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vEye, m_vLookAt);
    return tanf(fAngle) * fDistance * g_fViewRadiusScale;
}

const TVector4 *ACameraController::GetLookAt() { return &m_vLookAt; }

TBOOL ACameraController::StartSeqCommand(TINT a_iType, void *a_pCommand)
{
    if (a_iType == ASSeq::COMMAND_CUSTOM) {
        ASSeq::CustomCommand *pCommand = (ASSeq::CustomCommand *)a_pCommand;
        if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "changeFOV", -1) == 0) {
            TFLOAT fAngle = TStringManager::String8ToFloat(pCommand->m_szData1);
            if (fAngle < 180.0f && fAngle > 0.0f)
                ((ACamera *)m_pCamera)->m_oMatrix.m_fFOV = fAngle * 0.017453294f;
            return 1;
        }
        if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "clip", -1) == 0) {
            TFLOAT fNear = TStringManager::String8ToFloat(pCommand->m_szData1);
            TFLOAT fFar = TStringManager::String8ToFloat(pCommand->m_szData2);
            ARendererFogView *pRenderer = g_pRenderer;
            // DEADSTORE: a guess. Something stood between the pointer's load and
            // its use and left no instruction (it decides which of the two
            // pointers gets r9); nothing but the match shows what. Setting the
            // far distance twice, before and after the camera's load, matches too.
            g_pRenderer = pRenderer;
            pRenderer->m_fFogEnd = fFar;
            ((ACamera *)m_pCamera)->m_oMatrix.m_fNear = fNear;
        }
    }
    return ANTWorldEntityAnimated::StartSeqCommand(a_iType, a_pCommand);
}

TVector4 ACameraController::GetForward()
{
    TVector4 vPosition;
    CopyCameraAxis(vPosition, ((ACamera *)m_pCamera)->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD));
    return vPosition;
}

void ACameraController::SetCurrentCamera(TINT a_iA, TINT a_iB)
{
    m_iCurrentCamera = a_iA;
    if (a_iA != -1) {
        TBOOL bLinked = 1;
        if (m_pWorld->m_pLinks[a_iA].m_iLinked == 0)
            bLinked = 0;
        if (bLinked != 0) {
            TVector4 vFrom = m_pWorld->GetCamera(a_iA, 0)->m_vTarget - m_pWorld->GetCamera(a_iA, 0)->m_vEye;
            TVector4 vTo = m_pWorld->GetCamera(a_iA, 1)->m_vTarget - m_pWorld->GetCamera(a_iA, 1)->m_vEye;
            m_vCurrentOffset.Lerp3(vFrom, vTo, m_fRegionBlend);
            m_fCurrentDistance = m_vCurrentOffset.Magnitude();
            TFLOAT fTo = m_pWorld->GetCamera(a_iA, 1)->m_fFOV;
            m_fCurrentFOV = TMath::Lerp(fTo, m_pWorld->GetCamera(a_iA, 0)->m_fFOV, m_fRegionBlend);
        } else {
            TVector4 vFrom = m_pWorld->GetCamera(a_iA, 0)->m_vTarget - m_pWorld->GetCamera(a_iA, 0)->m_vEye;
            m_vCurrentOffset = vFrom;
            m_fCurrentDistance = m_vCurrentOffset.Magnitude();
            m_fCurrentFOV = m_pWorld->GetCamera(a_iA, 0)->m_fFOV;
        }
    }
    m_iPreviousCamera = a_iB;
    if (a_iB != -1) {
        TBOOL bLinked = 1;
        if (m_pWorld->m_pLinks[a_iB].m_iLinked == 0)
            bLinked = 0;
        if (bLinked != 0) {
            TVector4 vFrom = m_pWorld->GetCamera(a_iB, 0)->m_vTarget - m_pWorld->GetCamera(a_iB, 0)->m_vEye;
            TVector4 vTo = m_pWorld->GetCamera(a_iB, 1)->m_vTarget - m_pWorld->GetCamera(a_iB, 1)->m_vEye;
            m_vPreviousOffset.Lerp3(vFrom, vTo, m_fRegionBlend);
            m_fPreviousDistance = m_vPreviousOffset.Magnitude();
            TFLOAT fTo = m_pWorld->GetCamera(a_iB, 1)->m_fFOV;
            m_fPreviousFOV = TMath::Lerp(fTo, m_pWorld->GetCamera(a_iB, 0)->m_fFOV, m_fRegionBlend);
        } else {
            TVector4 vFrom = m_pWorld->GetCamera(a_iB, 0)->m_vTarget - m_pWorld->GetCamera(a_iB, 0)->m_vEye;
            m_vPreviousOffset = vFrom;
            m_fPreviousDistance = m_vPreviousOffset.Magnitude();
            m_fPreviousFOV = m_pWorld->GetCamera(a_iB, 0)->m_fFOV;
        }
    }
}

const TVector4 *ACameraController::GetLookAtPoint() { return &m_vLookAt; }

TFLOAT ACameraController::GetFarViewRadius()
{
    TFLOAT fAngle = ((ACamera *)m_pCamera)->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vEye, m_vLookAt);
    return tanf(fAngle) * fDistance * g_fFarViewRadiusScale;
}

TFLOAT ACameraController::GetExactViewRadius()
{
    TFLOAT fAngle = ((ACamera *)m_pCamera)->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vEye, m_vLookAt);
    return tanf(fAngle) * fDistance;
}

// The original has two unread words here, 0x20000000 and 0x40000000, the
// constants of a stripped function.
static TSTRIPPED TFLOAT ACameraController_Stripped(TBOOL a_bFlag) { return a_bFlag ? 1.08420217e-19f : 2.0f; }

void ACameraController::AddPoint(const TVector4 &a_rcVec)
{
    TINT iIndex = m_iNumPushDirections;
    if (iIndex < 8) {
        TVector4 *pArray = m_aPushDirections;
        m_iNumPushDirections = iIndex + 1;
        TVector4 *pDest = pArray + iIndex;
        *pDest = a_rcVec;
    }
}

TINT ACameraController::PlayFlyThrough(const TPString8 &a_rName)
{
    ANamedAnimationSet *pSet = m_pCameraAnimatable->m_oAnimations.GetNamedAnimationSet();
    TBOOL bHasAnimation = 0;
    TINT iCount = pSet->GetNumLoaded();
    for (TINT i = 0; i < iCount; i++) {
        if (pSet->GetLoaded(i)->m_oName.GetPtr() == a_rName.GetPtr())
            bHasAnimation = 1;
    }
    if (bHasAnimation == 0) {
        TBOOL bFoundName = 0;
        TINT16 iNames;
        {
            TRef<AModelInstance> oModel = m_pCameraAnimatable->GetModelRef();
            iNames = ((ASkeletonNamesView *)oModel->GetSkeleton())->m_iCount;
        }
        for (TINT i = 0; i < iNames; i++) {
            TBOOL bMatch;
            {
                TRef<AModelInstance> oModel = m_pCameraAnimatable->GetModelRef();
                const TUINT8 *pEntry = ((ASkeletonNamesView *)oModel->GetSkeleton())->m_ppNames[i];
                const TString8 *pString = a_rName.GetPtr() ? &a_rName.GetPtr()->m_oString : &TPString8::ms_sEmpty;
                const TCHAR *szName = pString->m_pBuffer;
                if (pEntry[0] == (TUINT8)TStringManager::String8Length(szName))
                    bMatch = TStringManager::String8CompareNoCase((const TCHAR *)pEntry + 1, szName, pEntry[0]) == 0;
                else
                    bMatch = 0;
            }
            if (bMatch)
                bFoundName = 1;
        }
        if (bFoundName == 0)
            return 0;
        pSet->RemoveAnimation(m_pFlyThroughAnimation);
        ANamedAnimation *pAnimation = m_pFlyThroughAnimation;
        {
            TRef<AModelInstance> oModel = m_pCameraAnimatable->GetModelRef();
            pAnimation->Create((TPString8 *)&a_rName, oModel->GetSkeleton(), *(const ANamedAnimationSettings *)&g_oDefaultAnimationSettings);
        }
        pSet->AddAnimation(m_pFlyThroughAnimation);
    }
    m_pCameraAnimatable->KillAllAnimations();
    if (m_pCameraAnimatable->PlayAnimation(a_rName) == TNULL)
        return 0;
    m_pCameraAnimatable->GetAnimationDuration(a_rName);
    m_fFlyThroughTime = 0.0f;
    m_pCameraAnimatable->SetVisible(1);
    SetMode(4);
    return 1;
}

TBOOL ACameraController::IsFlyThroughPlaying(const TPString8 &a_rName)
{
    if (m_iMode != 4)
        return 0;
    return m_pCameraAnimatable->IsPlayingAnimation(a_rName);
}

void ACameraController::UpdateAnimationMode(TFLOAT a_fDeltaTime)
{
    m_fFlyThroughTime = m_fFlyThroughTime + a_fDeltaTime;
    m_pCameraAnimatable->Update(a_fDeltaTime);
    m_pCameraAnimatable->GetModelRef()->GetSkeletonInstance()->UpdateState();
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel = m_pCameraAnimatable->GetModelRef();
        oModel->GetBoneMatrix(m_iCameraBone, oMatrix);
    }
    ((ACamera *)m_pCamera)->SetMatrix(oMatrix);
}

TFLOAT ACameraController::GetFlyThroughLength(const TPString8 &a_rName)
{
    AToshiAnimationInterface *pSet = &m_pCameraAnimatable->m_oAnimations;
    AToshiAnimationRef *pAnim = pSet->FindRef(pSet->m_llAnimRefs, a_rName);
    if (pAnim == TNULL)
        pAnim = pSet->FindRef(pSet->m_llOverlayAnimRefs, a_rName);
    return pAnim->GetDuration();
}

void ACameraController::Spring(TVector4 *a_pPosition, const TVector4 *a_pTarget, TVector4 *a_pVelocity, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TFLOAT fRatio = (a_fUnk2 * 3.75f) / a_fUnk1;
    if (fRatio >= 1.0f) {
        *a_pPosition = *a_pTarget;
        a_pVelocity->Set(0.0f, 0.0f, 0.0f, 1.0f);
        return;
    }
    TVector4 vDelta = *a_pTarget - *a_pPosition;
    TVector4 vAccel = vDelta - *a_pVelocity * 2.0f;
    a_pPosition->Add(*a_pVelocity * fRatio);
    a_pVelocity->Add(vAccel * fRatio);
}

void ACameraController::UpdatePathSpeed(TINT a_iDirection, TFLOAT a_fDeltaTime, TFLOAT a_fDistance)
{
    ACamera *pCamera = (ACamera *)m_pCamera;
    const TVector4 &rPlane = pCamera->m_aViewPlanes[1].AsVector4();
    TFLOAT fDot = Dot3(m_vLookAt, rPlane);
    TFLOAT fDistance = rPlane.w - fDot;
    if (a_fDistance > fDistance - 1.0f && a_iDirection == 1)
        m_fRegionBlend = a_fDeltaTime * 0.25f + m_fRegionBlend;
    else if (a_fDistance < fDistance - 1.5f)
        m_fRegionBlend = m_fRegionBlend - a_fDeltaTime * 0.25f;
    if (m_fRegionBlend < 0.0f)
        m_fRegionBlend = 0.0f;
    else if (m_fRegionBlend > 1.0f)
        m_fRegionBlend = 1.0f;
}

TINT ACameraController::GetPlayersCentre(TFLOAT a_fDeltaTime, TVector4 *a_pOut, TFLOAT *a_pfOut)
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    a_pOut->Set(0.0f, 0.0f, 0.0f, 1.0f);
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer != TNULL) {
            if (g_iFollowAllPlayers != 0 || IsNotId4(pPlayer) == 1) {
                if (pPlayer->m_uiFlags528 == 1) {
                    TVector4 vPosition = GetRespawnPos(pPlayer);
                    a_pOut->Add(vPosition);
                } else {
                    a_pOut->Add(pPlayer->m_vTranslation);
                }
                iCount++;
            }
        }
    }
    if (iCount == 0)
        *a_pOut = m_vLookAt;
    else
        a_pOut->Divide((TFLOAT)iCount);
    if (m_iTeleported != 0) {
        m_vLookAt = *a_pOut;
        m_vCentreVelocity.Set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    Spring(&m_vLookAt, a_pOut, &m_vCentreVelocity, m_oConsoleVar540.m_fValue, a_fDeltaTime);
    *a_pfOut = 0.0f;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer != TNULL) {
            if (g_iFollowAllPlayers != 0 || IsNotId4(pPlayer) == 1) {
                if (pPlayer->m_uiFlags528 == 0) {
                    TFLOAT fDistance = TVector4::Distance(pPlayer->m_vTranslation, m_vLookAt);
                    if (fDistance > *a_pfOut)
                        *a_pfOut = fDistance;
                }
            }
        }
    }
    return iCount > 1;
}

void ACameraController::MoveTowardsWanted(TFLOAT a_fDeltaTime, TVector4 *a_pPosition, TFLOAT *a_pfFOV)
{
    static TVector4 s_vMove;
    {
        TVector4 vTemp = m_vEye - *a_pPosition;
        s_vMove.Set(vTemp.AsVector3());
    }
    TFLOAT fLength = s_vMove.Magnitude();
    if (fLength > m_fMoveSpeed * a_fDeltaTime)
        m_fMoveSpeed = a_fDeltaTime * 0.75f + m_fMoveSpeed;
    else if (fLength < m_fMoveSpeed * a_fDeltaTime)
        m_fMoveSpeed = m_fMoveSpeed - 2.0f * a_fDeltaTime;
    if (m_fMoveSpeed > 7.0f)
        m_fMoveSpeed = 7.0f;
    else if (m_fMoveSpeed < 3.0f)
        m_fMoveSpeed = 3.0f;
    s_vMove.ClampLength(m_fMoveSpeed * a_fDeltaTime);
    {
        TVector4 vTemp = *a_pPosition + s_vMove;
        m_vEye = vTemp;
    }
    *a_pPosition = m_vEye;
    TFLOAT fFOV = ((ACamera *)m_pCamera)->m_oMatrix.m_fFOV;
    // The FOV is stored in each branch (one store after jump2 merges them);
    // the extra use keeps a_pfFOV ahead of the vector copy's pointer in
    // global allocation.
    TFLOAT fDiff = *a_pfFOV - fFOV;
    if (fDiff < 0.0f) {
        TFLOAT fLimit = -(a_fDeltaTime * DegToRad(15.0f));
        if (fDiff < fLimit)
            fDiff = fLimit;
        *a_pfFOV = fFOV + fDiff;
    } else {
        TFLOAT fLimit = a_fDeltaTime * DegToRad(15.0f);
        if (fDiff > fLimit)
            fDiff = fLimit;
        *a_pfFOV = fFOV + fDiff;
    }
}

void ACameraController::UpdateAreaBlend(TFLOAT a_fDeltaTime, TINT a_iIndex, TFLOAT *a_pfOut)
{
    ACameraArea *pArea = &m_pWorld->m_pAreas[a_iIndex];
    if (m_iArea != pArea->m_iId) {
        m_iArea = pArea->m_iId;
        m_fAreaBlend = 1.0f;
        m_vBlendEye = m_vEye;
        m_vBlendLookAt = m_vLookAt;
        m_fBlendFOV = ((ACamera *)m_pCamera)->m_oMatrix.m_fFOV;
    }
    m_fAreaBlend = m_fAreaBlend - a_fDeltaTime;
    if (m_fAreaBlend < 0.0f || m_iTeleported != 0)
        m_fAreaBlend = 0.0f;
    m_vEye.Lerp3(m_pWorld->GetCamera(m_iArea, 0)->m_vEye, m_vBlendEye, m_fAreaBlend);
    m_vLookAt.Lerp3(m_pWorld->GetCamera(m_iArea, 0)->m_vTarget, m_vBlendLookAt, m_fAreaBlend);
    *a_pfOut = TMath::Lerp(m_pWorld->GetCamera(m_iArea, 0)->m_fFOV, m_fBlendFOV, m_fAreaBlend);
}

void ACameraController::UpdateOnPath(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iNode, TINT a_iOther, TFLOAT *a_pfOut)
{
    TINT iDirection = 0;
    TBOOL bLinked = 1;
    if (m_pWorld->m_pLinks[a_iNode].m_iLinked == 0)
        bLinked = 0;
    if (bLinked != 0 && a_iOther != 0)
        iDirection = 1;
    UpdatePathSpeed(iDirection, a_fDeltaTime, a_fDistance);
    if (m_pWorld->GetCamera(a_iNode, 0)->m_iCameraType == 2 || m_pWorld->GetCamera(a_iNode, 0)->m_iCameraType == 4) {
        TVector4 *pDirection = &m_vEye;
        SetCurrentCamera(a_iNode, -1);
        pDirection->Set(m_vCurrentOffset.AsVector3());
        pDirection->Normalise();
        m_vEye.x = -m_vEye.x;
        pDirection->y = -pDirection->y;
        pDirection->z = -pDirection->z;
        pDirection->Multiply(m_fCurrentDistance);
        const TVector4 *pLookAt = &m_vLookAt;
        m_vEye.x = m_vEye.x + m_vLookAt.x;
        pDirection->y = pDirection->y + pLookAt->y;
        pDirection->z = pDirection->z + pLookAt->z;
        *a_pfOut = m_pWorld->GetCamera(a_iNode, a_iOther)->m_fFOV;
        return;
    }
    TBOOL bLinked2 = 1;
    if (m_pWorld->m_pLinks[a_iNode].m_iLinked == 0)
        bLinked2 = 0;
    if (bLinked2 != 0 && a_iOther != 0) {
        TVector4 *pFrom = &m_pWorld->GetCamera(a_iNode, 0)->m_vEye;
        m_vEye.Lerp3(*pFrom, m_pWorld->GetCamera(a_iNode, a_iOther)->m_vEye, m_fRegionBlend);
        TFLOAT fFrom = m_pWorld->GetCamera(a_iNode, 0)->m_fFOV;
        *a_pfOut = TMath::Lerp(fFrom, m_pWorld->GetCamera(a_iNode, a_iOther)->m_fFOV, m_fRegionBlend);
    } else {
        ACameraNode *pNode = m_pWorld->GetCamera(a_iNode, 0);
        m_vEye = pNode->m_vEye;
        *a_pfOut = m_pWorld->GetCamera(a_iNode, 0)->m_fFOV;
    }
    SetCurrentCamera(-1, -1);
}

void ACameraController::UpdateBetweenPaths(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iA, TINT a_iB, TINT a_iOther, TFLOAT *a_pfOut, TFLOAT a_fBlend)
{
    TINT iDirection = 0;
    if ((IsLinked(m_pWorld, a_iA) != 0 || IsLinked(m_pWorld, a_iB) != 0) && a_iOther != 0)
        iDirection = 1;
    UpdatePathSpeed(iDirection, a_fDeltaTime, a_fDistance);
    if ((m_pWorld->GetCamera(a_iA, a_iOther)->m_iCameraType == 2 || m_pWorld->GetCamera(a_iA, a_iOther)->m_iCameraType == 4)
        && (m_pWorld->GetCamera(a_iB, a_iOther)->m_iCameraType == 2 || m_pWorld->GetCamera(a_iB, a_iOther)->m_iCameraType == 4)) {
        SetCurrentCamera(a_iA, a_iB);
        *a_pfOut = TMath::Lerp(m_fPreviousFOV, m_fCurrentFOV, a_fBlend);
        TFLOAT fDistanceBlend = TMath::Lerp(m_fPreviousDistance, m_fCurrentDistance, a_fBlend);
        TVector4 vBlend;
        vBlend.Lerp3(m_vPreviousOffset, m_vCurrentOffset, a_fBlend);
        vBlend.Normalise();
        m_vEye.Set(vBlend.AsVector3());
        TVector4 *pDirection = &m_vEye;
        m_vEye.x = -m_vEye.x;
        pDirection->y = -pDirection->y;
        pDirection->z = -pDirection->z;
        pDirection->Multiply(fDistanceBlend);
        const TVector4 *pLookAt = &m_vLookAt;
        m_vEye.x = m_vEye.x + m_vLookAt.x;
        pDirection->y = pDirection->y + pLookAt->y;
        pDirection->z = pDirection->z + pLookAt->z;
        return;
    }
    TFLOAT fRest = 1.0f - a_fBlend;
    TVector4 vFirst;
    TFLOAT fFirstFOV;
    if (IsLinked(m_pWorld, a_iA) != 0 && a_iOther != 0) {
        TVector4 *pFrom = &m_pWorld->GetCamera(a_iA, 0)->m_vEye;
        vFirst.Lerp3(*pFrom, m_pWorld->GetCamera(a_iA, a_iOther)->m_vEye, m_fRegionBlend);
        TFLOAT fFrom = m_pWorld->GetCamera(a_iA, 0)->m_fFOV;
        fFirstFOV = TMath::Lerp(fFrom, m_pWorld->GetCamera(a_iA, a_iOther)->m_fFOV, m_fRegionBlend);
    } else {
        ACameraNode *pNode = m_pWorld->GetCamera(a_iA, 0);
        vFirst = pNode->m_vEye;
        fFirstFOV = m_pWorld->GetCamera(a_iA, 0)->m_fFOV;
    }
    TVector4 vSecond;
    TFLOAT fSecondFOV;
    if (IsLinked(m_pWorld, a_iB) != 0 && a_iOther != 0) {
        TVector4 *pFrom = &m_pWorld->GetCamera(a_iB, 0)->m_vEye;
        vSecond.Lerp3(*pFrom, m_pWorld->GetCamera(a_iB, a_iOther)->m_vEye, m_fRegionBlend);
        TFLOAT fFrom = m_pWorld->GetCamera(a_iB, 0)->m_fFOV;
        fSecondFOV = TMath::Lerp(fFrom, m_pWorld->GetCamera(a_iB, a_iOther)->m_fFOV, m_fRegionBlend);
    } else {
        ACameraNode *pNode = m_pWorld->GetCamera(a_iB, 0);
        vSecond = pNode->m_vEye;
        fSecondFOV = m_pWorld->GetCamera(a_iB, 0)->m_fFOV;
    }
    m_vEye.Lerp3(vFirst, vSecond, fRest);
    *a_pfOut = TMath::Lerp(fFirstFOV, fSecondFOV, fRest);
    SetCurrentCamera(-1, -1);
}


// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT ACameraController_StrippedMinusOne() { return -1.0f; }
