// Unit 0x7F18FBD8-0x7F191D90 (was game/Unk7F18FBD8.cpp): AWeaponFoamGloves
// (include/game/AWeaponFoamGloves.h).

#include <new>
// TRenderName's inline SetName emits the "" before TSkeleton's "[ERROR]"
// message when it is read first; the remaining unused strings are supplied
// by TSTRIPPED functions in AWeaponFoamGloves.h.
#include "toshi/TRenderName.h"
#include "game/AAnimatableObject.h"
#include "game/AApplication.h"
#include "game/AWeaponFoamGloves.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ANTWorldEntityAnimated.h"
#include "toshi/TString8.h"

TDEFINE_CLASS(AWeaponFoamGloves, AWeapon, 0x10000, 4);

// The glove's scale vector. Its four identical components are written from
// one constant in the static initialiser.
TVector4 s_oFoamGloveScale(1.0f, 1.0f, 1.0f, 1.0f);
TFLOAT s_fFoamGlovesAimCache;
TINT s_iFoamGlovesAimInitialised;

AWeaponFoamGloves::AWeaponFoamGloves()
{
    TFLOAT *pTimers = m_afUnk60;
    m_pUnk48 = TNULL;
    m_fUnk50 = 1.0f;
    m_iUnk54 = -1;
    m_fUnk20 = 1.0f;
    m_iUnk24 = 0;
    m_iUnk3C = 0;
    m_pUnk40 = TNULL;
    m_pUnk44 = TNULL;
    m_fUnk4C = 1.0f;
    m_iUnk68 = 0;
    m_fUnk6C = 1.0f;
    m_pUnk70 = TMalloc(0x800, TNULL, TNULL, -1);
    {
        TString8 oName("bob_glove_R", 0);
        m_pUnk2C = lbl_801958A0->Unk7F05F25C(oName);
    }
    m_pUnk2C->Unk7F05C010(0);
    m_pUnk2C->Unk7F05D0AC();
    {
        TString8 oName("bob_glove_L", 0);
        m_pUnk28 = lbl_801958A0->Unk7F05F25C(oName);
    }
    m_pUnk28->Unk7F05C010(0);
    m_pUnk28->Unk7F05D0AC();
    {
        TString8 oName("trail", 0);
        m_iUnk30 = m_pUnk2C->Unk7F05C1C0(oName);
    }
    {
        TString8 oName("trail", 0);
        m_iUnk34 = m_pUnk28->Unk7F05C1C0(oName);
    }
    for (TINT i = 0; i < 2; i++) {
        TString8 oName("fx_sbtrail", 0);
        m_apUnk58[i] = lbl_801958A0->Unk7F05F25C(oName);
        if (m_apUnk58[i] != TNULL) {
            m_apUnk58[i]->Unk7F05C808();
            m_apUnk58[i]->Unk7F05CD80(0);
            m_apUnk58[i]->Unk7F05C5A0(0.0f);
            m_apUnk58[i]->Unk7F05C010(0);
        }
        pTimers[i] = 0.0f;
    }
}

AWeaponFoamGloves::~AWeaponFoamGloves()
{
    if (m_pUnk40)
        delete m_pUnk40;
    if (m_pUnk44)
        delete m_pUnk44;
    if (m_pUnk2C) {
        AModelInstance *pModel = m_pUnk2C.Get();
        m_pUnk2C = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk28) {
        AModelInstance *pModel = m_pUnk28.Get();
        m_pUnk28 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk48) {
        for (AParticle *pParticle = m_pUnk48->m_oParticleList.Head();
             pParticle != m_pUnk48->m_oParticleList.End(); pParticle = pParticle->Next())
            pParticle->m_iUnk6C = 0;
    }
    if (m_pUnk70) {
        TFree(m_pUnk70);
        m_pUnk70 = TNULL;
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_apUnk58[i]) {
            AModelInstance *pModel = m_apUnk58[i].Get();
            m_apUnk58[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}
void AWeaponFoamGloves::Unk7F18BA14(void *a_pEntity)
{
    ANTWorldEntityAnimated *pEntity = static_cast<ANTWorldEntityAnimated *>(a_pEntity);
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelRef());
        TString8 oName("c_r_hand", 0);
        m_iUnk18 = oRef.Get()->Unk7F05C1C0(oName);
    }
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelRef());
        TString8 oName("ch_l_locator", 0);
        m_iUnk1C = oRef.Get()->Unk7F05C1C0(oName);
    }
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelRef());
        TString8 oName("ch_main_locator", 0);
        m_iUnk54 = oRef.Get()->Unk7F05C1C0(oName);
    }
    {
        TString8 oName("karateglove_r_locator", 0);
        m_iUnk10 = m_pUnk2C->Unk7F05C1C0(oName);
    }
    {
        TString8 oName("karateglove_l_locator", 0);
        m_iUnk14 = m_pUnk28->Unk7F05C1C0(oName);
    }
    m_pUnk40 = new TUnk7F1E6BEC(a_pEntity, 0x26, &lbl_801970FC, &lbl_80196F48, -0xB1, 1.0f);
    m_pUnk44 = new TUnk7F1E6BEC(a_pEntity, 0x26, &lbl_801970FC, &lbl_80196F48, -0xB1, 1.0f);
    m_pEntity = a_pEntity;
}

void AWeaponFoamGloves::Unk7F18B490(TBOOL a_bUnk)
{
    if (m_pUnk28)
        m_pUnk28->Unk7F05C010(a_bUnk);
    if (m_pUnk2C)
        m_pUnk2C->Unk7F05C010(a_bUnk);
}

void AWeaponFoamGloves::Unk7F190778(TFLOAT a_fScale)
{
    AModelInstance *pModel = m_pUnk28;
    if (pModel) {
        TVector4 *pVec = &pModel->m_vUnk20;
        TFLOAT fValue = m_fUnk4C * a_fScale;
        pVec->x = fValue;
        pVec->y = fValue;
        pVec->z = fValue;
        pVec->w = 1.0f;
    }
    pModel = m_pUnk2C;
    if (pModel) {
        TVector4 *pVec = &pModel->m_vUnk20;
        TFLOAT fValue = m_fUnk50 * a_fScale;
        pVec->x = fValue;
        pVec->y = fValue;
        pVec->z = fValue;
        pVec->w = 1.0f;
    }
}

void AWeaponFoamGloves::Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk)
{
    // The aim limit: fn_7F312390 of the tuning angle (degrees to radians), worked out once.
    if (s_iFoamGlovesAimInitialised == 0) {
        s_fFoamGlovesAimCache = Unk7F312390(TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk3C * 0.017453294f);
        s_iFoamGlovesAimInitialised = 1;
    }
    TINT iEquipped = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(7), 7);
    TINT iKind = iEquipped == 2 ? 0x25 : 0x24;
    Unk7F18B644(a_rVec, TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk38, iKind, s_fFoamGlovesAimCache);
    Unk7F191768();
    m_iUnk24 = 0;
}

void AWeaponFoamGloves::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk3C == 1) {
        if (m_afUnk60[0] > 0.0f) {
            m_fUnk50 = m_fUnk6C * a_fDeltaTime + m_fUnk50;
            if (m_fUnk50 > 2.5f)
                m_fUnk50 = 2.5f;
        }
        if (m_afUnk60[1] > 0.0f) {
            m_fUnk4C = m_fUnk6C * a_fDeltaTime + m_fUnk4C;
            if (m_fUnk4C > 2.5f)
                m_fUnk4C = 2.5f;
        }
    } else {
        if (m_fUnk4C != 1.0f || m_fUnk50 != 1.0f) {
            m_fUnk50 -= a_fDeltaTime * m_fUnk6C;
            if (m_fUnk50 < 1.0f)
                m_fUnk50 = 1.0f;
            m_fUnk4C -= a_fDeltaTime * m_fUnk6C;
            if (m_fUnk4C < 1.0f)
                m_fUnk4C = 1.0f;
        }
    }
    if (m_iUnk24 != 0) {
        m_fUnk20 += a_fDeltaTime;
        if (m_fUnk20 > 2.0f)
            m_fUnk20 = 2.0f;
        TVector4 vScaled;
        vScaled.Multiply(s_oFoamGloveScale, m_fUnk20);
        TVector4 vResult;
        TVector4 vScaledCopy = vScaled;
        vResult.Multiply(vScaledCopy, m_fUnk4C);
        TVector4 vResultCopy1 = vResult;
        m_pUnk28->m_vUnk20 = vResultCopy1;
        vScaled.Multiply(s_oFoamGloveScale, m_fUnk20);
        TVector4 vScaledCopy2 = vScaled;
        vResult.Multiply(vScaledCopy2, m_fUnk50);
        TVector4 vResultCopy11 = vResult;
        m_pUnk2C->m_vUnk20 = vResultCopy11;
    } else {
        if (m_fUnk20 != 1.0f) {
            m_fUnk20 -= a_fDeltaTime * 3.0f;
            if (m_fUnk20 < 1.0f)
                m_fUnk20 = 1.0f;
            TVector4 vScaled;
            vScaled.Multiply(s_oFoamGloveScale, m_fUnk20);
            TVector4 vResult;
            TVector4 vScaledCopy = vScaled;
        vResult.Multiply(vScaledCopy, m_fUnk4C);
            TVector4 vResultCopy2 = vResult;
        m_pUnk28->m_vUnk20 = vResultCopy2;
            vScaled.Multiply(s_oFoamGloveScale, m_fUnk20);
            TVector4 vScaledCopy2 = vScaled;
        vResult.Multiply(vScaledCopy2, m_fUnk50);
            TVector4 vResultCopy12 = vResult;
        m_pUnk2C->m_vUnk20 = vResultCopy12;
        } else {
            TVector4 vResult;
            vResult.Multiply(s_oFoamGloveScale, m_fUnk4C);
            TVector4 vResultCopy3 = vResult;
        m_pUnk28->m_vUnk20 = vResultCopy3;
            vResult.Multiply(s_oFoamGloveScale, m_fUnk50);
            TVector4 vResultCopy13 = vResult;
        m_pUnk2C->m_vUnk20 = vResultCopy13;
        }
    }
    m_pUnk40->Unk7F1E6BA4(a_fDeltaTime);
    m_pUnk44->Unk7F1E6BA4(a_fDeltaTime);
    Unk7F1914BC(a_fDeltaTime);
    if (m_pUnk48) {
        TUnk7F2346A0 *pHolder = m_pUnk48->m_pUnkC;
        AParticleSystemGeneric *pObj = pHolder->m_pUnk0;
        if (pObj->m_pEmitter->Unk7F233E20() == 0) {
            for (AParticle *pParticle = m_pUnk48->m_oParticleList.Head();
                 pParticle != m_pUnk48->m_oParticleList.End(); pParticle = pParticle->Next())
                pParticle->m_iUnk6C = 0;
            pObj->Unk7F22CF78();
            m_pUnk48 = TNULL;
        } else {
            TINT iOffset = 0;
            for (AParticle *pParticle = m_pUnk48->m_oParticleList.Head();
                 pParticle != m_pUnk48->m_oParticleList.End(); pParticle = pParticle->Next()) {
                pParticle->m_iUnk6C = iOffset + (TUINT32)m_pUnk70;
                iOffset += 0x40;
            }
            m_pUnk48->Unk7F233FCC();
        }
    }
}

void AWeaponFoamGloves::Unk7F190DB8()
{
    TMatrix44 oBase = TMatrix44::IDENTITY;
    ANTWorldEntityAnimated *pEntity = (ANTWorldEntityAnimated *)m_pEntity;
    TMatrix44 oBone;
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelRef());
        oRef.Get()->Unk7F05C214(m_iUnk18, oBone);
    }
    TVector4 vTranslate(0.026f, 0.048f, 0.002f, 1.0f);
    TVector4 vTranslated;
    TMatrix44::TransformVector(vTranslated, oBase, vTranslate);
    oBase.AsBasisVector4(BASISVECTOR_RIGHT) = vTranslated;
    oBase.Rotate(-0.0069f, -0.0151f, -3.1378f);
    TMatrix44 oLocal;
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelRef());
        oRef.Get()->m_pUnk04->GetLocalMatrixImp(oLocal);
    }
    TMatrix44 oResult;
    oResult.Multiply(oLocal, oBone);
    TMatrix44 oCopy = oResult;
    oResult.Multiply(oCopy, oBase);
    oCopy = oResult;
    oResult.Multiply(oCopy, oBase);
    oCopy = oResult;
    m_pUnk2C->Unk7F05BBDC(oCopy);
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelRef());
        oRef.Get()->Unk7F05C214(m_iUnk1C, oBone);
    }
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelRef());
        oRef.Get()->m_pUnk04->GetLocalMatrixImp(oLocal);
    }
    oResult.Multiply(oLocal, oBone);
    oCopy = oResult;
    oResult.Multiply(oCopy, oBase);
    oCopy = oResult;
    oResult.Multiply(oCopy, oBase);
    oCopy = oResult;
    m_pUnk28->Unk7F05BBDC(oCopy);
}

void AWeaponFoamGloves::Unk7F1913E0(TBOOL a_bUnk1, TBOOL a_bUnk2, TFLOAT a_fUnk)
{
    m_iUnk3C = 1;
    if (a_bUnk2)
        Unk7F19144C(0);
    if (a_bUnk1)
        Unk7F19144C(1);
    m_fUnk6C = a_fUnk;
    m_iUnk68 = 1;
}

void AWeaponFoamGloves::Unk7F19144C(TINT a_iIndex)
{
    m_afUnk60[a_iIndex] = 0.33f;
    if (m_apUnk58[a_iIndex]) {
        m_apUnk58[a_iIndex]->Unk7F05C010(1);
        m_apUnk58[a_iIndex]->Unk7F05C5A0(0.0f);
    }
}

void AWeaponFoamGloves::Unk7F1914BC(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated *pEntity = (ANTWorldEntityAnimated *)m_pEntity;
    TMatrix44 oBone;
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelRef());
        oRef.Get()->Unk7F05C25C(m_iUnk54, oBone);
    }
    for (TINT i = 0; i <= 1; i++) {
        TFLOAT fTimer = m_afUnk60[i] - a_fDeltaTime;
        m_afUnk60[i] = fTimer;
        if (!(fTimer > 0.0f)) {
            m_apUnk58[i]->Unk7F05C010(0);
            m_afUnk60[i] = 0.0f;
        } else {
            TFLOAT fValue = 0.33f - fTimer;
            if (fValue > 0.1f)
                m_apUnk58[i]->Unk7F05C5A0(fTimer * 10.0f);
            else if (fValue >= 0.18f)
                m_apUnk58[i]->Unk7F05C5A0(fValue * 6.6666665f);
            else
                m_apUnk58[i]->Unk7F05C5A0(1.0f);
            if (m_iUnk68 == 1 && m_apUnk58[i]) {
                if (i == 1) {
                    TMatrix44 oMatrix = TMatrix44::IDENTITY;
                    Unk7F191A30(&oBone.AsBasisVector4(BASISVECTOR_RIGHT), oMatrix);
                    m_apUnk58[i]->Unk7F05BBDC(oMatrix);
                } else {
                    m_apUnk58[i]->Unk7F05BBDC(oBone);
                }
            }
        }
    }
}

void AWeaponFoamGloves::Unk7F191768()
{
    m_iUnk68 = 0;
    if (m_iUnk3C != 0) {
        m_iUnk3C = 0;
        if (m_iUnk24 != 0) {
            TINT iWeapon = Unk7F18B524(1, 1) == 2 ? 0x27 : 0x26;
            TFLOAT fSpeed = iWeapon == 0x27 ? TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk7C : TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk78;
            void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197234, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
            if (pEffect)
                m_pUnk48 = (static_cast<AParticleSystemGeneric *>(pEffect))->GetEmitter(lbl_80197234);
            TVector4 vPoint;
            {
                TMatrix44 oMatrix;
                m_pUnk2C->Unk7F05C25C(m_iUnk30, oMatrix);
                vPoint = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
                vPoint.w = (static_cast<ANTWorldEntity *>(m_pEntity))->m_vTranslation.y;
            }
            m_pUnk44->Unk7F1E6AEC(vPoint, iWeapon, 0, fSpeed);
            if (m_pUnk48) {
                TUnk7F2346A0 *pHolder = m_pUnk48->m_pUnkC;
                AParticleSystemGeneric *pObj = pHolder->m_pUnk0;
                pObj->m_vPosition = vPoint;
                m_pUnk48->Unk7F233DBC(0x10);
            }
            {
                TMatrix44 oMatrix;
                m_pUnk28->Unk7F05C25C(m_iUnk34, oMatrix);
                vPoint = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
                vPoint.w = (static_cast<ANTWorldEntity *>(m_pEntity))->m_vTranslation.y;
            }
            m_pUnk40->Unk7F1E6AEC(vPoint, iWeapon, 0, fSpeed);
            if (m_pUnk48) {
                TUnk7F2346A0 *pHolder = m_pUnk48->m_pUnkC;
                AParticleSystemGeneric *pObj = pHolder->m_pUnk0;
                pObj->m_vPosition = vPoint;
                m_pUnk48->Unk7F233DBC(0x10);
                if (m_pUnk48) {
                    TINT iOffset = 0;
                    for (AParticle *pParticle = m_pUnk48->m_oParticleList.Head();
                         pParticle != m_pUnk48->m_oParticleList.End(); pParticle = pParticle->Next()) {
                        pParticle->m_iUnk6C = iOffset + (TUINT32)m_pUnk70;
                        iOffset += 0x40;
                    }
                    m_pUnk48->Unk7F233FCC();
                }
            }
            Unk7F18B524(1, 1);
            Unk7F18B8E0(1, 2, 4);
        }
    }
}

void AWeaponFoamGloves::Unk7F191A30(const TVector4 *a_pVec, TMatrix44 &a_rMatrix)
{
    a_rMatrix.Identity();
    TMatrix44 oEntity = static_cast<ANTWorldEntity *>(m_pEntity)->Unk7F083F24();
    TVector4 vScaled;
    const TVector4 *pSrc = a_pVec;
    TVector4 *pDst = &a_rMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    for (TINT i = 0; i < 3; i++) {
        vScaled = oEntity.AsBasisVector4(BASISVECTOR_RIGHT);
        vScaled.Multiply(vScaled.Unk7F299154(*pSrc) * -2.0f);
        TVector4 vSum;
        vSum.y = vScaled.y + pSrc->y;
        vSum.z = vScaled.z + pSrc->z;
        vSum.x = vScaled.x + pSrc->x;
        vSum.w = vScaled.w;
        *pDst = vSum;
        pSrc++;
        pDst++;
    }
    TVector4 vDelta = *pSrc - a_rMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vScaled = oEntity.AsBasisVector4(BASISVECTOR_RIGHT);
    vScaled.Multiply(vScaled.Unk7F299154(vDelta) * -2.0f);
    TVector4 vTranslation;
    vTranslation.y = vDelta.y + vScaled.y + a_rMatrix.AsBasisVector4(BASISVECTOR_FORWARD).y;
    vTranslation.z = vDelta.z + vScaled.z + a_rMatrix.AsBasisVector4(BASISVECTOR_FORWARD).z;
    vTranslation.x = vDelta.x + vScaled.x + a_rMatrix.AsBasisVector4(BASISVECTOR_FORWARD).x;
    vTranslation.w = 1.0f;
    a_rMatrix.GetTranslation() = vTranslation;
}
