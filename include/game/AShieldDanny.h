#ifndef GAME_ASHIELDDANNY_H
#define GAME_ASHIELDDANNY_H

#include "game/AShield.h"
#include "game/TUnk7F1F0768.h"

// Danny's shield (0x1A0 bytes): it adds three small ghost effects at 0x180
// and three impact effects in AShield's m_apUnk150 array. Its primary vtable
// is lbl_8009DD78 and its TObject vtable lbl_8009DD78+0x20.
class AShieldDanny : public AShield {
    TDECLARE_CLASS();

public:
    AShieldDanny(void *a_pUnk);
    ~AShieldDanny(); // slot 1 of the primary vtable

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F1ECAC4(); // slot 81
    virtual void Unk7F1ECBF8(); // slot 82
    virtual void Unk7F1ECD24(const TVector4 &a_rPosition, const TVector4 &a_rDirection); // slot 83

    // Stand-in for the empty string the original keeps just after its
    // "bad_alloc": the inline member that used it was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    TUnk7F1F0768 m_aGhost[3]; // 0x180, 0x188, 0x190
    TUINT8 m_aUnk198[0x8];    // 0x198..0x19F
};

inline const TCHAR *AShieldDanny::UnkStripped() { return ""; }

#endif
