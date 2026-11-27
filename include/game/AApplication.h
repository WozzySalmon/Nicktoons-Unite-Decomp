#ifndef GAME_AAPPLICATION_H
#define GAME_AAPPLICATION_H

#include "toshi/TApplication.h"
#include "toshi/TString8.h"

class AApplication;

// Classes not identified yet are named after their constructor's address
// (TUnk7F03AE80), or after their instance pointer for singletons. A comment
// "vtable at 0xNN" means GCC 2.95 puts the vtable pointer there, after the data.

class TUnk7F28E854 { // 0x14 bytes, at AApplication+0xD4. Destructor fn_7F28E874.
public:
    TUnk7F28E854() __asm__("fn_7F28E854");
    ~TUnk7F28E854();
    void Unk7F28E8B4(void *a_pEmitter, AApplication *a_pApp,
                     TBOOL (*a_fnCallback)(AApplication *, void *, bool *), TINT a_iUnk) __asm__("fn_7F28E8B4"); // fn_7F28E8B4
    void Unk7F28E8EC() __asm__("fn_7F28E8EC"); // fn_7F28E8EC
    TINT m_unk[5]; // the constructor points 0x0 and 0x4 at the object (a list head?)
};

class TUnk7F2458BCBase { // vtable at 0x48
public:
    TINT m_unk00[11];
    TINT m_unk2C;
    TINT m_unk30;
    TINT m_unk34[3];
    TUINT m_uiFlags; // 0x40
    TINT m_unk44;
    virtual ~TUnk7F2458BCBase();

    void SetUnk2C30(TINT a_iUnk2C, TINT a_iUnk30)
    {
        m_unk2C = a_iUnk2C;
        m_unk30 = a_iUnk30;
    }
};
class TUnk7F2458BC : public TUnk7F2458BCBase { // 0x460 bytes, at AApplication+0xD0
public:
    TUnk7F2458BC() __asm__("fn_7F2458BC");
    TINT m_unk4C[(0x460 - 0x4C) / 4];
};

class TPString8;
class TUnk7F03AE80Base { // vtable at 0, so the data is in the derived class
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F03AE80Base();
    virtual TBOOL Init();
    virtual void Unk5();
    virtual bool IsReady();
    virtual void Unk7();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Unk9();
    virtual void Shutdown();
};
class TUnk7F03AE80 : public TUnk7F03AE80Base { // 0xAAF60 bytes, at AApplication+0x48
public:
    TUnk7F03AE80() __asm__("fn_7F03AE80");
    void Unk7F03D4A4(const TPString8 &a_rName, TFLOAT a_fUnk, TFLOAT a_fUnk2) __asm__("fn_7F03D4A4"); // fn_7F03D4A4
    void Unk7F03FD24(TINT a_iUnk) __asm__("fn_7F03FD24"); // fn_7F03FD24
    void Unk7F040F0C(TINT a_iUnk) __asm__("fn_7F040F0C"); // fn_7F040F0C
    TINT m_unk04[(0xAAF60 - 4) / 4];
};

// Toshi's run-time type information (as in OpenBarnyard): every TObject has a
// virtual GetClass, and TClass::IsA checks a class against another.
class TClass {
public:
    TBOOL IsA(TClass *a_pClass) __asm__("fn_7F29417C"); // fn_7F29417C
    TINT m_unk00[0x30 / 4];
};

// Returned by TUnk7F0115C4::GetUnk. A Toshi TObject (GetClass is its first virtual).
class TUnk7F011E50Object {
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

class TUnk7F0115C4 { // 0x64 bytes, at AApplication+0x58; vtable at 0x60
public:
    TUnk7F0115C4() __asm__("fn_7F0115C4");
    TUnk7F011E50Object *GetUnk() __asm__("fn_7F011E50");      // fn_7F011E50
    TBOOL Init() __asm__("fn_7F0116BC");                     // fn_7F0116BC
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F01170C"); // fn_7F01170C
    void Unk7F011918(void *a_pUnk) __asm__("fn_7F011918");   // fn_7F011918
    void Unk7F012120() __asm__("fn_7F012120");               // fn_7F012120
    void Unk7F0117E8() __asm__("fn_7F0117E8");               // fn_7F0117E8
    void Shutdown() __asm__("fn_7F011FD0");                  // fn_7F011FD0
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk7F0115C4 *ms_pSingleton __asm__("lbl_80195650"); // lbl_80195650

    TINT m_unk00[0x60 / 4];
    virtual ~TUnk7F0115C4();
};

class TUnk7F0154C0 { // 0x10 bytes, at AApplication+0x54; vtable at 0xC
public:
    TUnk7F0154C0() __asm__("fn_7F0154C0");
    void Shutdown() __asm__("fn_7F015524");                  // fn_7F015524
    TBOOL Init() __asm__("fn_7F01551C");                     // fn_7F01551C
    bool IsReady() __asm__("fn_7F015754");                   // fn_7F015754
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0155D8"); // fn_7F0155D8
    TINT m_unk00[3];
    virtual ~TUnk7F0154C0();
};
class TUnk7F02FA7C { // 0xC bytes, at AApplication+0x28
public:
    TUnk7F02FA7C() __asm__("fn_7F02FA7C");
    ~TUnk7F02FA7C();                  // fn_7F02FA98
    TBOOL Init() __asm__("fn_7F02FAC8");                     // fn_7F02FAC8
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F02FB6C"); // fn_7F02FB6C
    void Shutdown() __asm__("fn_7F02FBFC");                  // fn_7F02FBFC
    TINT m_unk00[0xC / 4];
};
class TUnk7F02F338 { // 0x410 bytes, at AApplication+0x2C; vtable at 0x40C
public:
    TUnk7F02F338() __asm__("fn_7F02F338");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F02F408"); // fn_7F02F408
    TINT m_unk00[0x40C / 4];
    virtual ~TUnk7F02F338();
};
class TUnk7F21C7A0 { // 0x160 bytes, at AApplication+0x30
public:
    TUnk7F21C7A0() __asm__("fn_7F21C7A0");
    ~TUnk7F21C7A0();                  // fn_7F21CD4C
    void Unk7F21EAB0() __asm__("fn_7F21EAB0");               // fn_7F21EAB0
    void Shutdown() __asm__("fn_7F21F254");                  // fn_7F21F254
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F21F4C8"); // fn_7F21F4C8
    TINT m_unk00[0x160 / 4];
};
class TUnk7F01FCE8 { // 0x38 bytes, at AApplication+0x34
public:
    TUnk7F01FCE8() __asm__("fn_7F01FCE8");
    ~TUnk7F01FCE8();                  // fn_7F01FD68
    TBOOL Init() __asm__("fn_7F01FE30");                     // fn_7F01FE30
    void Shutdown() __asm__("fn_7F01FE38");                  // fn_7F01FE38
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F01FE3C"); // fn_7F01FE3C
    TINT m_unk00[0x38 / 4];
};
class TUnk7F0069BCBase { // vtable at 0, so the data is in the derived class
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F0069BCBase();
};
class TUnk7F0069BC : public TUnk7F0069BCBase { // 0x9C bytes, at AApplication+0x38
public:
    TUnk7F0069BC() __asm__("fn_7F0069BC");
    TINT m_unk04[(0x9C - 4) / 4];
};
class TUnk7F028A38Base { // vtable at 0, so the data is in the derived class
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F028A38Base();
};
class TUnk7F028A38 : public TUnk7F028A38Base { // 0xFC bytes, at AApplication+0x3C
public:
    TUnk7F028A38() __asm__("fn_7F028A38");
    TINT m_unk04[(0xFC - 4) / 4];
};
class TUnk7F05EF50 { // 0x24 bytes, at AApplication+0x40
public:
    TUnk7F05EF50() __asm__("fn_7F05EF50");
    ~TUnk7F05EF50(); // fn_7F05EFD4
    TINT m_unk00[0x24 / 4];
};
class TUnk7F0751A8Base { // vtable at 0, so the data is in the derived class
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F0751A8Base();
};
class TUnk7F0751A8 : public TUnk7F0751A8Base { // 0x16030 bytes, at AApplication+0x44
public:
    TUnk7F0751A8() __asm__("fn_7F0751A8");
    TINT m_unk04[(0x16030 - 4) / 4];
};
class TUnk7F039648 { // 0x38 bytes, at AApplication+0x4C; vtable at 0x34
public:
    TUnk7F039648() __asm__("fn_7F039648");
    TINT m_unk00[0x34 / 4];
    virtual ~TUnk7F039648();
};
class TUnk7F02132C { // 0x20 bytes, at AApplication+0x50
public:
    TUnk7F02132C() __asm__("fn_7F02132C");
    ~TUnk7F02132C();                  // fn_7F021360
    TBOOL Init(const TCHAR *a_szFile) __asm__("fn_7F0213B4"); // fn_7F0213B4
    void Shutdown() __asm__("fn_7F021430");                  // fn_7F021430
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F021A80"); // fn_7F021A80
    TINT m_unk00[0x20 / 4];
};
class TUnk7F0274D8 { // 0x70 bytes, at AApplication+0x60; vtable at 0x6C
public:
    TUnk7F0274D8() __asm__("fn_7F0274D8");
    TBOOL Init() __asm__("fn_7F0276E4");                     // fn_7F0276E4
    void Shutdown() __asm__("fn_7F02779C");                  // fn_7F02779C
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0277D4"); // fn_7F0277D4
    TINT m_unk00[0x6C / 4];
    virtual ~TUnk7F0274D8();
};
class TUnk7F051598 { // base of TUnk7F0516D4 (constructor fn_7F051598); vtable at 0x20
public:
    TINT m_unk00[8];
    virtual ~TUnk7F051598();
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
class TUnk7F0516D4 : public TUnk7F051598 { // 0x180 bytes, at AApplication+0x64
public:
    static TUnk7F0516D4 *Create() __asm__("fn_7F0516D4"); // fn_7F0516D4: new TUnk7F0516D4 (constructor fn_7F051708)
    TINT m_unk24[(0x180 - 0x24) / 4];
};
struct TUnk7F240314_C0 {
    TFLOAT m_fUnk0;
    TFLOAT m_fUnk4;
    TINT Unk7F240914() __asm__("fn_7F240914"); // fn_7F240914
};
class TUnk7F240314_C {
public:
    TINT m_unk00[0xC0 / 4];
    TUnk7F240314_C0 m_oUnkC0;
};
class TUnk7F240314 { // 0x10 bytes, at AApplication+0x68
public:
    TUnk7F240314(TINT a_iUnk, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_7F240314");
    ~TUnk7F240314(); // fn_7F2403BC
    TINT m_unk00[3];
    TUnk7F240314_C *m_pUnkC;
};
class TUnk7F2402AC { // 0x38 bytes, at AApplication+0x6C; freed without a destructor
public:
    TUnk7F2402AC() { Init(); }
    void Init() __asm__("fn_7F2402AC");
    TINT m_unk00[0x38 / 4];
};

class TUnk7F055728 { // 0x60 bytes, at AApplication+0x24; vtable at 0x5C
public:
    TUnk7F055728() __asm__("fn_7F055728");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F055958"); // fn_7F055958
    TBOOL Init() __asm__("fn_7F055C88");                     // fn_7F055C88
    TBOOL Unk55CD0() __asm__("fn_7F055CD0");                 // fn_7F055CD0
    void Shutdown() __asm__("fn_7F055FC8");                  // fn_7F055FC8
    TINT m_unk00[0x5C / 4];
    virtual ~TUnk7F055728();
};

class TUnk7F035CA8 { // 0xDC bytes, at AApplication+0x5C; vtable at 0xD8
public:
    TUnk7F035CA8() __asm__("fn_7F035CA8");
    TBOOL Init() __asm__("fn_7F035F98");                     // fn_7F035F98
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F03658C"); // fn_7F03658C
    void Unk7F0363EC() __asm__("fn_7F0363EC");               // fn_7F0363EC
    void Shutdown() __asm__("fn_7F0366D4");                  // fn_7F0366D4
    TINT m_unk00[13];
    TINT m_unk34;
    TINT m_unk38[(0xD8 - 0x38) / 4];
    virtual ~TUnk7F035CA8();
};

class TUnk7F013380 { // 0x18 bytes, at AApplication+0x20 until InitApp has run; vtable at 0x14
public:
    TUnk7F013380() __asm__("fn_7F013380");
    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F01361C"); // fn_7F01361C
    TINT m_unk00[5];
    virtual ~TUnk7F013380();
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
    static TBOOL CallbackF98(void *a_pUnk);

    TINT m_unk1C;
    TUnk7F013380 *m_pUnk20;
    TUnk7F055728 *m_pUnk24;
    TUnk7F02FA7C *m_pUnk28;
    TUnk7F02F338 *m_pUnk2C;
    TUnk7F21C7A0 *m_pUnk30;
    TUnk7F01FCE8 *m_pUnk34;
    TUnk7F0069BC *m_pUnk38;
    TUnk7F028A38 *m_pUnk3C;
    TUnk7F05EF50 *m_pUnk40;
    TUnk7F0751A8 *m_pUnk44;
    TUnk7F03AE80 *m_pUnk48;
    TUnk7F039648 *m_pUnk4C;
    TUnk7F02132C *m_pUnk50;
    TUnk7F0154C0 *m_pUnk54;
    TUnk7F0115C4 *m_pUnk58;
    TUnk7F035CA8 *m_pUnk5C;
    TUnk7F0274D8 *m_pUnk60;
    TUnk7F0516D4 *m_pUnk64;
    TUnk7F240314 *m_pUnk68;
    TUnk7F2402AC *m_pUnk6C;
    TINT m_unk70;
    TINT m_unk74, m_unk78, m_unk7C;
    TFLOAT m_unk80;  // the longest frame time OnUpdate passes on
    TFLOAT m_fUnk84; // not set by the constructor
    TINT m_unk88, m_unk8C, m_unk90, m_unk94, m_unk98, m_unk9C, m_unkA0;
    TString8 m_strUnkA4; // set by -script: the script path without its first character
    TString8 m_strUnkB0; // set by -script: the script's file name without folder and extension
    TINT m_unkBC, m_unkC0, m_unkC4, m_unkC8, m_unkCC;
    TUnk7F2458BC *m_pUnkD0;
    TUnk7F28E854 m_unkD4;
};

extern AApplication g_oTheApp;

#endif
