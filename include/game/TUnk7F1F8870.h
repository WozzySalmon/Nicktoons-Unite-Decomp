#ifndef GAME_TUNK7F1F8870_H
#define GAME_TUNK7F1F8870_H

#include "toshi/Defines.h"
#include "toshi/TNodeList.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1E8F14.h"

class AParticle;
class AParticleEmitter;
class AParticleSystemGeneric;
class ANTCharEntity;
class TPString8;
class TString8;

// One of the 16 effect slots of the special-effect manager whose code starts
// at fn_7F1F9CB0 (the power-up orbits around a player and the pick-up light
// columns). The slot is 0x120 bytes. The code is in game/Unk7F1F8870.cpp.
// m_iType is 0 when the slot is free; 1 to 3 are the three orbit effects (three
// models circling the owner), 4 to 11 the effects made of particles.
class TUnk7F1F8870 : public TNodeList<TUnk7F1F8870>::TNode {
public:
    TUnk7F1F8870() __asm__("fn_7F1F8870");
    ~TUnk7F1F8870(); // fn_7F1F89A8

    // Starts the effect a_iType on the entity a_pUnk (the manager picks a free slot).
    void Unk7F1F8A7C(TINT a_iType, void *a_pUnk) __asm__("fn_7F1F8A7C");
    void Unk7F1F8D28(TFLOAT a_fValue) __asm__("fn_7F1F8D28");
    void Unk7F1F9684() __asm__("fn_7F1F9684");
    // The orbit effects: a particle effect (if a name is given) and three models.
    void Unk7F1F97E4(const TPString8 *a_pName, const TString8 &a_rModel) __asm__("fn_7F1F97E4");
    // The other effects: up to three particle effects, one of them with a
    // colour, and a model.
    void Unk7F1F9978(const TPString8 *a_pName1, const TPString8 *a_pName2, const TVector4 *a_pColour,
                     const TPString8 *a_pName3, const TCHAR *a_szModel) __asm__("fn_7F1F9978");

    // 0x00..0x0B: a list node (nothing links the slots)
    ANTCharEntity *m_pOwner; // 0x0C
    TUINT32 m_uiUnk10; // 0x10: the type (a TINT, 0 when the slot is free)
    TRef<AModelInstance> m_aoModels[3]; // 0x14
    union {
        AParticleSystemGeneric *m_apSystems[1]; // 0x20: the orbit effects' particle effect
        AParticleEmitter *m_pEmitter;           // the other effects' emitter
    };
    AParticle *m_pParticle;       // 0x24
    TUINT8 m_aUnk28[0x8];         // 0x28..0x2F
    TUnk7F1E8F14 m_aoEffects[2];  // 0x30, 0xA0
    TFLOAT m_fUnk110;             // 0x110: the angle of the next spiral particle
    TFLOAT m_fTime;               // 0x114
    TUINT8 m_aUnk118[0x8];        // 0x118..0x11F
};

#endif
