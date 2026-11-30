#ifndef TOSHI_TORDERTABLE_H
#define TOSHI_TORDERTABLE_H

// OpenBarnyard's TOrderTable (0x14 bytes): a node in the renderer's priority
// list, with the registered materials of one shader. Its functions here are
// in the renderer's unit, which is not decompiled: their address names stay.
// The constructor initialises the node and the material list.
class TShader;
class TMaterial;
class TMesh;
class TRenderPacket;

// OpenBarnyard's TRegMaterial: a material registered with an order table.
class TRegMaterial {
public:
    TRenderPacket *AddRenderPacket(TMesh *a_pMesh) __asm__("fn_7F2B3578");
};

class TOrderTable {
public:
    // The original ASysShaderHAL calls these two on each table explicitly:
    // its constructor sets up the node, the second one takes ProDG's flag 2
    // (destroy without freeing the table).
    void Unk7F2B2E24() __asm__("fn_7F2B2E24");
    void Unk7F2B2E44(TINT a_iFlags) __asm__("fn_7F2B2E44");

    TBOOL Create(TShader *a_pShader, TINT a_iPriority) __asm__("fn_7F2B3104");
    void Render() __asm__("fn_7F2B33F0");

    void *RegisterMaterial(TMaterial *a_pMaterial) __asm__("fn_7F2B3148");
    // OpenBarnyard's is static; here the callers pass the order table in r3
    // (ASysMaterialHAL::SetOrderTable), and the function reads only r4.
    void DeregisterMaterial(void *a_pRegMaterial) __asm__("fn_7F2B3224");

    TINT m_iUnk00;         // 0x0: the priority-list node's next pointer
    TINT m_iUnk04;         // 0x4: its previous pointer
    TUINT8 m_aUnk08[0xC];  // 0x8: priority and the material list
};

#endif
