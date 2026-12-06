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

// The list node of the particle manager's types (as TUnkFxNodeE in
// game/Unk7F21C73C.cpp, 0x1C bytes: vtable pointer at 0x18). Its vtable and
// V2 are in that unit.
class TUnkFxNodeE : public TNodeList<TUnkFxNodeE>::TNode {
public:
    virtual ~TUnkFxNodeE() {}
    virtual void V1(const PProperties *a_pProperties) = 0;
    virtual void V2(TUINT32 a_uiColour);
    TString8 m_strName; // 0xC
};

// The node of the "ParticleSystemType" effects (vtable lbl_800A56B8, 0x140
// bytes).
class TUnk7F220354 : public TUnkFxNodeE {
public:
    virtual ~TUnk7F220354() {}
    virtual void V1(const PProperties *a_pProperties);
    virtual void V2(TUINT32 a_uiColour);

    TUINT8 m_aUnk1C[4];       // 0x1C: the type record is 8-byte aligned
    AParticleSystemType m_oType; // 0x20
};

// What an effect hands its system back to (the object at 0x1D0 of the
// effect; vtable lbl_800A5698).
class TUnk7F2203C0 {
public:
    virtual ~TUnk7F2203C0() {}
    virtual void V1(AParticleSystemGeneric *a_pSystem) = 0;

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

    AParticleSystemGeneric m_oSystem;      // 0x30
    TUnk7F2203C0 *m_pNode;            // 0x1D0
    TUINT8 m_aUnk1D4[0xC];             // 0x1D4
};

void TUnk7F220354::V1(const PProperties *a_pProperties)
{
    m_oType.Create(a_pProperties);
}

void TUnk7F220354::V2(TUINT32 a_uiColour)
{
    m_oType.m_oEmitterType.Unk7F232300(a_uiColour);
}

void TUnk7F220120::Unk19(void *a_pNode)
{
    TUnk7F220354 *pNode = (TUnk7F220354 *)a_pNode;
    TVector4 vA = TVector4::VEC_ZERO;
    TVector4 vB = TVector4::VEC_POSX;
    AParticleSystemCreateData oData(vA, vB, 0);
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->SetOwner(this);
    AParticleSystemType *pType = &pNode->m_oType;
    pSystem->m_pType = pType;
    pSystem->Init(&oData);
    pType->AddSystem(pSystem);
    Unk9(pType->m_oEmitterType.m_iUnk10);
    pSystem->Update(0.0f);
    pSystem->Start();
}

TUnk7F220120::TUnk7F220120()
{
    m_pNode = TNULL;
}

TUnk7F220120::~TUnk7F220120()
{
    m_pNode = TNULL;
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
    m_oSystem.Reset();
    m_usUnk2 = 0;
    m_usCount = 0;
    m_iUnk20 = 0;
}

void TUnk7F220120::Unk14()
{
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->m_pEmitter->Unk7F233E2C(m_usUnk2);
    pSystem->Render();
}

TBOOL TUnk7F220120::Unk13(TFLOAT a_fDelta)
{
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->Update(a_fDelta);
    m_usCount = pSystem->m_pEmitter->Unk7F233E38();
    return pSystem->m_bFinished ^ 1;
}
