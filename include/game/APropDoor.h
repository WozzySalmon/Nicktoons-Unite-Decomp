#ifndef GAME_APROPDOOR_H
#define GAME_APROPDOOR_H

#include "game/AWorldPropAnimated.h"

class ANamedAnimation;

// A door (0x1A0 bytes). Its unit is game/APropDoor.cpp. Its main vtable is
// _vt.9APropDoor: the slots below are the ones whose function differs from
// AWorldPropAnimated's (tools/vtdecl.py); slot 43 is pure. _vt.9APropDoor.12ATriggerUtil is
// its table for ATriggerUtil (the destructor and slot 34's function).
class APropDoor : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropDoor();
    virtual ~APropDoor(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData) = 0; // slot 43: pure in APropDoor
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66

    void Open();
    void Close();
    void CloseAtOnce();
    void PlayDoorAnimation(const TPString8 &a_rName); // APropDoorHold::OnTriggered passes a pooled string
    void FinishDoorAnimation();
    void CreateAnimations();
    TFLOAT UnkStripped1() TSTRIPPED;
    TFLOAT UnkStripped2() TSTRIPPED;

    TINT m_iDoorState; // 0x170: the state (APropDoorTrigger sets it too)
    TINT m_iOpened;                         // 0x174
    TINT m_iUnk178;                         // 0x178
    TUINT8 m_aUnk17C[4];                    // 0x17C..0x17F
    TFLOAT m_fCloseTime;                       // 0x180: the time left to close
    TINT m_iClosing;                         // 0x184: the close timer is running
    TBOOL m_bStayOpen;                        // 0x188: read by "StayOpen"
    ANamedAnimation *m_pOpenAnimation;                // 0x18C: the "open" named animation
    ANamedAnimation *m_pCloseAnimation;                // 0x190: the "close" named animation
    class AToshiAnimationRef *m_pPlaying;          // 0x194: the animation being played
    TUINT8 m_aUnk198[0x1A0 - 0x198];        // 0x198..0x19F
};

#endif
