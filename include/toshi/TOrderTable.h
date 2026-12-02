#ifndef TOSHI_TORDERTABLE_H
#define TOSHI_TORDERTABLE_H

#include "toshi/TDList.h"
#include "toshi/TNodeList.h"
#include "toshi/TRenderPacket.h"

// OpenBarnyard's TOrderTable and TRegMaterial. The code is in
// src/toshi/TOrderTable.cpp. Here the small setters are out of line, and
// DeregisterMaterial, DeregisterAllMaterials and AllocRenderPacket are
// members (their callers pass an order table in r3).
class TShader;
class TMaterial;
class TMesh;
class TOrderTable;

// A material registered with an order table (0x20 bytes).
class TRegMaterial : public TNodeList<TRegMaterial>::TNode {
public:
    enum {
        State_Registered = 1,
        State_Used = 2,
    };

    TRegMaterial();
    ~TRegMaterial();

    void SetOrderTable(TOrderTable *a_pOrderTable);
    void SetFlags(TUINT32 a_eFlags);
    void SetMaterial(TMaterial *a_pMaterial);
    // Allocates a render packet for the mesh and links it to this material.
    TRenderPacket *AddRenderPacket(TMesh *a_pMesh);
    void SetNextRegMat(TRegMaterial *a_pRegMat);
    // Renders the packets added since the last call.
    void Render();

    TUINT32 GetFlags() const { return m_State; }
    TMaterial *GetMaterial() const { return m_pMaterial; }
    TRegMaterial *GetNextRegMat() const { return m_pNextRegMat; }

    TUINT32 m_State;                  // 0xC
    TOrderTable *m_pOrderTable;       // 0x10
    TMaterial *m_pMaterial;           // 0x14
    TRenderPacket *m_pLastRenderPacket; // 0x18
    TRegMaterial *m_pNextRegMat;      // 0x1C
};

// The registered materials of one shader, in the renderer's priority list
// (0x14 bytes).
class TOrderTable : public TGenericPriList::TNode {
public:
    TOrderTable();
    ~TOrderTable();

    static TBOOL CreateStaticData(TUINT a_uiMaxMaterials, TUINT a_uiMaxRenderPackets);
    // Takes the memory of a_uiSize bytes' worth of render packets from the
    // end of the packet buffer (the loading screen uses it).
    static void *Unk7F2B30A4(TUINT a_uiSize) __asm__("fn_7F2B30A4");
    // Gives the packets taken by Unk7F2B30A4 back.
    static void Unk7F2B30F8() __asm__("fn_7F2B30F8");

    TBOOL Create(TShader *a_pShader, TINT a_iPriority);
    TRegMaterial *RegisterMaterial(TMaterial *a_pMat);
    void DeregisterMaterial(TRegMaterial *a_pRegMat);
    void DeregisterAllMaterials();
    TRenderPacket *AllocRenderPacket();
    void UseMaterial(TRegMaterial *a_pRegMat);
    void Render();
    void Flush();

    static TUINT s_uiMaxRenderPackets;
    static TUINT s_uiNumRenderPackets;
    static TRenderPacket *s_pRenderPackets;
    static TUINT s_uiMaxMaterials;
    static TRegMaterial *s_pRegMaterials;
    static TUINT s_uiMaxNumRenderPackets;
    static TUINT s_uiPeakRenderPackets;
    static TUINT s_uiUnk8019612C;
    static TUINT s_uiOrigMaxRenderPackets;
    static TNodeList<TRegMaterial> s_llRegMatRegisteredList;
    static TNodeList<TRegMaterial> s_llRegMatFreeList;

    TShader *m_pShader;         // 0xC
    TRegMaterial *m_pLastRegMat; // 0x10
};

#endif
