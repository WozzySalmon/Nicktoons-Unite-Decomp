#ifndef GAME_APROPCROCKERVALVE_H
#define GAME_APROPCROCKERVALVE_H

#include "game/AWorldPropAnimated.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/TUnk7F1FBA84.h"

// A prop that raises a shield while a player is near it (0x190 bytes). Its
// unit is src/game/APropCrockerValve.cpp. Its main vtable is lbl_80074F98,
// its table for TUnk7F13ED24 lbl_80074F78 and its TObject vtable
// lbl_80075240. The pooled name of the world prop is "TT_Generator".
class APropCrockerValve : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropCrockerValve();
    virtual ~APropCrockerValve(); // slot 1

    // Declared in emission order: GCC writes the out-of-line functions in
    // the order of the definitions in the .cpp.
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083C50(); // slot 22
    void Unk7F129380(TBOOL a_bUnk); // called by ACrocker
    virtual void Unk7F084718(); // slot 59

    // GCC writes these inline virtual functions after the static
    // initialiser, in this order.
    // fn_7F1296AC stores its argument.
    virtual void Unk7F084714(TINT a_iUnk) { m_iUnk180 = a_iUnk; } // slot 58
    virtual TBOOL Unk7F084694() { return !m_iUnk178; } // slot 47
    virtual TINT Unk7F084688() { return m_iUnk178 == 1; } // slot 45
    virtual TINT Unk7F08470C() { return m_iUnk17C; } // slot 56

    // Stand-in for the removed inline function whose empty string leaves
    // four zero bytes after "bad_alloc" in this unit's .rodata.
    const TCHAR *UnkStripped() TSTRIPPED;

    AShieldCalamitousCrocker *m_pUnk170; // 0x170
    TFLOAT m_fUnk174; // 0x174
    TINT m_iUnk178; // 0x178
    TINT m_iUnk17C; // 0x17C
    TINT m_iUnk180; // 0x180
    TFLOAT m_fUnk184; // 0x184
    TUINT8 m_aUnk188[0x8]; // 0x188..0x18F
};

inline const TCHAR *APropCrockerValve::UnkStripped() { return ""; }

#endif
