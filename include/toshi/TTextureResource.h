#ifndef TOSHI_TTEXTURERESOURCE_H
#define TOSHI_TTEXTURERESOURCE_H

#include "toshi/TTextureFactory.h"

// A texture (0x38 bytes): OpenBarnyard's TTexture. Its virtual functions
// after GetHeight have OpenBarnyard's names, in another order (the vtable
// shows only which are pure). The code is in src/toshi/TTextureResource.cpp.
class TTextureResource : public TResource {
    TDECLARE_CLASS();

public:
    virtual ~TTextureResource();
    virtual TUINT GetWidth() = 0;
    virtual TUINT GetHeight() = 0;
    virtual TBOOL Lock(void *a_pLockState) __asm__("fn_7F2A72C0");
    virtual void Unlock() __asm__("fn_7F2A72C8");
    virtual void CreateFromT2Texture(void *a_pTexture) = 0;
    virtual TBOOL Create(const TCHAR *a_szFileName, TUINT a_eTextureFlags) = 0;
    virtual TBOOL CreateEx(void *a_pData, TUINT a_uiDataSize, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiMipLevels, TUINT a_eFormat, TUINT a_uiMipMapFlags) __asm__("fn_7F2A72A0");
    virtual TBOOL Create(void *a_pData, TUINT a_uiDataSize, TUINT a_eTextureFlags, TUINT a_uiWidth, TUINT a_uiHeight) = 0;

    TUINT32 m_eAddressing;                      // 0x2C
    TUINT32 m_eTextureFlags;                    // 0x30
    TTextureFactory::NameEntry *m_pNameEntry;   // 0x34
};

#endif
