#ifndef GAME_TUNK80195960_H
#define GAME_TUNK80195960_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk7F06FAC0.h"
#include "game/TUnk7F19D954.h"
#include "toshi/TPString8.h"
#include "toshi/TVector2.h"
#include "toshi/T2DList.h"
#include "toshi/TEvent.h"
#include "game/AConsoleVar.h"

class TUnk7F01F518;
class ANTWorldEntity;
class ACamera;
class TUnk7F022F6C;

// A 0x14-byte node of the four lists at 0x3C4 (one of them is a pool of free
// nodes that the constructor fills with 20 of them). The word at 0x10 is
// cleared while the controller scans the lists.
class TUnk7F06FAC0Node : public T2DList<TUnk7F06FAC0Node>::Node {
public:
    TUnk7F06FAC0Node() : m_pEntity(TNULL) {}
    ~TUnk7F06FAC0Node() {}
    ANTWorldEntity *m_pEntity; // 0x08: the entity (a pointer to this node is at its 0xBC)
    TFLOAT m_fValue; // 0x0C: the entity's slot 23 gets it
    TINT m_iUnk10; // 0x10: set while the entity is touched

    // TUnk80195960::UpdateSeeThroughEntities reads and writes the node through these. They
    // give the same instructions as the fields, but each call adds notes to
    // the RTL, and with them its fade loop and its last loop are over the
    // scheduler's 100-insn limit for moving code between blocks (the
    // original moves nothing in those two loops).
    TFLOAT GetValue() const { return m_fValue; }
    void SetValue(TFLOAT a_fValue) { m_fValue = a_fValue; }
    ANTWorldEntity *GetEntity() const { return m_pEntity; }
    void SetEntity(ANTWorldEntity *a_pEntity) { m_pEntity = a_pEntity; }
    TINT GetUnk10() const { return m_iUnk10; }
    void SetUnk10(TINT a_iUnk10) { m_iUnk10 = a_iUnk10; }
};
class AAnimatableObject;

// The script command Unk7F0729AC reads: three strings from 0xC (the name and
// its two values).
class TUnk7F0729ACCommand {
public:
    TUINT8 m_aUnk00[0xC];
    const TCHAR *m_szName;   // 0xC
    const TCHAR *m_szValue1; // 0x10
    const TCHAR *m_szValue2; // 0x14
};

// The object in lbl_80195858 that Unk7F0729AC writes a float to at 0x14.
class TUnk80195858Local {
public:
    TUINT8 m_aUnk00[0x14];
    TFLOAT m_fUnk14; // 0x14
};

// The camera controller whose pointer is at lbl_80195960 (ASBL1SandyEscortState
// calls it the state controller). It is an animated world entity: its
// constructor (fn_7F06FB78) starts with ANTWorldEntityAnimated's, and its code
// is in game/Unk7F06FAC0.cpp. It follows the players with the game camera
// (m_pUnk164) in one of five modes (m_iUnk160). Functions keep their
// addresses' names.
// The camera world (the constructor's argument, kept at 0x168): the scripted
// camera nodes and the areas that choose between them.
class TUnk7F06BDA4Node {
public:
    TVector4 m_vPosition; // 0x00
    TVector4 m_vLookAt;   // 0x10
    TFLOAT m_fFOV;        // 0x20
    TINT m_iUnk24;        // 0x24
    TINT m_iUnk28;        // 0x28
    TUINT8 m_aUnk2C[0x4];
};

// The list of neighbouring areas inside an area: a count and the indices.
// Its functions are defined outside the class, so they are template copies
// (fn_7F07484C is GetCount's).
template <int N>
class TUnk7F06BDA4Neighbours {
public:
    TINT GetCount() const;

    TINT m_iCount; // 0x00
    TINT m_aiItems[N]; // 0x04
};

template <int N>
TINT TUnk7F06BDA4Neighbours<N>::GetCount() const
{
    return m_iCount;
}

class TUnk7F06BDA4Area {
public:
    TBOOL ContainsPoint(const TVector4 *a_pPosition) __asm__("ContainsPoint__C18TUnk7F06A114RegionRC8TVector4");

    TINT m_iUnk00; // 0x00: matched against the nodes' 0x28
    TINT m_iId; // 0x04
    TUnk7F06BDA4Neighbours<(0x160 - 0x0C) / 4> m_oNeighbours; // 0x08
};

class TUnk7F06BDA4Link {
public:
    TUINT8 m_aUnk00[0x30];
    TINT m_iUnk30; // 0x30
    TUINT8 m_aUnk34[0x40 - 0x34];
};

class TUnk7F06BDA4World {
public:
    TUnk7F06BDA4Node *GetCamera(TINT a_iIndex, TINT a_iUnk) __asm__("GetCamera__12TUnk7F06A114ii");

    TUINT8 m_aUnk00[0x60];
    TINT m_iNodeCount; // 0x60
    TUnk7F06BDA4Link *m_pLinks; // 0x64: 0x40-byte records
    TUINT m_uiAreaCount; // 0x68
    TUnk7F06BDA4Area *m_pAreas; // 0x6C
};

class TUnk80195960;

// The empty second base of TUnk80195960, which stores the object in
// lbl_80195960 after ANTWorldEntityAnimated's constructor and clears it
// after the members' destructors, as TSingleton<T> does (its static member
// has the address name here, so it can't be TSingleton<TUnk80195960> itself).
class TUnk80195960Singleton {
public:
    TUnk80195960Singleton();
    ~TUnk80195960Singleton();
};

class TUnk80195960 : public ANTWorldEntityAnimated, public TUnk80195960Singleton {
public:
    TINT PlayFlyThrough(const TPString8 &a_rName) __asm__("fn_7F073118");
    TFLOAT GetFlyThroughLength(const TPString8 &a_rName) __asm__("fn_7F0736D4");
    TBOOL IsFlyThroughPlaying(const TPString8 &a_rName);
    void SetMode(TINT a_iUnk);
    void AddShake(TINT a_iValue, TFLOAT a_f1, TFLOAT a_f2);
    void SetPan(const class TVector2 &a_rAxes);
    // The address of m_vUnk1A0.
    const TVector4 *GetLookAt();
    // A copy of m_vUnk1A0 (ACalamitous::UpdateFacing inlines it). TSTRIPPED:
    // game/Unk7F06FAC0.cpp writes every inline member, and the original has
    // no copy.
    TVector4 GetUnk1A0() const TSTRIPPED;
    TFLOAT GetViewRadius();

    // The animation event callback connected to the listener at 0x1C0.
    static TBOOL AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL HandleAnimationEvents(void *a_pOwner, TUnk7F19D954Data *a_pData);

    // The first virtual functions of this class (slots 81..84 of lbl_80052D98;
    // the three events call 82..84, and the original defines them empty).
    virtual TVector4 GetForward() __asm__("fn_7F072AA4"); // slot 81: the camera's position with w 1
    virtual void Unk7F071974(void *a_pOwner, void *a_pData); // slot 82
    virtual void Unk7F07196C(void *a_pOwner, void *a_pData); // slot 83
    virtual void Unk7F071970(void *a_pOwner, void *a_pData); // slot 84

    // Slot 5 (a script command, a TUnk7F0729ACCommand for type 10): returns 1
    // for "changeFOV", else the result of ANTWorldEntityAnimated's slot 5.
    virtual TBOOL StartInstruction(TINT a_iType, void *a_pCommand) __asm__("fn_7F0729AC");

    // Not called outside the unit.
    TUnk80195960(TUnk7F06BDA4World *a_pWorld) __asm__("fn_7F06FB78");
    virtual ~TUnk80195960(); // slot 1: fn_7F070468
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0705A8"); // slot 11: the per-frame update
    virtual TBOOL SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3) __asm__("fn_7F07169C"); // slot 6: starts and ends the fly-through mode
    void UpdateAnimationMode(TFLOAT a_fDeltaTime) __asm__("fn_7F073538");
    void UpdateFlyThroughMode(TFLOAT a_fDeltaTime) __asm__("fn_7F070DB4");
    // Eases a_pPosition towards a_pTarget with a_pVelocity (a damped spring).
    void Spring(TVector4 *a_pPosition, const TVector4 *a_pTarget, TVector4 *a_pVelocity, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    void SetCurrentCamera(TINT a_iA, TINT a_iB) __asm__("fn_7F072B04");
    void UpdateCarriedEntity(TFLOAT a_fDeltaTime);
    void UpdateAverageMode(TFLOAT a_fDeltaTime);
    void UpdateFollowMode(TFLOAT a_fDeltaTime) __asm__("fn_7F070BCC");
    // The camera-follow helpers of UpdateFollowMode (names of their results are guesses).
    TINT GetPlayersCentre(TFLOAT a_fDeltaTime, TVector4 *a_pOut, TFLOAT *a_pfOut) __asm__("fn_7F073A44");
    void UpdateAreaBlend(TFLOAT a_fDeltaTime, TINT a_iIndex, TFLOAT *a_pfOut) __asm__("fn_7F073F6C");
    TINT FindCameras(const TVector4 *a_pPosition, TINT *a_piOut, TFLOAT *a_pfOut) __asm__("fn_7F071978");
    void UpdateBetweenPaths(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iA, TINT a_iB, TINT a_iOther, TFLOAT *a_pfOut, TFLOAT a_fBlend) __asm__("fn_7F074348");
    void UpdateOnPath(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iNode, TINT a_iOther, TFLOAT *a_pfOut) __asm__("fn_7F0740C4");
    void MoveTowardsWanted(TFLOAT a_fDeltaTime, TVector4 *a_pPosition, TFLOAT *a_pfOut);
    void ApplyShakes();
    void UpdateSeeThroughEntities(TFLOAT a_fDeltaTime) __asm__("fn_7F072400");
    void SetCamera(ACamera *a_pCamera);
    void SetFreeMode(TINT a_iUnk);
    void MoveBack(TFLOAT a_fValue) __asm__("fn_7F0710F4");
    void MoveForward(TFLOAT a_fValue) __asm__("fn_7F07123C");
    void MoveLeft(TFLOAT a_fValue) __asm__("fn_7F071384");
    void MoveRight(TFLOAT a_fValue) __asm__("fn_7F0714CC");
    void TurnCamera(TFLOAT a_fValue);
    void TiltCamera(TFLOAT a_fValue);
    TFLOAT GetFarViewRadius();
    TFLOAT GetExactViewRadius();
    const TVector4 *GetLookAtPoint();
    void AddPoint(const TVector4 &a_rcVec);
    void UpdatePathSpeed(TINT a_iDirection, TFLOAT a_fDeltaTime, TFLOAT a_fDistance);

    TUINT8 m_aUnk154[0x160 - 0x154];
    TINT m_iUnk160; // 0x160: the mode (0 to 4)
    TUnk7F01F518 *m_pUnk164; // 0x164: the camera (ACamera)
    TUnk7F06BDA4World *m_pUnk168; // 0x168: the constructor's argument
    TINT m_iUnk16C; // 0x16C
    TINT m_iUnk170; // 0x170
    TINT m_iUnk174; // 0x174: the bone "ss_cam" of the model at 0xD0
    TINT m_iUnk178; // 0x178: APropPlayerTeleport sets this when it teleports
    TFLOAT m_fUnk17C; // 0x17C
    TFLOAT m_fUnk180; // 0x180
    TFLOAT m_fUnk184; // 0x184
    TUINT8 m_aUnk188[0x190 - 0x188];
    TVector4 m_vUnk190; // 0x190
    TVector4 m_vUnk1A0; // 0x1A0: the position ADeathZone measures respawn points from (fn_7F15EED4)
    TVector2 m_vUnk1B0; // 0x1B0
    TINT m_iUnk1B8; // 0x1B8
    ANTWorldEntity *m_pUnk1BC; // 0x1BC
    TGenericListener m_oListener1C0; // 0x1C0: the animation events (AnimationEventCallback)
    TUINT8 m_aUnk1D4[0x1E0 - 0x1D4];
    TUnk7F06FAC0 m_aUnk1E0[10]; // 0x1E0: shakes
    TINT m_iUnk3C0; // 0x3C0: how many of m_aUnk1E0 are in use
    T2DList<TUnk7F06FAC0Node> m_oUnk3C4; // 0x3C4
    T2DList<TUnk7F06FAC0Node> m_oUnk3CC; // 0x3CC
    T2DList<TUnk7F06FAC0Node> m_oUnk3D4; // 0x3D4
    T2DList<TUnk7F06FAC0Node> m_oUnk3DC; // 0x3DC: the free nodes
    TUINT8 m_aUnk3E4[0x3F0 - 0x3E4];
    TVector4 m_aUnk3F0[8]; // 0x3F0
    TINT m_iUnk470; // 0x470: how many of m_aUnk3F0 are in use
    TUINT8 m_aUnk474[0x480 - 0x474];
    TINT m_iUnk480; // 0x480
    TUINT8 m_aUnk484[0x490 - 0x484];
    TVector4 m_vUnk490; // 0x490
    TFLOAT m_fUnk4A0; // 0x4A0
    TFLOAT m_fUnk4A4; // 0x4A4
    TUINT8 m_aUnk4A8[0x4B0 - 0x4A8];
    TINT m_iUnk4B0; // 0x4B0
    TUINT8 m_aUnk4B4[0x4C0 - 0x4B4];
    TVector4 m_vUnk4C0; // 0x4C0
    TFLOAT m_fUnk4D0; // 0x4D0
    TFLOAT m_fUnk4D4; // 0x4D4
    TUINT8 m_aUnk4D8[0x4E0 - 0x4D8];
    TFLOAT m_fUnk4E0; // 0x4E0
    TUINT8 m_aUnk4E4[0x4E8 - 0x4E4];
    TFLOAT m_fUnk4E8; // 0x4E8
    TUINT8 m_aUnk4EC[0x4F0 - 0x4EC];
    TVector4 m_vUnk4F0; // 0x4F0
    TVector4 m_vUnk500; // 0x500
    TFLOAT m_fUnk510; // 0x510
    TINT m_iUnk514; // 0x514
    TINT m_iUnk518; // 0x518
    AAnimatableObject *m_pUnk51C; // 0x51C
    TUnk7F022F6C *m_pUnk520; // 0x520: the named animation
    TFLOAT m_fUnk524; // 0x524
    TINT m_iUnk528; // 0x528
    TUINT8 m_aUnk52C[0x530 - 0x52C];
    TVector4 m_vUnk530; // 0x530
    AConsoleVar m_oConsoleVar540; // 0x540
    TFLOAT m_fUnk54C; // 0x54C
    TINT m_aiUnk550[4]; // 0x550

    static TUnk80195960 *ms_pSingleton __asm__("lbl_80195960");
};

inline TUnk80195960Singleton::TUnk80195960Singleton() { TUnk80195960::ms_pSingleton = static_cast<TUnk80195960 *>(this); }
inline TUnk80195960Singleton::~TUnk80195960Singleton() { TUnk80195960::ms_pSingleton = TNULL; }
inline TVector4 TUnk80195960::GetUnk1A0() const { return m_vUnk1A0; }

#endif
