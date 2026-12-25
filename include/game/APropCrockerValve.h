#ifndef GAME_APROPCROCKERVALVE_H
#define GAME_APROPCROCKERVALVE_H

#include "game/AWorldPropAnimated.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/AIceCube.h"

// A prop that raises a shield while a player is near it (0x190 bytes). Its
// unit is src/game/APropCrockerValve.cpp. Its main vtable is _vt.17APropCrockerValve,
// its table for ATriggerUtil _vt.17APropCrockerValve.12ATriggerUtil and its TObject vtable
// _vt.17APropCrockerValve.7TObject. The pooled name of the world prop is "TT_Generator".
class APropCrockerValve : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropCrockerValve();
    virtual ~APropCrockerValve(); // slot 1

    // Declared in emission order: GCC writes the out-of-line functions in
    // the order of the definitions in the .cpp.
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PreRenderUpdate(); // slot 22
    void SetShielded(TBOOL a_bShielded); // called by ACrocker
    virtual void OnIceCubeBroken(); // slot 59

    // GCC writes these inline virtual functions after the static
    // initialiser, in this order.
    // APropCrockerValve::OnFrozen stores its argument.
    virtual void OnFrozen(TINT a_iFrozen) { m_iFrozen = a_iFrozen; } // slot 58
    virtual TBOOL IsAttackableProp() { return !m_iOpened; } // slot 47
    virtual TINT IsDead() { return m_iOpened == 1; } // slot 45
    virtual TINT CanBeFrozen() { return m_iCanFreeze; } // slot 56

    // A member the original linker stripped (see the .cpp).
    TFLOAT UnkStripped() TSTRIPPED;

    AShieldCalamitousCrocker *m_pValveShield; // 0x170
    TFLOAT m_fUnk174; // 0x174
    TINT m_iOpened; // 0x178
    TINT m_iCanFreeze; // 0x17C
    TINT m_iFrozen; // 0x180
    TFLOAT m_fChargeAngle; // 0x184
    TUINT8 m_aUnk188[0x8]; // 0x188..0x18F
};

#endif
