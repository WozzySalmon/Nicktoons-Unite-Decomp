#ifndef GAME_APROPTRAMP_H
#define GAME_APROPTRAMP_H

#include "game/AWorldPropAnimated.h"
#include "game/APropPlatform.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TMatrix44.h"
#include "toshi/T2DynamicVector.h"

class TUnk7F069E78;
class ANTCharEntity;

// A trampoline prop (0x1A0 bytes): its unit, game/Unk7F15C208.cpp, is not
// decompiled yet. Its TClass parent is AWorldPropAnimated and its main vtable
// is lbl_80086480. Only the slots and members that APropAnemone's code reads
// are declared here.
class APropTramp : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    // This unit defines all of these functions; symbols.txt holds their
    // compiled names, so they carry no original labels.
    APropTramp();
    APropTramp(const TPString8 &a_rName, APropPlatform *a_pOwner);
    virtual ~APropTramp(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties); // slot 34
    virtual void Unk7F082B04(const TVector4 &a_rcColour); // slot 66
    virtual void Unk7F13D4A4(const TMatrix44 *a_pTransform, const TVector4 *a_pAABB,
                             const TCHAR *a_szName, void *a_pUnk); // slot 81
    virtual void Unk7F07DB8C(); // slot 84

    TINT m_iUnk170;            // 0x170
    T2DynamicVector<ANTCharEntity *> m_aUnk174; // 0x174..0x18B: the characters on it
    TUINT8 m_aUnk18C[4];       // 0x18C..0x18F
    TFLOAT m_fUnk190;          // 0x190
    TUnk7F022F6C *m_pUnk194;   // 0x194: named animation
    APropPlatform *m_pUnk198;  // 0x198: owner/platform
    TINT m_iUnk19C;            // 0x19C: bounce sound
};

#endif
