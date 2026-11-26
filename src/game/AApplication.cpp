// AApplication: the game's application class (vmtext 0x7F004000-0x7F0063EC).
// Not all functions are decompiled yet; see config/GNOE78/symbols.txt.

#include "game/AApplication.h"
#include "toshi/TStringManager.h"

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
void fn_7F012120(void *);
TINT fn_7F015754(void *);
TINT fn_7F245788(void);
void fn_7F2AF5D0(void *, TINT);
void fn_7F006748(TINT);
TINT fn_7F294220(void *);
void fn_7F2940F0(void *);
}
extern void *lbl_80196100;
extern TBOOL (*lbl_801960F0)(TUnk7F2458BC *);

// Returned by the first virtual function below; fn_7F29417C compares it with a string.
// A 0x30-byte global object (in .bss) the result is compared with.
class TUnk8012DB68;
extern TUnk8012DB68 lbl_8012DB68;
inline TUnk8012DB68 *GetUnk8012DB68() { return &lbl_8012DB68; }

class TUnk7F29417C {
public:
    TINT Compare(TUnk8012DB68 *a_pOther); // fn_7F29417C
};
extern "C" TINT fn_7F29417C(TUnk7F29417C *, TUnk8012DB68 *);
inline TINT TUnk7F29417C::Compare(TUnk8012DB68 *a_pOther) { return fn_7F29417C(this, a_pOther); }

class TUnk80195678 {
public:
    TINT m_unk00[5];
    TINT m_unk14;
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195678 *ms_pSingleton;
};

// Globals from other files, not identified yet.
class TUnk80195F48 { public: ~TUnk80195F48(); };
class TUnk80196104 { // 0xC bytes; its constructor (fn_7F2AF70C) sets lbl_80196104
public:
    TUnk80196104(void (*a_fnExit)());
    void Unk7F2AF7D0(TINT a_iUnk); // fn_7F2AF7D0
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
void fn_7F28E518(const TCHAR *a_szFormat, ...); // debug printf
void fn_7F00668C(TINT);
void fn_7F263F70(void);
void fn_7F2BA7A4(TINT);
TBOOL fn_7F2ADC30(void);
}
extern TINT lbl_801958BC;
extern TUnk800E86DC *(*lbl_801960A8)();
extern TUnk800E86DC *(*lbl_801960B0)();

class TUnk7F246144 { public: TUnk7F246144(); TINT m_unk00[0x18 / 4]; };
class TUnk7F05A498 { // 0x1C bytes
public:
    TUnk7F05A498();
    ~TUnk7F05A498();                                 // fn_7F05A4C8
    TINT Unk7F05A5E4(const TCHAR *a_szName);         // fn_7F05A5E4
    void Unk7F05A778(TINT a_iUnk);                   // fn_7F05A778
    void Init();                                     // fn_7F05A864
    static TUnk7F05A498 *ms_pSingleton;              // lbl_80195874
    TINT m_unk00[0x1C / 4];
};

class TUnk8012EE90;
extern TUnk8012EE90 lbl_8012EE90;
extern "C" void fn_7F29435C(TUnk8012EE90 *, TINT, TINT, TBOOL (*)(void *), TINT);

// GCC 2.95 puts the vtable pointer after all of a class's own data, so a
// vtable at 0x1C in a 0x30-byte object means a base class with 0x1C bytes.
class TUnk7F038FFCBase { // vtable at 0x1C
public:
    TINT m_unk00[7];
    virtual ~TUnk7F038FFCBase();
};
class TUnk7F038FFC : public TUnk7F038FFCBase { // 0x30 bytes
public:
    TUnk7F038FFC(TINT a_iUnk);
    TINT m_unk20[4];
};
class TUnk7F2BA68C { // made by fn_7F2BA7A4, kept in lbl_80196140
public:
    void SetUnk00(TUnk7F038FFC *a_pUnk); // fn_7F2BA828
    TUnk7F038FFC *GetUnk00();            // fn_7F2BA830
    void Update(TFLOAT a_fDeltaTime);    // fn_7F2BA838
};
extern TUnk7F2BA68C *lbl_80196140;

// Used by AApplication::OnUpdate. Singletons are named after their instance pointer.
class TUnk80195FFC { public: void Unk7F28E61C(); }; // fn_7F28E61C
extern TUnk80195FFC *lbl_80195FFC;
class TUnk8019606C_10 {
public:
    void Unk7F29581C(); // fn_7F29581C
    TINT m_unk00[7];
    TFLOAT m_fUnk1C;
};
class TUnk8019606C { public: TINT m_unk00[4]; TUnk8019606C_10 *m_pUnk10; };
extern TUnk8019606C *lbl_8019606C;

#define UNK_SINGLETON_STATICS(NAME)                                       \
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; } \
    static NAME *GetSingleton() { return ms_pSingleton; }                 \
    static NAME *ms_pSingleton

class TUnk80195F10 {
public:
    ~TUnk80195F10(); // fn_7F23EFE8
    void Update();   // fn_7F23F04C
    UNK_SINGLETON_STATICS(TUnk80195F10);
};
class TUnk801958A0 {
public:
    void Unk7F05F45C(); // fn_7F05F45C
    void Update();      // fn_7F05F9DC
    UNK_SINGLETON_STATICS(TUnk801958A0);
};
class TUnk801956B4 { // vtable at 0xF0
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F02EB90
    UNK_SINGLETON_STATICS(TUnk801956B4);
    TINT m_unk00[0xF0 / 4];
    virtual ~TUnk801956B4();
};
class TUnk80195710 {
public:
    ~TUnk80195710();                  // fn_7F039E38
    void Update(TFLOAT a_fDeltaTime); // fn_7F039E8C
    UNK_SINGLETON_STATICS(TUnk80195710);
};
class TUnk80195DE0 { // vtable at 0x40
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F20A58C
    UNK_SINGLETON_STATICS(TUnk80195DE0);
    TINT m_unk00[0x40 / 4];
    virtual ~TUnk80195DE0();
};

// Used by AApplication::OnDestroy.
class TUnk80197BCC {
public:
    void Unk7F2B114C(); // fn_7F2B114C
    UNK_SINGLETON_STATICS(TUnk80197BCC);
};
class TUnk80195698 {
public:
    ~TUnk80195698(); // fn_7F026E88
    UNK_SINGLETON_STATICS(TUnk80195698);
};
class TUnk80195C40 { // vtable at 0x51C
public:
    UNK_SINGLETON_STATICS(TUnk80195C40);
    TINT m_unk00[0x51C / 4];
    virtual ~TUnk80195C40();
};
class TUnk80195D0C { // vtable at 0x8
public:
    UNK_SINGLETON_STATICS(TUnk80195D0C);
    TINT m_unk00[2];
    virtual ~TUnk80195D0C();
};
class TUnk80195D1C { // vtable at 0x24
public:
    UNK_SINGLETON_STATICS(TUnk80195D1C);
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
void fn_7F0749F4(void);
void fn_7F006BC0(TINT *, TINT *);
void fn_7F0152AC(void);
void fn_7F06269C(void);
}
extern TINT lbl_80195B18;
extern TINT lbl_80195B1C;

void AApplicationExit();
TUnk800E86DC *GetUnk800E86DC();
void PrintMemInfo(const TCHAR *a_szName, TMemoryHeap *a_pMemBlock);

// Used by AApplication::CreateUnk59C4, which loads data\strpool.dat.
class TUnk7F29E4F0 { // 0x30 bytes
public:
    TUnk7F29E4F0(const TCHAR *a_szFile, TINT a_iUnk, TINT a_iUnk2, TUnk800E86DC *a_pUnk, TINT a_iUnk3);
    void Unk7F29F190(); // fn_7F29F190
    TINT m_unk00[0x30 / 4];
};
class TUnk7F29DA70 { // 0x1C bytes
public:
    TUnk7F29DA70(TUnk800E86DC *a_pUnk);
    TINT m_unk00[0x1C / 4];
};
class TUnk80196050 {
public:
    void Unk7F295F98(TUnk7F29E4F0 *a_pUnk); // fn_7F295F98
    void Unk7F295FA4(TUnk7F29DA70 *a_pUnk); // fn_7F295FA4
};
extern TUnk80196050 *lbl_80196050;

// Used by AApplication::CreateUnk5A60: three global objects set up with 0x40 each.
class TUnk7F28EAEC { // 0x24 bytes (lbl_8012F120 to lbl_8012F144)
public:
    void Unk7F28EAEC(TINT a_iUnk); // fn_7F28EAEC
    TINT m_unk00[0x24 / 4];
};
extern TUnk7F28EAEC lbl_8012E274;
extern TUnk7F28EAEC lbl_8012F120;
extern TUnk7F28EAEC lbl_8012F144;
extern "C" void fn_7F062634(void);

AApplication g_oTheApp;

AApplication::AApplication()
    : m_unk1C(0), m_pUnk20(0), m_pUnk24(0), m_pUnk28(0), m_pUnk2C(0), m_pUnk30(0), m_pUnk34(0),
      m_pUnk38(0), m_pUnk3C(0), m_pUnk40(0), m_pUnk44(0), m_pUnk48(0), m_pUnk4C(0), m_pUnk50(0),
      m_pUnk54(0), m_pUnk58(0), m_pUnk5C(0), m_pUnk60(0), m_pUnk64(0), m_pUnk68(0), m_pUnk6C(0),
      m_unk70(-1), m_unk74(0), m_unk78(0), m_unk7C(0), m_unk80(0.25f),
      m_unk88(0), m_unk8C(-1), m_unk90(-1), m_unk94(0), m_unk98(0), m_unk9C(0), m_unkA0(0),
      m_strUnkA4(TNULL), m_strUnkB0(TNULL), m_unkBC(0), m_unkC0(-1), m_pUnkD0(0)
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
    fn_7F28E518("Starting Nicktoons...\n");
    lbl_801958BC = 1;
    fn_7F00668C(2);
    fn_7F00668C(0);
    lbl_801960A8 = GetUnk800E86DC;
    lbl_801960B0 = GetUnk800E86DC;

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
    new TUnk7F246144;
    fn_7F29435C(&lbl_8012EE90, 0, 0, CallbackF98, 0);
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

// fn_7F004E14
void AApplicationExit()
{
    g_oTheApp.Shutdown(TFALSE);
}

// fn_7F004E40
void AApplication::Shutdown(TBOOL a_bUnk)
{
    if (TUnk7F0115C4::IsSingletonCreated()) {
        if (TUnk7F0115C4::ms_pSingleton->GetUnk()->Unk1()->Compare(GetUnk8012DB68()) == 1)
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
    lbl_80195FFC->Unk7F28E61C();
    lbl_80196104->Unk7F2AF7D0(1);
    m_fUnk84 = lbl_8019606C->m_pUnk10->m_fUnk1C;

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
        m_unkD4.Unk7F28E8EC();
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
        delete m_pUnk38;
        m_pUnk38 = TNULL;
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
        lbl_8019606C->m_pUnk10->Unk7F29581C();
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
        fn_7F0749F4();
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
    fn_7F012120(m_pUnk58);
    bool bUnk48 = m_pUnk48->Unk6();
    bool bUnk54 = fn_7F015754(m_pUnk54);
    return bUnk48 & bUnk54;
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
    TUnk7F29E4F0 *pUnk = new TUnk7F29E4F0("data\\strpool.dat", 0x400, 0, &lbl_800E86DC, 0);
    lbl_80196050->Unk7F295F98(pUnk);
    TUnk7F29DA70 *pUnk2 = new TUnk7F29DA70(&lbl_800E86DC);
    lbl_80196050->Unk7F295FA4(pUnk2);
    pUnk->Unk7F29F190();
    return TTRUE;
}

// fn_7F005A60
TBOOL AApplication::CreateUnk5A60()
{
    lbl_8012E274.Unk7F28EAEC(0x40);
    lbl_8012F120.Unk7F28EAEC(0x40);
    lbl_8012F144.Unk7F28EAEC(0x40);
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
TBOOL AApplication::CallbackAF8()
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
        if (!TStringManager::String8Compare(argv[i], "-width") && i + 1 < argc) {
            m_unk8C = TStringManager::String8ToInt(argv[i + 1]);
        } else if (!TStringManager::String8Compare(argv[i], "-height") && i + 1 < argc) {
            m_unk90 = TStringManager::String8ToInt(argv[i + 1]);
        } else if (!TStringManager::String8Compare(argv[i], "-fullscreen")) {
            m_unk94 = 1;
        } else if (!TStringManager::String8Compare(argv[i], "-view")) {
            m_unk98 = 1;
        } else if (!TStringManager::String8Compare(argv[i], "-level")) {
            static const struct {
                const TCHAR *m_szName;
                TINT m_iLevel;
            } s_aLevels[] = {
                { "DP01", 0 }, { "DP02", 1 }, { "DP03", 2 }, { "DP04", 3 },  { "SB01", 4 },
                { "SB02", 5 }, { "SB03", 6 }, { "SB04", 7 }, { "TT01", 8 },  { "TT02", 9 },
                { "TT04", 10 }, { "JN01", 11 }, { "JN04", 12 },
            };
            for (TINT j = 0; j < 13; j++) {
                if (!TStringManager::String8Compare(argv[i + 1], s_aLevels[j].m_szName, 4)) {
                    m_unkC0 = s_aLevels[j].m_iLevel;
                    break;
                }
            }
        } else if (!TStringManager::String8Compare(argv[i], "-PR")) {
            m_unkBC = 1;
        } else if (!TStringManager::String8Compare(argv[i], "-script") && i + 2 < argc) {
            m_unk9C = 1;
            if (!TStringManager::String8Compare(argv[i + 1], "-DP01"))
                m_unkA0 = 0;
            else if (!TStringManager::String8Compare(argv[i + 1], "-DP02"))
                m_unkA0 = 1;
            else if (!TStringManager::String8Compare(argv[i + 1], "-DP03"))
                m_unkA0 = 2;
            else if (!TStringManager::String8Compare(argv[i + 1], "-DP04"))
                m_unkA0 = 3;
            else if (!TStringManager::String8Compare(argv[i + 1], "-TT01"))
                m_unkA0 = 8;
            else if (!TStringManager::String8Compare(argv[i + 1], "-TT02"))
                m_unkA0 = 9;
            else if (!TStringManager::String8Compare(argv[i + 1], "-TT04"))
                m_unkA0 = 10;
            else if (!TStringManager::String8Compare(argv[i + 1], "-JN01"))
                m_unkA0 = 11;
            else if (!TStringManager::String8Compare(argv[i + 1], "-JN04"))
                m_unkA0 = 12;
            else if (!TStringManager::String8Compare(argv[i + 1], "-SB01"))
                m_unkA0 = 4;
            else if (!TStringManager::String8Compare(argv[i + 1], "-SB02"))
                m_unkA0 = 5;
            else if (!TStringManager::String8Compare(argv[i + 1], "-SB03"))
                m_unkA0 = 6;
            else if (!TStringManager::String8Compare(argv[i + 1], "-SB04"))
                m_unkA0 = 7;
            else if (!TStringManager::String8Compare(argv[i + 1], "-LAB"))
                m_unkA0 = 14;

            m_strUnkA4 = argv[i + 2];
            m_strUnkA4.Remove(0, 1);
            TINT iSlash = m_strUnkA4.FindReverse('\\');
            m_strUnkB0.Copy(m_strUnkA4);
            m_strUnkB0.Remove(0, iSlash + 1);
            m_strUnkB0.Remove(m_strUnkB0.Length() - 4, 4);
        }
    }
}

// fn_7F005F98
TBOOL AApplication::CallbackF98(void *a_pUnk)
{
    if (!fn_7F294220(a_pUnk))
        fn_7F2940F0(a_pUnk);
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
    if (pUnk && (!lbl_801960F0 || lbl_801960F0(pUnk)))
        return pUnk->m_uiFlags & 1;
    return TFALSE;
}

// fn_7F00606C: prints the memory statistics of a memory block (the global block if TNULL).
void PrintMemInfo(const TCHAR *a_szName, TMemoryHeap *a_pMemBlock)
{
    if (!a_pMemBlock)
        a_pMemBlock = lbl_80196080->GetGlobalBlock();
    TMemory::MemInfo oInfo;
    TMemory::GetMemInfo(oInfo, a_pMemBlock);
    fn_7F28E518("%s:\tF=%i, \tU=%i, \tH=%i, \tSH=%i, \tLH=%i\n", a_szName, oInfo.m_uiLogicTotalFree,
                oInfo.m_uiLogicTotalUsed, oInfo.m_iNumHoles, oInfo.m_uiSmallestHole, oInfo.m_uiLargestHole);
}
