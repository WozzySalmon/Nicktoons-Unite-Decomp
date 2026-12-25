#ifndef GAME_APROPTRIGGERFLYTROUGH_H
#define GAME_APROPTRIGGERFLYTROUGH_H

#include "game/APropTrigger.h"
#include "toshi/TPString8.h"

// The trigger's 8 bytes at 0x100, zeroed by their own constructor: the
// trigger has no constructor of its own (an inline one would be written out
// with a third 0.0f constant, which the original's .rodata doesn't have).
struct AFlyThroughStart {
    AFlyThroughStart() : m_iUnk0(0), m_fDuration(0.0f) {}
    TINT m_iUnk0;       // 0x0
    TFLOAT m_fDuration; // 0x4: property "Duration"
};

// A trigger that starts a fly-through camera state. It reads "CameraAnim",
// "Duration" and "OnEndTarget" from its properties; after it has fired once
// (m_iUnkE0) it pushes an AFlyThroughState and can call slot 43 on the entity
// named by "OnEndTarget". 0x110 bytes, TClass version 0x10000.
class APropFlyThroughTrigger : public APropTrigger {
    TDECLARE_CLASS();

public:
    virtual ~APropFlyThroughTrigger() {}

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual TBOOL AcceptsObject(TObject &a_rObject); // slot 72

    void StartFlyThrough();
    void TriggerEndTarget();

    AFlyThroughStart m_oStart;              // 0x100
    TPString8 m_strCameraAnim;      // 0x108: property "CameraAnim"
    TPString8 m_strOnEndTarget;     // 0x10C: property "OnEndTarget"
};


#endif
