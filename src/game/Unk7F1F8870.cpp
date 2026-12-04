// Unit 0x7F1F8870-0x7F1F9CB0: TUnk7F1F8870 (include/game/TUnk7F1F8870.h), the
// effect slots of the special-effect manager: the three orbiting models of the
// damage boost, unlimited power and invulnerability power-ups, and the light
// columns of the health and power pick-ups. The unit owns the .ctors and
// .dtors entries of the "anim_up" string at the end.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/TUnk7F1F8870.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ANTCharEntity.h"
#include "game/TUnk7F05EF50.h"

extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

extern TPString8 lbl_80196F40;
extern TPString8 lbl_80197130;
extern TPString8 lbl_80197134;
extern TPString8 lbl_80197194;
extern TPString8 lbl_80197198;
extern TPString8 lbl_8019719C;
extern TPString8 lbl_801971A0;
extern TPString8 lbl_801971A4;
extern TPString8 lbl_801971A8;

// The string at the end of the unit is built when the game starts and nothing
// in the unit reads it.
TPString8Static g_strUnk8012D340 __asm__("lbl_8012D340") = "anim_up";

TUnk7F1F8870::TUnk7F1F8870()
    : m_pOwner(TNULL)
    , m_uiUnk10(0)
{
    m_fUnk110 = 0.0f;
    for (TINT i = 0; i < 3; i++)
        m_aoModels[i] = (AModelInstance *)TNULL;
    for (TINT i = 0; i < 1; i++)
        m_apSystems[i] = TNULL;
}

TUnk7F1F8870::~TUnk7F1F8870()
{
    Unk7F1F9684();
}

void TUnk7F1F8870::Unk7F1F8A7C(TINT a_iType, void *a_pUnk)
{
    m_pOwner = (ANTCharEntity *)a_pUnk;
    m_uiUnk10 = a_iType;
    switch (a_iType) {
    case 0:
        break;
    case 1: {
        TString8 oName("fx_damageboostorbits", 0);
        Unk7F1F97E4(&lbl_80197194, oName);
        break;
    }
    case 2: {
        TString8 oName("fx_unlimitedpowerorbits", 0);
        Unk7F1F97E4(&lbl_801971A8, oName);
        break;
    }
    case 3: {
        TString8 oName("fx_invulnerabilityorbits", 0);
        Unk7F1F97E4(TNULL, oName);
        break;
    }
    case 10: {
        TVector4 oColour(0.87059f, 0.97647f, 0.1490196f, 0.0f);
        Unk7F1F9978(&lbl_801971A0, &lbl_80196F40, &oColour, &lbl_80197130, "fx_pickupvolumelighthealth");
        break;
    }
    case 9:
    case 11: {
        TVector4 oColour(0.965f, 0.369f, 1.0f, 0.0f);
        Unk7F1F9978(&lbl_801971A4, &lbl_80196F40, &oColour, &lbl_80197134, "fx_pickupvolumelightpower");
        break;
    }
    case 4: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        Unk7F1F9978(&lbl_801971A0, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    case 5: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        Unk7F1F9978(&lbl_801971A0, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    case 6: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        Unk7F1F9978(&lbl_801971A4, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    case 7: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        Unk7F1F9978(&lbl_80197198, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    case 8: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        Unk7F1F9978(&lbl_8019719C, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    }
    m_fTime = 0.0f;
    Unk7F1F8D28(0.0f);
}

void TUnk7F1F8870::Unk7F1F8D28(TFLOAT a_fDeltaTime)
{
    switch ((TINT)m_uiUnk10) {
    case 0:
        break;
    case 1 ... 3: {
        {
            TMatrix44 oMatrix = TMatrix44::IDENTITY;
            if (m_aoModels[0]) {
                oMatrix.RotateY(m_fTime);
                oMatrix.RotateZ(lbl_801984C8 * 0.16666667f);
                oMatrix.RotateY(m_fTime * 5.0f);
                m_aoModels[0]->Unk7F05BBDC(oMatrix);
            }
            if (m_aoModels[1]) {
                oMatrix = TMatrix44::IDENTITY;
                oMatrix.RotateY(-m_fTime);
                oMatrix.RotateZ(-lbl_801984C8 * 0.16666667f);
                oMatrix.RotateY(m_fTime * 5.0f);
                m_aoModels[1]->Unk7F05BBDC(oMatrix);
            }
            if (m_aoModels[2]) {
                oMatrix = TMatrix44::IDENTITY;
                oMatrix.RotateY(m_fTime * 5.0f);
                m_aoModels[2]->Unk7F05BBDC(oMatrix);
            }
            TVector4 vPosition;
            m_pOwner->Unk7F07F95C(vPosition);
            vPosition.y -= 0.1f;
            for (TINT i = 0; i < 3; i++) {
                if (m_aoModels[i])
                    m_aoModels[i]->Unk7F05BEC0(vPosition);
            }
            if (m_apSystems[0])
                m_apSystems[0]->m_vPosition = vPosition;
            m_fTime += a_fDeltaTime;
        }
        break;
    }
    case 4 ... 11: {
        if (m_pEmitter == TNULL) {
            Unk7F1F9684();
            return;
        }
        m_pEmitter->m_pUnkC->m_pUnk0->m_vPosition = m_pOwner->m_vTranslation;
        TFLOAT fAlpha = 0.0f;
        TFLOAT fSize = 0.0f;
        m_fTime += a_fDeltaTime;
        TUnk7F1E8F14 *pEffect0;
        TUnk7F1E8F14 *pEffect1;
        if (!(m_fTime <= 1.33f)) {
            if (m_aoModels[0])
                m_aoModels[0]->Unk7F05C5A0(fAlpha);
            pEffect0 = &m_aoEffects[0];
            pEffect1 = &m_aoEffects[1];
            if (!m_pEmitter->Unk7F233E20())
                Unk7F1F9684();
        } else {
            pEffect0 = &m_aoEffects[0];
            pEffect1 = &m_aoEffects[1];
            if (!(m_fTime >= 1.0f)) {
                TFLOAT fStep = lbl_801984D0 * 0.05f;
                TINT iCount = (TINT)((lbl_801984D0 * (m_fTime * 3.0f) - m_fUnk110) / fStep);
                TFLOAT fScale = 1.0f / (lbl_801984C8 * (lbl_801984C8 * 18.0f));
                if (iCount > 0) {
                  TINT i = iCount;
                  do {
                    AParticle *pParticle1 = m_pEmitter->Unk7F233D80();
                    AParticle *pParticle2 = m_pEmitter->Unk7F233D80();
                    TFLOAT fAngle = m_fUnk110;
                    TFLOAT fDrop = fAngle * fAngle * fScale;
                    TFLOAT fSin;
                    TFLOAT fCos;
                    TMath::SinCos(fAngle, fSin, fCos);
                    if (pParticle1) {
                        TVector4 vSide = TVector4::VEC_POSX * (fCos * 0.4f);
                        TVector4 vFront = TVector4::VEC_POSZ * (fSin * 0.4f);
                        TVector4 vAround = vSide + vFront;
                        TVector4 vDrop = TVector4::VEC_NEGY * fDrop;
                        TVector4 vPosition = vAround + vDrop;
                        pParticle1->m_vUnk10 = vPosition;
                    }
                    if (pParticle2) {
                        TVector4 vSide = TVector4::VEC_POSX * (-fCos * 0.3f);
                        TVector4 vFront = TVector4::VEC_POSZ * (-fSin * 0.3f);
                        TVector4 vAround = vSide + vFront;
                        TVector4 vDrop = TVector4::VEC_NEGY * fDrop;
                        TVector4 vPosition = vAround + vDrop;
                        pParticle2->m_vUnk10 = vPosition;
                    }
                    m_fUnk110 += fStep;
                    i--;
                  } while (i != 0);
                }
            }
            if (!(m_fTime > 0.25f)) {
                fAlpha = 1.0f;
                fSize = m_fTime * 7.5757575f;
            } else if (!(m_fTime > 0.33f)) {
                fAlpha = 1.0f - (m_fTime - 0.25f) * 0.9259259f;
                fSize = m_fTime * 7.5757575f;
            } else {
                fAlpha = 1.0f - (m_fTime - 0.25f) * 0.9259259f;
                fSize = 2.5f - (m_fTime - 0.33f);
            }
        }
        TBOOL bEffect0 = (pEffect0->m_pParticle != 0) ? TTRUE : TFALSE;
        if (bEffect0) {
            pEffect0->Unk7F1E907C(m_pOwner->m_vTranslation, a_fDeltaTime);
            pEffect0->Unk7F1E9388(fAlpha);
        }
        TBOOL bEffect1 = (pEffect1->m_pParticle != 0) ? TTRUE : TFALSE;
        if (bEffect1) {
            pEffect1->Unk7F1E907C(m_pOwner->m_vTranslation, a_fDeltaTime);
            pEffect1->Unk7F1E9388(fAlpha);
        }
        if (m_aoModels[0]) {
            if (fSize > 0.0f)
                m_aoModels[0]->m_vUnk20 = TVector4(1.0f, fSize, 1.0f, 1.0f);
            else
                fAlpha = 0.0f;
            m_aoModels[0]->Unk7F05C5A0(fAlpha);
            if (m_pParticle)
                m_aoModels[0]->Unk7F05BEC0(m_pParticle->m_vUnk10);
            else
                m_aoModels[0]->Unk7F05BEC0(m_pOwner->m_vTranslation);
        }
        break;
    }
    }
}
void TUnk7F1F8870::Unk7F1F9684()
{
    TRef<AModelInstance> *pRef = &m_aoModels[0];
    for (TINT i = 0; i < 3; i++, pRef++) {
        AModelInstance *pModel = pRef->Get();
        if (pModel) {
            *pRef = (AModelInstance *)TNULL;
            TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F410(pModel);
        }
    }
    TUnk7F1E8F14 *pEffect = &m_aoEffects[0];
    for (TINT i = 0; i < 2; i++, pEffect++) {
        TBOOL bEffect = (pEffect->m_pParticle != 0) ? TTRUE : TFALSE;
        if (bEffect == 1)
            pEffect->Unk7F1E8FDC();
    }
    TINT iType = m_uiUnk10;
    if (iType <= 11 && iType >= 4) {
        if (m_pEmitter != TNULL) {
            m_pEmitter->m_pUnkC->m_iUnk88 = 1;
            m_pEmitter = TNULL;
        }
    } else {
        for (TINT i = 0; i < 1; i++) {
            if (m_apSystems[i] != TNULL) {
                m_apSystems[i]->Unk7F22CF48(0, 1);
                m_apSystems[i] = TNULL;
            }
        }
    }
    m_uiUnk10 = 0;
}

void TUnk7F1F8870::Unk7F1F97E4(const TPString8 *a_pName, const TString8 &a_rModel)
{
    if (a_pName != TNULL)
        m_apSystems[0] = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*a_pName, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    else
        m_apSystems[0] = TNULL;
    TINT iLen = a_rModel.Length();
    for (TINT i = 0; i < 3; i++) {
        if (iLen != 0) {
            m_aoModels[i] = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F25C(a_rModel);
            m_aoModels[i]->Unk7F05C010(1);
            m_aoModels[i]->Unk7F05C808();
        } else
            m_aoModels[i] = TNULL;
    }
}

void TUnk7F1F8870::Unk7F1F9978(const TPString8 *a_pName1, const TPString8 *a_pName2, const TVector4 *a_pColour,
                               const TPString8 *a_pName3, const TCHAR *a_szModel)
{
    AParticleEmitter *pEmitter = TNULL;
    if (a_pName1 != TNULL) {
        AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*a_pName1, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            m_pEmitter = pSystem->GetEmitter(*a_pName1);
    }
    if (a_pName2 != TNULL) {
        AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*a_pName2, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            pEmitter = pSystem->GetEmitter(*a_pName2);
        if (pEmitter) {
            TUnk7F1E8F14 *pEffect = &m_aoEffects[0];
            AParticle *pParticle = pEmitter->Unk7F233D80();
            pEmitter->m_pUnkC->m_iUnk88 = 1;
            pEffect->Unk7F1E8F20(*a_pColour, 5.0f, 0.0f);
            if (pParticle)
                pEffect->Unk7F1E8F50(pParticle);
            m_pParticle = pParticle;
        }
    }
    pEmitter = TNULL;
    if (a_pName3 != TNULL) {
        AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(*a_pName3, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            pEmitter = pSystem->GetEmitter(*a_pName3);
        if (pEmitter) {
            TUnk7F1E8F14 *pEffect = &m_aoEffects[1];
            AParticle *pParticle = pEmitter->Unk7F233D80();
            pEmitter->m_pUnkC->m_iUnk88 = 1;
            TVector4 oWhite(1.0f, 1.0f, 1.0f, 0.0f);
            pEffect->Unk7F1E8F20(oWhite, 5.0f, 0.0f);
            if (pParticle)
                pEffect->Unk7F1E8F50(pParticle);
        }
    }
    if (a_szModel != TNULL) {
        m_aoModels[0] = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F25C(TString8(a_szModel, 0));
        m_aoModels[0]->Unk7F05C010(1);
        m_aoModels[0]->Unk7F05C808();
    }
    m_fUnk110 = 0.0f;
}
