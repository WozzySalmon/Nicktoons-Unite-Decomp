#ifndef GAME_ASHIELDCOCKERVALVE_H
#define GAME_ASHIELDCOCKERVALVE_H

#include "game/AShield.h"
#include "game/AShieldEffect.h"

// A shield that replaces four of AShield's virtual functions. Its primary
// vtable is lbl_8009EE70 and its TObject vtable lbl_8009F130.
class AShieldCrockerValve : public AShield {
    TDECLARE_CLASS();

public:
    ~AShieldCrockerValve(); // slot 1 of the primary vtable

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82

    // Three members the original's linker removed (bodies unknown); their
    // constant, string and constant stayed in .rodata, in that order, after
    // the "bad_alloc" block. Defined in the .cpp: as inline functions the
    // string would be written out first, when the header is read.
    TSTRIPPED TFLOAT UnkStrippedZero();
    TSTRIPPED const TCHAR *UnkStrippedName();
    TSTRIPPED TFLOAT UnkStrippedOne();
};


#endif
