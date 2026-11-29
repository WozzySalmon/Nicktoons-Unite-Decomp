#ifndef GAME_ASHIELDCOCKERVALVE_H
#define GAME_ASHIELDCOCKERVALVE_H

#include "game/AShield.h"
#include "game/TUnk7F1ED53C.h"

// A shield that replaces four of AShield's virtual functions. Its primary
// vtable is lbl_8009EE70 and its TObject vtable lbl_8009F130.
class AShieldCrockerValve : public AShield {
    TDECLARE_CLASS();

public:
    ~AShieldCrockerValve(); // slot 1 of the primary vtable

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F1ECAC4(); // slot 81
    virtual void Unk7F1ECBF8(); // slot 82

    // Three members the original's linker removed (bodies unknown); their
    // constant, string and constant stayed in .rodata, in that order, after
    // the "bad_alloc" block. Defined in the .cpp: as inline functions the
    // string would be written out first, when the header is read.
    TSTRIPPED TFLOAT UnkStrippedZero();
    TSTRIPPED const TCHAR *UnkStrippedName();
    TSTRIPPED TFLOAT UnkStrippedOne();
};


#endif
