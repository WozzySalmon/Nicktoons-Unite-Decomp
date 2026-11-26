#ifndef GAME_AAPPLICATION_H
#define GAME_AAPPLICATION_H

#include "toshi/TApplication.h"
#include "toshi/TString8.h"

// Member types not identified yet, named after their constructor's address.
class TUnk7F28E854 { // Destructor fn_7F28E874.
public:
    TUnk7F28E854();
    ~TUnk7F28E854();
    TINT m_unk;
};

// Object at AApplication+0xD0, with flags at 0x40.
class TUnkAppD0 {
public:
    TINT m_unk00[16];
    TUINT m_uiFlags; // 0x40
};

// Objects AApplication makes and updates, named after their constructors.
class TUnk7F03AE80 { // 0xAAF60 bytes, at AApplication+0x48
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual TINT Unk6();
    virtual void Unk7();
    virtual void Update(TFLOAT a_fDeltaTime);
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

class TUnk7F0115C4 { // 0x64 bytes, at AApplication+0x58. The instance is ms_pSingleton.
public:
    TUnk7F011E50Object *GetUnk();      // fn_7F011E50
    void Update(TFLOAT a_fDeltaTime); // fn_7F01170C
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk7F0115C4 *ms_pSingleton; // lbl_80195650
};

class TUnk7F0154C0 { // 0x10 bytes, at AApplication+0x54
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F0155D8
};
class TUnk7F02FA7C { // 0xC bytes, at AApplication+0x28
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F02FB6C
};
class TUnk7F02F338 { // 0x410 bytes, at AApplication+0x2C
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F02F408
};
class TUnk7F21C7A0 { // 0x160 bytes, at AApplication+0x30
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F21F4C8
};
class TUnk7F01FCE8 { // 0x38 bytes, at AApplication+0x34
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F01FE3C
};
class TUnk7F02132C { // 0x20 bytes, at AApplication+0x50
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F021A80
};
class TUnk7F0274D8 { // 0x70 bytes, at AApplication+0x60
public:
    void Update(TFLOAT a_fDeltaTime); // fn_7F0277D4
};
class TUnk7F0516D4 { // made by fn_7F0516D4, at AApplication+0x64
public:
    TINT m_unk00[8];
    // 0x20: vtable pointer
    virtual void Unk1();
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
};
class TUnk7F055728 { // 0x60 bytes, kept in AApplication::m_pUnk24
public:
    TUnk7F055728();
    void Update(TFLOAT a_fDeltaTime); // fn_7F055958
    TBOOL Init();    // fn_7F055C88
    TBOOL Unk55CD0(); // fn_7F055CD0
    TINT m_unk00[0x60 / 4];
};

class TUnk7F035CA8 { // 0xDC bytes, kept in AApplication::m_pUnk5C
public:
    TUnk7F035CA8();
    TBOOL Init(); // fn_7F035F98
    void Update(TFLOAT a_fDeltaTime); // fn_7F03658C
    TINT m_unk00[13];
    TINT m_unk34;
    TINT m_unk38[(0xDC - 0x38) / 4];
};

class TUnk7F013380 { // 0x18 bytes, kept in AApplication::m_pUnk20 until InitApp has run
public:
    TUnk7F013380();
    TBOOL Update(TFLOAT a_fDeltaTime); // fn_7F01361C

    TINT m_unk00[5];
    // 0x14: vtable pointer
    virtual ~TUnk7F013380();
};

// The game's application class. The one instance is g_oTheApp (0x800E85B8).
class AApplication : public TApplication {
public:
    AApplication();
    virtual ~AApplication();
    virtual TBOOL OnCreate(TINT argc, TCHAR **argv);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual TBOOL OnDestroy();                   // fn_7F005274

    void InitApp(); // fn_7F004424
    void ParseCommandLine(TINT argc, TCHAR **argv); // fn_7F005B50
    TBOOL CreateUnk59C4(); // fn_7F0059C4
    TBOOL CreateUnk5A60(); // fn_7F005A60

    void Shutdown(TBOOL a_bUnk);
    void SetUnk74(TINT a_iUnk);
    void SetUnk78(TINT a_iUnk);
    void SetUnk7C(TINT a_iUnk);
    TBOOL IsUnkReady();
    void SetUnkD0Flag(TINT a_iEnable);
    TBOOL GetUnkD0Flag();

    TBOOL CallbackAB4();
    static TBOOL CallbackABC();
    static TBOOL CallbackAF8();
    static TBOOL OnUnk7CEvent(AApplication *a_pApp, void *a_pUnk, bool *a_pData);
    static TBOOL CallbackF98(void *a_pUnk);

    TINT m_unk1C;
    TUnk7F013380 *m_pUnk20;
    TUnk7F055728 *m_pUnk24;
    TUnk7F02FA7C *m_pUnk28;
    TUnk7F02F338 *m_pUnk2C;
    TUnk7F21C7A0 *m_pUnk30;
    TUnk7F01FCE8 *m_pUnk34;
    TINT m_unk38, m_unk3C, m_unk40, m_unk44;
    TUnk7F03AE80 *m_pUnk48;
    TINT m_unk4C;
    TUnk7F02132C *m_pUnk50;
    TUnk7F0154C0 *m_pUnk54;
    TUnk7F0115C4 *m_pUnk58;
    TUnk7F035CA8 *m_pUnk5C;
    TUnk7F0274D8 *m_pUnk60;
    TUnk7F0516D4 *m_pUnk64;
    TINT m_unk68, m_unk6C;
    TINT m_unk70;
    TINT m_unk74, m_unk78, m_unk7C;
    TFLOAT m_unk80;
    TFLOAT m_fUnk84; // not set by the constructor
    TINT m_unk88, m_unk8C, m_unk90, m_unk94, m_unk98, m_unk9C, m_unkA0;
    TString8 m_strUnkA4; // set by -script: the script path without its first character
    TString8 m_strUnkB0; // set by -script: the script's file name without folder and extension
    TINT m_unkBC, m_unkC0, m_unkC4, m_unkC8, m_unkCC;
    TUnkAppD0 *m_pUnkD0;
    TUnk7F28E854 m_unkD4;
};

extern AApplication g_oTheApp;

#endif
