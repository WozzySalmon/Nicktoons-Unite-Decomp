#ifndef GAME_AANIMATIONBREAKPOINTPARTICLES_H
#define GAME_AANIMATIONBREAKPOINTPARTICLES_H

#include "game/AAnimationBreakpoint.h"
#include "game/AModelInstance.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TNodeList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/AParticleSystemGeneric.h"

class AAnimatableObject;
class AParticle;

extern TPString8 lbl_80197168 __asm__("lbl_80197168");

// The node types of the manager's lists (defined in game/Unk7F21863C.cpp).
class TUnkFxNodeA;
class TUnkFxNodeB;
class TUnkFxNodeC;
class TUnkFxNodeD;
class TUnkFxObjD;
class TUnkFxObjC;
class TUnk7F21D4E8;
struct TUnk7F221854Batch;

// An int that starts at 0 when its owner is made.
struct TUnkFxZero {
    TUnkFxZero() { m_iValue = 0; }
    union {
        TINT m_iValue;
        void *m_pValue;
    };
};

// An empty first base: its constructor stores the object's address in the
// singleton before the lists are built, and the destructor clears it after
// they are gone.
class TUnk7F21D4E8Singleton {
public:
    inline TUnk7F21D4E8Singleton(TUnk7F21D4E8 *a_pManager);
    inline ~TUnk7F21D4E8Singleton();
};

// The manager of particle effects (0x160 bytes; AApplication.h's
// TUnk7F21C7A0 is the same object). Most of its unit is in
// game/Unk7F21863C.cpp; the other functions keep their address names.
class TUnk7F21D4E8 : public TUnk7F21D4E8Singleton {
public:
    TUnk7F21D4E8();
    ~TUnk7F21D4E8();
    // Look a list's entry up by name (TNULL: none).
    TUnkFxNodeB *Unk7F21D160(const TCHAR *a_szName);
    // The object of the a_iIndex-th entry of the list at 0x68.
    TUnkFxObjD *Unk7F21D120(TINT a_iIndex);
    // The a_iIndex-th entry of the list at 0x24.
    TUnkFxNodeB *Unk7F21D1F4(TINT a_iIndex);
    // The object of the entry with this name in the list at 0x68, as a number.
    TINT Unk7F21D230(const TCHAR *a_szName);
    // Makes the material of a texture "NAME.tga" and returns the texture's
    // record (fn_7F21D2C8; it doesn't use the manager).
    class TUnk7F05A510 *Unk7F21D2C8(class ASysMaterial **a_ppMaterial, const TCHAR *a_szName);
    // Adds a_fDelta to the time at 0x150 and returns 1 (fn_7F21F4C8).
    TINT Unk7F21F4C8(TFLOAT a_fDelta);
    // Steps the running effects by that time and clears it (returns 1).
    TINT Unk7F21F4E0();
    // The update: the view planes, the running effects' particle counts by
    // their distance from the camera, then their batches.
    void Unk7F21F6E0();
    // Turns the quad's half sizes to the view and sets its four corners.
    void Unk7F21D60C();
    // Sizes the free mesh list and makes the effects' nodes.
    void Unk7F21D8F0() __asm__("fn_7F21D8F0");
    // A batch with room for a_uiVertices vertices of the effects drawn with
    // a_pMaterial (the particle systems' render functions).
    TUnk7F221854Batch *Unk7F21E884(TUINT a_uiMinVertices, TUINT a_uiVertices, TUnkFxObjD *a_pMaterial);
    // Start-up: fills the five block pools of the paged particle arrays
    // and makes the 1024 particles (AApplication calls it).
    TBOOL Unk7F21EAB0() __asm__("fn_7F21EAB0");
    // Sets the four tuning words after the manager's singleton (fn_7F21F6BC).
    void Unk7F21F6BC(TINT a_iUnk) __asm__("fn_7F21F6BC");
    // Loads an effect file and the library inside it (fn_7F21DF2C); the
    // second reads the library from the properties (fn_7F21E01C).
    TINT Unk7F21DF2C(const TCHAR *a_szFile);
    TINT Unk7F21E01C(class PProperties &a_rProperties, TINT a_iUnk) __asm__("fn_7F21E01C");
    void Unk7F21DC90();
    void Unk7F21E78C();
    void Unk7F21FB20();
    void Shutdown() __asm__("fn_7F21F254");
    AParticleSystemGeneric *Unk7F21D4E8(const TPString8 &a_rName, const TVector4 &a_rcPosition, const TVector4 &a_rcDirection, TBOOL a_bUnk) __asm__("fn_7F21D4E8");
    // APickupSolid looks up an effect by name and then a bone inside it.
    TUnkFxObjC *Unk7F21D3C0(const TCHAR *a_szName, const TCHAR *a_szPart) __asm__("fn_7F21D3C0");
    // The entry of the list at 0x68 that holds this object.
    TUnkFxNodeD *Unk7F21EA54(TUnkFxObjD *a_pObj);
    // Puts a finished effect back in its home list.
    void Unk7F21D598(TUnkFxNodeC *a_pNode);
    // Takes back a particle (AParticleEmitter's destructor passes each of
    // its particles to it).
    // Hands out a free particle, or TNULL (AParticleEmitter::Unk7F233E44).
    AParticle *Unk7F21FC34();
    void Unk7F21FCEC(AParticle *a_pParticle);
    // Which kind of effect a type name is (0 to 4, 1 when unknown).
    TINT Unk7F21C73C(const TPString8 &a_rName);

    TNodeList<TUnkFxNodeA> m_oListA4;      // 0x04
    TNodeList<TUnkFxNodeA> m_oListA14;     // 0x14
    TNodeList<TUnkFxNodeB> m_oListB24;     // 0x24
    TNodeList<TUnkFxNodeC> m_oListC34;     // 0x34
    TNodeList<TUnkFxNodeC> m_oListC44;     // 0x44
    TUnkFxZero m_oUnk54;                   // 0x54
    TNodeList<AParticle> m_oFreeParticles; // 0x58
    TNodeList<TUnkFxNodeD> m_oListD68;     // 0x68
    TUnkFxZero m_oUnk78;                   // 0x78
    TUINT8 m_aUnk7C[4];
    // 0x80: the six axis directions, then each frame the view's planes
    // turned around (fn_7F21F6E0).
    TVector4 m_avUnk80[6];
    TINT m_iPlaneCount;                    // 0xE0
    TUINT8 m_aUnkE4[0xC];
    TVector4 m_vUnkF0;   // 0xF0: the four corners of a flat particle
    TVector4 m_vUnk100;  // 0x100
    TVector4 m_vUnk110;  // 0x110
    TVector4 m_vUnk120;  // 0x120
    TVector4 m_vUnk130;  // 0x130: the quad's half width and half height
    TVector4 m_vUnk140;  // 0x140: along the view (fn_7F21D60C)
    TFLOAT m_fUnk150;    // 0x150
    TUINT8 m_aUnk154[0xC];

    static TUnk7F21D4E8 *ms_pSingleton __asm__("lbl_80195DF0");
};

inline TUnk7F21D4E8Singleton::TUnk7F21D4E8Singleton(TUnk7F21D4E8 *a_pManager)
{
    TUnk7F21D4E8::ms_pSingleton = a_pManager;
}

inline TUnk7F21D4E8Singleton::~TUnk7F21D4E8Singleton()
{
    TUnk7F21D4E8::ms_pSingleton = TNULL;
}

// The object at AAnimationBreakpointParticles+0x8. Its three functions only
// need that address, so their names are their addresses.
class TUnk7F026294 {
public:
    TUnk7F026294();
    TBOOL Unk7F0262A0(const PProperties *a_pProperties);
    AAnimatableObject *Unk7F026334(AAnimatableObject *a_pObject);

    TPooledString8 *m_pUnk00;
    TPString8 m_strUnk04;
};

// Starts a sprite or static particle effect ("Mode" is "Sprite" or "Static")
// at a bone ("Bone", "DoubleSided") of the object, as in OpenBarnyard's
// AAnimationBreakpointSoundParticle's Execute. 0x20 bytes. Its destructor is
// inline (its code is after the static initialiser in the original unit).
class AAnimationBreakpointParticles : public AAnimationBreakpoint {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointParticles();

    virtual TBOOL Create(const PProperties *a_pProperties);
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime) __asm__("fn_7F026500");

    TUnk7F026294 m_oUnk08;             // 0x8
    TINT m_iMode;                      // 0x10
    TPString8 m_strUnk14;              // 0x14
    TPString8 m_strUnk18;              // 0x18
    AParticleSystemGeneric *m_pEffect;           // 0x1C
};

#endif
