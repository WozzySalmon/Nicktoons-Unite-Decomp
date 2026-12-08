// Unit 0x7F183040-0x7F1841C4 (was game/Unk7F183040.cpp):
// AProjectileFreezeRayCharged (include/game/AProjectileFreezeRayCharged.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's strings, floats, vtable and class name.
#include "toshi/TTextureFactory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AProjectileFreezeRayCharged.h"
#include "game/AProjectileFreezeRay.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/AEntityHash.h"
#include "game/TUnk8019599C.h"
#include "game/ANTEntityManager.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195DA0.h"
#include "game/TUnk8008BBF0.h"
#include "game/TUnk801958E8.h"
#include "toshi/TMath.h"
#include "toshi/TQuaternion.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"

// Pooled names filled in by TPString8Initialiser tables, and the debug
// globals the collision query takes.
extern TPString8 lbl_80197068 __asm__("lbl_80197068");
extern TPString8 lbl_80197090 __asm__("lbl_80197090");
extern TPString8 lbl_80196E2C __asm__("lbl_80196E2C");
extern const TFLOAT lbl_8019806C __asm__("lbl_8019806C");
extern TINT lbl_80198068 __asm__("lbl_80198068");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(AProjectileFreezeRayCharged, AProjectile, 0x10000, 16);

AProjectileFreezeRayCharged::AProjectileFreezeRayCharged()
    : AProjectile(0x11),
      m_pUnk48(TNULL),
      m_oUnk4C(1.0f, 0.1f, 30.0f),
      m_iUnk68(0),
      m_oUnk70(lbl_80197090, *(const TINT *)&TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk04, 0.0f),
      m_pUnkD0(TNULL)
{
    for (TINT i = 0; i < 2; i++) {
        m_aSnowflakes[i] = lbl_801958A0->Unk7F05F25C(TString8("fx_snowflake", 0));
        m_aSnowflakes[i]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aSnowflakes[i]->Unk7F05C010(0);
        m_aSnowflakes[i]->Unk7F05C808();
        m_aSnowflakes[i]->m_uiUnk14 |= 0x10;
    }

    m_aSnowflakes[0]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f,
                                           TMath::Max(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkD0,
                                                      TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkD4)));

    m_pUnk64 = static_cast<ACrystalCentre *>(
        ANTEntityManager::ms_pSingleton->Unk7F080774(&ACrystalCentre::ms_oClass));
    m_pUnk64->Unk7F1FA494(TString8("fx_icecrystal03", 0), TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkC4);
}

AProjectileFreezeRayCharged::~AProjectileFreezeRayCharged()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aSnowflakes[i]) {
            AModelInstance *pModel = m_aSnowflakes[i].Get();
            m_aSnowflakes[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

void AProjectileFreezeRayCharged::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
}

void AProjectileFreezeRayCharged::Unk7F183518(TUnk7F183518 *a_pUnk)
{
    m_pUnk48 = a_pUnk;
    m_iUnk68 = 1;
}

void AProjectileFreezeRayCharged::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk68 == 1)
        Unk7F1836C0(a_fDeltaTime);
    else
        Unk7F18355C(a_fDeltaTime);
}

void AProjectileFreezeRayCharged::Unk7F18355C(TFLOAT a_fDeltaTime)
{
    m_pUnk64->Unk7F082B5C(a_fDeltaTime);
    m_oUnk70.Unk7F1E7084(a_fDeltaTime);
    if (m_pUnk64->m_iUnk188 == 0)
        Unk06();
}

void AProjectileFreezeRayCharged::Unk06()
{
    AProjectile::Unk06();
    m_pUnk48 = TNULL;
    m_iUnk68 = 0;
}

void AProjectileFreezeRayCharged::Unk07()
{
    Unk06();
    if (m_pUnk64->m_iUnk188 != 0)
        m_pUnk64->Unk7F1FA680();
    if (m_oUnk70.GetTimeLeft() != -1.0f)
        m_oUnk70.Unk7F1E70D4();
    m_aSnowflakes[0]->Unk7F05C010(0);
    m_aSnowflakes[1]->Unk7F05C010(0);
    if (m_pUnkD0) {
        m_pUnkD0->Unk7F22CF48(0, 1);
        m_pUnkD0 = TNULL;
    }
}

void AProjectileFreezeRayCharged::Unk7F1836C0(TFLOAT a_fDeltaTime)
{
    if (lbl_8019806C == m_fUnk34) {
        m_aSnowflakes[0]->Unk7F05C010(1);
        m_aSnowflakes[1]->Unk7F05C010(1);
        m_pUnkD0 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80197068, m_vUnk10, TVector4::VEC_POSY, TTRUE);
    }

    m_vUnk20.y += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkB0 * a_fDeltaTime;
    TVector4 vStart(m_vUnk10);
    AProjectile::Unk03(a_fDeltaTime);

    if (m_pUnkD0)
        m_pUnkD0->m_vPosition = m_vUnk10;

    m_aSnowflakes[0]->Unk7F05BEC0(m_vUnk10);
    m_aSnowflakes[1]->Unk7F05BEC0(m_vUnk10);

    TFLOAT fSpin = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkAC * a_fDeltaTime;
    m_aSnowflakes[0]->Unk7F05D520(fSpin);
    m_aSnowflakes[1]->Unk7F05D520(-fSpin);
    m_oUnk4C.Unk7F1E6DA4(a_fDeltaTime);

    TFLOAT fHalf = 0.5f;
    TFLOAT fCharge = m_oUnk4C.GetValue() + 1.0f;
    TFLOAT fFirst = (TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkD0 - TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkC8) * fHalf * fCharge +
                    TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkC8;
    m_aSnowflakes[0]->m_vUnk20.Set(fFirst, fFirst, fFirst, 1.0f);
    TFLOAT fSecond = (TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkD4 - TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkCC) * (1.0f - fCharge * fHalf) +
                     TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkCC;
    m_aSnowflakes[1]->m_vUnk20.Set(fSecond, fSecond, fSecond, 1.0f);

    TVector4 vDirection(m_vUnk10);
    vDirection -= vStart;
    TFLOAT fDistance = vDirection.Magnitude();
    vDirection.Multiply(1.0f / fDistance);

    TUnk7F063540Hits oHits;
    oHits.m_iCount = TNULL;
    TUnk7F0649Hit *p = oHits.m_aHits;
    for (TINT i = 256; i != 0; --i, ++p) {
        p->m_iUnk0 = 0;
        p->m_iUnk4 = -1;
        p->m_iUnk8 = -1;
        p->m_fUnkC = -1.0f;
        p->m_iUnk10 = 0;
    }
    TUnk7F063540Hits *pHits = &oHits;

    TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
        vStart, vDirection, fDistance, pHits, m_pUnk48->m_pUnk20, TNULL, 0x28, 0xC1, lbl_80198068);
    if (pHit != TNULL) {
        TUnk7F063540HitsIterator oCur = pHits->Begin();
        if (oCur != pHits->End()) {
            TVector4 vHit = vStart + vDirection * fDistance;
            TVector4 vNormal;
            if ((TUINT)(pHit->m_iUnk3C - 1) <= 1U) {
                ANTWorldEntity *pEntity = Unk7F069704(pHit);
                if (pEntity->Unk7F08470C())
                    TUnk80195DA0::ms_pSingleton->Unk7F1FD598(pEntity);
                vNormal = TVector4::VEC_POSY;
            } else {
                while (oCur != pHits->End() && oCur->m_iUnk0 == 0)
                    ++oCur;
                if (oCur == pHits->End())
                    vNormal = TVector4::VEC_NEGY;
                else
                    vNormal = Unk7F067D3C(&oCur.m_pHits->m_aHits[oCur.m_iIndex]);
            }

            if (!(TVector4::DotProduct3(vNormal, TVector4::VEC_NEGY) < 0.5f)) {
                TUnk8008BBF0 oCallback;
                TUINT32 uiCount = 0;
                AEntityHashResult *aResults = AEntityHash::ms_pSingleton->Unk7F075B94(
                    &vHit, &uiCount, &oCallback, 0, 0x1F4, 0, TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkC0);
                for (TUINT32 i = 0; i < uiCount; ++i) {
                    ANTWorldEntity *pEntity = aResults[i].m_pEntity;
                    if (pEntity->Unk7F08470C())
                        TUnk80195DA0::ms_pSingleton->Unk7F1FD598(pEntity);
                }
                m_pUnk64->Unk7F1FB784(vHit, vNormal);

                TQuaternion oRotation;
                oRotation.Unk7F293890(TMatrix44::IDENTITY);
                TINT iShards = TUnk8019599C::ms_pSingleton->m_pUnk34->m_iUnkB4;
                TFLOAT fTwoPi = lbl_801984D0;
                TFLOAT fStep = fTwoPi / iShards;
                // A [0, 1) range: the folded 0.0f still takes its .rodata entry here.
        oRotation.Unk7F294BB0(TVector4::VEC_POSY, fStep * ARandom::GetSingleton()->m_oRandom.GetFloatRange(0.0f, 1.0f));

                TVector4 vShardStart(vHit);
                vShardStart.y += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkB8;
                for (TINT i = 0; i < iShards; ++i) {
                    oRotation.Unk7F294BB0(TVector4::VEC_POSY, fStep);
                    TVector4 vAxis(0.0f, 0.0f, 1.0f, 1.0f);
                    TQuaternion::RotateVector(vAxis, oRotation, vAxis);
                    TVector4 vShard(vShardStart);
                    vShard += vAxis * TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkBC;
                    vAxis *= TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk78;
                    TUnk7F16D7CC *pShard = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x10, vShard, vAxis);
                    if (pShard)
                        ((AProjectileFreezeRay *)pShard)->Unk7F182934((TUnk7F1820F8Obj *)m_pUnk48, 1);
                }

                TVector4 vUp(TVector4::VEC_NEGY);
                TVector4 vPosition(vHit);
                vPosition.y += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk08;
                TMatrix44 oMatrix;
                oMatrix.SetTranslation(vPosition);
                if (!(TMath::Abs(TVector4::DotProduct3(vUp, TVector4::VEC_NEGY)) <= 0.9f))
                    oMatrix.Unk7F2933F8(vUp, TVector4::VEC_POSZ);
                else
                    oMatrix.Unk7F2933F8(vUp, TVector4::VEC_NEGY);
                m_oUnk70.Unk7F1E6E70(oMatrix);
                ASoundManager::ms_pSingleton->Unk7F03CE84(0x53, vHit.AsVector3(), -1.0f);
            } else {
                TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196E2C, vHit, vNormal, TTRUE);
            }

            m_aSnowflakes[0]->Unk7F05C010(0);
            m_aSnowflakes[1]->Unk7F05C010(0);
            m_iUnk68 = 2;
            if (m_pUnkD0) {
                m_pUnkD0->Unk7F22CF48(0, 1);
                m_pUnkD0 = TNULL;
            }
        }
    }
}

void AProjectileFreezeRayCharged::Unk04()
{
    if (m_iUnk68 == 1) {
        m_aSnowflakes[0]->Unk7F05D8B4();
        m_aSnowflakes[1]->Unk7F05D8B4();
    }
}

// A function the linker removed: its -1.0f is the unit's last float
// constant (0x8008BBEC), after the charge update's.
TFLOAT AProjectileFreezeRayChargedStripped() TSTRIPPED;
TFLOAT AProjectileFreezeRayChargedStripped() { return -1.0f; }
