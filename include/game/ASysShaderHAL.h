#ifndef GAME_ASYSSHADERHAL_H
#define GAME_ASYSSHADERHAL_H

#include "game/ASysShader.h"
#include "game/ASysMaterial.h"
#include "game/ASysMesh.h"
#include "toshi/TOrderTable.h"

// The GameCube implementations of the simple textured shader, its material
// and its mesh (the same three classes as in OpenBarnyard's platform ports).
// The code is in src/game/ASysShaderHAL.cpp. The virtual functions keep the
// parents' names and their addresses' labels; the functions with no slot in
// the parent have their addresses' names too.
class TOrderTable;

class ASysShaderHAL : public ASysShader {
    TDECLARE_CLASS();

public:
    ASysShaderHAL();
    virtual ~ASysShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void Render(void *a_pRenderPacket);
    virtual ASysMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASysMesh *CreateMesh(const TCHAR *a_szName);

    // One table per blend mode: default, untextured, Z biased, and two sky
    // modes (the priorities are in Create).
    // Four members, not an array: the original constructor calls the
    // TOrderTable constructor four times (an array is built in a loop).
    TOrderTable m_oOrderTable0; // 0x10
    TOrderTable m_oOrderTable1; // 0x24
    TOrderTable m_oOrderTable2; // 0x38
    TOrderTable m_oOrderTable3; // 0x4C

    static TUINT32 ms_uiState __asm__("_13ASysShaderHAL.ms_uiState");
};

class ASysMaterialHAL : public ASysMaterial {
    TDECLARE_CLASS();

public:
    ASysMaterialHAL();
    virtual ~ASysMaterialHAL();

    virtual void PreRender();
    virtual void PostRender();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    void SetOrderTable(TOrderTable *a_pOrderTable);


    TOrderTable *m_pAssignedOrderTable; // 0x70
    TUINT8 m_aUnk74[0xC];               // 0x74: unused here
};

class ASysMeshHAL : public ASysMesh {
    TDECLARE_CLASS();

public:
    ASysMeshHAL();
    virtual ~ASysMeshHAL();

    virtual TBOOL Render();
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);
    virtual void SetZBias(TINT a_iZBias) {}

    // The 0x14 bytes after ASysMesh are not read by this unit.
    TUINT8 m_aUnk34[0x14]; // 0x34 (ASysMesh is 0x34 bytes; the class 0x48)
};

#endif
