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

// The object at +0x4 of the argument of fn_7F045D98. Its callback slots
// are at +0x8 and +0xC.

class TUnk7F04601C {
public:
    TUINT8 m_aUnk0[0x8];                    // 0x0
    TINT m_iUnk8;                           // 0x8
    TUINT8 m_aUnkC[0x24];                   // 0xC
    TINT m_iUnk30;                          // 0x30
};

class TUnk7F2A2D4C {
public:
    void UpdateState() __asm__("fn_7F2A2D4C");

    TUnk7F04601C *m_pUnk00;                 // 0x0
    TUnk7F0674F8 *m_pUnk04;                // 0x4
    typedef void (*t_Callback)(TUnk7F0674F8 *);
    t_Callback m_pfnUnk08;                            // 0x8
    void (*m_pfnUnk0C)();                   // 0xC
    void *m_pUnk10;                         // 0x10
};

// The 8-byte node inserted in ATerrainInterface's second list.
class TUnk7F045FB4 : public T2SList<TUnk7F045FB4>::Node {
public:
    TUnk7F05F25C *m_pModel; // 0x4
};

// The default skin colour is a function-local static in Unk7F045D98.

// The descriptor passed to fn_7F046124: either an array of names, or a
// T2DynamicVector<TString8> of names.
class TUnk7F04616C {
public:
    const TCHAR **m_apszNames00;                // 0x0
    TINT m_iNumNames04;                         // 0x4
    T2DynamicVector<TString8> *m_pNameVector08; // 0x8
};

// The renderer's resource tree (renderer+0x13C). Its root node is at +0
// and the node count at +0x14, as in TNodeTree<TResource>.
class TUnk7F046A64 : public TNodeTree<TResource> {
public:
    TResource *Remove(TResource *a_pNode, TBOOL a_bFlag);
};

// The 12 bytes at ATerrainSection+0x28D0: only its string pointer is used.
struct TUnk7F0467D0 {
    TCHAR *m_pBuffer; // 0x0
    TUINT8 m_aUnk4[0x8];
};

// The section's collision list. Its destructor releases the list with mode 2.
class TUnk7F0468D0 : public TUnk7F067DE0 {
public:
    TUnk7F0468D0() : TUnk7F067DE0() {}
    ~TUnk7F0468D0() { Unk7F067DFC(2); }
};

// ATerrainSection (0x2960 bytes): a 4-byte list node, then TObject at 0x4.
// Its constructor is inlined into the create functions and fn_7F046684.
class ATerrainSection : public T2SList<ATerrainSection>::Node, public TObject {
public:
    void Unk7F046890();

    TUnk7F0674F8 *m_pUnk08; // 0x8
    TDECLARE_CLASS();

public:
    TSTRIPPED ATerrainSection(TINT a_iMode = -1);
    virtual ~ATerrainSection();

    TUnk7F2A7E70 m_oUnkC;              // 0xC
    TUnk7F0467D0 m_sName28D0;              // 0x28D0
    TUINT8 m_aUnk28DC[0x3];            // 0x28DC..0x28DE
    TUINT8 m_uiFlags28DF;              // 0x28DF
    TUnk7F067434 *m_pCollisionSet28E0; // 0x28E0
    TUnk7F0468D0 m_oList28E4;    // 0x28E4
    TUINT8 m_aUnk28F4[0xC];            // 0x28F4
    TUnk7F068444 m_oFilter2900;        // 0x2900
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
    void Unk7F064D54() __asm__("fn_7F064D54");

    static TSTRIPPED const TCHAR *UnkStripped1();
    static TSTRIPPED const TCHAR *UnkStripped2();

    ATerrainSection *Unk7F045F84(const TCHAR *a_szName);
    void Unk7F046080(T2GenericSList::Node *a_pNode);
    void Unk7F046124(TUnk7F04616C *a_pArg);
    void Unk7F0465F0(T2GenericSList::Node *a_pNode);
    ATerrainSection *Unk7F046684(TUnk7F0674F8 *a_pEntity, const TCHAR *a_szName);
    void Unk7F046804();

    TBOOL m_bUnk30;                // 0x30
    TUnk800AEA30 m_oAllocator34;   // 0x34: vtable at 0x34, memory block at 0x38
    T2GenericSList m_llSections3C; // 0x3C
    TFLOAT m_fUnk40;               // 0x40
    TINT m_iUnk44;                 // 0x44
    TFLOAT m_fUnk48;               // 0x48
    TFLOAT m_fUnk4C;               // 0x4C
    T2GenericSList m_llModels50;   // 0x50
    TINT m_iUnk54;                 // 0x54
    TBOOL m_bUnk58;                // 0x58

};

TSTRIPPED inline const TCHAR *ATerrainInterface::UnkStripped1() { return "Database"; }
TSTRIPPED inline const TCHAR *ATerrainInterface::UnkStripped2() { return "POOL_ATerrainInterface"; }



#endif
