// Unit 0x7F21FFD0-0x7F2204E4: the particle effect that wraps an
// AParticleSystemGeneric ("ParticleSystemType") and the list node that makes
// one.
#include <new>
#include "game/TUnk7F226548.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMemory.h"
#include "toshi/TNodeList.h"
#include "toshi/TObject.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TString8.h"

// The record that sets a system up (its class is in game/Unk7F22C4AC.cpp,
// 0x3C bytes).
class AParticleSystemCreateData : public TObject {
public:
    AParticleSystemCreateData(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection, TINT a_iUnk)
        __asm__("fn_7F22C5B0");
    virtual ~AParticleSystemCreateData();

    TUINT8 m_aUnk[0x3C - sizeof(TObject)];
};

// An AParticleSystemGeneric as a member (0x1A0 bytes; its code is still the
// original's: game/Unk7F22C4AC.cpp). Only the fields this unit reads.
struct TUnk7F220120System {
    TUINT8 m_aUnk00[0xC];
    void *m_pUnkC;     // 0xC: the effect that owns it
    void *m_pUnk10;    // 0x10: the type record
    TUINT8 m_aUnk14[0xFC];
    AParticleEmitter *m_pEmitter; // 0x110
    TUINT8 m_aUnk114[0x68];
    TINT m_iUnk17C;    // 0x17C
    TUINT8 m_aUnk180[0x20];
};
void Unk7F22C8D4(TUnk7F220120System *a_pSystem) __asm__("fn_7F22C8D4");
void Unk7F22C970(TUnk7F220120System *a_pSystem, TINT a_iFlags) __asm__("fn_7F22C970");
void Unk7F22C9F0(TUnk7F220120System *a_pSystem, void *a_pOwner) __asm__("fn_7F22C9F0");
void Unk7F22C9F8(TUnk7F220120System *a_pSystem, AParticleSystemCreateData *a_pData) __asm__("fn_7F22C9F8");
void Unk7F22CBD8(TUnk7F220120System *a_pSystem) __asm__("fn_7F22CBD8");
void Unk7F22CC2C(TUnk7F220120System *a_pSystem, TFLOAT a_fValue) __asm__("fn_7F22CC2C");
void Unk7F22CB78(TUnk7F220120System *a_pSystem) __asm__("fn_7F22CB78");
void Unk7F22CD78(TUnk7F220120System *a_pSystem) __asm__("fn_7F22CD78");

// The type record of a "ParticleSystemType" effect (game/Unk7F22C4AC.cpp:
// 0x120 bytes, a TObject; its code is still the original's).
class AParticleSystemType : public TObject {
public:
    AParticleSystemType() __asm__("fn_7F22C674");
    virtual ~AParticleSystemType();

    TUINT8 m_aUnk04[0x2C];
    TINT m_iUnk30; // 0x30
    TUINT8 m_aUnk34[0xEC];
};
void Unk7F22C758(AParticleSystemType *a_pType) __asm__("fn_7F22C758");
void Unk7F22C8A0(AParticleSystemType *a_pType, TUnk7F220120System *a_pSystem) __asm__("fn_7F22C8A0");
void Unk7F232300(void *a_pType) __asm__("fn_7F232300");

// The list node of the particle manager's types (as TUnkFxNodeE in
// game/Unk7F21C73C.cpp, 0x1C bytes: vtable pointer at 0x18). Its vtable and
// V2 are in that unit.
class TUnkFxNodeE : public TNodeList<TUnkFxNodeE>::TNode {
public:
    virtual ~TUnkFxNodeE() {}
    virtual void V1(TUnk7F220120System *a_pSystem) = 0;
    virtual void V2();
    TString8 m_strName; // 0xC
};

// The node of the "ParticleSystemType" effects (vtable lbl_800A56B8, 0x140
// bytes).
class TUnk7F220354 : public TUnkFxNodeE {
public:
    virtual ~TUnk7F220354() {}
    virtual void V1(TUnk7F220120System *a_pSystem);
    virtual void V2();

    TUINT8 m_aUnk1C[4];       // 0x1C: the type record is 8-byte aligned
    AParticleSystemType m_oType; // 0x20
};

// What an effect hands its system back to (the object at 0x1D0 of the
// effect; vtable lbl_800A5698).
class TUnk7F2203C0 {
public:
    virtual ~TUnk7F2203C0() {}
    virtual void V1(TUnk7F220120System *a_pSystem) = 0;

    // Nothing in the game calls this: the original has the destructor and
    // the vtable (lbl_800A5698) because some stripped code did.
    void Unused() TSTRIPPED;
};
void TUnk7F2203C0::Unused() { this->TUnk7F2203C0::~TUnk7F2203C0(); }

// The effect (constructor fn_7F220120, vtable lbl_800A55E8, 0x1E0 bytes): a
// quad renderer that only carries an AParticleSystemGeneric at 0x30.
class TUnk7F220120 : public TUnk7F221854 {
public:
    TUnk7F220120();
    virtual ~TUnk7F220120();

    virtual TBOOL IsVisible();                 // slot 8
    virtual void Unk11();                      // slot 11
    virtual void Unk12();                      // slot 12
    virtual TBOOL Unk13(TFLOAT a_fDelta);      // slot 13
    virtual void Unk14();                      // slot 14
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("ParticleSystemType") == 0; } // slot 15
    virtual TUnk7F221854 *Create() { return new TUnk7F220120(); }          // slot 16
    virtual TINT GetType() { return 0x64; }                                // slot 17
    virtual void *Unk18() { return new TUnk7F220354(); }                   // slot 18
    virtual void Unk19(void *a_pNode);         // slot 19

    TUnk7F220120System m_oSystem;      // 0x30
    TUnk7F2203C0 *m_pNode;            // 0x1D0
    TUINT8 m_aUnk1D4[0xC];             // 0x1D4
};

void TUnk7F220354::V1(TUnk7F220120System *)
{
    Unk7F22C758(&m_oType);
}

void TUnk7F220354::V2()
{
    Unk7F232300((TUINT8 *)&m_oType + 0x20);
}

void TUnk7F220120::Unk19(void *a_pNode)
{
    TUnk7F220354 *pNode = (TUnk7F220354 *)a_pNode;
    TVector4 vA = TVector4::VEC_ZERO;
    TVector4 vB = TVector4::VEC_POSX;
    AParticleSystemCreateData oData(vA, vB, 0);
    TUnk7F220120System *pSystem = &m_oSystem;
    Unk7F22C9F0(pSystem, this);
    AParticleSystemType *pType = &pNode->m_oType;
    pSystem->m_pUnk10 = pType;
    Unk7F22C9F8(pSystem, &oData);
    Unk7F22C8A0(pType, pSystem);
    Unk9(pType->m_iUnk30);
    Unk7F22CC2C(pSystem, 0.0f);
    Unk7F22CB78(pSystem);
}

TUnk7F220120::TUnk7F220120()
{
    Unk7F22C8D4(&m_oSystem);
    m_pNode = TNULL;
}

TUnk7F220120::~TUnk7F220120()
{
    m_pNode = TNULL;
    Unk7F22C970(&m_oSystem, 2);
}

TBOOL TUnk7F220120::IsVisible()
{
    return m_oSystem.m_pEmitter->Unk7F233E38() > 0;
}

void TUnk7F220120::Unk11()
{
    m_pNode = TNULL;
}

void TUnk7F220120::Unk12()
{
    if (m_pNode) {
        m_pNode->V1(&m_oSystem);
        m_pNode = TNULL;
    }
    TVector4 vA = TVector4::VEC_ZERO;
    TVector4 vB = TVector4::VEC_POSX;
    Unk7F22CBD8(&m_oSystem);
    m_usUnk2 = 0;
    m_usCount = 0;
    m_iUnk20 = 0;
}

void TUnk7F220120::Unk14()
{
    TUnk7F220120System *pSystem = &m_oSystem;
    pSystem->m_pEmitter->Unk7F233E2C(m_usUnk2);
    Unk7F22CD78(pSystem);
}

TBOOL TUnk7F220120::Unk13(TFLOAT a_fDelta)
{
    TUnk7F220120System *pSystem = &m_oSystem;
    Unk7F22CC2C(pSystem, a_fDelta);
    m_usCount = pSystem->m_pEmitter->Unk7F233E38();
    return pSystem->m_iUnk17C ^ 1;
}
