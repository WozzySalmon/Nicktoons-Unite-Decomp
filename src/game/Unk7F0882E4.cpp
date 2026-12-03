// Unit 0x7F0882E4-0x7F08861C: a small position/scale object and its icon
// scale console variables (include/game/TUnk7F0882E4.h).

#include <new>
// The original's .rodata (0x80055920) is "bad_alloc", "[ERROR] %s is to
// long...", "", then TTextureFactory.h's two HAL names: TSkeleton.h's
// SetName (the error string alone) is parsed before TRenderName.h's ("" and
// the error string), which TTextureFactory.h includes.
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F0882E4.h"
#include "toshi/TSingleton.h"

// The unit declares only what it uses of the camera manager: the camera manager's current camera, whose world position is the
// vector at 0x40 (AFreeCamera's matrix translation).
struct TUnk7F0882E4Camera {
    TUINT8 m_aUnk00[0x40];
    TVector4 m_vTranslation; // 0x40
};

class TUnk7F01FCE8 : public TSingleton<TUnk7F01FCE8> {
public:
    TUnk7F0882E4Camera *GetUnk4();
};

AConsoleVar TUnk7F0882E4::cvIconMaxScale("icon_maxscale", 1.167f);
AConsoleVar TUnk7F0882E4::cvIconMaxRange("icon_maxrange", 20.0f);
AConsoleVar TUnk7F0882E4::cvIconMinScale("icon_minscale", 0.7f);
AConsoleVar TUnk7F0882E4::cvIconMinRange("icon_minrange", 5.0f);

TUnk7F0882E4::TUnk7F0882E4(ANTCharEntity *a_pEntity)
{
    m_vPos.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_fUnk10 = 1.0f;
    m_iUnk14 = 0;
    m_iUnk18 = 0;
    m_pUnk20 = a_pEntity;
}

TUnk7F0882E4::~TUnk7F0882E4() {}

void TUnk7F0882E4::Reset()
{
    m_vPos = TVector4::VEC_ZERO;
    m_fUnk10 = 1.0f;
    m_iUnk14 = 0;
    m_iUnk18 = 0;
    m_iUnk1C = 0;
}

TFLOAT TUnk7F0882E4::Unk7F0883A8()
{
    TVector4 vCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->m_vTranslation;
    TFLOAT fDistance = TVector4::Distance(vCamera, m_vPos);
    TFLOAT fScale;
    if (!(fDistance >= cvIconMinRange.m_fValue)) {
        fScale = cvIconMinScale.m_fValue;
    } else if (!(fDistance <= cvIconMaxRange.m_fValue)) {
        fScale = cvIconMaxScale.m_fValue;
    } else {
        TFLOAT fT = (fDistance - cvIconMinRange.m_fValue) / (cvIconMaxRange.m_fValue - cvIconMinRange.m_fValue);
        fScale = fT * (cvIconMaxScale.m_fValue - cvIconMinScale.m_fValue) + cvIconMinScale.m_fValue;
    }
    if (m_iUnk14)
        fScale *= 0.5f;
    return fScale;
}
