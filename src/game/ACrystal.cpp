// Unit 0x7F1F9EC8-0x7F1FA3A8: ACrystal (include/game/ACrystal.h), after the
// special-effect manager's file (game/APowerupEffectManager.cpp). A crystal's two
// keyframed values drive its scale and fade.

#include <new>
#include "game/ACrystal.h"
#include "game/AStaticMeshManager.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/APowerupEffectManager.h"

// The manager's singleton pointer is defined here, the first global of this
// file: its static initialisers are named after it.
template <> APowerupEffectManager *TSingleton<APowerupEffectManager>::ms_pSingleton = TNULL;

// Stands for an inline member the original linker stripped: its 0.0f
// constant is the first float after ACrystal's "bad_alloc".
TSTRIPPED TFLOAT ACrystal::UnkStripped1() { return 0.0f; }

TDEFINE_CLASS(ACrystal, ANTWorldEntityStaticMesh, 0x10000, 16);

ACrystal::ACrystal()
    : m_oGrowScale(0.0f), m_oOpacity(1.0f)
{
    m_iActive = 0;
}

ACrystal::ACrystal(TFLOAT a_fGrowScale, TFLOAT a_fOpacity)
    : m_oGrowScale(a_fGrowScale), m_oOpacity(a_fOpacity)
{
    m_iActive = 0;
}

// Slot 72: loads the model named a_rModelName into the crystal's mesh.
void ACrystal::LoadModel(const TString8 &a_rModelName)
{
    AStaticMesh *pMesh = &m_oStaticMesh;
    AStaticMeshManager::ms_pSingleton->RegisterMesh(&a_rModelName, pMesh);
    pMesh->m_pModelInstance->SetBlendModeAlpha();
    pMesh->m_pModelInstance->SetFXMaterialFlag(1);
    SetMatrix(TMatrix44::IDENTITY);
    SetVisible(0);
    SetInHash(TFALSE);
}

void ACrystal::StartGrowing()
{
    TVector4 vColour(0.001f, 0.001f, 0.001f, 1.0f);
    m_oStaticMesh.m_vScale = vColour;
    SetVisible(1);
    m_oGrowScale.Reset();
    m_oOpacity.Reset();
    m_iActive = 1;
}

void ACrystal::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iActive) {
        AKeyframedValue *pUnk144 = &m_oOpacity;
        pUnk144->Update(a_fDeltaTime);
        TFLOAT fValue = pUnk144->m_fValue;
        if (fValue <= 0.0f) {
            m_iActive = 0;
            SetVisible(0);
        } else {
            AKeyframedValue *pUnk100 = &m_oGrowScale;
            m_oStaticMesh.m_fOpacity = fValue;
            pUnk100->Update(a_fDeltaTime);
            TFLOAT fNew = pUnk100->m_fValue;
            TMath::Clip(fNew, 0.001f, 1.0f);
            m_oStaticMesh.m_vScale.Set(fNew, fNew, fNew, 1.0f);
        }
        ANTWorldEntity::Tick(a_fDeltaTime);
    }
}
