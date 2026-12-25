// AApplication: the game's application class (vmtext 0x7F004000-0x7F0063EC).
// Not all functions are decompiled yet; see config/GNOE78/symbols.txt.

#include <new>
// Unused here, but the original's .rodata has their strings after
// "bad_alloc": TRenderName.h's "" and "[ERROR] ..." and TTextureFactory.h's
// two TTexture...HAL names.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/T2DList.h"
#include "toshi/T2DataVector.h"
// Template members whose code is in the instance block at the end of this
// file but which header inline functions use first.
struct ASoundCommand;
struct ASoundSample;
template <> TUINT T2DList<ASoundCommand>::Size() const;
template <> T2DList<ASoundCommand>::Iterator T2DList<ASoundCommand>::Begin() const;
template <> void T2DataVector<ASoundSample>::Clear();
#include "game/AApplication.h"
#include "toshi/T2DataVector.h"
#include "game/AGameLoader.h"
#include "game/T2GUIFontManager.h"
#include "game/AJoinManager.h"
#include "game/ATokenManager.h"
#include "game/SaveLoadSKU.h"
#include "game/TResetMonitor.h"
#include "game/A2GUIRenderer.h"
#include "toshi/TDebug.h"
#include "game/TLoadingCallback.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TThread.h"
#include "toshi/T2Locale.h"
#include "game/AWeaponManager.h"
#include "game/AEntityHash.h"
#include "game/AInGameHud.h"
#include "game/T2GUITextureSectionManager.h"
#include "toshi/TRenderInterface.h"
#include "game/ASoundManager.h"
#include "game/ADiscErrorScreen.h"
#include "game/AAnimationBreakpointParticles.h"

// Functions from other files, not identified yet. C names, so they link to the
// original code's symbols.
extern "C" {
void fn_8003A4B4(void);
void fn_80025D44(TINT);
void fn_80025BA8(void);
void fn_80024ED8(void);
void fn_7F2DA810(void);
void fn_7F2D75BC(void);
void fn_80019220(TINT, TINT, TINT);
void fn_8003B4C8(TINT *, TINT);
void fn_8003A67C(void);
void fn_80041F0C(void);
TINT fn_7F245788(void) __asm__("Create__14ALocaleManager");
}
extern TBOOL (*g_pfnIsVisible)(ADebugDisplay *) __asm__("_12T2GUIElement.ms_pfnIsVisible");

class AAnimatableObjectManagerView {
public:
    TINT m_unk00[5];
    TINT m_iPaused;
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static AAnimatableObjectManagerView *ms_pSingleton __asm__("_t10TSingleton1Z24AAnimatableObjectManager.ms_pSingleton");
};

// Globals from other files, not identified yet.
// In .bss, not .sbss: bigger than 8 bytes, so it is not reached through r13.
// Declared incomplete so the compiler doesn't use small-data addressing.
class TUnk800E86DC;
extern TUnk800E86DC g_oPoolAllocators __asm__("g_aPoolAllocators"); // the first of the three

// Used by AApplication::OnCreate.
// The game's memory pools (game/AMemoryPools.cpp).
void CreatePool(TINT a_iPool);
void DestroyPool(TINT a_iPool);
extern "C" {
void CreateTGUIManager(void) __asm__("CreateTGUIManager__Fv");
void fn_7F2BA7A4(TINT);
TBOOL fn_7F2ADC30(void);
}
extern TINT g_iTextureNameCheck __asm__("_27AMaterialLibraryManagerList.ms_iTextureNameCheck");
extern TUnk800E86DC *(*g_pfnGetAllocator)();
extern TUnk800E86DC *(*g_pfnStringAllocator)();

class ATextureLibraryManager { // 0x1C bytes
public:
    ATextureLibraryManager() __asm__("__22ATextureLibraryManager");
    ~ATextureLibraryManager();                                 // fn_7F05A4C8
    TINT LoadLibrary(const TCHAR *a_szName) __asm__("LoadLibrary__22ATextureLibraryManagerPCc");         // fn_7F05A5E4
    void UnloadLibrary(TINT a_iUnk);                                          // fn_7F05A778
    void Init() __asm__("Init__22ATextureLibraryManager");                                     // fn_7F05A864
    static ATextureLibraryManager *ms_pSingleton __asm__("_t10TSingleton1Z22ATextureLibraryManager.ms_pSingleton");
    TINT m_unk00[0x1C / 4];
};


class T2GUIRootView {
public:
    void AddChildTail(ADebugDisplay *a_pUnk) __asm__("AddChildTail__12T2GUIElementP12T2GUIElement");
};
// T2GUI (made by fn_7F2BA7A4, kept in g_pT2GUI) is declared in
// game/T2GUIElement.h: a second definition here made ProDG write an empty
// object.

// Used by AApplication::OnUpdate. Singletons are named after their instance pointer.
// The scheduler (include/toshi/TScheduler.h), declared here with only what
// AApplication uses: the real header brings TTask and TNodeTree.
class TScheduler {
public:
    void Unk7F295DE0();
    void DestroyAllTasks();
    TINT m_unk00[7];
    TFLOAT m_TotalTime; // 0x1C
};
// The kernel (TKernelInterface, include/toshi/TKernelInterface.h), with
// only what AApplication uses.
class TKernelInterfaceView {
public:
    TINT m_unk00;
    TGenericEmitter m_oEmitter; // 0x4
    TScheduler *m_pScheduler;
};
extern TKernelInterfaceView *g_pKernelInterface __asm__("_t10TSingleton1Z16TKernelInterface.ms_pSingleton");

#define UNK_SINGLETON_STATICS(NAME, LABEL)                                \
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; } \
    static NAME *GetSingleton() { return ms_pSingleton; }                 \
    static NAME *ms_pSingleton __asm__(LABEL)

class AAssetStreaming {
public:
    AAssetStreaming(); // fn_7F23EF68, 0x418 bytes
    ~AAssetStreaming(); // fn_7F23EFE8
    void Update() __asm__("RunJobs__15AAssetStreaming"); // fn_7F23F04C
    UNK_SINGLETON_STATICS(AAssetStreaming, "_t10TSingleton1Z15AAssetStreaming.ms_pSingleton");
    TINT m_unk00[0x418 / 4];
};
class AModelManagerView {
public:
    void UnloadAll() __asm__("UnloadAll__13AModelManager"); // fn_7F05F45C
    void Update() __asm__("UpdateLoading__13AModelManager");      // fn_7F05F9DC
    UNK_SINGLETON_STATICS(AModelManagerView, "g_pModelManager");
};
class AMusicManager {
public:
    AMusicManager() __asm__("__13AMusicManager"); // fn_7F039DC4, 0x48 bytes
    ~AMusicManager();                  // fn_7F039E38
    void Update(TFLOAT a_fDeltaTime); // fn_7F039E8C
    UNK_SINGLETON_STATICS(AMusicManager, "_13AMusicManager.ms_pSingleton");
    TINT m_unk00[0x48 / 4];
};
class ACheatManager {
public:
    ACheatManager(); // fn_7F026E40, 0x38 bytes
    ~ACheatManager(); // fn_7F026E88
    UNK_SINGLETON_STATICS(ACheatManager, "_13ACheatManager.ms_pSingleton");
    TINT m_unk00[0x38 / 4];
};
class ALivesManager { // vtable at 0x8
public:
    ALivesManager() __asm__("__13ALivesManager"); // fn_7F1C5420, 0xC bytes
    UNK_SINGLETON_STATICS(ALivesManager, "_13ALivesManager.ms_pSingleton");
    TINT m_unk00[2];
    virtual ~ALivesManager();
};
extern "C" {
void FreeFonts() __asm__("FreeFonts__Fv");
void fn_7F2ADC38(void);
void fn_7F2BA7F0(void);
void DestroyTGUIManager(void) __asm__("DestroyTGUIManager__Fv");
void UnloadTRB(TINT *, TINT *) __asm__("UnloadTRB__FPP4TTRBPPv");
void FreeHudData(void);
}
void DestroyHitBlocks();
extern TINT g_pBossDataTRB;
extern TINT g_pBossData;

// Used by AApplication::InitApp.
class ASoundBankView { // vtable at 0x30
public:
    static ASoundBankView *Find(const TPString8 &a_rName) __asm__("Find__10ASoundBankRC9TPString8"); // fn_7F043640
    TINT m_unk00[0x30 / 4];
    virtual TBOOL Unk1();
};
// ASoundManagerView (the sound manager's singleton) is declared in
// game/ANickToonsWorldState.h, for the same reason.
class AInputMapManagerView {
public:
    void ReadControlsData() __asm__("ReadControlsData__16AInputMapManager"); // fn_7F028C7C
    UNK_SINGLETON_STATICS(AInputMapManagerView, "_t10TSingleton1Z16AInputMapManager.ms_pSingleton");
};
// game/AEntityAnimUnitTest.cpp's two free functions.
void LoadEntityData();
void UnloadEntityData();
extern TMemory::MemBlock *g_apPoolBlocks[];
extern TINT g_szEnemyBossDataFile;
extern "C" {
void LoadTRB(TINT *, TINT *, TINT) __asm__("LoadTRB__FPP4TTRBPPvPCc");
void LoadHudData(void);
void LoadFonts() __asm__("LoadFonts__Fv");
}

// The object InitApp makes last: a SaveLoadSKU (game/SaveLoadSKU.cpp) whose
// OnRemoval also calls AGameLoader::StartFrontEnd. Its vtable (0x80042AF0) and
// destructor (fn_7F006340) and OnRemoval (fn_7F006370) are in this unit.
class AStartupSaveLoad : public SaveLoadSKU {
public:
    AStartupSaveLoad() : SaveLoadSKU(g_oTheApp.m_pSaveFile, 1) {}
    virtual ~AStartupSaveLoad() {}
    virtual void OnRemoval()
    {
        SaveLoadSKU::OnRemoval();
        AGameLoader::StartFrontEnd();
    }
};

void AApplicationExit();
TUnk800E86DC *GetUnk800E86DC();
void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);

// Used by AApplication::CreateUnk59C4, which loads data\strpool.dat.
class TPString8Pool { // 0x30 bytes; loaded from data\\strpool.dat
public:
    TPString8Pool(const TCHAR *a_szFile, TINT a_iUnk, TINT a_iUnk2, TUnk800E86DC *a_pUnk, TINT a_iUnk3) __asm__("__13TPString8PoolPCciiP11T2AllocatorPv");
    // TPString8Static::InitialiseStatic(this) (toshi/TPString8Static.h).
    void InitialiseStatic() __asm__("InitialiseStatic__15TPString8StaticP13TPString8Pool");
    TINT m_unk00[0x30 / 4];
};
// Only the free list (toshi/TPString16.h would bring in <new>, whose
// "bad_alloc" string would move this unit's .rodata).
class TPooledString16 {
public:
    static TFreeList ms_oFreeList;
};

class TPString16PoolView { // 0x1C bytes
public:
    // TPString16Pool (toshi/TPString16.h).
    TPString16PoolView(TUnk800E86DC *a_pUnk) __asm__("__14TPString16PoolP11T2Allocator");
    TINT m_unk00[0x1C / 4];
};

// Used by AApplication::CreateUnk5A60: three free lists grown to 0x40 items
// (the third is TPooledString8's).
extern TFreeList g_oPooledStringList;
void CreateHitBlocks();

AApplication g_oTheApp;

AApplication::AApplication()
    : m_iFirstUpdateDone(0), m_pLoadingIcon(0), m_pRenderer(0), m_pVibrators(0), m_pVibration(0), m_pParticles(0), m_pCameras(0),
      m_pRandom(0), m_pInputMaps(0), m_pModels(0), m_pEntityHash(0), m_pSoundManager(0), m_pSoundBankLoader(0), m_pAnimatables(0),
      m_pHudElements(0), m_pGameStates(0), m_pGUISystem(0), m_pInputDevices(0), m_pMoviePlayer(0), m_pSaveFile(0), m_pProgress(0),
      m_iSaveSlot(-1), m_iInGame(0), m_iPaused(0), m_iInitialised(0), m_fMaxFrameTime(0.25f),
      m_unk88(0), m_iWidth(-1), m_iHeight(-1), m_iFullscreen(0), m_iView(0), m_iScripted(0), m_iScript(0),
      m_strScriptPath(), m_strScriptName(), m_iPR(0), m_iStartLevel(-1), m_pDebugDisplay(0)
{
    m_iFullscreen = 1;
}

TUnk800E86DC *GetUnk800E86DC()
{
    return &g_oPoolAllocators;
}

AApplication::~AApplication()
{
    delete ADiscErrorScreen::ms_pSingleton;
    delete TResetMonitor::ms_pSingleton;
}

// fn_7F0041A4
TBOOL AApplication::OnCreate(TINT argc, TCHAR **argv)
{
    new TResetMonitor(AApplicationExit);
    ParseCommandLine(argc, argv);
    TDebug_FinalPrintf("Starting Nicktoons...\n");
    g_iTextureNameCheck = 1;
    CreatePool(2);
    CreatePool(0);
    g_pfnStringAllocator = GetUnk800E86DC;
    g_pfnGetAllocator = GetUnk800E86DC;

    PrintMemInfo("1", TNULL);
    if (!CreateUnk59C4())
        return TFALSE;
    PrintMemInfo("2", TNULL);
    if (!CreateUnk5A60())
        return TFALSE;
    PrintMemInfo("3", TNULL);
    if (!CallbackAB4())
        return TFALSE;
    PrintMemInfo("4", TNULL);

    m_pRenderer = new ARenderer;
    if (!m_pRenderer->Init())
        return TFALSE;
    new ADiscErrorScreen;
    TObject::ms_oClass.RecurseTree(TNULL, TNULL, InitialiseClassCallback, TNULL);
    CreateTGUIManager();
    fn_7F2BA7A4(0x20);
    fn_7F2ADC30();
    if (!m_pRenderer->CreateShaders())
        return TFALSE;
    PrintMemInfo("7", TNULL);

    m_pGUISystem = new AGUISystem;
    if (!m_pGUISystem->Init())
        return TFALSE;
    PrintMemInfo("8", TNULL);
    g_pT2GUI->SetUnk00(new A2GUIRenderer(m_pGUISystem->m_pDisplayContext));
    new ATextureLibraryManager;
    ATextureLibraryManager::ms_pSingleton->Init();
    PrintMemInfo("9", TNULL);

    m_pLoadingIcon = new ALoadingIcon;
    return TApplication::OnCreate(argc, argv);
}

// fn_7F004424
void AApplication::InitApp()
{
    CreatePool(1);
    m_pSoundManager = new ASoundManagerStartView;
    if (!m_pSoundManager->Init())
        return;

    PrintMemInfo("sound_pre_load", TNULL);
    m_pLoadingIcon->Update(0.0f);
    ASoundManagerView::GetSingleton()->Load("Data/Sound/Sound.trb");
    PrintMemInfo("sound_post_load", TNULL);
    m_pLoadingIcon->Update(0.0f);
    m_pSoundBankLoader = new ASoundBankLoaderView;
    PrintMemInfo("sound_block", g_apPoolBlocks[1]);
    LoadEntityData();
    m_pProgress = new AGameProgress;
    m_pSaveFile = new ASaveFile(0x2000, 0x20, 0x2040, 0);
    m_pSoundManager->SetSpeakerMode(g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings.GetSpeakerMode());
    m_pSoundManager->SetMasterVolume(0xFF);
    {
        ASoundManagerStartView *pUnk = m_pSoundManager;
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), "Music");
        pUnk->SetCategoryVolume(oName, m_pSaveFile->m_pSaveData->m_oSettings.m_fMusicVolume, 0.0f);
    }
    TFLOAT fUnk = m_pSaveFile->m_pSaveData->m_oSettings.m_fSoundVolume;
    {
        ASoundManagerStartView *pUnk = m_pSoundManager;
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), "GUI");
        pUnk->SetCategoryVolume(oName, fUnk, 0.0f);
    }
    {
        ASoundManagerStartView *pUnk = m_pSoundManager;
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), "VO");
        pUnk->SetCategoryVolume(oName, fUnk, 0.0f);
    }
    {
        ASoundManagerStartView *pUnk = m_pSoundManager;
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), "InGame");
        pUnk->SetCategoryVolume(oName, fUnk, 0.0f);
    }
    new AWeaponManager;
    PrintMemInfo("10", TNULL);
    m_pLoadingIcon->Update(0.0f);
    if (!CallbackABC())
        return;

    PrintMemInfo("11", TNULL);
    m_pLoadingIcon->Update(0.0f);
    LoadTRB(&g_pBossDataTRB, &g_pBossData, g_szEnemyBossDataFile);
    LoadHudData();
    new ALivesManager;
    new ATokenManager;
    PrintMemInfo("12", TNULL);
    m_pLoadingIcon->Update(0.0f);
    new AAssetStreaming;
    PrintMemInfo("13", TNULL);
    m_pInputDevices = new AInputDeviceManager;
    if (!m_pInputDevices->Init())
        return;

    new AJoinManager;
    new ACheatManager;
    PrintMemInfo("14", TNULL);
    m_iFontLibrary = ATextureLibraryManager::ms_pSingleton->LoadLibrary("data/matlibs/gui_fonts.ttl");
    m_iDialogLibrary = ATextureLibraryManager::ms_pSingleton->LoadLibrary("data/matlibs/gui_dialogs.ttl");
    m_iHudLibrary = ATextureLibraryManager::ms_pSingleton->LoadLibrary("data/matlibs/gui_hud.ttl");
    PrintMemInfo("15", TNULL);
    m_pLoadingIcon->Update(0.0f);
    T2GUIFontManager::Open("data/gui/fonts.trb");
    T2GUITextureSectionManager::Open("data/gui/texsec.trb");
    LoadFonts();
    PrintMemInfo("16", TNULL);
    m_pLoadingIcon->Update(0.0f);
    m_pDebugDisplay = new ADebugDisplay;
    ((T2GUIRootView *)g_pT2GUI->m_pRootElement)->AddChildTail(m_pDebugDisplay);
    m_pDebugDisplay->SetAttachment(8, 8);
    m_pDebugDisplay->m_uiFlags &= ~1;
    m_pInputMaps = new AInputMapManagerStartView;
    m_pHudElements = new AHudElementManager;
    if (!m_pHudElements->Init())
        return;

    new AInGameHud;
    m_pCameras = new ACameraManager;
    if (!m_pCameras->Init())
        return;

    PrintMemInfo("17", TNULL);
    m_pVibrators = new AVibratorManager;
    if (!m_pVibrators->CreateVibrators())
        return;

    m_pVibration = new AVibrationManager;
    PrintMemInfo("18", TNULL);
    m_pGameStates = new AGameStateController;
    if (!m_pGameStates->Init())
        return;

    PrintMemInfo("19", TNULL);
    m_pParticles = new AParticleManager;
    m_pParticles->CreatePools();
    PrintMemInfo("20", TNULL);
    PrintMemInfo("21", TNULL);
    m_pLoadingIcon->Update(0.0f);
    m_pRandom = new ARandom;
    m_pModels = new AModelManager;
    m_pEntityHash = new AEntityHash;
    AInputMapManagerView::GetSingleton()->ReadControlsData();
    PrintMemInfo("23", TNULL);
    m_pAnimatables = new AAnimatableObjectManager;
    if (!m_pAnimatables->Init("data/animBPs.trb"))
        return;

    PrintMemInfo("24", TNULL);
    m_pMoviePlayer = ABINKMoviePlayerView::Create();
    if (!m_pMoviePlayer || !m_pMoviePlayer->Init())
        return;

    ASoundBankView *pGui;
    {
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), "gui");
        pGui = ASoundBankView::Find(oName);
    }
    bool bGui = !pGui->Unk1();
    ASoundBankView *pMusic;
    {
        TPString8 oName = TPString8::Create(TStringPools::GetTPString8Pool(), "music");
        pMusic = ASoundBankView::Find(oName);
    }
    bool bMusic = !pMusic->Unk1();
    if (bGui == TTRUE && bMusic == TTRUE)
        ASoundManagerView::GetSingleton()->UpdateSampleFrequencies(pGui);

    g_pKernelInterface->m_pScheduler->Unk7F295DE0();
    new AMusicManager;
    m_oKernelListener.Connect(&g_pKernelInterface->m_oEmitter, this, (TGenericListener::t_Callback)OnUnk7CEvent, 0);
    m_iInitialised = 1;
    m_pInputDevices->Update(0.1f);
    TThread::Sleep(200);
    m_pInputDevices->Update(0.1f);
    TThread::Sleep(200);
    m_pInputDevices->Update(0.1f);
    TThread::Sleep(200);
    m_pInputDevices->Update(0.1f);
    AStartupSaveLoad *pUnk = new AStartupSaveLoad;
    pUnk->CheckCardAtStart();
    AGameStateController::ms_pSingleton->PushState(pUnk);
    m_pLoadingIcon->Update(0.0f);
    TLoadingCallback::ms_pInstance->RunCallback();
    TResetMonitor::ms_pSingleton->CheckReset(1);
    PrintMemInfo("END AApplication::InitApp", TNULL);
}

// fn_7F004E14
void AApplicationExit()
{
    g_oTheApp.Shutdown(TFALSE);
}

// fn_7F004E40
void AApplication::Shutdown(TBOOL a_bUnk)
{
    if (AGameStateController::IsSingletonCreated()) {
        if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&SaveLoad::ms_oClass) == TTRUE)
            ((SaveLoadSKU *)AGameStateController::ms_pSingleton->GetCurrentState())->CancelJob();
    }
    fn_8003A4B4();
    fn_80025D44(1);
    fn_80025BA8();
    fn_80024ED8();
    fn_7F2DA810();
    fn_7F2D75BC();
    if (a_bUnk)
        fn_80019220(1, 0, 1);
    else
        fn_80019220(0, 0, 0);
}

// fn_7F004F0C
TBOOL AApplication::OnUpdate(TFLOAT a_fDeltaTime)
{
    // Limits the frame time to m_unk80 (0.25 seconds).
    if (a_fDeltaTime > m_fMaxFrameTime)
        a_fDeltaTime = m_fMaxFrameTime;
    TLoadingCallback::ms_pInstance->RunCallback();
    TResetMonitor::ms_pSingleton->CheckReset(1);
    m_fTotalTime = g_pKernelInterface->m_pScheduler->m_TotalTime;

    if (TApplication::OnUpdate(a_fDeltaTime)) {
        if (!m_iFirstUpdateDone) {
            if (!m_pLoadingIcon->Update(a_fDeltaTime)) {
                InitApp();
                delete m_pLoadingIcon;
                m_pLoadingIcon = TNULL;
                m_iFirstUpdateDone = 1;
            }
        } else {
            if (AAssetStreaming::IsSingletonCreated())
                AAssetStreaming::GetSingleton()->Update();
            if (AModelManagerView::IsSingletonCreated())
                AModelManagerView::GetSingleton()->Update();
            if (m_pInputDevices)
                m_pInputDevices->Update(a_fDeltaTime);
            if (m_pGUISystem)
                m_pGUISystem->Update(a_fDeltaTime);
            if (g_pT2GUI)
                g_pT2GUI->Update(a_fDeltaTime);
            if (AJoinManager::IsSingletonCreated())
                AJoinManager::GetSingleton()->Update(a_fDeltaTime);

            if (!m_iPaused && m_iInitialised) {
                if (m_pGameStates)
                    m_pGameStates->Update(a_fDeltaTime);
                if (m_pHudElements)
                    m_pHudElements->Update(a_fDeltaTime);
                if (m_pAnimatables)
                    m_pAnimatables->Update(a_fDeltaTime);
                if (AMusicManager::IsSingletonCreated())
                    AMusicManager::GetSingleton()->Update(a_fDeltaTime);
                if (m_pSoundManager)
                    m_pSoundManager->Update(a_fDeltaTime);
                if (m_pCameras)
                    m_pCameras->Update(a_fDeltaTime);
                if (m_pVibrators)
                    m_pVibrators->UpdateVibrators(a_fDeltaTime);
                if (m_pVibration)
                    m_pVibration->Update(a_fDeltaTime);
                if (AInGameHud::IsSingletonCreated())
                    AInGameHud::GetSingleton()->Update(a_fDeltaTime);
                if (m_pParticles)
                    m_pParticles->AddTime(a_fDeltaTime);
                if (m_pMoviePlayer)
                    m_pMoviePlayer->Update(a_fDeltaTime);
            } else {
                AGameState *pUnk = m_pGameStates->GetCurrentState();
                if (pUnk && pUnk->UpdatesWhilePaused()) {
                    AMusicManager::GetSingleton()->Update(a_fDeltaTime);
                    m_pSoundManager->Update(a_fDeltaTime);
                    m_pGameStates->Update(a_fDeltaTime);
                    if (m_pVibrators)
                        m_pVibrators->UpdateVibrators(a_fDeltaTime);
                    if (m_pVibration)
                        m_pVibration->Update(a_fDeltaTime);
                }
            }
            m_pRenderer->Update(a_fDeltaTime);
        }
        return TTRUE;
    }
    return TFALSE;
}

// fn_7F005274
TBOOL AApplication::OnDestroy()
{
    m_iInitialised = 0;
    if (TApplication::OnDestroy()) {
        if (m_iScripted) {
            m_strScriptPath.Remove(0, m_strScriptPath.Length());
            m_strScriptName.Remove(0, m_strScriptName.Length());
        }
        m_oKernelListener.Disconnect();
        delete AMusicManager::ms_pSingleton;
        if (AModelManagerView::ms_pSingleton)
            AModelManagerView::ms_pSingleton->UnloadAll();
        if (TRenderInterface::GetSingleton())
            TRenderInterface::GetSingleton()->FlushDyingResources();
        delete m_pDebugDisplay;
        m_pDebugDisplay = TNULL;
        T2GUITextureSectionManager::Close();
        FreeFonts();
        T2GUIFontManager::Close("data/gui/fonts.trb");
        fn_7F2ADC38();
        ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iFontLibrary);
        ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iDialogLibrary);
        ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iHudLibrary);
        if (m_pGameStates) {
            m_pGameStates->Shutdown();
            m_pGameStates->DestroyCurrentState();
            delete m_pGameStates;
            m_pGameStates = TNULL;
        }
        delete g_pT2GUI->GetUnk00();
        delete AInGameHud::ms_pSingleton;
        if (m_pGUISystem) {
            m_pGUISystem->Shutdown();
            m_pGUISystem->Destroy();
            delete m_pGUISystem;
            m_pGUISystem = TNULL;
        }
        if (m_pSoundManager) {
            m_pSoundManager->Shutdown();
            delete m_pSoundManager;
            m_pSoundManager = TNULL;
        }
        if (m_pSoundBankLoader) {
            delete m_pSoundBankLoader;
            m_pSoundBankLoader = TNULL;
        }
        if (m_pAnimatables) {
            m_pAnimatables->Shutdown();
            delete m_pAnimatables;
            m_pAnimatables = TNULL;
        }
        if (m_pHudElements) {
            m_pHudElements->Shutdown();
            delete m_pHudElements;
            m_pHudElements = TNULL;
        }
        delete m_pEntityHash;
        m_pEntityHash = TNULL;
        delete m_pModels;
        m_pModels = TNULL;
        delete m_pInputMaps;
        m_pInputMaps = TNULL;
        delete m_pRandom;
        m_pRandom = TNULL;
        if (m_pParticles) {
            m_pParticles->Shutdown();
            delete m_pParticles;
            m_pParticles = TNULL;
        }
        if (m_pVibrators) {
            m_pVibrators->DestroyVibrators();
            delete m_pVibrators;
            m_pVibrators = TNULL;
        }
        if (m_pVibration) {
            delete m_pVibration;
            m_pVibration = TNULL;
        }
        if (m_pCameras) {
            m_pCameras->Shutdown();
            delete m_pCameras;
            m_pCameras = TNULL;
        }
        delete ACheatManager::ms_pSingleton;
        if (m_pInputDevices) {
            m_pInputDevices->Shutdown();
            delete m_pInputDevices;
            m_pInputDevices = TNULL;
        }
        delete AJoinManager::ms_pSingleton;
        if (m_pMoviePlayer) {
            m_pMoviePlayer->Shutdown();
            delete m_pMoviePlayer;
            m_pMoviePlayer = TNULL;
        }
        g_pKernelInterface->m_pScheduler->DestroyAllTasks();
        fn_7F2BA7F0();
        DestroyTGUIManager();
        if (m_pRenderer) {
            m_pRenderer->Shutdown();
            delete m_pRenderer;
            m_pRenderer = TNULL;
        }
        delete AAssetStreaming::ms_pSingleton;
        delete ATextureLibraryManager::ms_pSingleton;
        delete AWeaponManager::ms_pSingleton;
        delete ALivesManager::ms_pSingleton;
        delete ATokenManager::ms_pSingleton;
        delete m_pSaveFile;
        m_pSaveFile = TNULL;
        delete m_pProgress;
        m_pProgress = TNULL;
        UnloadEntityData();
        UnloadTRB(&g_pBossDataTRB, &g_pBossData);
        FreeHudData();
        DestroyHitBlocks();
        CallbackAF8();
        return TTRUE;
    }
    return TFALSE;
}

// fn_7F0058C0
TBOOL AApplication::IsUnkReady()
{
    m_pGameStates->Unk7F012120();
    bool bResult = true;
    bResult &= m_pSoundManager->IsReady();
    bResult &= m_pHudElements->IsReady();
    return bResult;
}

// fn_7F00594C
void AApplication::SetUnk74(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        TINT iUnk = a_iUnk;
        fn_8003B4C8(&iUnk, 0xFFFFFF);
        fn_8003A67C();
        fn_80041F0C();
    }
    m_iInGame = a_iUnk;
}

// fn_7F00599C
void AApplication::SetUnk78(TINT a_iUnk)
{
    m_iPaused = a_iUnk;
    if (AAnimatableObjectManagerView::IsSingletonCreated())
        AAnimatableObjectManagerView::ms_pSingleton->m_iPaused = a_iUnk;
}

// fn_7F0059C4: loads data\strpool.dat
TBOOL AApplication::CreateUnk59C4()
{
    TPString8Pool *pUnk = new TPString8Pool("data\\strpool.dat", 0x400, 0, &g_oPoolAllocators, 0);
    TStringPools::ms_pInstance->SetTPString8Pool(pUnk);
    TPString16PoolView *pUnk2 = new TPString16PoolView(&g_oPoolAllocators);
    TStringPools::ms_pInstance->SetTPString16Pool((TPString16Pool *)pUnk2);
    pUnk->InitialiseStatic();
    return TTRUE;
}

// fn_7F005A60
TBOOL AApplication::CreateUnk5A60()
{
    g_oPooledStringList.SetCapacity(0x40);
    TPooledString16::ms_oFreeList.SetCapacity(0x40);
    TPooledString8::ms_oFreeList.SetCapacity(0x40);
    CreateHitBlocks();
    return TTRUE;
}

// fn_7F005AB4
TBOOL AApplication::CallbackAB4()
{
    return TTRUE;
}

// fn_7F005ABC
TBOOL AApplication::CallbackABC()
{
    if (fn_7F245788()) {
        T2Locale::ms_pSingleton->SetLanguage(0);
        return TTRUE;
    }
    return TFALSE;
}

// fn_7F005AF8
void AApplication::CallbackAF8()
{
    DestroyPool(1);
}

// fn_7F005B1C
void AApplication::SetUnk7C(TINT a_iUnk)
{
    m_iInitialised = a_iUnk;
}

// fn_7F005B24
TBOOL AApplication::OnUnk7CEvent(AApplication *a_pApp, void *a_pUnk, bool *a_pData)
{
    a_pApp->SetUnk7C(!*a_pData);
    return TTRUE;
}

// fn_7F005B50
void AApplication::ParseCommandLine(TINT argc, TCHAR **argv)
{
    for (TINT i = 0; i < argc; i++) {
        if (!TStringManager::String8CompareNoCase(argv[i], "-width") && i + 1 < argc) {
            m_iWidth = TStringManager::String8ToInt(argv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-height") && i + 1 < argc) {
            m_iHeight = TStringManager::String8ToInt(argv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-fullscreen")) {
            m_iFullscreen = 1;
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-view")) {
            m_iView = 1;
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-level")) {
            static const struct {
                const TCHAR *m_szName;
                TINT m_iLevel;
            } s_aLevels[] = {
                { "DP01", 0 }, { "DP02", 1 }, { "DP03", 2 }, { "DP04", 3 },  { "SB01", 4 },
                { "SB02", 5 }, { "SB03", 6 }, { "SB04", 7 }, { "TT01", 8 },  { "TT02", 9 },
                { "TT04", 10 }, { "JN01", 11 }, { "JN04", 12 },
            };
            for (TINT j = 0; j < 13; j++) {
                if (!TStringManager::String8CompareNoCase(argv[i + 1], s_aLevels[j].m_szName, 4)) {
                    m_iStartLevel = s_aLevels[j].m_iLevel;
                    break;
                }
            }
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-PR")) {
            m_iPR = 1;
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-script") && i + 2 < argc) {
            m_iScripted = 1;
            if (!TStringManager::String8CompareNoCase(argv[i + 1], "-DP01"))
                m_iScript = 0;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-DP02"))
                m_iScript = 1;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-DP03"))
                m_iScript = 2;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-DP04"))
                m_iScript = 3;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-TT01"))
                m_iScript = 8;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-TT02"))
                m_iScript = 9;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-TT04"))
                m_iScript = 10;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-JN01"))
                m_iScript = 11;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-JN04"))
                m_iScript = 12;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-SB01"))
                m_iScript = 4;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-SB02"))
                m_iScript = 5;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-SB03"))
                m_iScript = 6;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-SB04"))
                m_iScript = 7;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-LAB"))
                m_iScript = 14;

            m_strScriptPath.Copy(argv[i + 2]);
            m_strScriptPath.Remove(0, 1);
            TINT iSlash = m_strScriptPath.FindReverse('\\');
            m_strScriptName.Copy(m_strScriptPath);
            m_strScriptName.Remove(0, iSlash + 1);
            m_strScriptName.Remove(m_strScriptName.Length() - 4, 4);
        }
    }
}

// fn_7F005F98. InitApp passes it to TObject's TClass::RecurseTree, so it
// initialises every class.
TBOOL AApplication::InitialiseClassCallback(TClass *a_pClass, void *a_pData)
{
    if (!a_pClass->IsInitialized())
        a_pClass->Initialize();
    return TTRUE;
}

// fn_7F005FD8
void AApplication::SetUnkD0Flag(TINT a_iEnable)
{
    ADebugDisplay *pUnk = m_pDebugDisplay;
    if (pUnk) {
        if (a_iEnable == 1)
            pUnk->m_uiFlags |= 1;
        else
            pUnk->m_uiFlags &= ~1;
    }
}

// fn_7F00600C
TBOOL AApplication::GetUnkD0Flag()
{
    ADebugDisplay *pUnk = m_pDebugDisplay;
    return (pUnk && (!g_pfnIsVisible || g_pfnIsVisible(pUnk))) ? (pUnk->m_uiFlags & 1) : TFALSE;
}

// fn_7F00606C: prints the memory statistics of a memory block (the global block if TNULL).
void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock)
{
    if (!a_pMemBlock)
        a_pMemBlock = TMemory::GetSingleton()->GetGlobalBlock();
    TMemory::MemInfo oInfo;
    TMemory::GetMemInfo(oInfo, a_pMemBlock);
    TDebug_FinalPrintf("%s:\tF=%i, \tU=%i, \tH=%i, \tSH=%i, \tLH=%i\n", a_szName, oInfo.m_uiLogicTotalFree,
                oInfo.m_uiLogicTotalUsed, oInfo.m_iNumHoles, oInfo.m_uiSmallestHole, oInfo.m_uiLargestHole);
}

// Template instances. AApplication is the first unit in link order, so the
// original link step (-frepo, see tools/prodg_cc.py) put here every template
// instance that it offered and some other unit needed: 0x7F0060D4 to
// 0x7F0062E4. AApplication's own code calls none of them, so the original got
// them from inline functions in headers not found yet. They are written here
// as explicit specializations so that ProDG emits each one in place, in the
// original's address order (implicit instances would all go to the end of the
// file, after the non-template functions between them). The three that header
// inline functions use first are declared at the top of the file.
// The headers for the classes below are included here, after the functions
// above, so that they do not disturb this file's earlier .rodata.
#include "toshi/TModel.h"
#include "toshi/TStack.h"
#include "toshi/TGUIInputManager.h"
#include "toshi/T2Vector.h"
#include "toshi/T2RedBlackTree.h"
#include "game/AToshiAnimationInterface.h"
#include "game/AVibrationEntry.h"
#include "game/AModel.h"
#include "game/ALevelArea.h"

// The top of TGUIScreen's input-manager stack (game/TGUISystem.cpp and
// game/TGUIScreen.cpp call it).
template <> TGUIInputManager *&TStack<TGUIInputManager *, 8>::Top()
{
    return m_aItems[m_iTop];
}

template <> void T2DynamicVector<TString8>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TString8 *)m_poElements + i)->~TString8();
    m_iNumElements = 0;
}

class ATextureLibrary;
template <> void T2DynamicVector<ATextureLibrary *>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
    {
    }
    m_iNumElements = 0;
}

// The sound manager's command list and sample vector (game/AGUIAnimatedPicture.cpp
// calls them).
template <> ASoundCommand *T2DList<ASoundCommand>::Front() const
{
    return static_cast<ASoundCommand *>(m_oRoot.m_pNext);
}

template <> TUINT T2DList<ASoundCommand>::Size() const
{
    return T2GenericDList::Size();
}

template <> TBOOL T2DList<ASoundCommand>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> T2DList<ASoundCommand>::Iterator T2DList<ASoundCommand>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> void T2DataVector<ASoundSample>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((ASoundSample *)m_poElements + i)->~ASoundSample();
    m_iNumElements = 0;
}

// TModelCollisionData's two vectors (their other members are in
// src/toshi/TModel.cpp).
void TModelCollisionData::S1Vector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        (*this)[i].~S1();
    m_iNumElements = 0;
}

TINT TModelCollisionData::CollGroupVector::Size() const
{
    return m_iNumElements;
}

// The size of the breakpoint list of a named animation (game/ANamedAnimation.cpp calls it).
class AAnimationBreakpoint;
template <> TINT T2DataVector<AAnimationBreakpoint *>::Size() const
{
    return m_iNumElements;
}

// The animation events of an animated object (game/AToshiAnimationInterface.cpp calls them).
AAnimationRequest &AAnimationEventList::Push()
{
    return m_aEvents[m_iNumEvents++];
}

TINT AAnimationEventList::Size()
{
    return m_iNumEvents;
}

// The named animation sets of a model (game/AAnimatableObjectType.cpp calls Size).
template <> TINT T2Vector<TRef<ANamedAnimationSet>, 4>::Size() const
{
    return m_iNumElements;
}

// The command array of the input manager (game/AControllerMessageScreen.cpp calls them).
template <> TBOOL T2Vector<AVibrationEntry, 4>::IsEmpty() const
{
    return m_iNumElements == 0;
}

template <> AVibrationEntry &T2Vector<AVibrationEntry, 4>::Back()
{
    return m_aItems[m_iNumElements - 1];
}

// The model instance references of a loaded model (game/AModelManager.cpp calls it).
template <> TINT T2DynamicVector<TRef<AModelInstance> >::Size() const
{
    return m_iNumElements;
}

// The block pointers of a block stack: the elements are pointers, so there
// is nothing to destroy.
void ABlockPointerVector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
    {
    }
    m_iNumElements = 0;
}

// The texture records' stack (ALevelArea.h): this unit holds the
// template's PopBack and Clear.
void TTextureStack::PopBack()
{
    Pop();
}

void TTextureStack::Clear()
{
    while (m_iCount != 0)
        PopBack();
}

// How many nodes a red-black tree has (called by every map type).
TINT T2GenericRedBlackTree::GetNumElements() const
{
    return m_iNumElements;
}
