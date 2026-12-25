// Unit 0x7F12F818-0x7F12FBC8 (was game/APropGlowStatic.cpp): APropGlowStatic
// (include/game/APropGlowStatic.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/APropGlowStatic.h"
#include "game/AEntityParams.h"
#include "game/AStaticMesh.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TMath.h"

TDEFINE_CLASS(APropGlowStatic, AWorldPropStatic, 0x10000, 16);

APropGlowStatic::APropGlowStatic()
{
}

APropGlowStatic::~APropGlowStatic()
{
}

void APropGlowStatic::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropStatic::ProcessParams(a_pProperties);

    if (m_pCollision->m_iFlags != 0)
        m_pCollision->m_iFlags |= 0x10;

    TFLOAT fMin;
    TFLOAT fMax;
    TFLOAT fChangeAcc;

    a_pProperties->GetValue(fMin, "MinGlow");
    AOscillatingValue *pGlow = &m_oGlowController;
    a_pProperties->GetValue(fMax, "MaxGlow");
    m_fMeanGlow = (fMin + fMax) * 0.5f;
    a_pProperties->GetValue(fChangeAcc, "GlowChangeAcc");
    pGlow->Init((fMax - fMin) * 0.5f, fChangeAcc, 30.0f);

    TFLOAT fGlow = m_fMeanGlow + pGlow->m_fValue;
    TMath::Clip(fGlow, 0.05f, 1.0f);
    m_oStaticMesh.SetUpMeshOpacity(fGlow);
}

void APropGlowStatic::Tick(TFLOAT a_fDelta)
{
    AOscillatingValue *pGlow = &m_oGlowController;
    pGlow->Update(a_fDelta);

    TFLOAT fGlow = m_fMeanGlow + pGlow->m_fValue;
    TMath::Clip(fGlow, 0.05f, 1.0f);
    m_oStaticMesh.SetMeshOpacity(fGlow);
    AWorldPropStatic::Tick(a_fDelta);
}

TSTRIPPED TFLOAT APropGlowStatic::UnkStripped() { return -1.0f; }
