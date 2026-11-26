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

// Object at AApplication+0x48; its sixth virtual function is called by fn_7F0058C0.
class TUnkApp48 {
public:
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual TINT Unk6();
};

// Object at AApplication+0xD0, with flags at 0x40.
class TUnkAppD0 {
public:
    TINT m_unk00[16];
    TUINT m_uiFlags; // 0x40
};

// Objects made by AApplication::OnCreate, named after their constructors.
class TUnk7F055728 { // 0x60 bytes, kept in AApplication::m_pUnk24
public:
    TUnk7F055728();
    TBOOL Init();    // fn_7F055C88
    TBOOL Unk55CD0(); // fn_7F055CD0
    TINT m_unk00[0x60 / 4];
};

class TUnk7F035CA8 { // 0xDC bytes, kept in AApplication::m_pUnk5C
public:
    TUnk7F035CA8();
    TBOOL Init(); // fn_7F035F98
    TINT m_unk00[13];
    TINT m_unk34;
    TINT m_unk38[(0xDC - 0x38) / 4];
};

class TUnk7F013380 { // 0x18 bytes, kept in AApplication::m_pUnk20
public:
    TUnk7F013380();
    TINT m_unk00[0x18 / 4];
};

// The game's application class. The one instance is g_oTheApp (0x800E85B8).
class AApplication : public TApplication {
public:
    AApplication();
    virtual ~AApplication();
    virtual TBOOL OnCreate(TINT argc, TCHAR **argv);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime); // fn_7F004F0C
    virtual TBOOL OnDestroy();                   // fn_7F005274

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
    TINT m_unk28, m_unk2C, m_unk30, m_unk34, m_unk38,
        m_unk3C, m_unk40, m_unk44;
    TUnkApp48 *m_pUnk48;
    TINT m_unk4C, m_unk50;
    void *m_pUnk54;
    void *m_pUnk58;
    TUnk7F035CA8 *m_pUnk5C;
    TINT m_unk60, m_unk64, m_unk68, m_unk6C;
    TINT m_unk70;
    TINT m_unk74, m_unk78, m_unk7C;
    TFLOAT m_unk80;
    TINT m_unk84; // not set by the constructor
    TINT m_unk88, m_unk8C, m_unk90, m_unk94, m_unk98, m_unk9C, m_unkA0;
    TString8 m_strUnkA4; // set by -script: the script path without its first character
    TString8 m_strUnkB0; // set by -script: the script's file name without folder and extension
    TINT m_unkBC, m_unkC0, m_unkC4, m_unkC8, m_unkCC;
    TUnkAppD0 *m_pUnkD0;
    TUnk7F28E854 m_unkD4;
};

extern AApplication g_oTheApp;

#endif
