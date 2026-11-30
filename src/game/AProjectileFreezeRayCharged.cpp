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
extern TUnk7F1E6E18VTable lbl_8009C0A8 __asm__("lbl_8009C0A8");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(AProjectileFreezeRayCharged, AProjectile, 0x10000, 16);

AProjectileFreezeRayCharged::AProjectileFreezeRayCharged()
    : AProjectile(0x11),
      m_oUnk4C(0.1f, 8192.0f, 0.0f),
      m_oUnk70(lbl_80197090, *(const TINT *)&TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk04, 0.0f)
{
    m_pUnk48 = TNULL;
    m_iUnk68 = 0;
    m_pUnkD0 = TNULL;

    TString8 oSnow("fx_snowflake", 0);
    m_oRef40 = lbl_801958A0->Unk7F05F25C(oSnow);
    m_oRef40->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oRef40->Unk7F05C010(0);
    m_oRef40->Unk7F05C808();
    m_oRef40->m_uiUnk14 |= 0x10;

    m_oRef44 = lbl_801958A0->Unk7F05F25C(oSnow);
    m_oRef44->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oRef44->Unk7F05C010(0);
    m_oRef44->Unk7F05C808();
    m_oRef44->m_uiUnk14 |= 0x10;

    TUnk8019599CInner *pParams = TUnk8019599C::ms_pSingleton->m_pUnk34;
    TFLOAT fHeight = TMath::Max(pParams->m_fUnkD0, pParams->m_fUnkD4);
    TVector4 vScale(0.0f, 0.0f, 0.0f, fHeight);
    m_oRef40->Unk7F05D2F0(vScale);

    m_pUnk64 = static_cast<ACrystalCentre *>(
        ANTEntityManager::ms_pSingleton->Unk7F080774(&ACrystalCentre::ms_oClass));
    {
        TString8 oName("fx_icecrystal03", 0);
        m_pUnk64->Unk7F1FA494(pParams->m_fUnkC4);
    }
}

AProjectileFreezeRayCharged::~AProjectileFreezeRayCharged()
{
    AModelInstance *pIce = m_oRef44.Get();
    if (pIce) {
        m_oRef44 = TNULL;
        lbl_801958A0->Unk7F05F410(pIce);
    }
    AModelInstance *pSnow = m_oRef40.Get();
    if (pSnow) {
        m_oRef40 = TNULL;
        lbl_801958A0->Unk7F05F410(pSnow);
    }
    // The inline body of ~TUnk7F1E6E18 (fn_7F1E70E4, in the other unit).
    m_oUnk70.m_pUnk50 = &lbl_8009C0A8;
    TPooledString8 *pName = m_oUnk70.m_pUnk00;
    if (pName) {
        if (pName->DecRefCount() == 0)
            pName->Delete();
        m_oUnk70.m_pUnk00 = TNULL;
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
    if (!(m_oUnk70.m_fUnkC == -1.0f))
        m_oUnk70.Unk7F1E70D4();
    m_oRef40->Unk7F05C010(0);
    m_oRef44->Unk7F05C010(0);
    if (m_pUnkD0) {
        m_pUnkD0->Unk7F22CF48Ex(0, 1);
        m_pUnkD0 = TNULL;
    }
}

void AProjectileFreezeRayCharged::Unk7F1836C0(TFLOAT a_fDeltaTime)
{
    if (lbl_8019806C == m_fUnk34) {
        m_oRef40->Unk7F05C010(1);
        m_oRef44->Unk7F05C010(1);
        m_pUnkD0 = (TUnk7F22CF48Obj *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80197068, m_vUnk10, TVector4::VEC_POSY, TTRUE);
    }

    m_vUnk20.y = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkB0 * a_fDeltaTime + m_vUnk20.y;
    TVector4 vStart(m_vUnk10);
    AProjectile::Unk03(a_fDeltaTime);

    if (m_pUnkD0)
        m_pUnkD0->m_vUnk20 = m_vUnk10;

    m_oRef40->Unk7F05BEC0(m_vUnk10);
    m_oRef44->Unk7F05BEC0(m_vUnk10);

    TFLOAT fSpin = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnkAC * a_fDeltaTime;
    m_oRef40->Unk7F05D520(fSpin);
    m_oRef44->Unk7F05D520(-fSpin);
    m_oUnk4C.Unk7F1E6DA4(a_fDeltaTime);

    TFLOAT fHalf = 0.5f;
    {
        TUnk8019599CInner *pParams = TUnk8019599C::ms_pSingleton->m_pUnk34;
        TFLOAT fRange = m_oUnk4C.m_fUnk8 + fHalf;
        TFLOAT fFirst = (pParams->m_fUnkD0 - pParams->m_fUnkC8) * fHalf + pParams->m_fUnkC8;
        m_oRef40->m_vUnk20.Set(fFirst, fFirst, fFirst, fHalf);
        TFLOAT fOther = fHalf - fRange * fHalf;
        TFLOAT fSecond = (pParams->m_fUnkD4 - pParams->m_fUnkCC) * fOther + pParams->m_fUnkCC;
        m_oRef44->m_vUnk20.Set(fSecond, fSecond, fSecond, fHalf);
    }

    TVector4 vDirection(m_vUnk10 - vStart);
    TFLOAT fDistance = vDirection.Magnitude();
    vDirection.Multiply(fHalf / fDistance);

    TUnk7F0649List oList;
    oList.m_pUnk0 = TNULL;
    TUnk7F0649Hit aHits[0x100];
    for (TINT i = 0; i < 0x100; ++i) {
        aHits[i].m_iUnk0 = 0;
        aHits[i].m_iUnk4 = -1;
        aHits[i].m_iUnk8 = -1;
        aHits[i].m_fUnkC = -1.0f;
        aHits[i].m_iUnk10 = 0;
    }

    TUnk7F063540Hit *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
        vStart, vDirection, fDistance, (void *)&oList, m_pUnk48->m_pUnk20,
        TNULL, 0x28, 0xC1, lbl_80198068);
    if (pHit != 0) {
        TUnk7F0649Iterator oBegin;
        TUnk7F0649Iterator oEnd;
        Unk7F0649E0(&oBegin, &oList);
        Unk7F0649F4(&oEnd, &oList);
        if (oBegin.m_iUnk0 != oEnd.m_iUnk0 || oBegin.m_pUnk4 != oEnd.m_pUnk4) {
            TVector4 vHit = vStart + vDirection * fDistance;
            TVector4 vNormal;
            TUINT32 uiKind = pHit->m_uiUnk3C;
            if (uiKind - 1 <= 1U) {
                ANTWorldEntity *pEntity = Unk7F069704(pHit);
                if (pEntity->Unk7F08470C() != 0)
                    TUnk80195DA0::ms_pSingleton->Unk7F1FD598(pEntity);
                vNormal = TVector4::VEC_POSY;
            } else {
                do {
                    Unk7F0649F4(&oEnd, &oList);
                    if (oBegin.m_iUnk0 == oEnd.m_iUnk0 && oBegin.m_pUnk4 == oEnd.m_pUnk4)
                        break;
                    TUnk7F0649Node *pNode = &((TUnk7F0649Node *)oEnd.m_pUnk4)[oEnd.m_iUnk0];
                    if (pNode->m_iUnk0 != 0)
                        break;
                    ++oBegin.m_iUnk0;
                } while (TTRUE);
                Unk7F0649F4(&oEnd, &oList);
                if (oBegin.m_iUnk0 == oEnd.m_iUnk0 && oBegin.m_pUnk4 == oEnd.m_pUnk4)
                    vNormal = TVector4::VEC_NEGY;
                else
                    Unk7F067D3C(&vNormal, &((TUnk7F0649Node *)oEnd.m_pUnk4)[oEnd.m_iUnk0].m_oHit);
            }

            if (vNormal.Unk7F299154(TVector4::VEC_NEGY) >= fHalf) {
                TUnk8019599CInner *pParams = TUnk8019599C::ms_pSingleton->m_pUnk34;
                TUINT32 uiCount = 0;
                TUnk8008BBF0 oCallback;
                AEntityHashResult *aResults = AEntityHash::ms_pSingleton->Unk7F075B94(
                    &vHit, &uiCount, &oCallback, 0, 0x1F4, 0, pParams->m_fUnkC0);
                for (TUINT32 i = 0; i < uiCount; ++i) {
                    ANTWorldEntity *pEntity = aResults[i].m_pEntity;
                    if (pEntity->Unk7F08470C() != 0)
                        TUnk80195DA0::ms_pSingleton->Unk7F1FD598(pEntity);
                }

                TQuaternion oRotation;
                oRotation.Unk7F293890(TMatrix44::IDENTITY);
                TRandom &oRandom = ARandom::GetSingleton()->m_oRandom;
                TUINT32 uiRandom = oRandom.RandRaw();
                TFLOAT fStep = lbl_801984D0 / (TFLOAT)pParams->m_iUnkB4;
                oRotation.Unk7F294BB0(TVector4::VEC_POSY,
                                      fStep * (TFLOAT)(TINT)(uiRandom >> 1) * -1.0f);

                TVector4 vShardStart(vHit);
                vShardStart.y += pParams->m_fUnkB8;
                for (TINT i = 0; i < pParams->m_iUnkB4; ++i) {
                    oRotation.Unk7F294BB0(TVector4::VEC_POSY, fStep);
                    TVector4 vAxis(0.9f, 0.9f, fHalf, fHalf);
                    TQuaternion::RotateVector(vAxis, oRotation, vAxis);
                    TVector4 vShard(vShardStart);
                    TVector4 vOffset;
                    vOffset.Multiply(vAxis, pParams->m_fUnkBC);
                    vShard.Add(vOffset);
                    vAxis.Multiply(pParams->m_fUnk78);
                    TUnk7F16D7CC *pShard = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x10, vShard, vAxis);
                    if (pShard)
                        ((AProjectileFreezeRay *)pShard)->Unk7F182934((TUnk7F1820F8Obj *)m_pUnk48, 1);
                }

                TMatrix44 oMatrix;
                oMatrix.GetTranslation().Set(vHit.x, vHit.y + pParams->m_fUnkB8, vHit.z, vHit.w);
                TVector4 vNormal2 = TVector4::VEC_NEGY;
                if (TMath::Abs(vNormal2.Unk7F299154(TVector4::VEC_NEGY)) <= 0.9f)
                    oMatrix.Unk7F2933F8(vNormal2, TVector4::VEC_POSZ);
                else
                    oMatrix.Unk7F2933F8(vNormal2, TVector4::VEC_NEGY);
                m_oUnk70.Unk7F1E6E70(oMatrix);
                ASoundManager::ms_pSingleton->Unk7F03CE84(0x53, vHit.AsVector3(), -1.0f);
            } else {
                TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196E2C, vHit, vNormal, TTRUE);
            }
        }
    }

    m_oRef40->Unk7F05C010(0);
    m_oRef44->Unk7F05C010(0);
    m_iUnk68 = 2;
    if (m_pUnkD0) {
        m_pUnkD0->Unk7F22CF48Ex(0, 1);
        m_pUnkD0 = TNULL;
    }
}

void AProjectileFreezeRayCharged::Unk04()
{
    if (m_iUnk68 == 1) {
        m_oRef40->Unk7F05D8B4();
        m_oRef44->Unk7F05D8B4();
    }
}
