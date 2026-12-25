// Unit 0x7F0882E4-0x7F08861C: a small position/scale object and its icon
// scale console variables (include/game/ATargetMarker.h).

#include <new>
// The original's .rodata (0x80055920) is "bad_alloc", "[ERROR] %s is to
// long...", "", then TTextureFactory.h's two HAL names: TSkeleton.h's
// SetName (the error string alone) is parsed before TRenderName.h's ("" and
// the error string), which TTextureFactory.h includes.
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/ATargetMarker.h"
#include "toshi/TSingleton.h"
#include "game/ACameraManager.h"
#include "game/AFreeCamera.h"

AConsoleVar ATargetMarker::cvIconMaxScale("icon_maxscale", 1.167f);
AConsoleVar ATargetMarker::cvIconMaxRange("icon_maxrange", 20.0f);
AConsoleVar ATargetMarker::cvIconMinScale("icon_minscale", 0.7f);
AConsoleVar ATargetMarker::cvIconMinRange("icon_minrange", 5.0f);

ATargetMarker::ATargetMarker(TINT a_iKind)
{
    m_vPos.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_fOpacity = 1.0f;
    m_iScalesWithDistance = 0;
    m_iShown = 0;
    m_iKind = a_iKind;
}

ATargetMarker::~ATargetMarker() {}

void ATargetMarker::Reset()
{
    m_vPos = TVector4::VEC_ZERO;
    m_fOpacity = 1.0f;
    m_iScalesWithDistance = 0;
    m_iShown = 0;
    m_iTarget = 0;
}

TFLOAT ATargetMarker::GetDistanceScale()
{
    TVector4 vCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
    TFLOAT fDistance = TVector4::Distance(vCamera, m_vPos);
    TFLOAT fScale;
    if (fDistance < cvIconMinRange.m_fValue) {
        fScale = cvIconMinScale.m_fValue;
    } else if (fDistance > cvIconMaxRange.m_fValue) {
        fScale = cvIconMaxScale.m_fValue;
    } else {
        TFLOAT fT = (fDistance - cvIconMinRange.m_fValue) / (cvIconMaxRange.m_fValue - cvIconMinRange.m_fValue);
        fScale = fT * (cvIconMaxScale.m_fValue - cvIconMinScale.m_fValue) + cvIconMinScale.m_fValue;
    }
    if (m_iScalesWithDistance)
        fScale *= 0.5f;
    return fScale;
}
