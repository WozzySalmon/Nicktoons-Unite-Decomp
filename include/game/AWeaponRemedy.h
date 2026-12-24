#ifndef GAME_AWEAPONREMEDY_H
#define GAME_AWEAPONREMEDY_H

#include "game/AWeapon.h"
#include "game/TUnk7F1E8F14.h"
#include "toshi/TRef.h"
#include "game/TUnk7F1E6C70.h"
#include "game/AModelInstance.h"

class AAnimatableObject;
class TPString8;
class TUnk7F022F6C;
class AParticleEmitter;
class AParticleSystemGeneric;

// AWeaponRemedy (0xD0 bytes). Its TClass is registered with TObject as
// the parent, but it inherits AWeapon in C++ (the constructor calls
// __7AWeapon and the vtable has the AWeapon layout).
class AWeaponRemedy : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponRemedy(TPString8 *a_pString);
    virtual ~AWeaponRemedy();

    virtual TINT Unk7F18BA04() { return 0xD; }
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime);
    virtual void Unk7F18BA14(void *a_pEntity);
    virtual TBOOL Unk7F18B4BC() { return TFALSE; }

    void Unk7F1992F4();
    void Unk7F199328();
    void Unk7F199354();
    void Unk7F199490(TINT a_iUnk);
    void Unk7F199498();
    void Unk7F199594();
    void Unk7F19A038(TINT a_iUnk);
    void Unk7F19A128();
    void Unk7F19A1C8(TINT a_iUnk);
    void Unk7F19A214();

    TUnk7F1E8F14 m_oUnk10;           // 0x10
    AParticleSystemGeneric *m_pUnk80;       // 0x80
    AParticleSystemGeneric *m_pUnk84;       // 0x84
    AParticleEmitter *m_pUnk88;       // 0x88
    TRef<AModelInstance> m_pUnk8C;   // 0x8C
    TUnk7F1E6C70 m_oUnk90;           // 0x90
    AAnimatableObject *m_pUnkA8;     // 0xA8
    TUnk7F022F6C *m_pUnkAC;          // 0xAC
    TUnk7F022F6C *m_pUnkB0;          // 0xB0
    TUnk7F022F6C *m_pUnkB4;          // 0xB4
    TINT m_iUnkB8;                   // 0xB8
    TINT m_iUnkBC;                   // 0xBC
    TINT m_iUnkC0;                   // 0xC0
    TFLOAT m_fUnkC4;                 // 0xC4
    TFLOAT m_fUnkC8;                 // 0xC8
    TFLOAT m_fUnkCC;                 // 0xCC
};

#endif
