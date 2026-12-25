// Unit 0x7F2A7224-0x7F2A73BC (was toshi/TTextureResource.cpp): TTextureResource,
// OpenBarnyard's TTexture (include/toshi/TTextureResource.h). Its
// constructor isn't in the game.

#include <new>
#include "toshi/TTextureResource.h"
#include "toshi/TRenderInterface.h"

TDEFINE_CLASS_NORUNTIME(TTextureResource, TResource, 0x10000, 1);

TTextureResource::~TTextureResource()
{
    TTextureFactory *pFactory = (TTextureFactory *)TRenderInterface::GetSingleton()->GetSystemResource(0x1B);
    pFactory->DeregisterTexture(this);
}

TBOOL TTextureResource::CreateEx(void *a_pData, TUINT a_uiDataSize, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiMipLevels, TUINT a_eFormat, TUINT a_uiMipMapFlags)
{
    return TResource::Create();
}

TBOOL TTextureResource::Lock(void *a_pLockState)
{
    return TFALSE;
}

void TTextureResource::Unlock()
{
}
