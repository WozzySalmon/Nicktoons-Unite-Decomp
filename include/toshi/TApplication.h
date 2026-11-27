#ifndef TOSHI_TAPPLICATION_H
#define TOSHI_TAPPLICATION_H

#include "toshi/Defines.h"
#include "toshi/TString8.h"

// Toshi's application base class (OpenJPOG's, without the console and the
// kernel pointer: the kernel is a global here). The code is in
// src/toshi/TApplication.cpp. GCC 2.95 puts the vtable pointer after the data
// of the first class with virtual functions, so it sits at 0x18.
class TApplication {
public:
    enum {
        TApplicationFlag_Created = 1 << 0,
        TApplicationFlag_Destroyed = 1 << 1,
    };

    TApplication();
    virtual ~TApplication();
    virtual TBOOL OnCreate(TINT argc, TCHAR **argv);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual TBOOL OnDestroy();

    TBOOL Create(const TCHAR *a_szName, TINT argc, TCHAR **argv);
    TBOOL Execute();
    void Destroy();

    // No inline members: GCC 2.95 emits every inline member function of a
    // class with virtual functions, out of line and unused, in the file that
    // defines its first virtual function (the original has no such copy).

    TString8 m_oName;     // 0x0
    TUINT m_uiState;      // 0xC
    TBOOL m_bVerbose;     // 0x10
    TBOOL m_bShowConsole; // 0x14
    // 0x18: vtable pointer
};

#endif
