#ifndef GAME_APROPTRIGGERSS_H
#define GAME_APROPTRIGGERSS_H

#include "game/APropTrigger.h"
#include "toshi/TPString8.h"

// An APropTrigger that starts a scripted sequence when a player enters it.
// The property list supplies the sequence's name ("Sequence") and the
// EndLevel flag; 0x100 and 0x104 are extra state of this class.
class APropTriggerSS : public APropTrigger {
    TDECLARE_CLASS();

public:
    // The create functions inline this constructor. GCC also writes it out
    // of line here (this unit has the vtable), and the original linker
    // removed that unused copy: TSTRIPPED, defined after the class.
    APropTriggerSS() TSTRIPPED;

    // The inline destructor's only work is the implicit TPString8 member
    // destructor (the pooled sequence name); GCC writes the three vtable
    // assignments at the start of its body.
    virtual ~APropTriggerSS() {}

    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual TBOOL AcceptsObject(TObject &a_rObject); // slot 72

    void StartSequence();

    TINT m_iEndLevel;          // 0x100: the EndLevel property
    TINT m_iStarted;          // 0x104: set once the sequence has been started
    TPString8 m_strSequence; // 0x108
    TUINT8 m_aUnk10C[4];     // 0x10C..0x10F
};

inline APropTriggerSS::APropTriggerSS()
    : m_iEndLevel(0)
    , m_iStarted(0)
{
}

#endif
