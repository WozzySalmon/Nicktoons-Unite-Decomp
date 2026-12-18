#ifndef TOSHI_TTEXTUREFACTORY_H
#define TOSHI_TTEXTUREFACTORY_H

#include "toshi/TResource.h"
#include "toshi/TNodeList.h"
#include "toshi/TRenderName.h"

class TTextureResource;

// Makes textures and keeps their names in 1024 lists (0x402C bytes), as in
// OpenBarnyard. Only the destructor, Dump and DeregisterTexture are left in
// the game (the linker removed the rest). The code is in
// src/toshi/TTextureFactory.cpp.
class TTextureFactory : public TResource {
    TDECLARE_CLASS();

public:
    class NameEntry : public TNodeList<NameEntry>::TNode {
    public:
        // OpenBarnyard's accessors (Dump uses them).
        const TCHAR *GetName() const { return m_szName; }
        TTextureResource *GetTexture() const { return m_pTexture; }

        TCHAR m_szName[50];            // 0xC
        TTextureResource *m_pTexture;  // 0x40
    };

    enum { NUM_LISTS = 1024 };

    virtual ~TTextureFactory();
    virtual void Dump() const __asm__("fn_7F2A6FB0");
    virtual TTextureResource *CreateTextureFromFile(const TCHAR *a_szFilePath, TUINT32 a_eTextureFlags) = 0;
    virtual TTextureResource *CreateTextureFromMemory(void *a_pData, TUINT a_uiDataSize, TUINT a_eTextureFlags, TUINT a_uiWidth, TUINT a_uiHeight) = 0;
    virtual TTextureResource *CreateEx(void *a_pData, TUINT a_uiDataSize, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiMipLevels, TUINT a_eFormat, TUINT a_uiMipMapFlags) = 0;
    virtual TTextureResource *CreateFromT2Texture(void *a_pTexture) = 0;

    void DeregisterTexture(TTextureResource *a_pTexture);

    TNodeList<NameEntry> m_aLists[NUM_LISTS]; // 0x2C
};

// The two texture files (TTextureFactory.cpp, TTextureResource.cpp) have
// TRenderName.h's two strings and these two after their "bad_alloc", and no
// code that uses them: a header both include has inline functions with
// them. What they did is unknown; these are never emitted.
static inline const TCHAR *TTextureFactory_HALName() { return "TTextureFactoryHAL"; }
static inline const TCHAR *TTextureResource_HALName() { return "TTextureResourceHAL"; }

#endif
