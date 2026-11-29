// Unit 0x7F1375A0-0x7F1378E4 (was game/Unk7F1375A0.cpp): APropSnapTo
// (include/game/APropSnapTo.h).

#include <new>
// Nothing here calls it, but the original's .rodata has its
// "[ERROR] %s is to long..." and the two TTexture strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropSnapTo.h"
#include "game/TUnk7F069E78.h"

TDEFINE_CLASS(APropSnapTo, ANTWorldEntity, 0x10000, 16);

APropSnapTo::APropSnapTo()
{
}

APropSnapTo::~APropSnapTo()
{
}

void APropSnapTo::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);

    TVector4 oDimensions;
    a_pProperties->Unk7F069EB8(oDimensions, "AABBDimensions");
    Unk7F082B04(oDimensions);
    a_pProperties->Unk7F069E98(m_iUnkD4, "ActiveOnce");
    a_pProperties->Unk7F069E98(m_iUnkD0, "Active");
}

void APropSnapTo::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
}

void APropSnapTo::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_iUnkD0 ^= 1;
}

inline TINT APropSnapTo::Unk7F084614()
{
    return 1;
}

inline TVector4 APropSnapTo::Unk7F083A18()
{
    TVector4 oOffset(0.0f, -0.3f, 0.0f, 1.0f);
    TVector4 oResult;
    oResult.Set(m_vTranslation.x + oOffset.x, m_vTranslation.y + oOffset.y, m_vTranslation.z + oOffset.z, m_vTranslation.w);
    return oResult;
}
