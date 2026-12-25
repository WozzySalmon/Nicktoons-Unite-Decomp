#ifndef GAME_APROPTRAMP_H
#define GAME_APROPTRAMP_H

#include "game/AWorldPropAnimated.h"
#include "game/APropPlatform.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TMatrix44.h"
#include "toshi/T2DynamicVector.h"

class TPString8;
class AEntityParams;
class ANTCharEntity;

// A trampoline prop (0x1A0 bytes): its unit is game/APropTramp.cpp. Its TClass
// parent is AWorldPropAnimated and its main vtable is _vt.10APropTramp. Only the
// slots and members that APropAnemone's code reads are declared here.
class APropTramp : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    // This unit defines all of these functions; symbols.txt holds their
    // compiled names, so they carry no original labels.
    APropTramp();
    APropTramp(const TPString8 &a_rName, APropPlatform *a_pOwner);
    virtual ~APropTramp(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66
    virtual void Create(const TMatrix44 *a_pTransform, const TVector4 *a_pAABB,
                             const TCHAR *a_szName); // slot 81
    virtual void CreateAnimations(); // slot 84

    TINT m_iBouncing;            // 0x170
    T2DynamicVector<ANTCharEntity *> m_aCharacters; // 0x174..0x18B: the characters on it
    TUINT8 m_aUnk18C[4];       // 0x18C..0x18F
    TFLOAT m_fBounceSpeed;          // 0x190
    ANamedAnimation *m_pBounceAnimation;   // 0x194: named animation
    APropPlatform *m_pPlatform;  // 0x198: owner/platform
    TINT m_iBounceSound;            // 0x19C: bounce sound
};

#endif
