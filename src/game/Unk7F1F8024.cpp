// Unit 0x7F1F8024-0x7F1F9CB0: the walker shield's flame model
// (TUnk7F1F8024, include/game/TUnk7F1F8024.h), the effect objects that follow
// the shield and the orbit effects (not written yet). The original's .rodata
// for this range is several source files; the functions are compared one by
// one and none is linked.
#include <new>
#include "game/TUnk7F1F8024.h"
#include "game/TUnk7F1F8380.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
// Three colour words the constructor stores each time it runs.
extern TUINT32 lbl_800B82A8[3] __asm__("lbl_800B82A8");

// The class keeps the model in a plain pointer (AWalkerShield destroys the
// objects by hand), so the counted-pointer code works on it through a view.
static inline TRef<AModelInstance> &ModelRef(AModelInstance **a_ppModel)
{
    return *reinterpret_cast<TRef<AModelInstance> *>(a_ppModel);
}

TUnk7F1F8024 *TUnk7F1F8024::Initialise()
{
    m_pModel = TNULL;
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_walkershieldflame", 0);
        ModelRef(&m_pModel) = pManager->Unk7F05F25C(oName);
    }
    m_pModel->Unk7F05C808();
    lbl_800B82A8[0] = 0xFF0000FF;
    lbl_800B82A8[1] = 0x00FF00FF;
    lbl_800B82A8[2] = 0x0000FFFF;
    return this;
}

void TUnk7F1F8024::Unk7F1F8128(TINT a_iUnk)
{
    AModelInstance *pModel = m_pModel;
    if (pModel) {
        ModelRef(&m_pModel) = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    ModelRef(&m_pModel) = TNULL;
    if (a_iUnk & 1)
        TFree(this);
}

void TUnk7F1F8024::Set(TINT a_iIndex, TFLOAT a_fValue)
{
    m_fValue = a_fValue;
    m_iIndex = a_iIndex;
}

void TUnk7F1F8024::Unk7F1F8244(TINT a_iUnk)
{
    m_pModel->Unk7F05C010(a_iUnk);
}

void TUnk7F1F8024::Unk7F1F8268(const TMatrix44 &a_rMatrix)
{
    m_pModel->Unk7F05BBDC(a_rMatrix);
}

void TUnk7F1F8024::Unk7F1F828C(const TVector4 &a_rPosition)
{
    m_pModel->Unk7F05BEC0(a_rPosition);
}

void TUnk7F1F8024::Unk7F1F82B0(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    TFLOAT fTime = a_fFirst + m_fValue;
    if (!(fTime < 0.5f))
        fTime -= 0.5f;
    TFLOAT fScale = (fTime + fTime) * 0.65f + 1.0f;
    TVector4 vScale(fScale, fScale, 1.0f, 1.0f);
    m_pModel->m_vUnk20 = vScale;
    TFLOAT fAlpha;
    if (!(fTime >= 0.33f))
        fAlpha = fTime * 3.0303030014f;
    else
        fAlpha = 1.0f - (fTime - 0.33f) * 5.8823533058f;
    m_pModel->Unk7F05C5A0(a_fSecond * fAlpha);
}

TUnk7F1F8380::TUnk7F1F8380()
{
    m_pEntity = TNULL;
    m_pParticle = TNULL;
}

void TUnk7F1F8380::Unk7F1F8394(ANTWorldEntity *a_pEntity, AParticle *a_pParticle)
{
    m_pParticle = a_pParticle;
    m_pEntity = a_pEntity;
    TVector4 vPosition;
    a_pEntity->Unk7F084724(vPosition);
    m_pParticle->m_vUnk10 = vPosition;
}

void TUnk7F1F8380::Unk7F1F8410()
{
    m_pEntity = TNULL;
    m_pParticle->Reset();
    m_pParticle = TNULL;
}

void TUnk7F1F8380::Unk7F1F844C()
{
    if (IsActive()) {
        TVector4 vPosition;
        m_pEntity->Unk7F084724(vPosition);
        m_pParticle->m_vUnk10 = vPosition;
    }
}

void TUnk7F1F8380::Unk7F1F84D8(TFLOAT a_fAlpha)
{
    if (IsActive() && m_pParticle)
        m_pParticle->SetAlpha(a_fAlpha);
}

void TUnk7F1F8380::Unk7F1F8520(TFLOAT a_fSize)
{
    if (IsActive() && m_pParticle)
        m_pParticle->m_fUnk5C = a_fSize;
}
