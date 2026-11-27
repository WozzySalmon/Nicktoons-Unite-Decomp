#ifndef TOSHI_TRENDERNAME_H
#define TOSHI_TRENDERNAME_H

#include "toshi/Defines.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

// Only an inline SetName, the same as OpenBarnyard's TMaterial::SetName
// (out of line there; this engine's TMaterial is a TObject in
// src/toshi/TShader.cpp, so the class here has a made-up name). The render files (TCameraObject,
// TSceneObject, TManagedModel, TIndexFactoryResourceInterface,
// TIndexPoolResourceInterface, TTextureFactory, TTextureResource,
// TTransformObject, TVertexFactoryResourceInterface) have its two strings, "" and the "[ERROR]"
// message, after their "bad_alloc", and no code that uses them: a header
// they all include has such an inline function. Where the "" comes from is
// a guess (an empty name for TNULL).
class TRenderName {
public:
    void SetName(const TCHAR *a_szName)
    {
        if (a_szName == TNULL)
            a_szName = "";
        TINT iNameLen = TStringManager::String8Length(a_szName);
        if (iNameLen > 0x1F)
            TUtil::Log("[ERROR] %s is to long, needs to be less then %d characters\n", a_szName, 0x20);
        TStringManager::String8Copy(m_szName, a_szName, 0x20);
    }

    TCHAR m_szName[0x20];
};

#endif
