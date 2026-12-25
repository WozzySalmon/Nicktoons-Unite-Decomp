#ifndef GAME_AAPPLICATION_H
#define GAME_AAPPLICATION_H

#include "toshi/TApplication.h"
#include "toshi/TEvent.h"
#include "toshi/TDList.h"
#include "toshi/TString8.h"
#include "toshi/TClass.h"
#include "toshi/TSingleton.h"
#include "game/ARandom.h"
#include "game/AModelManager.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2DList.h"
#include "toshi/TTRB.h"

class AApplication;
class AGameState;

// Classes not identified yet are named after their constructor's address
// (ASoundManagerStartView), or after their instance pointer for singletons. A comment
// "vtable at 0xNN" means GCC 2.95 puts the vtable pointer there, after the data.


#include "game/ADebugDisplay.h" // at AApplication+0xD0
#include "game/AGUISystem.h"   // at AApplication+0x5C

class TPString8;
class ASoundManagerViewBase { // vtable at 0, so the data is in the derived class
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~ASoundManagerViewBase();
    virtual TBOOL Init();
    virtual void Unk5();
    virtual bool IsReady();
    virtual void Unk7();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Unk9();
    virtual void Shutdown();
};
class ASoundManagerStartView : public ASoundManagerViewBase { // 0xAAF60 bytes, at AApplication+0x48
public:
    ASoundManagerStartView() __asm__("__13ASoundManager");
    void SetCategoryVolume(const TPString8 &a_rName, TFLOAT a_fUnk, TFLOAT a_fUnk2) __asm__("SetCategoryVolume__13ASoundManagerRC9TPString8ff"); // fn_7F03D4A4
    void SetSpeakerMode(TINT a_iUnk) __asm__("SetSpeakerMode__13ASoundManageri"); // fn_7F03FD24
    void SetMasterVolume(TINT a_iUnk) __asm__("SetMasterVolume__13ASoundManageri"); // fn_7F040F0C
    TINT m_unk04[(0xAAF60 - 4) / 4];
};

// Returned by AGameStateController::GetUnk. A Toshi TObject (GetClass is its first virtual).
class AGameStateView {
public:
    TBOOL IsA(TClass *a_pClass) { return GetClass()->IsA(a_pClass); }

    virtual TClass *GetClass();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual TBOOL Unk14();
};

class AGameStateController { // 0x64 bytes, at AApplication+0x58; vtable at 0x60
public:
    AGameStateController() __asm__("__20AGameStateController");
    AGameStateView *GetUnk() __asm__("GetCurrentState__20AGameStateController");      // fn_7F011E50
    // The object at +4 is the current game state: callers of
    // fn_7F011E50 use it with AGameState's fn_7F011158 (ASSeqFade).
    AGameState *GetCurrentState() __asm__("GetCurrentState__20AGameStateController");
    TBOOL Init() __asm__("Init__20AGameStateController");                     // fn_7F0116BC
    void Update(TFLOAT a_fDeltaTime) __asm__("Update__20AGameStateControllerf"); // fn_7F01170C
    void PushState(void *a_pUnk) __asm__("PushState__20AGameStateControllerP10AGameState");   // fn_7F011918
    void Unk7F012120() __asm__("Unk7F012120__20AGameStateController");               // fn_7F012120
    void DestroyCurrentState() __asm__("DestroyCurrentState__20AGameStateController");               // fn_7F0117E8
    void ProcessInput(const TInputInterface::InputEvent *a_pEvent) __asm__("ProcessInput__20AGameStateControllerPCQ215TInputInterface10InputEvent");
    TBOOL ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pEvent) __asm__("ProcessInactiveDeviceInput__20AGameStateControllerPCQ215TInputInterface10InputEvent");
    void Shutdown() __asm__("Shutdown__20AGameStateController");                  // fn_7F011FD0
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static AGameStateController *ms_pSingleton __asm__("_t10TSingleton1Z20AGameStateController.ms_pSingleton");

    TINT m_unk00[0x5C / 4];
    AGameState *m_pCurrentState; // 0x5C
    virtual ~AGameStateController();
};

#include "game/AHudElementManager.h"
#include "game/AVibratorManager.h"  // at AApplication+0x28
#include "game/AVibrationManager.h"  // at AApplication+0x2C
// The particle effect manager (0x160 bytes, at AApplication+0x30), in
// AAnimationBreakpointParticles.h.
class AParticleManager;
#include "game/ACameraManager.h"
class AInputMapManagerStartViewBase { // vtable at 0, so the data is in the derived class
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~AInputMapManagerStartViewBase();
};
class AInputMapManagerStartView : public AInputMapManagerStartViewBase { // 0xFC bytes, at AApplication+0x3C
public:
    AInputMapManagerStartView() __asm__("__16AInputMapManager");
    TINT m_unk04[(0xFC - 4) / 4];
};
class AEntityHash; // 0x16030 bytes, at AApplication+0x44 (game/AEntityHash.h)
class ASoundBankLoaderView { // 0x38 bytes, at AApplication+0x4C; vtable at 0x34
public:
    ASoundBankLoaderView() __asm__("__16ASoundBankLoader");
    // AWeaponGhostFist reads the first eight words as floats.
    TFLOAT m_fUnk00, m_fUnk04, m_fUnk08, m_fUnk0C;
    TFLOAT m_fUnk10, m_fUnk14, m_fUnk18, m_fUnk1C;
    TINT m_unk20[(0x34 - 0x20) / 4];
    virtual ~ASoundBankLoaderView();
};
class AAnimatableObject;
class AAnimatableObjectType;

// The 0x10-byte model entries in the "Main" TRB symbol.
class TFile;

// A TSingleton (pointer at g_pAnimatableObjectManager).
class AAnimatableObjectManager : public TSingleton<AAnimatableObjectManager> { // 0x20 bytes, at AApplication+0x50
public:
    struct Entry {
        const TCHAR *m_szModel;    // 0x0
        const TCHAR *m_szAnimation; // 0x4
        TFLOAT m_fTime;            // 0x8
        TINT m_iSound;             // 0xC
    };
    struct Data {
        TINT m_iCount;             // 0x0
        Entry *m_pEntries;         // 0x4, 0x10 bytes each
    };
    AAnimatableObjectManager();
    ~AAnimatableObjectManager();                  // fn_7F021360
    TBOOL Init(const TCHAR *a_szFile); // fn_7F0213B4
    void Shutdown();                  // fn_7F021430
    void Update(TFLOAT a_fDeltaTime); // fn_7F021A80

    void DeleteTypes();
    AAnimatableObject *CreateObjectFromType(void *a_pFound, TINT a_iUnk1, TINT a_iUnk2);
    AAnimatableObject *CreateObjectFromModel(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2);
    void AddBreakpoints(AAnimatableObject *a_pObject);
    void DestroyObject(void *a_pObject);
    void *FindType(const TPString8 *a_pName);
    void AddType(TFile *a_pFile, const TCHAR *a_szName);
    void RemoveAllTypes();

    // 0x0: the empty TSingleton base still takes 4 bytes
    T2DList<AAnimatableObject> m_oList04; // 0x4: the object's node is at +4
    T2DList<AAnimatableObjectType> m_oList0C;      // 0xC
    TINT m_iPaused;            // 0x14, set from AApplication::SetUnk78
    TTRB *m_pTrb18;           // 0x18
    Data *m_pMain1C; // 0x1C, the TRB symbol "Main"
};
class AMoviePlayerView { // base of ABINKMoviePlayerView (constructor fn_7F051598); vtable at 0x20
public:
    TINT m_unk00[8];
    virtual ~AMoviePlayerView();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual TBOOL Init();
    virtual void Shutdown();
};
class ABINKMoviePlayerView : public AMoviePlayerView { // 0x180 bytes, at AApplication+0x64
public:
    static ABINKMoviePlayerView *Create() __asm__("Create__16ABINKMoviePlayer"); // fn_7F0516D4: new ABINKMoviePlayer (include/game/ABINKMoviePlayer.h)
    TINT m_unk24[(0x180 - 0x24) / 4];
};
struct AGameSettings {
    TFLOAT m_fSoundVolume;  // 0x00
    TFLOAT m_fMusicVolume;  // 0x04
    TUINT8 m_iSpeakerMode;  // 0x08
    TUINT8 m_bVibration;  // 0x09

    void SetDefaults();
    void SetSoundVolume(TFLOAT a_fValue);
    void SetMusicVolume(TFLOAT a_fValue);
    void SetSpeakerMode(TUINT8 a_iValue);
    void SetFlag(TBOOL a_bValue);
    TUINT8 GetSpeakerMode();
    TBOOL IsValid();
};
class AGameProgress { // 0x38 bytes, at AApplication+0x6C; freed without a destructor
public:
    AGameProgress() { Init(); }
    void Init();
    void ReachLevel(TINT a_iValue);

    // 0x00..0x07; in a save slot, [1] is shown with text 0x5D, [2] is the
    // level (bit 15 set: none) and bit 0 of [3] hides the percentage.
    // The last level reached: word 2, cleared (and stored back) when bit 15
    // is set.
    TINT16 GetLevel()
    {
        TINT iLevel = m_aUnk00[2];
        if (iLevel & 0x8000)
            iLevel = 0;
        m_aUnk00[2] = iLevel;
        return iLevel;
    }

    TUINT16 m_aUnk00[4];
    TUINT8 m_auiWeapons[0x10];    // 0x08..0x17: weapon state bytes
    TUINT16 m_auiWeaponTimers[0x10]; // 0x18..0x37: weapon timers
};

// One save-slot record, 0x3C bytes. The state word is at 0x0 (0xC in
// ASaveFileData) and the slot's save data follows it.
class ASaveSlot {
public:
    TINT m_iState;        // 0x0: 0 when empty
    AGameProgress m_oData; // 0x4..0x3B
};

class ASaveFileData {
public:
    void Init();
    // The main menu's save screens reach the slots through this (an inline
    // accessor: indexing m_aSlots directly folds the 0xC offset into the
    // base, not the index).
    ASaveSlot *GetSlot(TINT a_iIndex) { return &m_aSlots[a_iIndex]; }

    TINT m_iUnk0;                   // 0x0
    TUINT m_uiSize;                 // 0x4
    TUINT m_uiChecksum;                 // 0x8
    ASaveSlot m_aSlots[3]; // 0xC..0xBF
    AGameSettings m_oSettings;        // 0xC0 (0xC bytes: AFB8's screen copies it)
    TUINT8 m_uiUnlocks;                // 0xCC: bits 0 to 2 (the main menu's AUnlocksScreen counts them)
};
class ASaveFile { // 0x10 bytes, at AApplication+0x68
public:
    ASaveFile(TUINT a_uiAlignment, TUINT a_uiSize, TUINT a_uiDataOffset, TUINT a_uiHeaderSize);
    ~ASaveFile();
    void InitData();
    void InitHeader();
    void UpdateChecksum();
    TBOOL IsValid();
    TUINT32 CalculateChecksum();
    void CopyFrom(ASaveFile *a_pOther);

    TUINT m_uiSize;             // 0x00
    TUINT m_uiAllocSize;        // 0x04
    TUINT8 *m_pData;            // 0x08
    ASaveFileData *m_pSaveData;    // 0x0C
};

class ARenderer;
class ASkyDome;
class TViewport;
class TCameraObject;
class ACamera;
class TMatrix44;
class TVector3;
class TVector2;
class TQuaternion;

// An empty base like TSingleton, whose static is g_pRenderer (this unit's
// singleton keeps its address name).
class ARendererSingleton {
public:
    inline ARendererSingleton();
    inline ~ARendererSingleton();
};

class ARenderer : public ARendererSingleton { // 0x60 bytes, at AApplication+0x24; vtable at 0x5C
public:
    ARenderer();
    void Update(TFLOAT a_fDeltaTime); // fn_7F055958
    TBOOL Init();                     // fn_7F055C88
    TBOOL CreateShaders();                 // fn_7F055CD0
    void Shutdown();                  // fn_7F055FC8
    void Unk7F057484();
    // Projects a world point from the given camera object to a screen point.
    TBOOL ProjectToScreen(void *a_pCamera, TVector4 *a_pPoint, TVector4 *a_pDir);
    static void SetAmbientColour();
    static void SetSunLight();
    void CreateMainViewport();
    void RenderMainScene(TFLOAT a_fDeltaTime);
    void RenderGUIObject(TINT a_iUnk, TFLOAT a_fDeltaTime);
    static void LoadLighting(const TCHAR *a_szPath);
    static void UnloadLighting();
    void UpdateFrustumPlanes();
    void CreateLoadingScreen(const TCHAR *a_szUnk);
    void DestroyLoadingScreen();
    void ThrowFrameEvent();
    void RenderMovie(TFLOAT a_fDeltaTime);
    void SetCameraObject(const TMatrix44 *a_pMatrix, ACamera *a_pCamera);
    void ProjectToScreen(TVector3 *a_pPoint);
    void GetScreenRay(ACamera *a_pCamera, const TVector2 *a_pScreen, TVector3 *a_pOrigin, TVector3 *a_pDir);
    void GetScreenRay(const TVector3 *a_pPos, const TQuaternion *a_pRot, const TVector2 *a_pScreen,
                     TVector3 *a_pOrigin, TVector3 *a_pDir);
    void Unk7F056808(TFLOAT a_fDeltaTime);
    void GetScreenSize(TFLOAT *a_pOut);
    TBOOL IsOnScreen(TVector4 *a_pUnk1, TVector4 *a_pUnk2);
    // Where a world point is on the screen (0 on it, 1-8 the side it is
    // off, 9 at the camera); a_pScreen gets the position, kept inside the
    // margins when it is off screen.
    TINT ConvertWorldToScreenClipped(TVector4 *a_pPoint, TVector4 *a_pScreen, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fTop,
                     TFLOAT a_fBottom);
    static ARenderer *ms_pSingleton __asm__("g_pRenderer");
    TINT m_iUnk04;
    TViewport *m_pViewport;     // 0x08
    TCameraObject *m_pCameraObject; // 0x0C
    TViewport *m_pViewport2; // 0x10
    TFLOAT m_fFogEnd; // 0x14: the far fog distance (game/ASysShaderHAL.cpp)
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TINT m_iUnk20;
    TINT m_iUnk24;
    TINT m_unk28[2];
    TINT m_iUnk30;
    TGenericEmitter m_oEmitter; // 0x34
    TGenericDList m_oList;      // 0x40
    void *m_pFreedBlock; // 0x48: a block freed at shutdown
    ASkyDome *m_pSky; // 0x4C: the 0x1B0-byte object
    TBOOL m_bRenderWorld; // 0x50: TFALSE while a movie plays (the front end's movie states)
    TINT m_iUnk54;
    TINT m_iDialogAnswered; // 0x58: the front end's question dialog sets it to 1 when answered
    virtual ~ARenderer();
};

inline ARendererSingleton::ARendererSingleton() { ARenderer::ms_pSingleton = static_cast<ARenderer *>(this); }
inline ARendererSingleton::~ARendererSingleton() { ARenderer::ms_pSingleton = TNULL; }


// The loading icon (code in game/ALoadingIcon.cpp): a black picture over the
// whole screen and a spinning "LoadIcon.tga" picture in the corner.
class T2GUIRectangle;
class ALoadingIcon { // 0x18 bytes, at AApplication+0x20 until InitApp has run; vtable at 0x14
public:
    ALoadingIcon();
    TBOOL Update(TFLOAT a_fDeltaTime); // fn_7F01361C
    T2GUIRectangle *m_pBackground; // 0x0
    T2GUIRectangle *m_pIcon;       // 0x4
    TINT m_iFrame;               // 0x8: Update's frame count
    TINT m_iLibrary;               // 0xC: the "LoadIcon.ttl" texture library
    void *m_pMaterial;           // 0x10: the "LoadIcon.tga" material
    virtual ~ALoadingIcon();
};

// The game's application class. The one instance is g_oTheApp (0x800E85B8).
class AApplication : public TApplication {
public:
    AApplication();
    virtual ~AApplication();
    virtual TBOOL OnCreate(TINT argc, TCHAR **argv);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual TBOOL OnDestroy();

    void InitApp();                                 // fn_7F004424
    void ParseCommandLine(TINT argc, TCHAR **argv); // fn_7F005B50
    TBOOL CreateUnk59C4();                          // fn_7F0059C4
    TBOOL CreateUnk5A60();                          // fn_7F005A60

    void Shutdown(TBOOL a_bUnk);
    void SetUnk74(TINT a_iUnk);
    void SetUnk78(TINT a_iUnk);
    void SetUnk7C(TINT a_iUnk);
    TBOOL IsUnkReady();
    void SetUnkD0Flag(TINT a_iEnable);
    TBOOL GetUnkD0Flag();

    TBOOL CallbackAB4();
    TBOOL CallbackABC();
    void CallbackAF8();
    static TBOOL OnUnk7CEvent(AApplication *a_pApp, void *a_pUnk, bool *a_pData);
    static TBOOL InitialiseClassCallback(TClass *a_pClass, void *a_pData);

    TINT m_iFirstUpdateDone;
    ALoadingIcon *m_pLoadingIcon;
    ARenderer *m_pRenderer;
    AVibratorManager *m_pVibrators;
    AVibrationManager *m_pVibration;
    AParticleManager *m_pParticles;
    ACameraManager *m_pCameras;
    ARandom *m_pRandom;
    AInputMapManagerStartView *m_pUnk3C;
    AModelManager *m_pModels;
    AEntityHash *m_pEntityHash;
    ASoundManagerStartView *m_pSoundManager;
    ASoundBankLoaderView *m_pUnk4C;
    AAnimatableObjectManager *m_pAnimatables;
    AHudElementManager *m_pHudElements;
    AGameStateController *m_pGameStates;
    AGUISystem *m_pGUISystem;
    AInputDeviceManager *m_pInputDevices;
    ABINKMoviePlayerView *m_pMoviePlayer;
    ASaveFile *m_pSaveFile;
    AGameProgress *m_pProgress;
    TINT m_iSaveSlot;
    TINT m_unk74, m_unk78, m_iInitialised;
    TFLOAT m_fMaxFrameTime;  // the longest frame time OnUpdate passes on
    TFLOAT m_fTotalTime; // not set by the constructor
    TINT m_unk88, m_iWidth, m_iHeight, m_iFullscreen, m_iView, m_iScripted, m_iScript;
    TString8 m_strScriptPath; // set by -script: the script path without its first character
    TString8 m_strScriptName; // set by -script: the script's file name without folder and extension
    TINT m_iPR, m_iStartLevel, m_iFontLibrary, m_iDialogLibrary, m_iHudLibrary;
    ADebugDisplay *m_pDebugDisplay;
    TGenericListener m_unkD4;
};

extern AApplication g_oTheApp;

#endif
