#ifndef GAME_AAPPLICATION_H
#define GAME_AAPPLICATION_H

#include "toshi/TApplication.h"
#include "toshi/TString8.h"

// Classes not identified yet are named after their constructor's address
// (TUnk7F03AE80), or after their instance pointer for singletons. A comment
// "vtable at 0xNN" means GCC 2.95 puts the vtable pointer there, after the data.

class TUnk7F28E854 { // at AApplication+0xD4. Destructor fn_7F28E874.
public:
    TUnk7F28E854();
    ~TUnk7F28E854();
    void Unk7F28E8EC(); // fn_7F28E8EC
    TINT m_unk;
};

class TUnk7F2458BC { // 0x460 bytes, at AApplication+0xD0; flags at 0x40, vtable at 0x48
public:
    TINT m_unk00[16];
    TUINT m_uiFlags; // 0x40
    TINT m_unk44;
    virtual ~TUnk7F2458BC();
};

class TUnk7F03AE80 { // 0xAAF60 bytes, at AApplication+0x48; vtable at 0
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F03AE80();
    virtual void Unk4();
    virtual void Unk5();
    virtual TINT Unk6();
    virtual void Unk7();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Unk9();
    virtual void Shutdown();
};

// Returned by TUnk7F0115C4::GetUnk.
class TUnk7F29417C;
class TUnk7F011E50Object {
public:
    virtual TUnk7F29417C *Unk1();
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
    TUnk7F011E50Object *GetUnk();      // fn_7F011E50
    void Update(TFLOAT a_fDeltaTime); // fn_7F01170C
    void Unk7F0117E8();               // fn_7F0117E8
    void Shutdown();                  // fn_7F011FD0
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk7F0115C4 *ms_pSingleton; // lbl_80195650

    TINT m_unk00[0x60 / 4];
    virtual ~TUnk7F0115C4();
};

class TUnk7F0154C0 { // 0x10 bytes, at AApplication+0x54; vtable at 0xC
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F0155D8
    void Shutdown();                  // fn_7F015524
    TINT m_unk00[3];
    virtual ~TUnk7F0154C0();
};
class TUnk7F02FA7C { // 0xC bytes, at AApplication+0x28
public:
    ~TUnk7F02FA7C();                  // fn_7F02FA98
    void Update(TFLOAT a_fDeltaTime); // fn_7F02FB6C
    void Shutdown();                  // fn_7F02FBFC
};
class TUnk7F02F338 { // 0x410 bytes, at AApplication+0x2C; vtable at 0x40C
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F02F408
    TINT m_unk00[0x40C / 4];
    virtual ~TUnk7F02F338();
};
class TUnk7F21C7A0 { // 0x160 bytes, at AApplication+0x30
public:
    ~TUnk7F21C7A0();                  // fn_7F21CD4C
    void Shutdown();                  // fn_7F21F254
    void Update(TFLOAT a_fDeltaTime); // fn_7F21F4C8
};
class TUnk7F01FCE8 { // 0x38 bytes, at AApplication+0x34
public:
    ~TUnk7F01FCE8();                  // fn_7F01FD68
    void Shutdown();                  // fn_7F01FE38
    void Update(TFLOAT a_fDeltaTime); // fn_7F01FE3C
};
class TUnk7F0069BC { // 0x9C bytes, at AApplication+0x38; vtable at 0
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F0069BC();
};
class TUnk7F028A38 { // 0xFC bytes, at AApplication+0x3C; vtable at 0
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F028A38();
};
class TUnk7F05EF50 { // 0x24 bytes, at AApplication+0x40
public:
    ~TUnk7F05EF50(); // fn_7F05EFD4
};
class TUnk7F0751A8 { // 0x16030 bytes, at AApplication+0x44; vtable at 0
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual ~TUnk7F0751A8();
};
class TUnk7F039648 { // 0x38 bytes, at AApplication+0x4C; vtable at 0x34
public:
    TINT m_unk00[0x34 / 4];
    virtual ~TUnk7F039648();
};
class TUnk7F02132C { // 0x20 bytes, at AApplication+0x50
public:
    ~TUnk7F02132C();                  // fn_7F021360
    void Shutdown();                  // fn_7F021430
    void Update(TFLOAT a_fDeltaTime); // fn_7F021A80
};
class TUnk7F0274D8 { // 0x70 bytes, at AApplication+0x60; vtable at 0x6C
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F0277D4
    void Shutdown();                  // fn_7F02779C
    TINT m_unk00[0x6C / 4];
    virtual ~TUnk7F0274D8();
};
class TUnk7F0516D4 { // made by fn_7F0516D4, at AApplication+0x64; vtable at 0x20
public:
    TINT m_unk00[8];
    virtual ~TUnk7F0516D4();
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
    virtual void Unk13();
    virtual void Shutdown();
};
class TUnk7F240314 { // 0x10 bytes, at AApplication+0x68
public:
    ~TUnk7F240314(); // fn_7F2403BC
};
class TUnkApp6C { // 0x38 bytes, at AApplication+0x6C; freed without a destructor
public:
    TINT m_unk00[0x38 / 4];
};

class TUnk7F055728 { // 0x60 bytes, at AApplication+0x24; vtable at 0x5C
public:
    TUnk7F055728();
    void Update(TFLOAT a_fDeltaTime); // fn_7F055958
    TBOOL Init();                     // fn_7F055C88
    TBOOL Unk55CD0();                 // fn_7F055CD0
    void Shutdown();                  // fn_7F055FC8
    TINT m_unk00[0x5C / 4];
    virtual ~TUnk7F055728();
};

class TUnk7F035CA8 { // 0xDC bytes, at AApplication+0x5C; vtable at 0xD8
public:
    TUnk7F035CA8();
    TBOOL Init();                     // fn_7F035F98
    void Update(TFLOAT a_fDeltaTime); // fn_7F03658C
    void Unk7F0363EC();               // fn_7F0363EC
    void Shutdown();                  // fn_7F0366D4
    TINT m_unk00[13];
    TINT m_unk34;
    TINT m_unk38[(0xD8 - 0x38) / 4];
    virtual ~TUnk7F035CA8();
};

class TUnk7F013380 { // 0x18 bytes, at AApplication+0x20 until InitApp has run; vtable at 0x14
public:
    TUnk7F013380();
    TBOOL Update(TFLOAT a_fDeltaTime); // fn_7F01361C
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
    static TBOOL CallbackABC();
    TBOOL CallbackAF8();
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
    TUnkApp6C *m_pUnk6C;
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
