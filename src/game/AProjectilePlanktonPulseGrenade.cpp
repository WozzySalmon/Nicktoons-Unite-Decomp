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
extern TUnk80195678 *lbl_80195678 __asm__("_t10TSingleton1Z12TUnk7F02132C.ms_pSingleton");
extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");
extern TINT lbl_80198068 __asm__("lbl_80198068");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

TDEFINE_CLASS(AProjectilePlanktonPulseGrenade, AProjectile, 0x10000, 16);

AProjectilePlanktonPulseGrenade::AProjectilePlanktonPulseGrenade()
    : AProjectile(0x1F),
      m_pUnk40(TNULL),
      m_pUnk44(TNULL),
      m_pUnk48(TNULL),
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
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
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
            oRef->Unk7F05BEC0(a_rUnk10);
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
        ((AAnimatableObject *)m_pUnk44)->Unk7F021188(1);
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
    m_pUnk5C = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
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
        ((AAnimatableObject *)m_pUnk44)->Unk7F021188(0);
        lbl_80195678->Unk7F0218E8(m_pUnk44);
        m_pUnk44 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->Unk7F22CF48(0, 1);
        m_pUnk5C = TNULL;
    }
    AProjectile::Unk06();
    m_pUnk40 = TNULL;
    m_pUnk48 = TNULL;
    m_iUnk54 = -1;
    m_iUnk50 = 0;
}

void AProjectilePlanktonPulseGrenade::Unk07()
{
    Unk06();
}

static inline void SetScale(TVector4 &a_rScale, TFLOAT a_fValue)
{
    a_rScale.Set(a_fValue, a_fValue, a_fValue, 1.0f);
}

static inline TBOOL HasParticle(const TUnk7F1E16F0 &a_rShadow)
{
    return a_rShadow.m_pUnk8 != TNULL;
}

void AProjectilePlanktonPulseGrenade::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk50 != 0) {
        m_fUnk58 += a_fDeltaTime;
        if (!(m_fUnk58 <= 1.0f))
            m_fUnk58 = 1.0f;
        if (m_pUnk44)
            SetScale(((AAnimatableObject *)m_pUnk44)->GetModelRef()->m_vUnk20, m_fUnk58);

        TMatrix44 oMatrix;
        m_pUnk48->GetModelRef()->Unk7F05C25C(m_iUnk54, oMatrix);
        m_vUnk10 = oMatrix.GetTranslation();
        Unk7F16C540();
    } else {
        m_fUnk70 += a_fDeltaTime;
        if (m_pUnk44) {
            TFLOAT fScale = Unk7F312390(m_fUnk70 * lbl_801984D0 * 3.0f);
            SetScale(((AAnimatableObject *)m_pUnk44)->GetModelRef()->m_vUnk20, fScale * 0.25f + 1.0f);
        }

        m_vUnk20.y += a_fDeltaTime * 13.0f;
        TVector4 vStart = m_vUnk10;
        TVector4 vDirection = m_vUnk20;
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        if (m_pUnk5C)
            m_pUnk5C->m_vPosition = m_vUnk10;

        TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);
        TINT iMask = -0x294;
        TUnk7F063540Hits oHits;
        oHits.m_iCount = 0;
        TUnk7F0649Hit *pHit = oHits.m_aHits;
        for (TINT i = 0; i < 0x100; i++) {
            pHit->m_iUnk0 = 0;
            pHit->m_iUnk4 = -1;
            pHit->m_iUnk8 = -1;
            pHit->m_fUnkC = -1.0f;
            pHit->m_iUnk10 = 0;
            pHit++;
        }

        TUnk7F063540WaterBombResult *pResult = (TUnk7F063540WaterBombResult *)TUnk801958E8::ms_pSingleton->Unk7F063540(
            vStart, vDirection, fDistance, &oHits, m_pUnk40->m_pUnk20, TNULL, 0, iMask, lbl_80198068);
        if (pResult) {
            TVector4 vSound = vStart + vDirection * fDistance;
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x10A, *(const TVector3 *)&vSound, -1.0f);

            if (pResult->m_pUnk34->IsA(&ANTCharEntity::ms_oClass)) {
                TObject &rObject = *pResult->m_pUnk34;
                ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
                if (rEntity.Unk7F0803B8() == TNULL)
                    rEntity.Unk7F084650(m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL, 0x56, &vSound);
            } else if (pResult->m_pUnk34->IsA(&AShield::ms_oClass)) {
                TObject &rObject = *pResult->m_pUnk34;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                rEntity.Unk7F084650(m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL, 0x56, &vSound);
            }

            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197180, vSound, TVector4::VEC_NEGY, TTRUE);

            TUnk7F063540HitsIterator oIt(0, (TUnk7F063540Hits *)TNULL);
            oIt = oHits.Begin();
            while (oIt != oHits.End()) {
                TUnk7F0649Hit &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
                ANTWorldEntity *pEntity = (ANTWorldEntity *)rHit.m_iUnk10;
                if (pEntity == TNULL || pEntity->IsA(&APropPlatform::ms_oClass)) {
                    TUnk80195D50::ms_pSingleton->Unk7F1E0B30((ANTCharEntity *)m_pUnk40, 0x56, &vSound, 2, 2.0f,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk64,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk68,
                                              g_pUnk80195B1C->m_pUnk10->m_fUnk6C);
                    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197178, vSound, TVector4::VEC_NEGY, TTRUE);
                    break;
                }
                ++oIt;
            }
            Unk06();
            return;
        }
    }

    if (m_pUnk44)
        ((AAnimatableObject *)m_pUnk44)->GetModelRef()->Unk7F05BEC0(m_vUnk10);
    if (HasParticle(m_oUnk60) == TTRUE)
        m_oUnk60.Unk7F1E18F0();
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
    ANamedAnimationSet *pSet = m_pUnk44->GetNamedRef();
    m_pUnk4C = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.m_iUnk10 = 1;
    m_pUnk4C->Unk7F02322C(&lbl_80196E60, ((AAnimatableObject *)m_pUnk44)->GetModelRef()->Unk7F05BBAC(), oVec);
    pSet->Unk7F023B34(m_pUnk4C);
}

void AProjectilePlanktonPulseGrenade::Unk7F177094(TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnk54 = a_iUnk1;
    m_iUnk50 = 1;
    m_pUnk48 = (AAnimatableObject *)a_iUnk2;
    if (a_iUnk2 == 0)
        m_pUnk48 = (AAnimatableObject *)m_pUnk40->m_iUnkD0;
}

TFLOAT AProjectilePlanktonPulseGrenade::StrippedNegOne() { return -1.0f; }



