#ifndef GAME_ATERRAININTERFACE_H
#define GAME_ATERRAININTERFACE_H

#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/T2SList.h"
#include "toshi/TResource.h"
#include "toshi/TString8.h"
#include "toshi/TTransformObject.h"
#include "toshi/Unk7F2A7E70.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TModelInstanceView.h"

// The 8-byte node inserted in ATerrainInterface's second list.
class ATerrainModelNode : public T2SList<ATerrainModelNode>::Node {
public:
    AModelInstanceHolderView *m_pModel; // 0x4
};

// The default skin colour is a function-local static in PreRenderCallback.

// The descriptor passed to ATerrainInterface::LoadSections: either an array of names, or a
// T2DynamicVector<TString8> of names.
class AModelNameList {
public:
    const TCHAR **m_apszNames;                // 0x0
    TINT m_iNumNames;                         // 0x4
    T2DynamicVector<TString8> *m_pNameVector; // 0x8
};

// The section's collision list. Its destructor releases the list with mode 2.
class ATerrainCollisionInstance : public ACollisionModelInstance {
public:
    ATerrainCollisionInstance() : ACollisionModelInstance() {}
    ~ATerrainCollisionInstance() { Destruct(2); }
};

// ATerrainSection (0x2960 bytes): a 4-byte list node, then TObject at 0x4.
// Its constructor is inlined into the create functions and ATerrainInterface::CreateSection.
class ATerrainSection : public T2SList<ATerrainSection>::Node, public TObject {
public:
    void DisableFade();

    AModelInstanceView *m_pModel; // 0x8
    TDECLARE_CLASS();

public:
    TSTRIPPED ATerrainSection(TINT a_iMode = -1);
    TSTRIPPED ATerrainSection(AModelInstanceView *a_pEntity, TINT a_iMode);
    virtual ~ATerrainSection();

    TUnk7F2A7E70 m_oUnkC;              // 0xC
    TCHAR m_sName28D0[0xF];              // 0x28D0
    TUINT8 m_uiFlags28DF;              // 0x28DF
    ACollisionModelSet *m_pCollisionSet28E0; // 0x28E0
    ATerrainCollisionInstance m_oList28E4;    // 0x28E4
    TUINT8 m_aUnk28F4[0xC];            // 0x28F4
    ACollisionObject m_oFilter2900;        // 0x2900
    TUINT8 m_aUnk2944[0xC];            // 0x2944
    T2GenericSList::Node *m_pNode2950; // 0x2950
    TUINT8 m_aUnk2954[0xC];            // 0x2954
};

// ATerrainInterface (0x5C bytes): a singleton whose pointer is in sdata,
// then a TResource, two circular lists and a few counters.
class ATerrainInterface : public TSingleton<ATerrainInterface>, public TResource {
    TDECLARE_CLASS();

public:
    ATerrainInterface();
    virtual ~ATerrainInterface();

    virtual void DestroyResource();
    void DestroyStaticCache() __asm__("DestroyStaticCache__Fv");

    static TSTRIPPED const TCHAR *UnkStripped1();
    static TSTRIPPED const TCHAR *UnkStripped2();

    ATerrainSection *AddModel(const TCHAR *a_szName);
    void RemoveSection(T2GenericSList::Node *a_pNode);
    void LoadSections(AModelNameList *a_pArg);
    void RemoveModel(T2GenericSList::Node *a_pNode);
    ATerrainSection *CreateSection(AModelInstanceView *a_pEntity, const TCHAR *a_szName);
    void UpdateSections();

    TBOOL m_bUnk30;                // 0x30
    AMemoryPoolAllocator m_oAllocator;   // 0x34: vtable at 0x34, memory block at 0x38
    T2SList<ATerrainSection> m_llSections; // 0x3C
    TINT m_iUnk40;                 // 0x40
    TINT m_iUnk44;                 // 0x44
    TFLOAT m_fUnk48;               // 0x48
    TFLOAT m_fUnk4C;               // 0x4C
    T2SList<ATerrainModelNode> m_llModels; // 0x50
    TINT m_iUnk54;                 // 0x54
    TBOOL m_bSectionsChanged;                // 0x58

};

// Only ATerrainInterface.cpp has these strings in its .rodata.
#ifdef ATERRAININTERFACE_CPP
#endif

#endif
