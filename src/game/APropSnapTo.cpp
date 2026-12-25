// Unit 0x7F1375A0-0x7F1378E4 (was game/APropSnapTo.cpp): APropSnapTo
// (include/game/APropSnapTo.h).

#include <new>
// Nothing here uses them, but the original's .rodata has their strings
// after "bad_alloc": TRenderName.h's "[ERROR] %s is to long..." and
// TTextureFactory.h's two TTexture...HAL names.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APropSnapTo.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(APropSnapTo, ANTWorldEntity, 0x10000, 16);

APropSnapTo::APropSnapTo()
{
}

APropSnapTo::~APropSnapTo()
{
}

void APropSnapTo::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);

    TVector4 oDimensions;
    a_pProperties->GetValue(oDimensions, "AABBDimensions");
    SetHalfSize(oDimensions);
    a_pProperties->GetFlag(m_iActiveOnce, "ActiveOnce");
    a_pProperties->GetFlag(m_iActive, "Active");
}

void APropSnapTo::Tick(TFLOAT a_fDeltaTime)
{
}

void APropSnapTo::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    m_iActive ^= 1;
}

inline TINT APropSnapTo::IsVisible()
{
    return 1;
}

inline TVector4 APropSnapTo::GetMarkerPosition()
{
    TVector4 oOffset(0.0f, -0.3f, 0.0f, 1.0f);
    return GetTranslation() + oOffset;
}
