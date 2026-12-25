#ifndef GAME_ASKINSHADERHAL_H
#define GAME_ASKINSHADERHAL_H

#include "game/ASkinShader.h"
#include "toshi/TOrderTable.h"

class ASkinMaterial;
class ASkinMesh;
class TVector3;
class TRenderPacket;

// The GameCube skin shader (0xA0 bytes), the platform implementation of
// OpenBarnyard's ASkinShader_DX8. Its five order tables start at 0x34; the
// word at 0x30 is between ASkinShader and them. The code is in
// src/game/ASkinShaderHAL.cpp.
class ASkinShaderHAL : public ASkinShader {
    TDECLARE_CLASS();

public:
    ASkinShaderHAL();
    virtual ~ASkinShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket);

    virtual ASkinMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASkinMesh *CreateMesh(const TCHAR *a_szName);
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) { return -1; }
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) {}
    virtual void RemoveLight(TINT a_iIndex) {}
    virtual void Unk24() {}
    virtual TFLOAT Unk25() { return 0.0f; }

    TINT m_iUnk30;           // 0x30
    // Five separate members, not an array: the original's constructor,
    // destructor and Create call each table one by one.
    TOrderTable m_oTable0;   // 0x34
    TOrderTable m_oTable1;   // 0x48
    TOrderTable m_oTable2;   // 0x5C
    TOrderTable m_oTable3;   // 0x70
    TOrderTable m_oTable4;   // 0x84
    TINT m_iUnk98;           // 0x98
    ASkinMaterial *m_pDefaultMaterial; // 0x9C
};

#endif
