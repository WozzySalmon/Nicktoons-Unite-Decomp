#ifndef TOSHI_TSHADER_H
#define TOSHI_TSHADER_H

#include "toshi/TObject.h"

// A shader (0xC bytes), as in OpenBarnyard without TryInvalidate and
// TryValidate. Every shader is in a list (sm_oShaderList). The code is in
// src/toshi/TShader.cpp.
class TShader : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    class TShaderList {
    public:
        TShaderList();

        void AddShader(TShader *a_pShader);
        void RemoveShader(TShader *a_pShader) __asm__("fn_7F2A69E4");

        TShader *m_pRoot;
    };

    TShader();
    virtual ~TShader();

    // Used by the shaders that override Validate (game/ASpriteShaderHAL.cpp).
    // Inline everywhere; the original has no copy of it in TShader.cpp.
    TBOOL IsValidated() const TSTRIPPED;
    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush() = 0;
    virtual void EndFlush() = 0;
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void Render(void *a_pRenderPacket) = 0;

    static TShaderList sm_oShaderList;

    TUINT32 m_State;         // 0x4
    TShader *m_pNextShader;  // 0x8
};

inline TBOOL TShader::IsValidated() const
{
    return (m_State & State_Validated) != 0;
}

#endif
