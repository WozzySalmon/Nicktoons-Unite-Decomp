#ifndef TOSHI_TAPPLICATION_H
#define TOSHI_TAPPLICATION_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"

// Toshi's application base class. Constructor fn_7F28E1AC, destructor fn_7F28E200.
// GCC 2.95 puts the vtable pointer after the data of the first class with virtual
// functions, so it sits at 0x18 here, after these 6 words.
class TApplication {
public:
    TApplication();
    virtual ~TApplication();
    virtual TBOOL OnCreate(TINT argc, TCHAR **argv); // fn_7F28E360
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F28E378");
    virtual TBOOL OnDestroy() __asm__("fn_7F28E38C");

    TINT m_unk00[6]; // 0x00
    // 0x18: vtable pointer
};

#endif
