#ifndef TOSHI_TMATERIAL_H
#define TOSHI_TMATERIAL_H

#include "toshi/TObject.h"

class TShader;
class TTexture;
class TRegMaterial;

// A material (0x48 bytes), as in OpenBarnyard with 5 texture stages. The
// code is in src/toshi/TShader.cpp.
class TMaterial : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        FLAGS_BLENDING = 2,
        FLAGS_CREATED = 4,
    };

    TMaterial();
    virtual ~TMaterial();
    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void PreRender() {}
    virtual void PostRender() {}

    void SetName(const TCHAR *a_szName);
    void SetFlags(TUINT32 a_eFlags, TBOOL a_bEnable);
    // Inline here (out of line in OpenBarnyard): ABINKMoviePlayer's code
    // indexes the array with a register that holds 0.
    void SetTexture(TUINT32 a_iStage, TTexture *a_pTexture) { m_pTextures[a_iStage] = a_pTexture; }
    void SetTextureNum(TUINT32 a_iNumTextures) { m_iNumTex = a_iNumTextures; }

    TUINT32 m_Flags;          // 0x4
    TShader *m_pShader;       // 0x8
    TRegMaterial *m_pRegMaterial; // 0xC
    TUINT32 m_iNumTex;        // 0x10
    TTexture *m_pTextures[5]; // 0x14
    TCHAR m_szName[0x20];     // 0x28
};

#endif
