#ifndef GAME_ASHIELDDANNY_H
#define GAME_ASHIELDDANNY_H

#include "game/AShield.h"
#include "game/AShieldGhostEffect.h"

// Danny's shield (0x1A0 bytes): it adds three small ghost effects at 0x180
// and three impact effects in AShield's m_apUnk150 array. Its primary vtable
// is _vt.12AShieldDanny.7TObject and its TObject vtable _vt.12AShieldDanny.7TObject+0x20.
class AShieldDanny : public AShield {
    TDECLARE_CLASS();

public:
    AShieldDanny(void *a_pOwner);
    ~AShieldDanny(); // slot 1 of the primary vtable

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82
    virtual void OnShieldBroken(const TVector4 &a_rPosition, const TVector4 &a_rDirection); // slot 83

    // Stand-in for the empty string the original keeps just after its
    // "bad_alloc": the inline member that used it was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    AShieldGhostEffect m_aGhost[3]; // 0x180, 0x188, 0x190
    TUINT8 m_aUnk198[0x8];    // 0x198..0x19F
};

inline const TCHAR *AShieldDanny::UnkStripped() { return ""; }

#endif
