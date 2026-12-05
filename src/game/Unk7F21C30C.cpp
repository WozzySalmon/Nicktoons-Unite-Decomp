// Unit 0x7F21C30C-0x7F21C73C: the list of particle-system types. It owns one
// object of each of the seven particle-system classes (TUnk7F226548.h's
// family) and finds the one whose IsType accepts a name. The effect loader
// (fn_7F21E01C in game/Unk7F21C73C.cpp) builds one on its stack.
#include <new>
#include "toshi/TNodeList.h"
#include "game/TUnk7F226548.h"

// The other particle-system classes, as far as this unit needs them (their
// own units declare them in full): the constructor, the size and the
// overrides of the base's pure virtual functions.
#define PARTICLE_TYPE_OVERRIDES                    \
    virtual void Unk11();                          \
    virtual TBOOL Unk13(TFLOAT a_fDelta);          \
    virtual void Unk14();                          \
    virtual TBOOL IsType(const TString8 &a_rName); \
    virtual TUnk7F221854 *Create();                \
    virtual TINT GetType();

class TUnk7F220120 : public TUnk7F221854 {
public:
    TUnk7F220120();
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0x1E0 - 0x30];
};

class TUnk7F2204E4 : public TUnk7F221854 {
public:
    TUnk7F2204E4() __asm__("__12TUnk7F2204E4");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0x1C0 - 0x30];
};

class TUnk7F2247B0 : public TUnk7F221854 {
public:
    TUnk7F2247B0() __asm__("__12TUnk7F2247B0");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0xC0 - 0x30];
};

class TUnk7F229F98 : public TUnk7F221854 {
public:
    TUnk7F229F98() __asm__("__12TUnk7F229F98");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0x90 - 0x30];
};

class TUnk7F229810 : public TUnk7F221854 {
public:
    TUnk7F229810() __asm__("__12TUnk7F229810");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0xC0 - 0x30];
};

class TUnk7F229A0C : public TUnk7F221854 {
public:
    TUnk7F229A0C() __asm__("__12TUnk7F229A0C");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0xB0 - 0x30];
};

// A list node that owns one particle-system object (0x10 bytes).
class TUnk7F21C30CNode : public TNodeList<TUnk7F21C30CNode>::TNode {
public:
    TUnk7F21C30CNode(TUnk7F221854 *a_pType) : m_pType(a_pType) {}
    ~TUnk7F21C30CNode()
    {
        delete m_pType;
        m_pType = TNULL;
    }

    TUnk7F221854 *m_pType; // 0xC
};

class TUnk7F21C30C : public TNodeList<TUnk7F21C30CNode> {
public:
    TUnk7F21C30C() __asm__("fn_7F21C30C");
    ~TUnk7F21C30C();

    // The particle-system object whose IsType accepts a_rName (TNULL if none).
    TUnk7F221854 *Find(const TString8 &a_rName) __asm__("fn_7F21C698");
};

TUnk7F21C30C::TUnk7F21C30C()
{
    InsertTail(new TUnk7F21C30CNode(new TUnk7F220120));
    InsertTail(new TUnk7F21C30CNode(new TUnk7F2204E4));
    InsertTail(new TUnk7F21C30CNode(new TUnk7F2247B0));
    InsertTail(new TUnk7F21C30CNode(new TUnk7F226548));
    InsertTail(new TUnk7F21C30CNode(new TUnk7F229F98));
    InsertTail(new TUnk7F21C30CNode(new TUnk7F229810));
    InsertTail(new TUnk7F21C30CNode(new TUnk7F229A0C));
}

TUnk7F21C30C::~TUnk7F21C30C()
{
}

TUnk7F221854 *TUnk7F21C30C::Find(const TString8 &a_rName)
{
    for (Iterator it = Begin(); it != End(); it++) {
        if (it->m_pType && it->m_pType->IsType(a_rName))
            return it->m_pType;
    }
    return TNULL;
}
