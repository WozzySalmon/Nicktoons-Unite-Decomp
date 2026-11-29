#ifndef GAME_APROPTRIGGERFLYTROUGH_H
#define GAME_APROPTRIGGERFLYTROUGH_H

#include "game/APropTrigger.h"
#include "toshi/TPString8.h"

// A trigger that starts a fly-through camera state. It reads "CameraAnim",
// "Duration" and "OnEndTarget" from its properties; after it has fired once
// (m_iUnkE0) it pushes an AFlyThroughState and can call slot 43 on the entity
// named by "OnEndTarget". 0x110 bytes, TClass version 0x10000.
class APropFlyThroughTrigger : public APropTrigger {
    TDECLARE_CLASS();

public:
    // Inlined in the create functions. GCC also writes a copy of it, which
    // the original's linker removed as unused: TSTRIPPED, defined after the
    // class (see ASSeqFlag.h).
    APropFlyThroughTrigger() TSTRIPPED;
    virtual ~APropFlyThroughTrigger() {}

    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk); // slot 32
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties); // slot 34 and TUnk7F13ED24 slot 2
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual TBOOL Unk7F153FCC(TObject &a_rObject); // slot 72

    void Unk7F151A98();
    void Unk7F151B80();

    TINT m_iUnk100;                 // 0x100: set to 0
    TFLOAT m_fDuration;             // 0x104: property "Duration"
    TPString8 m_strCameraAnim;      // 0x108: property "CameraAnim"
    TPString8 m_strOnEndTarget;     // 0x10C: property "OnEndTarget"
};

inline APropFlyThroughTrigger::APropFlyThroughTrigger()
    : m_iUnk100(0), m_fDuration(0.0f)
{
}

#endif
