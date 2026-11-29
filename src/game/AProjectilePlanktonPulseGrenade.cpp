// Unit 0x7F175D88-0x7F1771B4: AProjectilePlanktonPulseGrenade
// (include/game/AProjectilePlanktonPulseGrenade.h).

#include <new>
// TTextureFactory.h supplies the two strings the header leaves in .rodata.
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ANamedAnimationSet.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F021524.h"
#include "game/TUnk7F177094.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195B1C.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/APropPlatform.h"
#include "game/AShield.h"
#include "game/TUnk7F063540.h"
#include "game/AProjectilePlanktonPulseGrenade.h"

extern TPString8 lbl_80196E60 __asm__("lbl_80196E60");
extern TPString8 lbl_80197018 __asm__("lbl_80197018");
extern TPString8 lbl_80197178 __asm__("lbl_80197178");
extern TPString8 lbl_8019717C __asm__("lbl_8019717C");
extern TPString8 lbl_80197180 __asm__("lbl_80197180");
extern TUnk80195678 *lbl_80195678 __asm__("lbl_80195678");
extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");
extern TINT lbl_80198068 __asm__("lbl_80198068");
extern TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

TDEFINE_CLASS(AProjectilePlanktonPulseGrenade, AProjectile, 0x10000, 16);

AProjectilePlanktonPulseGrenade::AProjectilePlanktonPulseGrenade()
    : AProjectile(0x1F),
      m_pUnk40(TNULL),
      m_pUnk44(TNULL),
      m_iUnk48(0),
      m_pUnk4C(TNULL),
      m_iUnk50(0),
      m_iUnk54(-1),
      m_fUnk58(-1.0f),
      m_pUnk5C(TNULL),
      m_oUnk60(this, 0xF48723FF, 3.0f),
      m_fUnk70(0.0f)
{
}

AProjectilePlanktonPulseGrenade::~AProjectilePlanktonPulseGrenade() {}

void AProjectilePlanktonPulseGrenade::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk20 = a_rUnk20;
    m_vUnk10 = a_rUnk10;
    m_iUnk30 = 1;
    Unk7F16C540();
    TUnk80195678 *pTable = lbl_80195678;
    void *pFound = pTable->Unk7F021938(&lbl_80197018);
    if (pFound == TNULL)
        m_pUnk44 = (TUnk7F021524 *)pTable->Unk7F021524("fx_laserpulseeye", 0, 0);
    else
        m_pUnk44 = (TUnk7F021524 *)pTable->Unk7F02149C(pFound, 0, 0);

    if (m_pUnk44) {
        Unk7F176EFC();
        ((AAnimatableObject *)m_pUnk44)->PlayAnimation(lbl_80196E60);
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->Unk7F05C990();
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->m_uiUnk14 |= 0x10;
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->Unk7F05CD80(1);
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->Unk7F05BEC0(a_rUnk20);
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            AModelInstance *pModel = oRef;
            TVector4 *pVec = &pModel->m_vUnk20;
            pVec->x = 0.25f;
            pVec->y = 0.25f;
            pVec->z = 0.25f;
            pVec->w = 1.0f;
        }
        m_pUnk44->Unk7F021188(1);
    }

    m_fUnk58 = 0.25f;
    m_fUnk70 = 0.0f;
    m_oUnk60.Unk7F1E1740();
}

void AProjectilePlanktonPulseGrenade::Unk7F176360(const TVector4 &a_rUnk20)
{
    m_vUnk20 = a_rUnk20;
    m_iUnk50 = 0;
    if (m_pUnk44) {
        TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
        AModelInstance *pModel = oRef;
        TVector4 *pVec = &pModel->m_vUnk20;
        pVec->x = 1.0f;
        pVec->y = 1.0f;
        pVec->z = 1.0f;
        pVec->w = 1.0f;
    }
    m_pUnk5C = (TUnk7F22CF48Obj *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_8019717C, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
}

void AProjectilePlanktonPulseGrenade::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    m_oUnk60.Unk7F1E187C();
    if (m_pUnk44) {
        {
            TRef<ANamedAnimationSet> oSet(m_pUnk44->m_oRef28);
            oSet->Unk7F023B6C(m_pUnk4C);
        }
        if (m_pUnk4C)
            delete m_pUnk4C;
        m_pUnk4C = TNULL;
        m_pUnk44->Unk7F021188(0);
        lbl_80195678->Unk7F0218E8(m_pUnk44);
        m_pUnk44 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->Unk7F22CF48Ex(0, 1);
        m_pUnk5C = TNULL;
    }
    AProjectile::Unk06();
    m_pUnk40 = TNULL;
    m_iUnk48 = 0;
    m_iUnk54 = -1;
    m_iUnk50 = 0;
}

void AProjectilePlanktonPulseGrenade::Unk07()
{
    Unk06();
}

void AProjectilePlanktonPulseGrenade::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk50) {
        m_fUnk58 += a_fDeltaTime;
        if (!(m_fUnk58 <= 1.0f))
            m_fUnk58 = 1.0f;
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            AModelInstance *pModel = oRef;
            TVector4 *pVec = &pModel->m_vUnk20;
            pVec->x = m_fUnk58;
            pVec->y = m_fUnk58;
            pVec->z = m_fUnk58;
            pVec->w = 1.0f;
        }
        {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            TMatrix44 oMatrix;
            oRef->Unk7F05C25C(m_iUnk54, oMatrix);
            m_vUnk10 = oMatrix.GetTranslation();
        }
        Unk7F16C540();
    } else {
        m_fUnk70 += a_fDeltaTime;
        if (m_pUnk44) {
            TFLOAT fScale = Unk7F312390(m_fUnk70 * lbl_801984D0 * 3.0f);
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            TFLOAT fValue = fScale * 0.25f + 1.0f;
            AModelInstance *pModel = oRef;
            TVector4 *pVec = &pModel->m_vUnk20;
            pVec->x = fValue;
            pVec->y = fValue;
            pVec->z = fValue;
            pVec->w = 1.0f;
        }

        m_vUnk20.y += a_fDeltaTime * 13.0f;
        TVector4 vStart(m_vUnk10);
        TVector4 vDirection(m_vUnk20);
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        if (m_pUnk5C) {
            m_pUnk5C->m_vUnk20 = m_vUnk10;
        }

        TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);

        TUnk7F0649List oList;
        TUnk7F0649Hit aHits[256];
        oList.m_pUnk0 = TNULL;
        TUnk7F0649Hit *pHit = aHits;
        for (TINT i = 0; i < 256; ++i) {
            pHit->m_iUnk0 = 0;
            pHit->m_iUnk4 = -1;
            pHit->m_iUnk8 = -1;
            pHit->m_fUnkC = -1.0f;
            pHit->m_iUnk10 = 0;
            ++pHit;
        }

        TINT iUnk8 = -0xB1;
        TINT iUnkC = lbl_80198068;
        TINT iResult = TUnk801958E8::ms_pSingleton->Unk7F063540(
            vStart, vDirection, fDistance, aHits, (TINT)m_pUnk40->m_pUnk20, 0, 0, iUnk8, iUnkC);
        if (iResult) {
            TUnk7F063540WaterBombResult *pResult = (TUnk7F063540WaterBombResult *)iResult;
            TVector4 vOffset;
            vOffset.Multiply(vDirection, fDistance);
            TVector4 vHit = vStart + vOffset;
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x10A, vHit.AsVector3(), -1.0f);

            TObject *pObject = pResult->m_pUnk34;
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<ANTWorldEntity *>(pObject));
            if (pObject->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
                if (pChar->Unk7F0803B8() == TNULL) {
                    TObject *pOwner = m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL;
                    pChar->Unk7F084650(pOwner, 0x56, &vHit);
                }
            } else if (pObject->GetClass()->IsA(&AShield::ms_oClass)) {
                TObject *pOwner = m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL;
                pChar->Unk7F084650(pOwner, 0x56, &vHit);
            }

            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197180, vHit, TVector4::VEC_NEGY, TTRUE);

            TUnk7F0649Iterator oCur;
            TUnk7F0649Iterator oEnd;
            oEnd.m_iUnk0 = 0;
            oEnd.m_pUnk4 = TNULL;
            Unk7F0649E0(&oCur, &oList);
            if (oEnd.m_iUnk0 != oCur.m_iUnk0 || oEnd.m_pUnk4 != oCur.m_pUnk4)
                oEnd = oCur;

            for (;;) {
                Unk7F0649F4(&oCur, &oList);
                if (oEnd.m_iUnk0 == oCur.m_iUnk0 && oEnd.m_pUnk4 == oCur.m_pUnk4)
                    break;

                TUnk7F0649Node *pNode = &oCur.m_pUnk4[oCur.m_iUnk0];
                TObject *pOther = (TObject *)pNode->m_oHit.m_iUnk10;
                if (!pOther || pOther->GetClass()->IsA(&APropPlatform::ms_oClass)) {
                    TUnk80195B1CObject *pParams = g_pUnk80195B1C->m_pUnk10;
                    lbl_80195D50->Unk7F1E0B30((ANTCharEntity *)m_pUnk40, 0x56, &vHit, 2,
                                              2.0f, TNULL, TNULL,
                                              pParams->m_fUnk64, pParams->m_fUnk68, pParams->m_fUnk6C);
                    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197178, vHit, TVector4::VEC_NEGY, TTRUE);
                    break;
                }
                ++oEnd.m_iUnk0;
            }
            Unk06();
            return;
        }

        if (m_pUnk44) {
            TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
            oRef->Unk7F05BEC0(m_vUnk10);
        }
        if (m_oUnk60.m_pUnk8)
            m_oUnk60.Unk7F1E18F0();
    }
}
void AProjectilePlanktonPulseGrenade::Unk04()
{
    if (m_pUnk44) {
        TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
        oRef->Unk7F05D8B4();
    }
}

void AProjectilePlanktonPulseGrenade::Unk7F176EFC()
{
    {
        TRef<ANamedAnimationSet> oOld(m_pUnk44->GetNamedRef());
    }
    TUnk7F022F6C *pAnim = new TUnk7F022F6C(&lbl_80197624);
    m_pUnk4C = pAnim;
    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oRef(((AAnimatableObject *)m_pUnk44)->GetModelRef());
        pAnim->Unk7F02322C(&lbl_80196E60, oRef->Unk7F05BBAC(), oVec);
    }
    ANamedAnimationSet *pSet = m_pUnk44->m_oRef28.Get();
    pSet->Unk7F023B34(pAnim);
}

void AProjectilePlanktonPulseGrenade::Unk7F177094(TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnk54 = a_iUnk1;
    m_iUnk50 = 1;
    m_iUnk48 = a_iUnk2;
    if (a_iUnk2 == 0)
        m_iUnk48 = m_pUnk40->m_iUnkD0;
}



