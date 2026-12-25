#ifndef GAME_AFXSHADERHAL_H
#define GAME_AFXSHADERHAL_H

#include "toshi/TVector2.h"
#include "game/AFXShader.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "toshi/TOrderTable.h"

class AFXMeshData;
// The GameCube HAL effects shader, its material and its mesh. The names of
// the overrides come from the base AFXShader/TShader. The code is in
// src/game/AFXShaderHAL.cpp.
class AFXShaderHAL : public AFXShader {
    TDECLARE_CLASS();

public:
    AFXShaderHAL();
    virtual ~AFXShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket);

    virtual AFXMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual AFXMesh *CreateMesh(const TCHAR *a_szName);
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity);
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity);
    virtual void RemoveLight(TINT a_iIndex);

private:

public:
    TUINT8 m_aUnk30[0x4];       // 0x30
    TOrderTable m_oOpaqueOrderTable;      // 0x34
    TOrderTable m_oAlphaOrderTable;      // 0x48
    TOrderTable m_oLateOrderTable;      // 0x5C
    TINT m_iUnk70;              // 0x70
    AFXMaterial *m_pDefaultMaterial;      // 0x74
    TFLOAT m_fUnk78;            // 0x78
    TUINT8 m_aUnk7C[4];         // 0x7C
};

inline TINT AFXShaderHAL::AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity)
{
    return -1;
}

inline void AFXShaderHAL::SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity)
{
}

inline void AFXShaderHAL::RemoveLight(TINT a_iIndex)
{
}

class AFXMaterialHAL : public AFXMaterial {
    TDECLARE_CLASS();

public:
    AFXMaterialHAL();

    virtual void OnDestroy();
    virtual void PreRender();
    virtual void PostRender();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    void SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk);
    void SetUVMode(TINT a_iUVMode);
    void SetUVOffset(TFLOAT a_fUnk0, TINT a_iIndex, TFLOAT a_fUnk1);
    void SetUVWrap(TINT a_iIndex, TINT a_iUVWrap);

    TOrderTable *m_pOrderTable;             // 0x54
    TVector2 m_aUVOffsets[5];       // 0x58
    TINT m_aUVWrap[5];           // 0x80
    TINT m_iUVMode;              // 0x94
    TFLOAT m_fFade;            // 0x98
};

class AFXMeshHAL : public AFXMesh {
    TDECLARE_CLASS();

public:
    AFXMeshHAL();

    virtual TBOOL Render();
    virtual void OnDestroy();

    TBOOL Create(AFXMeshData *a_pMeshData);

    AFXMeshData *m_pMeshData;             // 0x20
    TUINT8 m_aUnk24[0x4];       // 0x24
};


#endif
