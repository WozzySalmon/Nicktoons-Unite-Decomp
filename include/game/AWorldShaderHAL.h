#ifndef GAME_AWORLDSHADERHAL_H
#define GAME_AWORLDSHADERHAL_H

#include "game/AWorldShader.h"
#include "game/AWorldMaterial.h"
#include "game/AWorldMesh.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderContext.h"
#include "game/AWorldMeshData.h"

// The GameCube/HAL world shader, its material and its mesh (the same three
// classes as in OpenBarnyard's platform ports). The code is in
// src/game/AWorldShaderHAL.cpp. The new virtual functions keep their slots'
// names; the overrides keep their parents' declarations.
class AWorldShaderHAL : public AWorldShader {
    TDECLARE_CLASS();

public:
    AWorldShaderHAL();
    virtual ~AWorldShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket);
    virtual AWorldMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual AWorldMesh *CreateMesh(const TCHAR *a_szName);

    // Defined in the class: GCC writes in-class inline virtuals out before
    // the implicit destructors at the end of the unit, as the original has.
    virtual TINT AddLight() { return -1; }
    virtual void SetLight() {}
    virtual void RemoveLight() {}

    void ApplyLight();

    TUINT32 m_uiUnk1C;    // 0x1C
    TOrderTable m_oOpaqueOrderTable; // 0x20
    TOrderTable m_oAlphaOrderTable; // 0x34
    TOrderTable m_oAdditiveOrderTable; // 0x48
    TOrderTable m_oLateOrderTable; // 0x5C
    TUINT32 m_uiUnk70;             // 0x70
    AWorldMaterial *m_pNoMaterial;      // 0x74: the "no_mat" material
};

class AWorldMaterialHAL : public AWorldMaterial {
    TDECLARE_CLASS();

public:
    AWorldMaterialHAL();

    virtual void OnDestroy();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void PreRender();
    virtual void PostRender();
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    void SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk = 0);

    TOrderTable *m_pOrderTable; // 0x5C
};

class AWorldMeshHAL : public AWorldMesh {
    TDECLARE_CLASS();

public:
    AWorldMeshHAL();

    virtual TBOOL Render();
    virtual void OnDestroy();

    TBOOL Create(AWorldMeshData *a_pMeshData);

    AWorldMeshData *m_pMeshData; // 0x14
    TUINT8 m_bNoCulling; // 0x18
};

#endif
