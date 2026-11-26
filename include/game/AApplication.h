#ifndef GAME_AAPPLICATION_H
#define GAME_AAPPLICATION_H

#include "toshi/TApplication.h"

// Member types not identified yet, named after their constructor's address.
class TUnk7F29FFB4 { // 0xC bytes. Destructor fn_7F2A01B0.
public:
    TUnk7F29FFB4(TINT a_iUnk);
    ~TUnk7F29FFB4();
    TINT m_unk[3];
};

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

// The game's application class. The one instance is g_oTheApp (0x800E85B8).
class AApplication : public TApplication {
public:
    AApplication();
    virtual ~AApplication();

    void Shutdown(TBOOL a_bUnk);
    void SetUnk74(TINT a_iUnk);
    void SetUnk78(TINT a_iUnk);
    void SetUnk7C(TINT a_iUnk);
    TBOOL IsUnkReady();
    void SetUnkD0Flag(TINT a_iEnable);
    TBOOL GetUnkD0Flag();

    static TBOOL CallbackAB4();
    static TBOOL CallbackABC();
    static TBOOL CallbackAF8();
    static TBOOL OnUnk7CEvent(AApplication *a_pApp, void *a_pUnk, bool *a_pData);
    static TBOOL CallbackF98(void *a_pUnk);

    TINT m_unk1C, m_unk20, m_unk24, m_unk28, m_unk2C, m_unk30, m_unk34, m_unk38,
        m_unk3C, m_unk40, m_unk44;
    TUnkApp48 *m_pUnk48;
    TINT m_unk4C, m_unk50;
    void *m_pUnk54;
    void *m_pUnk58;
    TINT m_unk5C, m_unk60, m_unk64, m_unk68, m_unk6C;
    TINT m_unk70;
    TINT m_unk74, m_unk78, m_unk7C;
    TFLOAT m_unk80;
    TINT m_unk84; // not set by the constructor
    TINT m_unk88, m_unk8C, m_unk90, m_unk94, m_unk98, m_unk9C, m_unkA0;
    TUnk7F29FFB4 m_unkA4;
    TUnk7F29FFB4 m_unkB0;
    TINT m_unkBC, m_unkC0, m_unkC4, m_unkC8, m_unkCC;
    TUnkAppD0 *m_pUnkD0;
    TUnk7F28E854 m_unkD4;
};

extern AApplication g_oTheApp;

#endif
