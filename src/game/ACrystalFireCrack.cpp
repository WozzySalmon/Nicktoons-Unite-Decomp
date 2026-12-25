// Unit 0x7F1FB0D0-0x7F1FB584 (was game/ACrystalFireCrack.cpp):
// ACrystalFireCrack (include/game/ACrystalFireCrack.h).
// It is a crystal that builds up and collapses: two keyframed values drive
// its scale/fade, and it asks its owner to spawn crack effects.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ACrystalFireCrack.h"
#include "toshi/TMatrix44.h"
#include "game/AModelInstance.h"

extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");

TDEFINE_CLASS(ACrystalFireCrack, ACrystal, 0x10000, 16);

ACrystalFireCrack::ACrystalFireCrack()
    : ACrystal(0.0f, 1.0f)
{
    m_oGrowScale.AddKey(8.0f, 1.0f);
    m_oGrowScale.AddKey(-0.75f, 0.0f);
    m_oOpacity.AddKey(-1.0f, 0.0f);
}

void ACrystalFireCrack::LoadModel(const TString8 &a_rModelName)
{
    ACrystal::LoadModel(a_rModelName);
    SetHalfSize(TVector4(0.4f, 0.3f, 0.4f, 1.0f));
}

void ACrystalFireCrack::Spawn(const TVector4 &a_rcVec, const TVector4 &a_rcDirection, const TVector4 &a_rcUp)
{
    AStaticMesh *pMesh = &m_oStaticMesh;
    TVector4 vPosition(a_rcVec);
    TMatrix44 oTransform;

    vPosition.y += -0.03f;
    oTransform.GetTranslation() = vPosition;
    oTransform.LookAtDirection(a_rcDirection, a_rcUp);
    oTransform.RotateX2(-g_fHalfPi);

    SetMatrix(oTransform);
    pMesh->m_pModelInstance->SetFXMeshValues(0.0f, 0, 0.0f, 0);
    pMesh->m_pModelInstance->SetFXMeshValues(0.5f, 0, 0.0f, 0);
    StartGrowing();
}

void ACrystalFireCrack::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iActive) {
        AKeyframedValue *pUnk144 = &m_oOpacity;
        AKeyframedValue *pUnk100 = &m_oGrowScale;

        pUnk144->Update(a_fDeltaTime);
        m_oStaticMesh.m_fOpacity = pUnk144->m_fValue;

        pUnk100->Update(a_fDeltaTime);
        TFLOAT fValue = pUnk100->m_fValue;
        if (fValue <= 0.0f) {
            m_iActive = 0;
            SetVisible(0);
        } else {
            m_oStaticMesh.m_vScale.Set(fValue, 1.0f, 1.0f, 1.0f);
        }
        ANTWorldEntity::Tick(a_fDeltaTime);
    }
}
