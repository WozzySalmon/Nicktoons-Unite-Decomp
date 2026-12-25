#ifndef GAME_ACAMERACONTROLLER_H
#define GAME_ACAMERACONTROLLER_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/ACameraShake.h"
#include "game/AAnimationEventsView.h"
#include "toshi/TPString8.h"
#include "toshi/TVector2.h"
#include "toshi/T2DList.h"
#include "toshi/TEvent.h"
#include "game/AConsoleVar.h"

class ACameraView;
class ANTWorldEntity;
class ACamera;
class ANamedAnimation;

// A 0x14-byte node of the four lists at 0x3C4 (one of them is a pool of free
// nodes that the constructor fills with 20 of them). The word at 0x10 is
// cleared while the controller scans the lists.
class ACameraTargetNode : public T2DList<ACameraTargetNode>::Node {
public:
    ACameraTargetNode() : m_pEntity(TNULL) {}
    ~ACameraTargetNode() {}
    ANTWorldEntity *m_pEntity; // 0x08: the entity (a pointer to this node is at its 0xBC)
    TFLOAT m_fValue; // 0x0C: the entity's slot 23 gets it
    TINT m_iTouched; // 0x10: set while the entity is touched

    // ACameraController::UpdateSeeThroughEntities reads and writes the node through these. They
    // give the same instructions as the fields, but each call adds notes to
    // the RTL, and with them its fade loop and its last loop are over the
    // scheduler's 100-insn limit for moving code between blocks (the
    // original moves nothing in those two loops).
    TFLOAT GetValue() const { return m_fValue; }
    void SetValue(TFLOAT a_fValue) { m_fValue = a_fValue; }
    ANTWorldEntity *GetEntity() const { return m_pEntity; }
    void SetEntity(ANTWorldEntity *a_pEntity) { m_pEntity = a_pEntity; }
    TINT IsTouched() const { return m_iTouched; }
    void SetTouched(TINT a_iUnk10) { m_iTouched = a_iUnk10; }
};
class AAnimatableObject;

// The script command Unk7F0729AC reads: three strings from 0xC (the name and
// its two values).
class ACameraScriptCommand {
public:
    TUINT8 m_aUnk00[0xC];
    const TCHAR *m_szName;   // 0xC
    const TCHAR *m_szValue1; // 0x10
    const TCHAR *m_szValue2; // 0x14
};

// The object in g_pRenderer that Unk7F0729AC writes a float to at 0x14.
class ARendererFogView {
public:
    TUINT8 m_aUnk00[0x14];
    TFLOAT m_fFogEnd; // 0x14
};

// The camera controller whose pointer is at g_pCameraController (ASBL1SandyEscortState
// calls it the state controller). It is an animated world entity: its
// constructor (fn_7F06FB78) starts with ANTWorldEntityAnimated's, and its code
// is in game/ACameraController.cpp. It follows the players with the game camera
// (m_pCamera) in one of five modes (m_iMode). Functions keep their
// addresses' names.
// The camera world (the constructor's argument, kept at 0x168): the scripted
// camera nodes and the areas that choose between them.
class ACameraNode {
public:
    TVector4 m_vTarget; // 0x00
    TVector4 m_vEye;   // 0x10
    TFLOAT m_fFOV;        // 0x20
    TINT m_iCameraType;        // 0x24
    TINT m_iArea;        // 0x28
    TUINT8 m_aUnk2C[0x4];
};

// The list of neighbouring areas inside an area: a count and the indices.
// Its functions are defined outside the class, so they are template copies
// (fn_7F07484C is GetCount's).
template <int N>
class ACameraAreaNeighbours {
public:
    TINT GetCount() const;

    TINT m_iCount; // 0x00
    TINT m_aiItems[N]; // 0x04
};

template <int N>
TINT ACameraAreaNeighbours<N>::GetCount() const
{
    return m_iCount;
}

class ACameraArea {
public:
    TBOOL ContainsPoint(const TVector4 *a_pPosition) __asm__("ContainsPoint__C13ACameraRegionRC8TVector4");

    TINT m_iArea; // 0x00: matched against the nodes' 0x28
    TINT m_iId; // 0x04
    ACameraAreaNeighbours<(0x160 - 0x0C) / 4> m_oNeighbours; // 0x08
};

class ACameraLink {
public:
    TUINT8 m_aUnk00[0x30];
    TINT m_iLinked; // 0x30
    TUINT8 m_aUnk34[0x40 - 0x34];
};

class ACameraWorldView {
public:
    ACameraNode *GetCamera(TINT a_iIndex, TINT a_iUnk) __asm__("GetCamera__11ALevelWorldii");

    TUINT8 m_aUnk00[0x60];
    TINT m_iNodeCount; // 0x60
    ACameraLink *m_pLinks; // 0x64: 0x40-byte records
    TUINT m_uiAreaCount; // 0x68
    ACameraArea *m_pAreas; // 0x6C
};

class ACameraController;

// The empty second base of ACameraController, which stores the object in
// g_pCameraController after ANTWorldEntityAnimated's constructor and clears it
// after the members' destructors, as TSingleton<T> does (its static member
// has the address name here, so it can't be TSingleton<ACameraController> itself).
class ACameraControllerSingleton {
public:
    ACameraControllerSingleton();
    ~ACameraControllerSingleton();
};

class ACameraController : public ANTWorldEntityAnimated, public ACameraControllerSingleton {
public:
    TINT PlayFlyThrough(const TPString8 &a_rName);
    TFLOAT GetFlyThroughLength(const TPString8 &a_rName);
    TBOOL IsFlyThroughPlaying(const TPString8 &a_rName);
    void SetMode(TINT a_iUnk);
    void AddShake(TINT a_iValue, TFLOAT a_f1, TFLOAT a_f2);
    void SetPan(const class TVector2 &a_rAxes);
    // The address of m_vLookAt.
    const TVector4 *GetLookAt();
    // A copy of m_vLookAt (ACalamitous::UpdateFacing inlines it). TSTRIPPED:
    // game/ACameraController.cpp writes every inline member, and the original has
    // no copy.
    TVector4 GetLookAtCopy() const TSTRIPPED;
    TFLOAT GetViewRadius();

    // The animation event callback connected to the listener at 0x1C0.
    static TBOOL AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL HandleAnimationEvents(void *a_pOwner, AAnimationEventsView *a_pData);

    // The first virtual functions of this class (slots 81..84 of lbl_80052D98;
    // the three events call 82..84, and the original defines them empty).
    virtual TVector4 GetForward(); // slot 81: the camera's position with w 1
    virtual void Unk7F071974(void *a_pOwner, void *a_pData); // slot 82
    virtual void Unk7F07196C(void *a_pOwner, void *a_pData); // slot 83
    virtual void Unk7F071970(void *a_pOwner, void *a_pData); // slot 84

    // Slot 5 (a script command, a ACameraScriptCommand for type 10): returns 1
    // for "changeFOV", else the result of ANTWorldEntityAnimated's slot 5.
    virtual TBOOL StartInstruction(TINT a_iType, void *a_pCommand);

    // Not called outside the unit.
    ACameraController(ACameraWorldView *a_pWorld);
    virtual ~ACameraController(); // slot 1: fn_7F070468
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11: the per-frame update
    virtual TBOOL SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6: starts and ends the fly-through mode
    void UpdateAnimationMode(TFLOAT a_fDeltaTime);
    void UpdateFlyThroughMode(TFLOAT a_fDeltaTime);
    // Eases a_pPosition towards a_pTarget with a_pVelocity (a damped spring).
    void Spring(TVector4 *a_pPosition, const TVector4 *a_pTarget, TVector4 *a_pVelocity, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    void SetCurrentCamera(TINT a_iA, TINT a_iB);
    void UpdateCarriedEntity(TFLOAT a_fDeltaTime);
    void UpdateAverageMode(TFLOAT a_fDeltaTime);
    void UpdateFollowMode(TFLOAT a_fDeltaTime);
    // The camera-follow helpers of UpdateFollowMode (names of their results are guesses).
    TINT GetPlayersCentre(TFLOAT a_fDeltaTime, TVector4 *a_pOut, TFLOAT *a_pfOut);
    void UpdateAreaBlend(TFLOAT a_fDeltaTime, TINT a_iIndex, TFLOAT *a_pfOut);
    TINT FindCameras(const TVector4 *a_pPosition, TINT *a_piOut, TFLOAT *a_pfOut);
    void UpdateBetweenPaths(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iA, TINT a_iB, TINT a_iOther, TFLOAT *a_pfOut, TFLOAT a_fBlend);
    void UpdateOnPath(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iNode, TINT a_iOther, TFLOAT *a_pfOut);
    void MoveTowardsWanted(TFLOAT a_fDeltaTime, TVector4 *a_pPosition, TFLOAT *a_pfOut);
    void ApplyShakes();
    void UpdateSeeThroughEntities(TFLOAT a_fDeltaTime);
    void SetCamera(ACamera *a_pCamera);
    void SetFreeMode(TINT a_iUnk);
    void MoveBack(TFLOAT a_fValue);
    void MoveForward(TFLOAT a_fValue);
    void MoveLeft(TFLOAT a_fValue);
    void MoveRight(TFLOAT a_fValue);
    void TurnCamera(TFLOAT a_fValue);
    void TiltCamera(TFLOAT a_fValue);
    TFLOAT GetFarViewRadius();
    TFLOAT GetExactViewRadius();
    const TVector4 *GetLookAtPoint();
    void AddPoint(const TVector4 &a_rcVec);
    void UpdatePathSpeed(TINT a_iDirection, TFLOAT a_fDeltaTime, TFLOAT a_fDistance);

    TUINT8 m_aUnk154[0x160 - 0x154];
    TINT m_iMode; // 0x160: the mode (0 to 4)
    ACameraView *m_pCamera; // 0x164: the camera (ACamera)
    ACameraWorldView *m_pWorld; // 0x168: the constructor's argument
    TINT m_iFreeMode; // 0x16C
    TINT m_iUnk170; // 0x170
    TINT m_iSequenceBone; // 0x174: the bone "ss_cam" of the model at 0xD0
    TINT m_iTeleported; // 0x178: APropPlayerTeleport sets this when it teleports
    TFLOAT m_fUnk17C; // 0x17C
    TFLOAT m_fUnk180; // 0x180
    TFLOAT m_fUnk184; // 0x184
    TUINT8 m_aUnk188[0x190 - 0x188];
    TVector4 m_vEye; // 0x190
    TVector4 m_vLookAt; // 0x1A0: the position ADeathZone measures respawn points from (fn_7F15EED4)
    TVector2 m_vPan; // 0x1B0
    TINT m_iCarriesEntity; // 0x1B8
    ANTWorldEntity *m_pCarriedEntity; // 0x1BC
    TGenericListener m_oListener1C0; // 0x1C0: the animation events (AnimationEventCallback)
    TUINT8 m_aUnk1D4[0x1E0 - 0x1D4];
    ACameraShake m_aShakes[10]; // 0x1E0: shakes
    TINT m_iNumShakes; // 0x3C0: how many of m_aShakes are in use
    T2DList<ACameraTargetNode> m_oFadingOut; // 0x3C4
    T2DList<ACameraTargetNode> m_oSeeThrough; // 0x3CC
    T2DList<ACameraTargetNode> m_oFadingIn; // 0x3D4
    T2DList<ACameraTargetNode> m_oFreeNodes; // 0x3DC: the free nodes
    TUINT8 m_aUnk3E4[0x3F0 - 0x3E4];
    TVector4 m_aPushDirections[8]; // 0x3F0
    TINT m_iNumPushDirections; // 0x470: how many of m_aPushDirections are in use
    TUINT8 m_aUnk474[0x480 - 0x474];
    TINT m_iPreviousCamera; // 0x480
    TUINT8 m_aUnk484[0x490 - 0x484];
    TVector4 m_vPreviousOffset; // 0x490
    TFLOAT m_fPreviousFOV; // 0x4A0
    TFLOAT m_fPreviousDistance; // 0x4A4
    TUINT8 m_aUnk4A8[0x4B0 - 0x4A8];
    TINT m_iCurrentCamera; // 0x4B0
    TUINT8 m_aUnk4B4[0x4C0 - 0x4B4];
    TVector4 m_vCurrentOffset; // 0x4C0
    TFLOAT m_fCurrentFOV; // 0x4D0
    TFLOAT m_fCurrentDistance; // 0x4D4
    TUINT8 m_aUnk4D8[0x4E0 - 0x4D8];
    TFLOAT m_fMoveSpeed; // 0x4E0
    TUINT8 m_aUnk4E4[0x4E8 - 0x4E4];
    TFLOAT m_fAreaBlend; // 0x4E8
    TUINT8 m_aUnk4EC[0x4F0 - 0x4EC];
    TVector4 m_vBlendEye; // 0x4F0
    TVector4 m_vBlendLookAt; // 0x500
    TFLOAT m_fBlendFOV; // 0x510
    TINT m_iArea; // 0x514
    TINT m_iCameraBone; // 0x518
    AAnimatableObject *m_pCameraAnimatable; // 0x51C
    ANamedAnimation *m_pFlyThroughAnimation; // 0x520: the named animation
    TFLOAT m_fFlyThroughTime; // 0x524
    TINT m_iUnk528; // 0x528
    TUINT8 m_aUnk52C[0x530 - 0x52C];
    TVector4 m_vCentreVelocity; // 0x530
    AConsoleVar m_oConsoleVar540; // 0x540
    TFLOAT m_fRegionBlend; // 0x54C
    TINT m_aiVibrations[4]; // 0x550

    static ACameraController *ms_pSingleton __asm__("_17ACameraController.ms_pSingleton");
};

inline ACameraControllerSingleton::ACameraControllerSingleton() { ACameraController::ms_pSingleton = static_cast<ACameraController *>(this); }
inline ACameraControllerSingleton::~ACameraControllerSingleton() { ACameraController::ms_pSingleton = TNULL; }
inline TVector4 ACameraController::GetLookAtCopy() const { return m_vLookAt; }

#endif
