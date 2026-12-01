// AParticleEmitter and AParticleEmitterType, and the template copies of the
// type's affector vector and list. No Toshi decomp has these classes; the
// functions without a known name keep their addresses' names.
#include <new>
#include "game/AParticleEmitter.h"
#include "game/AParticleEmitterType.h"
#include "game/AParticleEmitStrategy.h"
#include "game/AParticleAffector.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"

TDEFINE_CLASS_NORUNTIME(AParticleEmitter, TObject, 0x10000, 1);
TDEFINE_CLASS(AParticleEmitterType, TObject, 0x10000, 16);

AParticleEmitterType::AParticleEmitterType()
    : m_iUnk10(0), m_iUnkA8(0), m_pUnkAC(TNULL), m_iUnkB0(-1), m_fUnkD8(30.0f)
{
    // This order gives the original's store order (found by trying every
    // order).
    m_uiUnkDC = 1;
    m_pUnkE0 = TNULL;
    m_pUnkE4 = TNULL;
    m_uiUnk74 = 0xFFFFFFFF;
    m_uiUnk78 = 0xFFFFFFFF;
    m_uiUnk6C = 0xFFFFFFFF;
    m_uiUnk70 = 0xFFFFFFFF;
    m_oAffectors.Clear();
}

AParticleEmitterType::~AParticleEmitterType()
{
    while (!m_oAffectors.IsEmpty()) {
        AParticleAffector *pAffector = m_oAffectors.Back();
        m_oAffectors.PopBack();
        if (pAffector)
            delete pAffector;
    }

    while (!m_oUnkD0.IsEmpty()) {
        TUnk7F234350 *pEntry = m_oUnkD0.PopBack();
        if (pEntry)
            TFree(pEntry);
    }

    if (m_pUnkAC)
        delete m_pUnkAC;

    if (m_pUnkE4)
        m_pUnkE4->Delete();
}

AParticleEmitter::AParticleEmitter()
{
}

AParticleEmitter::~AParticleEmitter()
{
    while (!m_oParticleList.IsEmpty()) {
        AParticle *pParticle = m_oParticleList.RemoveHead();
        TUnk7F21D4E8::ms_pSingleton->Unk7F21FCEC(pParticle);
    }
}

TBOOL AParticleEmitter::Unk7F233B68()
{
    if (m_pUnkC->m_iUnk84 == 1 || (m_pUnkC->m_iUnk88 == 1 && m_pUnkC->m_iUnkC0 == 0))
        return TTRUE;

    if (m_pUnkC->m_pUnk4->m_fUnk18 != -1.0f && m_pUnkC->m_iUnkC0 == 0 &&
        m_pUnkC->m_fUnk78 > m_pUnkC->m_pUnk4->m_fUnk18)
        return TTRUE;

    return TFALSE;
}

AParticle *AParticleEmitter::Unk7F233D80()
{
    return Unk7(0.0f);
}

void AParticleEmitter::Unk7F233DBC(TINT a_iCount)
{
    if (a_iCount) {
        for (TINT i = 0; i < a_iCount; i++)
            Unk7(0.0f);
    }
}

TBOOL AParticleEmitter::Unk7F233E20()
{
    return m_pUnkC->m_iUnkC0;
}

void AParticleEmitter::Unk7F233E2C(TINT a_iValue)
{
    m_pUnkC->m_iUnkC8 = a_iValue;
}

TINT AParticleEmitter::Unk7F233E38()
{
    return m_pUnkC->m_iUnkC4;
}

AParticle *AParticleEmitter::Unk7F233E44()
{
    AParticle *pParticle = TUnk7F21D4E8::ms_pSingleton->Unk7F21FC34();
    if (!pParticle)
        return TNULL;

    pParticle->m_fAge = 0.0f;
    pParticle->m_vUnk20 = TVector4::VEC_ZERO;
    pParticle->m_vUnk10 = TVector4::VEC_ZERO;
    pParticle->m_fUnk78 = 0.0f;
    pParticle->m_fUnk74 = 0.0f;
    pParticle->m_fUnk70 = 0.0f;
    pParticle->m_fUnk6C = 0.0f;
    pParticle->m_vUnk40 = TVector4::VEC_ZERO;
    pParticle->m_iUnk60 = 0;
    pParticle->m_vUnk30 = TVector4::VEC_ZERO;
    pParticle->m_uiColour = 0xFFFFFFFF;
    pParticle->m_uiUnk68 = 0;
    pParticle->m_iUnk6C = 0;
    pParticle->m_pUnk50 = this;
    m_oParticleList.InsertTail(pParticle);
    return pParticle;
}

TBOOL AParticleEmitter::Unk7F233F84()
{
    TINT iMax = m_pUnkC->m_pUnk4->m_iUnkB0;
    if (iMax > 0 && m_pUnkC->m_iUnkA0 >= iMax) {
        m_pUnkC->m_iUnk88 = 1;
        return TFALSE;
    }

    m_pUnkC->m_iUnkA0++;
    return TTRUE;
}

// Turns the matrix of each particle that has one (AParticle::m_pUnk6C) to
// face the camera.
void AParticleEmitter::Unk7F233FCC()
{
    TNodeList<AParticle>::Iterator it = TNULL;
    TVector4 vDown = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
    vDown.x = -vDown.x;
    vDown.y = -vDown.y;
    vDown.z = -vDown.z;
    vDown.w = 1.0f;

    for (it = m_oParticleList.Begin(); it != m_oParticleList.End(); it++) {
        TMatrix44 *pMatrix = it->m_pUnk6C;
        if (pMatrix == TNULL)
            continue;

        TVector4 vDirection = it->m_vUnk20;
        vDirection.Normalise();
        TVector4 vToCamera;
        vToCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation() - it->m_vUnk10;
        vToCamera.Normalise();

        if (!(TMath::Abs(vDirection.Unk7F299154(vToCamera)) <= 0.99f)) {
            TVector4 vRight = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().AsBasisVector4(BASISVECTOR_RIGHT);
            vRight.w = 1.0f;
            pMatrix->Unk7F2933F8(vToCamera, vRight);
        } else {
            pMatrix->Unk7F2933F8(vDirection, vToCamera);
        }

        // Swaps the up and forward rows.
        vToCamera = pMatrix->AsBasisVector4(BASISVECTOR_UP);
        vDirection = pMatrix->AsBasisVector4(BASISVECTOR_FORWARD);
        pMatrix->AsBasisVector4(BASISVECTOR_UP) = vDirection;
        pMatrix->AsBasisVector4(BASISVECTOR_FORWARD) = vToCamera;
    }
}
