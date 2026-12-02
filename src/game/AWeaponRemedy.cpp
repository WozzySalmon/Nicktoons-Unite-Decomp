#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AWeaponRemedy.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F05EF50.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C40.h"
#include "game/AEntityHash.h"
#include "game/TUnk7F1F9CB0.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "toshi/TRandom.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk7F16D5C4.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");
extern const TFLOAT lbl_801984CC __asm__("lbl_801984CC");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

extern TPString8 lbl_80196E58 __asm__("lbl_80196E58");
extern TPString8 lbl_80196E60 __asm__("lbl_80196E60");
extern TPString8 lbl_80196E74 __asm__("lbl_80196E74");
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");
extern TPString8 lbl_801971E0 __asm__("lbl_801971E0");
extern TPString8 lbl_801971E4 __asm__("lbl_801971E4");

extern T2GlobalAllocator lbl_80197624;

TClass *AWeaponRemedy::GetClass() const { return &ms_oClass; }
TObject *AWeaponRemedy::CreateTObject() { return TNULL; }
TObject *AWeaponRemedy::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
void AWeaponRemedy::InitialiseClass() {}
void AWeaponRemedy::DeinitialiseClass() {}

AWeaponRemedy::AWeaponRemedy(TPString8 *a_pString)
    : m_oUnk90(
          TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk130,
          TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk134,
          30.0f)
{
    TVector4 vUnk;
    vUnk.x = 0.812f;
    vUnk.y = 0.996f;
    vUnk.z = 0.004f;
    vUnk.w = 1.0f;

    m_oUnk10.Unk7F1E8EDC(vUnk, TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk114, 0.0f);

    m_pUnk80 = TNULL;
    m_pUnk84 = TNULL;
    m_pUnk88 = TNULL;
    m_pUnk8C = TNULL;

    m_iUnkC0 = 0;
    m_pUnkA8 = TNULL;
    m_pUnkAC = TNULL;
    m_pUnkB0 = TNULL;
    m_pUnkB4 = TNULL;
    m_iUnkB8 = 0;
    m_fUnkC8 = 0.0f;
    m_fUnkC4 = 0.0f;

    TUnk80195678 *pManager = TUnk80195678::ms_pSingleton;
    void *pObj = pManager->Unk7F021938(a_pString);
    if (pObj == TNULL) {
        const TCHAR *szName;
        if (a_pString->m_pPtr == TNULL) {
            szName = TPString8::ms_sEmpty.m_pBuffer;
        }
        else {
            szName = a_pString->m_pPtr->m_oString.m_pBuffer;
        }
        m_pUnkA8 = (AAnimatableObject *)pManager->Unk7F021524(szName, 0, 0);
    }
    else {
        m_pUnkA8 = (AAnimatableObject *)pManager->Unk7F02149C(pObj, 0, 0);
    }

    {
        TRef<AModelInstance> pModel;
        AModelInstance *pM = m_pUnkA8->GetModelInstance();
        if (pM != TNULL) {
            pModel = pM;
        }
        pModel->Unk7F05D0AC();
    }

    TUnk7F05EF50 *pModelManager = lbl_801958A0;
    {
        TString8 oName("fx_glowremedy", 0);
        m_pUnk8C = pModelManager->Unk7F05F25C(oName);
    }

    m_pUnk8C->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pUnk8C->Unk7F05C010(0);
    m_pUnk8C->Unk7F05C808();
    m_pUnk8C->m_uiUnk14 |= 0x10;

    {
        TVector4 vColor;
        vColor.x = 0.0f;
        vColor.y = 0.0f;
        vColor.z = 0.0f;
        vColor.w = 1.0f;
        m_pUnk8C->Unk7F05D2F0(vColor);
    }

    {
        TFLOAT f118 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk118;
        TFLOAT f11C = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk11C;
        TVector4 vScale;
        vScale.x = f118;
        vScale.y = f11C;
        vScale.z = f118;
        vScale.w = 1.0f;
        m_pUnk8C->m_vUnk20 = vScale;
    }

    Unk7F19A1C8(0);
    Unk7F19A214();
    m_pUnkA8->PlayAnimation(lbl_80196E58);
}

AWeaponRemedy::~AWeaponRemedy()
{
    AModelInstance *pOld = m_pUnk8C;
    if (pOld != TNULL) {
        m_pUnk8C = TNULL;
        lbl_801958A0->Unk7F05F410(pOld);
    }

    if (m_pUnkA8 != TNULL) {
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnkA8);
        m_pUnkA8 = TNULL;
    }
}

void AWeaponRemedy::Unk7F1992F4()
{
    if (m_iUnkB8 == 2) {
        m_iUnkB8 = 1;
        m_fUnkC8 = 0.0f;
        m_fUnkCC = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk124;
    }
}

void AWeaponRemedy::Unk7F199328()
{
    m_iUnkB8 = 0;
    Unk7F19A1C8(0);
}

void AWeaponRemedy::Unk7F199354()
{
    if (m_iUnkB8 != 0) {
        m_iUnkB8 = 0;
        Unk7F19A038(0);
    }
}

void AWeaponRemedy::Unk7F18BA14(void *a_pEntity)
{
    TRef<AModelInstance> pModel = ((ANTWorldEntityAnimated *)a_pEntity)->m_pAnimD0->GetModelRef();
    TString8 oName("ch_r_locator", 0);
    m_iUnkBC = pModel->Unk7F05C1C0(oName);
    m_pEntity = a_pEntity;
}

void AWeaponRemedy::Unk7F199490(TINT a_iUnk)
{
    m_iUnkBC = a_iUnk;
}

void AWeaponRemedy::Unk7F199498()
{
    TRef<AModelInstance> pModel = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelRef();
    TString8 oName("ch_r_locator", 0);
    m_iUnkBC = pModel->Unk7F05C1C0(oName);
}

void AWeaponRemedy::Unk7F199594()
{
    m_pUnk8C->Unk7F05D8B4();
}

void AWeaponRemedy::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (m_iUnkC0 != 0) {
        TMatrix44 oMat;
        {
            TRef<AModelInstance> pModel;
            AAnimatableObject *pAnim = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0;
            AModelInstance *pM = pAnim->GetModelInstance();
            if (pM != TNULL) {
                pModel = pM;
            }
            pModel->Unk7F05C25C(m_iUnkBC, oMat);
        }

        oMat.Unk7F293358(lbl_801984C8);
        oMat.Unk7F2932B8(lbl_801984CC);

        {
            TRef<AModelInstance> pModel;
            AAnimatableObject *pAnim = m_pUnkA8;
            AModelInstance *pM = pAnim->GetModelInstance();
            if (pM != TNULL) {
                pModel = pM;
            }
            pModel->Unk7F05BBDC(oMat);
        }

        TVector4 vPos;
        TBOOL bUnk = (m_oUnk10.m_iUnk00 != 0) ? TTRUE : TFALSE;
        if (bUnk) {
            m_oUnk10.Unk7F1E907C(vPos, a_fDeltaTime);
        }

        {
            TUnk7F1E6C70 *pGlow = &m_oUnk90;
            pGlow->Unk7F1E6DA4(a_fDeltaTime);

            TFLOAT f118 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk118;
            TFLOAT f11C = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk11C;
            TFLOAT fScale = (pGlow->m_fUnk8 + 1.0f) * f118;
            TVector4 vScale;
            vScale.x = fScale;
            vScale.y = f11C;
            vScale.z = fScale;
            vScale.w = 1.0f;
            m_pUnk8C->m_vUnk20 = vScale;
        }

        m_pUnk8C->Unk7F05BEC0(vPos);

        switch (m_iUnkB8) {
        case 2:
            if (m_pUnkA8->Unk7F020ECC(lbl_80196E74) == 1 || m_pUnkA8->Unk7F020E64(lbl_80196E74) == TNULL) {
                Unk7F1992F4();
                m_pUnkA8->Unk7F020DF4(lbl_80196E74);
                m_pUnkA8->PlayAnimation(lbl_80196E60);
            }
            break;
        case 1:
        {
            m_fUnkC4 += a_fDeltaTime;
            if (!(m_fUnkC4 < 0.5f)) {
                TUINT32 uCount = 0;
                AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&((ANTWorldEntity *)m_pEntity)->m_vTranslation, &uCount, TNULL, 0, 500, 0, 2.0f);
                TINT iUnk = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(13), 13);
                TUINT32 iIdx = 0;
                while (iIdx < uCount) {
                    ANTWorldEntity *pEnt = pResults[iIdx].m_pEntity;
                    if (pEnt->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
                        APlayerEntity *pPlayer = (APlayerEntity *)pEnt;
                        TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(5, pPlayer);
                        switch (iUnk) {
                        case 0:
                            pPlayer->Unk7F0A0190(-(TINT)((TFLOAT)(double)TUnk8019599C::ms_pSingleton->m_pUnk08->m_iUnk6C * m_fUnkC4));
                            break;
                        case 1:
                            pPlayer->Unk7F0A0190(-(TINT)((TFLOAT)(double)TUnk8019599C::ms_pSingleton->m_pUnk08->m_iUnk70 * m_fUnkC4));
                            break;
                        case 2:
                            pPlayer->Unk7F0A0190(-(TINT)((TFLOAT)(double)TUnk8019599C::ms_pSingleton->m_pUnk08->m_iUnk74 * m_fUnkC4));
                            break;
                        }
                    }
                    iIdx++;
                }
                ((APlayerEntity *)m_pEntity)->Unk7F0A0190(-(TINT)((TFLOAT)(double)TUnk80195C40::ms_pSingleton->Unk7F1965B0(Unk7F18BA04(), 1) * m_fUnkC4));
                m_fUnkC4 = 0.0f;
            }

            m_fUnkC8 -= a_fDeltaTime;
            if (!(m_fUnkC8 > 0.0f)) {
                TRandom *pRand = &ARandom::GetSingleton()->m_oRandom;
                TFLOAT f100 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk100;
                TFLOAT f104 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk104;
                m_fUnkC8 = ((f104 - f100) * ((TFLOAT)(double)(pRand->RandRaw() >> 1U) * (1.0f / 2147483648.0f))) + f100;

                TFLOAT f128 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk128;
                TFLOAT f12C = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk12C;
                TFLOAT fNeg128 = -f128;
                TFLOAT fNeg12C = -f12C;
                TFLOAT fRandX = ((f128 - fNeg128) * ((TFLOAT)(double)(pRand->RandRaw() >> 1U) * (1.0f / 2147483648.0f))) + fNeg128;
                TFLOAT fRandZ = ((f12C - fNeg12C) * ((TFLOAT)(double)(pRand->RandRaw() >> 1U) * (1.0f / 2147483648.0f))) + fNeg12C;

                TVector4 vVec;
                vVec.x = fRandX;
                vVec.y = 0.0f;
                vVec.z = fRandZ;
                vVec.w = 1.0f;
                TMatrix44::TransformVector(vVec, oMat, vVec);

                TVector4 vNegY;
                vNegY = TVector4::VEC_NEGY;

                TFLOAT f10C = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk10C;
                TFLOAT f110 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk110;
                vNegY.Multiply(((f110 - f10C) * ((TFLOAT)(double)(pRand->RandRaw() >> 1U) * (1.0f / 2147483648.0f))) + f10C);

                TFLOAT f108 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk108;
                TFLOAT fNeg108 = -f108;
                vNegY.RotateX(((f108 - fNeg108) * ((TFLOAT)(double)(pRand->RandRaw() >> 1U) * (1.0f / 2147483648.0f))) + fNeg108);
                vNegY.RotateY(lbl_801984D0 * ((TFLOAT)(double)(pRand->RandRaw() >> 1U) * (1.0f / 2147483648.0f)));

                TUnk80195C20::ms_pSingleton->Unk7F16D5C4(1, vVec, vNegY);
            }

            if (m_pUnk88 == TNULL) {
                AParticleSystemGeneric *pEff = static_cast<AParticleSystemGeneric *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801971E4, TVector4::VEC_ZERO, TVector4::VEC_POSY, 1));
                if (pEff != TNULL) {
                    m_pUnk88 = pEff->Unk7F22CE88(lbl_801971E4);
                }
            }
            if (m_pUnk88 != TNULL) {
                AParticleSystemGeneric *pObj = m_pUnk88->m_pUnkC->m_pUnk0;
                pObj->m_vUnk20 = vPos;
                TVector4 vDir;
                vDir.x = -oMat.m_f31;
                vDir.y = -oMat.m_f32;
                vDir.z = -oMat.m_f33;
                vDir.w = oMat.m_f34;
                m_pUnk88->m_pUnkC->m_vUnk90 = vDir;
            }

            m_fUnkCC -= a_fDeltaTime;
            if (!(m_fUnkCC > 0.0f)) {
                m_pUnk84 = static_cast<AParticleSystemGeneric *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801971E0, TVector4::VEC_ZERO, TVector4::VEC_POSY, 1));
                if (m_pUnk84 != TNULL) {
                    TVector4 vP = vPos;
                    vP.y += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk120;
                    m_pUnk84->m_vUnk20 = vP;
                }
            }
        }
        break;
        default:
            break;
        }
    }
}

void AWeaponRemedy::Unk7F19A038(TINT a_iUnk)
{
    m_iUnkC0 = a_iUnk;
    if (a_iUnk == 1) {
        m_pUnkA8->PlayAnimation(lbl_80196E58);
        m_fUnkC4 = -TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk124;
        return;
    }
    Unk7F19A1C8(0);
    if (m_pUnk80 != TNULL) {
        TUnk7F1E8F14 *pUnk10 = &m_oUnk10;
        TBOOL bUnk = (pUnk10->m_iUnk00 != 0) ? TTRUE : TFALSE;
        if (bUnk == TTRUE) {
            pUnk10->Unk7F1E8FDC();
        }
        m_pUnk80->Unk7F22CF78();
        m_pUnk80 = TNULL;
        m_pUnk8C->Unk7F05C010(0);
        if (m_pUnk88 != TNULL) {
            m_pUnk88->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
            m_pUnk88 = TNULL;
        }
        if (m_pUnk84 != TNULL) {
            m_pUnk84->Unk7F22CF48(0, 1);
            m_pUnk84 = TNULL;
        }
    }
}

void AWeaponRemedy::Unk7F19A128()
{
    m_pUnkA8->Unk7F020DF4(lbl_80196E58);
    m_pUnkA8->PlayAnimation(lbl_80196E74);
    m_iUnkB8 = 2;
    m_pUnk80 = static_cast<AParticleSystemGeneric *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1));
    if (m_pUnk80 != TNULL) {
        AParticle *pParticle = m_pUnk80->Unk7F22CE88(lbl_80196F40)->Unk7F233D80();
        if (pParticle != TNULL) {
            m_oUnk10.Unk7F1E8F50(pParticle);
        }
    }
    m_pUnk8C->Unk7F05C010(1);
}

void AWeaponRemedy::Unk7F19A1C8(TINT a_iUnk)
{
    if (a_iUnk == 1 && m_iUnkC0 == 1) {
        m_pUnkA8->Unk7F021188(1);
        return;
    }
    m_pUnkA8->Unk7F021188(0);
}

void AWeaponRemedy::Unk7F19A214()
{
    TRef<ANamedAnimationSet> pSet;
    ANamedAnimationSet *pN = (ANamedAnimationSet *)m_pUnkA8->m_oUnk18.m_pNamedAnimationSet;
    if (pN != TNULL) {
        pSet = pN;
    }

    m_pUnkB4 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oUnk;
    oUnk.Initialise();
    {
        TRef<AModelInstance> pModel;
        AModelInstance *pM = m_pUnkA8->GetModelInstance();
        if (pM != TNULL) {
            pModel = pM;
        }
        m_pUnkB4->Unk7F02322C(&lbl_80196E58, pModel->Unk7F05BBAC(), oUnk);
    }
    pSet->Unk7F023B34(m_pUnkB4);

    m_pUnkB0 = new TUnk7F022F6C(&lbl_80197624);
    {
        TRef<AModelInstance> pModel;
        AModelInstance *pM = m_pUnkA8->GetModelInstance();
        if (pM != TNULL) {
            pModel = pM;
        }
        m_pUnkB0->Unk7F02322C(&lbl_80196E60, pModel->Unk7F05BBAC(), oUnk);
    }
    pSet->Unk7F023B34(m_pUnkB0);

    m_pUnkAC = new TUnk7F022F6C(&lbl_80197624);
    {
        TRef<AModelInstance> pModel;
        AModelInstance *pM = m_pUnkA8->GetModelInstance();
        if (pM != TNULL) {
            pModel = pM;
        }
        m_pUnkAC->Unk7F02322C(&lbl_80196E74, pModel->Unk7F05BBAC(), oUnk);
    }
    pSet->Unk7F023B34(m_pUnkAC);
}

TClass AWeaponRemedy::ms_oClass("AWeaponRemedy", &TObject::ms_oClass, AWeaponRemedy::CreateTObject,
                                 AWeaponRemedy::CreateTObjectInPlace, AWeaponRemedy::InitialiseClass,
                                 AWeaponRemedy::DeinitialiseClass, 0x10000, sizeof(AWeaponRemedy), 1);

TINT AWeaponRemedy::Unk7F18BA04()
{
    return 0xD;
}

TBOOL AWeaponRemedy::Unk7F18B4BC()
{
    return TFALSE;
}
