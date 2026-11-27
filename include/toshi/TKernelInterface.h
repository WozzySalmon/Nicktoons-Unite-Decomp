#ifndef TOSHI_TKERNELINTERFACE_H
#define TOSHI_TKERNELINTERFACE_H

#include "toshi/THPTimer.h"
#include "toshi/TEvent.h"
#include "toshi/TNodeList.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"

class TScheduler;

// Toshi's DLL (lib/vmtext_libs.s, OpenJPOG's TDLL; on the GameCube Load always fails). Only
// what TKernelInterface uses is declared. The vtable pointer is at 0x10.
class TDLL {
public:
    TDLL();
    virtual ~TDLL();

    TBOOL Load(const TString8 &a_rFileName) __asm__("fn_7F2BAFD4");
    const TString8 &GetFileName() const __asm__("fn_7F2BAFE0");

    TString8 m_oFileName; // 0x0
    TINT m_iUnk0C;        // 0xC
};

// A loaded interface DLL, in the kernel's list (0x20 bytes, as in OpenJPOG).
class TKernelInterfaceDLL : public TDLL, public TNodeList<TKernelInterfaceDLL>::TNode {
public:
    TKernelInterfaceDLL() {}
    virtual ~TKernelInterfaceDLL() {}
};

// Toshi's kernel (OpenJPOG's TKernelInterface, 0x48 bytes): it owns the
// system timer and the scheduler. Unlike OpenJPOG's it isn't a TObject; its
// one instance is the singleton. The code is in src/toshi/TKernelInterface.cpp.
class TKernelInterface : public TSingleton<TKernelInterface> {
public:
    TKernelInterface();
    ~TKernelInterface();

    // Create the kernel and its scheduler (returns TTRUE), and destroy them
    // (toshi/TUtil.cpp). The names are unknown.
    static TBOOL Create() __asm__("fn_7F299B18");
    static void Destroy() __asm__("fn_7F299B78");

    // Updates the timer, counts the frame rate and updates the scheduler.
    void Update();
    TKernelInterfaceDLL *LoadInterface(const TString8 &a_rFileName);
    TKernelInterfaceDLL *FindInterface(const TString8 &a_rFileName);

    THPTimer *GetSystemTimer() { return &m_oSysTimer; }

    TGenericEmitter m_oEmitter;                   // 0x4
    TScheduler *m_pScheduler;                     // 0x10
    TNodeList<TKernelInterfaceDLL> m_Interfaces;  // 0x14
    TINT m_iUnk24;                                // 0x24
    THPTimer m_oSysTimer;                         // 0x28
    TFLOAT m_fDeltaTime;                          // 0x38
    TFLOAT m_fAvgFPS;                             // 0x3C
    TUINT m_uiNumFrames;                          // 0x40
    TINT m_iUnk44;                                // 0x44
};

// The singleton's pointer, by another name (toshi/TScheduler.cpp).
// toshi/TApplication.cpp declares the kernel itself (see there).
extern TKernelInterface *g_pKernel __asm__("_t10TSingleton1Z16TKernelInterface.ms_pSingleton");

#endif
