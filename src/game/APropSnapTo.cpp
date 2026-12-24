// Unit 0x7F1375A0-0x7F1378E4 (was game/Unk7F1375A0.cpp): APropSnapTo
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
    a_pProperties->Unk7F069EB8(oDimensions, "AABBDimensions");
    SetHalfSize(oDimensions);
    a_pProperties->Unk7F069E98(m_iUnkD4, "ActiveOnce");
    a_pProperties->Unk7F069E98(m_iUnkD0, "Active");
}

void APropSnapTo::Tick(TFLOAT a_fDeltaTime)
{
}

void APropSnapTo::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_iUnkD0 ^= 1;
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
