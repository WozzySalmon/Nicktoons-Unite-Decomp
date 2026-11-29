// AApplication: the game's application class (vmtext 0x7F004000-0x7F0063EC).
// Not all functions are decompiled yet; see config/GNOE78/symbols.txt.

#include "game/AApplication.h"
#include "toshi/TDebug.h"
#include "game/Unk7F28E5DC.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TThread.h"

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
void fn_7F241110(void *);
void fn_8003B4C8(TINT *, TINT);
void fn_8003A67C(void);
void fn_80041F0C(void);
TINT fn_7F245788(void);
void fn_7F2AF5D0(void *, TINT);
void fn_7F006748(TINT);
}
extern void *lbl_80196100;
extern TBOOL (*lbl_801960F0)(TUnk7F2458BC *);

// The class Shutdown checks for (its unit, game/Unk7F23EF68.cpp, is a stub).
class SaveLoad {
public:
    static TClass ms_oClass;
};

class TUnk80195678 {
public:
    TINT m_unk00[5];
    TINT m_unk14;
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195678 *ms_pSingleton __asm__("lbl_80195678");
};

// Globals from other files, not identified yet.
class TUnk80195F48 { // its constructor (fn_7F246144) sets lbl_80195F48
public:
    TUnk80195F48() __asm__("fn_7F246144"); // fn_7F246144, 0x18 bytes
    ~TUnk80195F48();
    TINT m_unk00[0x18 / 4];
};
class TUnk80196104 { // 0xC bytes; its constructor (fn_7F2AF70C) sets lbl_80196104
public:
    TUnk80196104(void (*a_fnExit)()) __asm__("fn_7F2AF70C");
    void Unk7F2AF7D0(TINT a_iUnk) __asm__("fn_7F2AF7D0"); // fn_7F2AF7D0
    ~TUnk80196104();
    TINT m_unk00[0xC / 4];
};
extern TUnk80195F48 *lbl_80195F48;
extern TUnk80196104 *lbl_80196104;
// In .bss, not .sbss: bigger than 8 bytes, so it is not reached through r13.
// Declared incomplete so the compiler doesn't use small-data addressing.
class TUnk800E86DC;
extern TUnk800E86DC lbl_800E86DC;

// Used by AApplication::OnCreate.
extern "C" {
void fn_7F00668C(TINT);
void fn_7F263F70(void);
void fn_7F2BA7A4(TINT);
TBOOL fn_7F2ADC30(void);
}
extern TINT lbl_801958BC;
extern TUnk800E86DC *(*lbl_801960A8)();
extern TUnk800E86DC *(*lbl_801960B0)();

class TUnk7F05A498 { // 0x1C bytes
public:
    TUnk7F05A498() __asm__("fn_7F05A498");
    ~TUnk7F05A498();                                 // fn_7F05A4C8
    TINT Unk7F05A5E4(const TCHAR *a_szName) __asm__("fn_7F05A5E4");         // fn_7F05A5E4
    void Unk7F05A778(TINT a_iUnk) __asm__("fn_7F05A778");                   // fn_7F05A778
    void Init() __asm__("fn_7F05A864");                                     // fn_7F05A864
    static TUnk7F05A498 *ms_pSingleton __asm__("lbl_80195874");              // lbl_80195874
    TINT m_unk00[0x1C / 4];
};


// GCC 2.95 puts the vtable pointer after all of a class's own data, so a
// vtable at 0x1C in a 0x30-byte object means a base class with 0x1C bytes.
class TUnk7F038FFCBase { // vtable at 0x1C
public:
    TINT m_unk00[7];
    virtual ~TUnk7F038FFCBase();
};
class TUnk7F038FFC : public TUnk7F038FFCBase { // 0x30 bytes
public:
    TUnk7F038FFC(TINT a_iUnk) __asm__("fn_7F038FFC");
    TINT m_unk20[4];
};
class TUnk7F2AC354 {
public:
    void Unk7F2AC354(TUnk7F2458BC *a_pUnk) __asm__("fn_7F2AC354"); // fn_7F2AC354
};
class TUnk7F2BA68C { // made by fn_7F2BA7A4, kept in lbl_80196140
public:
    TUnk7F038FFC *m_pUnk00;
    TUnk7F2AC354 *m_pUnk04;
    void SetUnk00(TUnk7F038FFC *a_pUnk) __asm__("fn_7F2BA828"); // fn_7F2BA828
    TUnk7F038FFC *GetUnk00() __asm__("fn_7F2BA830");            // fn_7F2BA830
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F2BA838");    // fn_7F2BA838
};
extern TUnk7F2BA68C *lbl_80196140;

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
class TUnk8019606C {
public:
    TINT m_unk00;
    TGenericEmitter m_oUnk04; // 0x4
    TScheduler *m_pUnk10;
};
extern TUnk8019606C *lbl_8019606C __asm__("_t10TSingleton1Z16TKernelInterface.ms_pSingleton");

#define UNK_SINGLETON_STATICS(NAME, LABEL)                                \
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; } \
    static NAME *GetSingleton() { return ms_pSingleton; }                 \
    static NAME *ms_pSingleton __asm__(LABEL)

class TUnk80195F10 {
public:
    TUnk80195F10() __asm__("fn_7F23EF68"); // fn_7F23EF68, 0x418 bytes
    ~TUnk80195F10(); // fn_7F23EFE8
    void Update() __asm__("fn_7F23F04C");   // fn_7F23F04C
    UNK_SINGLETON_STATICS(TUnk80195F10, "lbl_80195F10");
    TINT m_unk00[0x418 / 4];
};
class TUnk801958A0 {
public:
    void Unk7F05F45C() __asm__("fn_7F05F45C"); // fn_7F05F45C
    void Update() __asm__("fn_7F05F9DC");      // fn_7F05F9DC
    UNK_SINGLETON_STATICS(TUnk801958A0, "lbl_801958A0");
};
class TUnk801956B4 { // vtable at 0xF0
public:
    TUnk801956B4() __asm__("fn_7F02E34C"); // fn_7F02E34C, 0xF4 bytes
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F02EB90"); // fn_7F02EB90
    UNK_SINGLETON_STATICS(TUnk801956B4, "lbl_801956B4");
    TINT m_unk00[0xF0 / 4];
    virtual ~TUnk801956B4();
};
class TUnk80195710 {
public:
    TUnk80195710() __asm__("fn_7F039DC4"); // fn_7F039DC4, 0x48 bytes
    ~TUnk80195710();                  // fn_7F039E38
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F039E8C"); // fn_7F039E8C
    UNK_SINGLETON_STATICS(TUnk80195710, "lbl_80195710");
    TINT m_unk00[0x48 / 4];
};
class TUnk80195DE0 { // vtable at 0x40
public:
    TUnk80195DE0() __asm__("fn_7F205A24"); // fn_7F205A24, 0x44 bytes
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F20A58C"); // fn_7F20A58C
    UNK_SINGLETON_STATICS(TUnk80195DE0, "lbl_80195DE0");
    TINT m_unk00[0x40 / 4];
    virtual ~TUnk80195DE0();
};

// Used by AApplication::OnDestroy.
class TUnk80197BCC {
public:
    void Unk7F2B114C() __asm__("fn_7F2B114C"); // fn_7F2B114C
    UNK_SINGLETON_STATICS(TUnk80197BCC, "lbl_80197BCC");
};
class TUnk80195698 {
public:
    TUnk80195698() __asm__("fn_7F026E40"); // fn_7F026E40, 0x38 bytes
    ~TUnk80195698(); // fn_7F026E88
    UNK_SINGLETON_STATICS(TUnk80195698, "lbl_80195698");
    TINT m_unk00[0x38 / 4];
};
class TUnk80195C40 { // vtable at 0x51C
public:
    TUnk80195C40() __asm__("fn_7F194E2C"); // fn_7F194E2C, 0x520 bytes
    UNK_SINGLETON_STATICS(TUnk80195C40, "lbl_80195C40");
    TINT m_unk00[0x51C / 4];
    virtual ~TUnk80195C40();
};
class TUnk80195D0C { // vtable at 0x8
public:
    TUnk80195D0C() __asm__("fn_7F1C5420"); // fn_7F1C5420, 0xC bytes
    UNK_SINGLETON_STATICS(TUnk80195D0C, "lbl_80195D0C");
    TINT m_unk00[2];
    virtual ~TUnk80195D0C();
};
class TUnk80195D1C { // vtable at 0x24
public:
    TUnk80195D1C() __asm__("fn_7F1C76B4"); // fn_7F1C76B4, 0x28 bytes
    UNK_SINGLETON_STATICS(TUnk80195D1C, "lbl_80195D1C");
    TINT m_unk00[0x24 / 4];
    virtual ~TUnk80195D1C();
};
extern "C" {
void fn_7F2AEC4C(void);
void fn_7F02FEF4(void);
void fn_7F2ADD08(const TCHAR *a_szFile);
void fn_7F2ADC38(void);
void fn_7F2BA7F0(void);
void fn_7F263FA4(void);
void fn_7F006BC0(TINT *, TINT *);
void fn_7F0152AC(void);
void fn_7F06269C(void);
}
extern TINT lbl_80195B18;
extern TINT lbl_80195B1C;

// Used by AApplication::InitApp.
class TUnk7F043640 { // vtable at 0x30
public:
    static TUnk7F043640 *Find(const TPString8 &a_rName) __asm__("fn_7F043640"); // fn_7F043640
    TINT m_unk00[0x30 / 4];
    virtual TBOOL Unk1();
};
class TUnk80195730 { // the sound manager?
public:
    void Load(const TCHAR *a_szFile) __asm__("fn_7F03C948");     // fn_7F03C948
    void Unk7F03E3F4(TUnk7F043640 *a_pUnk) __asm__("fn_7F03E3F4"); // fn_7F03E3F4
    UNK_SINGLETON_STATICS(TUnk80195730, "lbl_80195730");
};
class TUnk801956AC {
public:
    void Unk7F028C7C() __asm__("fn_7F028C7C"); // fn_7F028C7C
    UNK_SINGLETON_STATICS(TUnk801956AC, "lbl_801956AC");
};
// game/AEntityAnimUnitTest.cpp's two free functions.
void Unk7F07496C();
void Unk7F0749F4();
extern TMemory::MemBlock *lbl_800E86D0[];
extern TINT lbl_80195B20;
extern "C" {
void fn_7F006B28(TINT *, TINT *, TINT);
void fn_7F015224(void);
void fn_7F2ADC3C(const TCHAR *a_szFile);
void fn_7F2AEBC4(const TCHAR *a_szFile);
void fn_7F02FE88(void);
}

// The object InitApp makes last. Its class is defined in this file: the vtable
// (0x80042AF0, 36 functions) and two of its functions (the destructor fn_7F006340
// and the slot-17 override fn_7F006370) are here. Slots 4-14, 18, 19 and 22-27
// point at functions around 0x7F010000 that this class probably overrides; they
// keep the base names here until that file is decompiled.
class TUnk7F240BBCBase { // a Toshi TObject: vtable at 0
    // The asm names are the functions in AUnk80042AF0's vtable (0x80042AF0) at
    // each slot. Some may be overrides from a class in between.
public:
    // Slot 0 is SaveLoadSKU's GetClass: this class is SaveLoadSKU or derives
    // from it without its own GetClass.
    virtual TClass *GetClass() __asm__("GetClass__C11SaveLoadSKU");
    virtual void Delete() __asm__("Delete__7TObject");
    virtual ~TUnk7F240BBCBase();
    virtual void Unk4() __asm__("fn_7F0102FC");
    virtual void Unk5() __asm__("fn_7F011534");
    virtual void Unk6() __asm__("fn_7F0103CC");
    virtual void Unk7() __asm__("fn_7F241714");
    virtual void Unk8() __asm__("fn_7F012C8C");
    virtual void Unk9() __asm__("fn_7F012CAC");
    virtual void Unk10() __asm__("fn_7F010740");
    virtual void Unk11() __asm__("fn_7F011538");
    virtual void Unk12() __asm__("fn_7F0109F4");
    virtual void Unk13() __asm__("fn_7F010AAC");
    virtual void Unk14() __asm__("fn_7F011554");
    virtual void Unk15() __asm__("fn_7F2413D8");
    virtual void Unk16() __asm__("fn_7F241088");
    virtual void Unk17();
    virtual void Unk18() __asm__("fn_7F010FE0");
    virtual void Unk19() __asm__("fn_7F010F1C");
    virtual void Unk20() __asm__("fn_7F24164C");
    virtual void Unk21() __asm__("fn_7F24166C");
    virtual void Unk22() __asm__("fn_7F010AFC");
    virtual void Unk23() __asm__("fn_7F010B9C");
    virtual void Unk24() __asm__("fn_7F01155C");
    virtual void Unk25() __asm__("fn_7F011564");
    virtual void Unk26() __asm__("fn_7F012EBC");
    virtual void Unk27() __asm__("fn_7F012DD4");
    virtual void Unk28() __asm__("fn_7F241194");
    virtual void Unk29() __asm__("fn_7F2411E0");
    virtual void Unk30() __asm__("fn_7F24122C");
    virtual void Unk31() __asm__("fn_7F2412EC");
    virtual void Unk32() __asm__("fn_7F241338");
    virtual void Unk33() __asm__("fn_7F241384");
    virtual void Unk34() __asm__("fn_7F24128C");
    virtual void Unk35() __asm__("fn_7F240AA8");
    virtual void Unk36() __asm__("fn_7F2413D0");
};
class TUnk7F240BBC : public TUnk7F240BBCBase { // own vtable 0x800A88D0
public:
    TUnk7F240BBC(TUnk7F240314 *a_pUnk, TINT a_iUnk) __asm__("fn_7F240BBC"); // fn_7F240BBC
    virtual ~TUnk7F240BBC();                         // fn_7F240F54
    virtual void Unk17() __asm__("fn_7F2410CC");                            // fn_7F2410CC
    TINT m_unk04[(0xAC - 4) / 4];
};
extern "C" void fn_7F00FCFC(void);
class AUnk80042AF0 : public TUnk7F240BBC { // 0xAC bytes
public:
    AUnk80042AF0() : TUnk7F240BBC(g_oTheApp.m_pUnk68, 1) {}
    virtual ~AUnk80042AF0() {}
    virtual void Unk17()
    {
        TUnk7F240BBC::Unk17();
        fn_7F00FCFC();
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
    void Unk7F29F190() __asm__("InitialiseStatic__15TPString8StaticP13TPString8Pool");
    TINT m_unk00[0x30 / 4];
};
// Only the free list (toshi/TPString16.h would bring in <new>, whose
// "bad_alloc" string would move this unit's .rodata).
class TPooledString16 {
public:
    static TFreeList ms_oFreeList;
};

class TUnk7F29DA70 { // 0x1C bytes
public:
    // TPString16Pool (toshi/TPString16.h).
    TUnk7F29DA70(TUnk800E86DC *a_pUnk) __asm__("__14TPString16PoolP11T2Allocator");
    TINT m_unk00[0x1C / 4];
};

// Used by AApplication::CreateUnk5A60: three free lists grown to 0x40 items
// (the third is TPooledString8's).
extern TFreeList lbl_8012E274;
extern "C" void fn_7F062634(void);

AApplication g_oTheApp;

AApplication::AApplication()
    : m_unk1C(0), m_pUnk20(0), m_pUnk24(0), m_pUnk28(0), m_pUnk2C(0), m_pUnk30(0), m_pUnk34(0),
      m_pRandom(0), m_pUnk3C(0), m_pUnk40(0), m_pUnk44(0), m_pUnk48(0), m_pUnk4C(0), m_pUnk50(0),
      m_pUnk54(0), m_pUnk58(0), m_pUnk5C(0), m_pUnk60(0), m_pUnk64(0), m_pUnk68(0), m_pUnk6C(0),
      m_unk70(-1), m_unk74(0), m_unk78(0), m_unk7C(0), m_unk80(0.25f),
      m_unk88(0), m_unk8C(-1), m_unk90(-1), m_unk94(0), m_unk98(0), m_unk9C(0), m_unkA0(0),
      m_strUnkA4(), m_strUnkB0(), m_unkBC(0), m_unkC0(-1), m_pUnkD0(0)
{
    m_unk94 = 1;
}

TUnk800E86DC *GetUnk800E86DC()
{
    return &lbl_800E86DC;
}

AApplication::~AApplication()
{
    delete lbl_80195F48;
    delete lbl_80196104;
}

// fn_7F0041A4
TBOOL AApplication::OnCreate(TINT argc, TCHAR **argv)
{
    new TUnk80196104(AApplicationExit);
    ParseCommandLine(argc, argv);
    TDebug_FinalPrintf("Starting Nicktoons...\n");
    lbl_801958BC = 1;
    fn_7F00668C(2);
    fn_7F00668C(0);
    lbl_801960B0 = GetUnk800E86DC;
    lbl_801960A8 = GetUnk800E86DC;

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

    m_pUnk24 = new TUnk7F055728;
    if (!m_pUnk24->Init())
        return TFALSE;
    new TUnk80195F48;
    TObject::ms_oClass.RecurseTree(TNULL, TNULL, InitialiseClassCallback, TNULL);
    fn_7F263F70();
    fn_7F2BA7A4(0x20);
    fn_7F2ADC30();
    if (!m_pUnk24->Unk55CD0())
        return TFALSE;
    PrintMemInfo("7", TNULL);

    m_pUnk5C = new TUnk7F035CA8;
    if (!m_pUnk5C->Init())
        return TFALSE;
    PrintMemInfo("8", TNULL);
    lbl_80196140->SetUnk00(new TUnk7F038FFC(m_pUnk5C->m_unk34));
    new TUnk7F05A498;
    TUnk7F05A498::ms_pSingleton->Init();
    PrintMemInfo("9", TNULL);

    m_pUnk20 = new TUnk7F013380;
    return TApplication::OnCreate(argc, argv);
}

// fn_7F004424
void AApplication::InitApp()
{
    fn_7F00668C(1);
    m_pUnk48 = new TUnk7F03AE80;
    if (!m_pUnk48->Init())
        return;

    PrintMemInfo("sound_pre_load", TNULL);
    m_pUnk20->Update(0.0f);
    TUnk80195730::GetSingleton()->Load("Data/Sound/Sound.trb");
    PrintMemInfo("sound_post_load", TNULL);
    m_pUnk20->Update(0.0f);
    m_pUnk4C = new TUnk7F039648;
    PrintMemInfo("sound_block", lbl_800E86D0[1]);
    Unk7F07496C();
    m_pUnk6C = new TUnk7F2402AC;
    m_pUnk68 = new TUnk7F240314(0x2000, 0x20, 0x2040, 0);
    m_pUnk48->Unk7F03FD24(g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.Unk7F240914());
    m_pUnk48->Unk7F040F0C(0xFF);
    {
        TUnk7F03AE80 *pUnk = m_pUnk48;
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music");
        pUnk->Unk7F03D4A4(oName, m_pUnk68->m_pUnkC->m_oUnkC0.m_fUnk4, 0.0f);
    }
    TFLOAT fUnk = m_pUnk68->m_pUnkC->m_oUnkC0.m_fUnk0;
    {
        TUnk7F03AE80 *pUnk = m_pUnk48;
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI");
        pUnk->Unk7F03D4A4(oName, fUnk, 0.0f);
    }
    {
        TUnk7F03AE80 *pUnk = m_pUnk48;
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO");
        pUnk->Unk7F03D4A4(oName, fUnk, 0.0f);
    }
    {
        TUnk7F03AE80 *pUnk = m_pUnk48;
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame");
        pUnk->Unk7F03D4A4(oName, fUnk, 0.0f);
    }
    new TUnk80195C40;
    PrintMemInfo("10", TNULL);
    m_pUnk20->Update(0.0f);
    if (!CallbackABC())
        return;

    PrintMemInfo("11", TNULL);
    m_pUnk20->Update(0.0f);
    fn_7F006B28(&lbl_80195B18, &lbl_80195B1C, lbl_80195B20);
    fn_7F015224();
    new TUnk80195D0C;
    new TUnk80195D1C;
    PrintMemInfo("12", TNULL);
    m_pUnk20->Update(0.0f);
    new TUnk80195F10;
    PrintMemInfo("13", TNULL);
    m_pUnk60 = new TUnk7F0274D8;
    if (!m_pUnk60->Init())
        return;

    new TUnk801956B4;
    new TUnk80195698;
    PrintMemInfo("14", TNULL);
    m_unkC4 = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4("data/matlibs/gui_fonts.ttl");
    m_unkC8 = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4("data/matlibs/gui_dialogs.ttl");
    m_unkCC = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4("data/matlibs/gui_hud.ttl");
    PrintMemInfo("15", TNULL);
    m_pUnk20->Update(0.0f);
    fn_7F2ADC3C("data/gui/fonts.trb");
    fn_7F2AEBC4("data/gui/texsec.trb");
    fn_7F02FE88();
    PrintMemInfo("16", TNULL);
    m_pUnk20->Update(0.0f);
    m_pUnkD0 = new TUnk7F2458BC;
    lbl_80196140->m_pUnk04->Unk7F2AC354(m_pUnkD0);
    m_pUnkD0->SetUnk2C30(8, 8);
    m_pUnkD0->m_uiFlags &= ~1;
    m_pUnk3C = new TUnk7F028A38;
    m_pUnk54 = new TUnk7F0154C0;
    if (!m_pUnk54->Init())
        return;

    new TUnk80195DE0;
    m_pUnk34 = new TUnk7F01FCE8;
    if (!m_pUnk34->Init())
        return;

    PrintMemInfo("17", TNULL);
    m_pUnk28 = new TUnk7F02FA7C;
    if (!m_pUnk28->Init())
        return;

    m_pUnk2C = new TUnk7F02F338;
    PrintMemInfo("18", TNULL);
    m_pUnk58 = new TUnk7F0115C4;
    if (!m_pUnk58->Init())
        return;

    PrintMemInfo("19", TNULL);
    m_pUnk30 = new TUnk7F21C7A0;
    m_pUnk30->Unk7F21EAB0();
    PrintMemInfo("20", TNULL);
    PrintMemInfo("21", TNULL);
    m_pUnk20->Update(0.0f);
    m_pRandom = new ARandom;
    m_pUnk40 = new TUnk7F05EF50;
    m_pUnk44 = new TUnk7F0751A8;
    TUnk801956AC::GetSingleton()->Unk7F028C7C();
    PrintMemInfo("23", TNULL);
    m_pUnk50 = new TUnk7F02132C;
    if (!m_pUnk50->Init("data/animBPs.trb"))
        return;

    PrintMemInfo("24", TNULL);
    m_pUnk64 = TUnk7F0516D4::Create();
    if (!m_pUnk64 || !m_pUnk64->Init())
        return;

    TUnk7F043640 *pGui;
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "gui");
        pGui = TUnk7F043640::Find(oName);
    }
    bool bGui = !pGui->Unk1();
    TUnk7F043640 *pMusic;
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "music");
        pMusic = TUnk7F043640::Find(oName);
    }
    bool bMusic = !pMusic->Unk1();
    if (bGui == TTRUE && bMusic == TTRUE)
        TUnk80195730::GetSingleton()->Unk7F03E3F4(pGui);

    lbl_8019606C->m_pUnk10->Unk7F295DE0();
    new TUnk80195710;
    m_unkD4.Connect(&lbl_8019606C->m_oUnk04, this, (TGenericListener::t_Callback)OnUnk7CEvent, 0);
    m_unk7C = 1;
    m_pUnk60->Update(0.1f);
    TThread::Sleep(200);
    m_pUnk60->Update(0.1f);
    TThread::Sleep(200);
    m_pUnk60->Update(0.1f);
    TThread::Sleep(200);
    m_pUnk60->Update(0.1f);
    AUnk80042AF0 *pUnk = new AUnk80042AF0;
    pUnk->Unk28();
    TUnk7F0115C4::ms_pSingleton->Unk7F011918(pUnk);
    m_pUnk20->Update(0.0f);
    TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
    lbl_80196104->Unk7F2AF7D0(1);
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
    if (TUnk7F0115C4::IsSingletonCreated()) {
        if (TUnk7F0115C4::ms_pSingleton->GetUnk()->IsA(&SaveLoad::ms_oClass) == TTRUE)
            fn_7F241110(TUnk7F0115C4::ms_pSingleton->GetUnk());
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
    if (!(a_fDeltaTime <= m_unk80))
        a_fDeltaTime = m_unk80;
    TUnk7F28E5DC::ms_pInstance->Unk7F28E61C();
    lbl_80196104->Unk7F2AF7D0(1);
    m_fUnk84 = lbl_8019606C->m_pUnk10->m_TotalTime;

    if (TApplication::OnUpdate(a_fDeltaTime)) {
        if (!m_unk1C) {
            if (!m_pUnk20->Update(a_fDeltaTime)) {
                InitApp();
                delete m_pUnk20;
                m_pUnk20 = TNULL;
                m_unk1C = 1;
            }
        } else {
            if (TUnk80195F10::IsSingletonCreated())
                TUnk80195F10::GetSingleton()->Update();
            if (TUnk801958A0::IsSingletonCreated())
                TUnk801958A0::GetSingleton()->Update();
            if (m_pUnk60)
                m_pUnk60->Update(a_fDeltaTime);
            if (m_pUnk5C)
                m_pUnk5C->Update(a_fDeltaTime);
            if (lbl_80196140)
                lbl_80196140->Update(a_fDeltaTime);
            if (TUnk801956B4::IsSingletonCreated())
                TUnk801956B4::GetSingleton()->Update(a_fDeltaTime);

            if (!m_unk78 && m_unk7C) {
                if (m_pUnk58)
                    m_pUnk58->Update(a_fDeltaTime);
                if (m_pUnk54)
                    m_pUnk54->Update(a_fDeltaTime);
                if (m_pUnk50)
                    m_pUnk50->Update(a_fDeltaTime);
                if (TUnk80195710::IsSingletonCreated())
                    TUnk80195710::GetSingleton()->Update(a_fDeltaTime);
                if (m_pUnk48)
                    m_pUnk48->Update(a_fDeltaTime);
                if (m_pUnk34)
                    m_pUnk34->Update(a_fDeltaTime);
                if (m_pUnk28)
                    m_pUnk28->Update(a_fDeltaTime);
                if (m_pUnk2C)
                    m_pUnk2C->Update(a_fDeltaTime);
                if (TUnk80195DE0::IsSingletonCreated())
                    TUnk80195DE0::GetSingleton()->Update(a_fDeltaTime);
                if (m_pUnk30)
                    m_pUnk30->Update(a_fDeltaTime);
                if (m_pUnk64)
                    m_pUnk64->Update(a_fDeltaTime);
            } else {
                TUnk7F011E50Object *pUnk = m_pUnk58->GetUnk();
                if (pUnk && pUnk->Unk14()) {
                    TUnk80195710::GetSingleton()->Update(a_fDeltaTime);
                    m_pUnk48->Update(a_fDeltaTime);
                    m_pUnk58->Update(a_fDeltaTime);
                    if (m_pUnk28)
                        m_pUnk28->Update(a_fDeltaTime);
                    if (m_pUnk2C)
                        m_pUnk2C->Update(a_fDeltaTime);
                }
            }
            m_pUnk24->Update(a_fDeltaTime);
        }
        return TTRUE;
    }
    return TFALSE;
}

// fn_7F005274
TBOOL AApplication::OnDestroy()
{
    m_unk7C = 0;
    if (TApplication::OnDestroy()) {
        if (m_unk9C) {
            m_strUnkA4.Remove(0, m_strUnkA4.Length());
            m_strUnkB0.Remove(0, m_strUnkB0.Length());
        }
        m_unkD4.Disconnect();
        delete TUnk80195710::ms_pSingleton;
        if (TUnk801958A0::ms_pSingleton)
            TUnk801958A0::ms_pSingleton->Unk7F05F45C();
        if (TUnk80197BCC::ms_pSingleton)
            TUnk80197BCC::ms_pSingleton->Unk7F2B114C();
        delete m_pUnkD0;
        m_pUnkD0 = TNULL;
        fn_7F2AEC4C();
        fn_7F02FEF4();
        fn_7F2ADD08("data/gui/fonts.trb");
        fn_7F2ADC38();
        TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_unkC4);
        TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_unkC8);
        TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_unkCC);
        if (m_pUnk58) {
            m_pUnk58->Shutdown();
            m_pUnk58->Unk7F0117E8();
            delete m_pUnk58;
            m_pUnk58 = TNULL;
        }
        delete lbl_80196140->GetUnk00();
        delete TUnk80195DE0::ms_pSingleton;
        if (m_pUnk5C) {
            m_pUnk5C->Shutdown();
            m_pUnk5C->Unk7F0363EC();
            delete m_pUnk5C;
            m_pUnk5C = TNULL;
        }
        if (m_pUnk48) {
            m_pUnk48->Shutdown();
            delete m_pUnk48;
            m_pUnk48 = TNULL;
        }
        if (m_pUnk4C) {
            delete m_pUnk4C;
            m_pUnk4C = TNULL;
        }
        if (m_pUnk50) {
            m_pUnk50->Shutdown();
            delete m_pUnk50;
            m_pUnk50 = TNULL;
        }
        if (m_pUnk54) {
            m_pUnk54->Shutdown();
            delete m_pUnk54;
            m_pUnk54 = TNULL;
        }
        delete m_pUnk44;
        m_pUnk44 = TNULL;
        delete m_pUnk40;
        m_pUnk40 = TNULL;
        delete m_pUnk3C;
        m_pUnk3C = TNULL;
        delete m_pRandom;
        m_pRandom = TNULL;
        if (m_pUnk30) {
            m_pUnk30->Shutdown();
            delete m_pUnk30;
            m_pUnk30 = TNULL;
        }
        if (m_pUnk28) {
            m_pUnk28->Shutdown();
            delete m_pUnk28;
            m_pUnk28 = TNULL;
        }
        if (m_pUnk2C) {
            delete m_pUnk2C;
            m_pUnk2C = TNULL;
        }
        if (m_pUnk34) {
            m_pUnk34->Shutdown();
            delete m_pUnk34;
            m_pUnk34 = TNULL;
        }
        delete TUnk80195698::ms_pSingleton;
        if (m_pUnk60) {
            m_pUnk60->Shutdown();
            delete m_pUnk60;
            m_pUnk60 = TNULL;
        }
        delete TUnk801956B4::ms_pSingleton;
        if (m_pUnk64) {
            m_pUnk64->Shutdown();
            delete m_pUnk64;
            m_pUnk64 = TNULL;
        }
        lbl_8019606C->m_pUnk10->DestroyAllTasks();
        fn_7F2BA7F0();
        fn_7F263FA4();
        if (m_pUnk24) {
            m_pUnk24->Shutdown();
            delete m_pUnk24;
            m_pUnk24 = TNULL;
        }
        delete TUnk80195F10::ms_pSingleton;
        delete TUnk7F05A498::ms_pSingleton;
        delete TUnk80195C40::ms_pSingleton;
        delete TUnk80195D0C::ms_pSingleton;
        delete TUnk80195D1C::ms_pSingleton;
        delete m_pUnk68;
        m_pUnk68 = TNULL;
        delete m_pUnk6C;
        m_pUnk6C = TNULL;
        Unk7F0749F4();
        fn_7F006BC0(&lbl_80195B18, &lbl_80195B1C);
        fn_7F0152AC();
        fn_7F06269C();
        CallbackAF8();
        return TTRUE;
    }
    return TFALSE;
}

// fn_7F0058C0
TBOOL AApplication::IsUnkReady()
{
    m_pUnk58->Unk7F012120();
    bool bResult = true;
    bResult &= m_pUnk48->IsReady();
    bResult &= m_pUnk54->IsReady();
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
    m_unk74 = a_iUnk;
}

// fn_7F00599C
void AApplication::SetUnk78(TINT a_iUnk)
{
    m_unk78 = a_iUnk;
    if (TUnk80195678::IsSingletonCreated())
        TUnk80195678::ms_pSingleton->m_unk14 = a_iUnk;
}

// fn_7F0059C4: loads data\strpool.dat
TBOOL AApplication::CreateUnk59C4()
{
    TPString8Pool *pUnk = new TPString8Pool("data\\strpool.dat", 0x400, 0, &lbl_800E86DC, 0);
    TUnk80196050::ms_pInstance->SetTPString8Pool(pUnk);
    TUnk7F29DA70 *pUnk2 = new TUnk7F29DA70(&lbl_800E86DC);
    TUnk80196050::ms_pInstance->SetTPString16Pool((TPString16Pool *)pUnk2);
    pUnk->Unk7F29F190();
    return TTRUE;
}

// fn_7F005A60
TBOOL AApplication::CreateUnk5A60()
{
    lbl_8012E274.SetCapacity(0x40);
    TPooledString16::ms_oFreeList.SetCapacity(0x40);
    TPooledString8::ms_oFreeList.SetCapacity(0x40);
    fn_7F062634();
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
        fn_7F2AF5D0(lbl_80196100, 0);
        return TTRUE;
    }
    return TFALSE;
}

// fn_7F005AF8
void AApplication::CallbackAF8()
{
    fn_7F006748(1);
}

// fn_7F005B1C
void AApplication::SetUnk7C(TINT a_iUnk)
{
    m_unk7C = a_iUnk;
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
            m_unk8C = TStringManager::String8ToInt(argv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-height") && i + 1 < argc) {
            m_unk90 = TStringManager::String8ToInt(argv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-fullscreen")) {
            m_unk94 = 1;
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-view")) {
            m_unk98 = 1;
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
                    m_unkC0 = s_aLevels[j].m_iLevel;
                    break;
                }
            }
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-PR")) {
            m_unkBC = 1;
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-script") && i + 2 < argc) {
            m_unk9C = 1;
            if (!TStringManager::String8CompareNoCase(argv[i + 1], "-DP01"))
                m_unkA0 = 0;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-DP02"))
                m_unkA0 = 1;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-DP03"))
                m_unkA0 = 2;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-DP04"))
                m_unkA0 = 3;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-TT01"))
                m_unkA0 = 8;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-TT02"))
                m_unkA0 = 9;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-TT04"))
                m_unkA0 = 10;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-JN01"))
                m_unkA0 = 11;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-JN04"))
                m_unkA0 = 12;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-SB01"))
                m_unkA0 = 4;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-SB02"))
                m_unkA0 = 5;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-SB03"))
                m_unkA0 = 6;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-SB04"))
                m_unkA0 = 7;
            else if (!TStringManager::String8CompareNoCase(argv[i + 1], "-LAB"))
                m_unkA0 = 14;

            m_strUnkA4.Copy(argv[i + 2]);
            m_strUnkA4.Remove(0, 1);
            TINT iSlash = m_strUnkA4.FindReverse('\\');
            m_strUnkB0.Copy(m_strUnkA4);
            m_strUnkB0.Remove(0, iSlash + 1);
            m_strUnkB0.Remove(m_strUnkB0.Length() - 4, 4);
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
    TUnk7F2458BC *pUnk = m_pUnkD0;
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
    TUnk7F2458BC *pUnk = m_pUnkD0;
    return (pUnk && (!lbl_801960F0 || lbl_801960F0(pUnk))) ? (pUnk->m_uiFlags & 1) : TFALSE;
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
// instance that it offered and some other unit needed: fn_7F0060D4 to
// fn_7F0062E4. AApplication's own code calls none of them, so the original got
// them from inline functions in headers not found yet. This unused inline
// function offers the same instances; it emits no code of its own.
inline void OfferTemplateInstances(T2DynamicVector<TString8> &a_rStrings)
{
    a_rStrings.Clear(); // fn_7F0060E8
}
