// game/Unk7F1E7DC8.cpp (0x7F1E7DC8-0x7F1E8A5C): the plankton boss's
// shockwave (include/game/TUnk7F1E7DC8.h).
#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names between "bad_alloc" and this unit's first float.
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1E7DC8.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/AMotorComponent.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195D14.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

extern const TFLOAT lbl_80198388;

// The animated value every wave's update reads in one place (a static of
// this unit).
static TUnk7F1F6E64 s_oUnk7F1E8978(0.0f, -0.5f);

TUnk7F1E7DC8::TUnk7F1E7DC8()
    : m_fUnk08(0.0f), m_fUnk0C(0.0f), m_fUnk10(0.0f), m_oUnk14(0.25f, 0.0f)
{
}

TUnk7F1E7DC8::~TUnk7F1E7DC8()
{
    Release();
}

void TUnk7F1E7DC8::Unk7F1E7F18(const TVector4 &a_rPosition, void *a_pFilter, ANTCharEntity *a_pEntity)
{
    m_vUnk30 = a_rPosition;
    m_pUnk40 = a_pEntity;
    if (!m_aoRefs[0]) {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_planktonbossshockwave", 0);
        m_aoRefs[0] = pManager->Unk7F05F25C(oName);
    }
    if (!m_aoRefs[1]) {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_planktonbossshockwaveadd", 0);
        m_aoRefs[1] = pManager->Unk7F05F25C(oName);
    }
    if (m_aoRefs[0] && m_aoRefs[1]) {
        m_aoRefs[0]->Unk7F05C010(1);
        m_aoRefs[0]->Unk7F05CBEC();
        m_aoRefs[0]->Unk7F05C5A0(0.0f);
        m_aoRefs[0]->Unk7F05CEC8(0, 0);
        m_aoRefs[0]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 10.0f));
        m_aoRefs[1]->Unk7F05C010(1);
        m_aoRefs[1]->Unk7F05CBEC();
        m_aoRefs[1]->Unk7F05C5A0(0.0f);
        m_aoRefs[1]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        TVector4 vStart = a_rPosition + TVector4::VEC_NEGY;
        TVector4 vFrom(vStart);
        TFLOAT fDistance = 5.0f;
        TVector4 vHit;
        TVector4 vNormal;
        if (TUnk801958E8::ms_pSingleton->Unk7F063950(fDistance, a_pFilter, &vFrom, &vHit, &vNormal) == 1) {
            if (!(__builtin_fabsf(vNormal.Unk7F299154(TVector4::VEC_POSZ)) >= 0.9f)) {
                TMatrix44 mtx(TMatrix44::IDENTITY);
                mtx.Unk7F2933F8(vNormal, TVector4::VEC_POSZ);
                vHit.y += -0.02f;
                mtx.GetTranslation() = vHit;
                TVector4 vNeg = mtx.AsBasisVector4(BASISVECTOR_FORWARD);
                vNeg.Negate3();
                TVector4 vOld = mtx.AsBasisVector4(BASISVECTOR_UP);
                mtx.AsBasisVector4(BASISVECTOR_UP) = vNeg;
                mtx.AsBasisVector4(BASISVECTOR_FORWARD) = vOld;
                m_aoRefs[0]->Unk7F05BBDC(mtx);
                m_aoRefs[1]->Unk7F05BBDC(mtx);
            } else {
                m_aoRefs[0]->Unk7F05C010(0);
                m_aoRefs[1]->Unk7F05C010(0);
            }
        } else {
            m_aoRefs[0]->Unk7F05C010(0);
            m_aoRefs[1]->Unk7F05C010(0);
        }
    }
    m_fUnk10 = 0.1f;
    m_fUnk0C = 5.0f;
    m_fUnk08 = 0.0f;
    m_oUnk14.Set(0.25f, 0.0f);
}

void TUnk7F1E7DC8::Unk7F1E8444(TFLOAT a_fDeltaTime)
{
    if (!IsActive())
        return;
    TFLOAT fTime = m_fUnk08 + a_fDeltaTime;
    TBOOL bUnk = m_fUnk10 == 0.1f;
    m_fUnk0C = a_fDeltaTime * -2.5f + m_fUnk0C;
    m_fUnk08 = fTime;
    if (!(fTime <= 2.0f)) {
        Release();
        return;
    }
    TFLOAT fAlpha;
    if (!(fTime >= 0.5f))
        fAlpha = fTime + fTime;
    else
        fAlpha = 1.0f - (fTime - 0.5f) * 0.6666667f;
    m_aoRefs[0]->Unk7F05C5A0(fAlpha);
    m_aoRefs[1]->Unk7F05C5A0(fAlpha);
    m_fUnk10 = m_fUnk0C * a_fDeltaTime + m_fUnk10;
    m_aoRefs[0]->m_vUnk20.Set(m_fUnk10, m_fUnk10, m_fUnk10, 1.0f);
    m_aoRefs[1]->m_vUnk20.Set(m_fUnk10, m_fUnk10, m_fUnk10, 1.0f);
    TFLOAT fValue = a_fDeltaTime * -0.125f + m_oUnk14.GetUnkC();
    if (!(fValue >= 0.0f))
        fValue = 0.0f;
    m_oUnk14.Set(fValue, 0.0f);
    m_oUnk14.Unk7F1F6ED4(a_fDeltaTime);
    m_aoRefs[0]->Unk7F05CFAC(s_oUnk7F1E8978.m_fUnk0, 0, s_oUnk7F1E8978.m_fUnk4, 0);

    TFLOAT fRadius = m_fUnk10 * 2.4974401f;
    TFLOAT fMin = 0.0f;
    if (!bUnk)
        fMin = TMath::Max(fRadius - g_pUnk80195B1C->m_pUnk10->m_fUnk60, 0.0f);

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
        if (!pPlayer->m_oComponents.m_pMotor->Unk15())
            continue;
        TFLOAT fDist = TVector4::DistanceXZ(pPlayer->m_vTranslation, m_vUnk30);
        if (!(fRadius >= fDist) || !(fMin <= fDist))
            continue;
        AShield *pShield = pPlayer->Unk7F0A5660();
        TObject *pSender = static_cast<TObject *>(m_pUnk40);
        if (pShield->Unk7F1ED4DC()) {
            if (pShield->Unk7F1ED4D4() == 0) {
                TVector4 vShield = pShield->m_vTranslation;
                TVector4 vDir = m_vUnk30;
                vDir.x -= vShield.x;
                vDir.y -= vShield.y;
                vDir.z -= vShield.z;
                vDir.w = 0.0f;
                vDir.Normalise();
                TVector4 vTarget = vShield + vDir * lbl_80198388;
                pShield->Unk7F084650(pSender, 0x57, &vTarget);
            }
        } else if (pPlayer->Unk7F084688() == 0) {
            pPlayer->Unk7F084650(pSender, 0x57, &m_vUnk30);
        }
    }
}

void TUnk7F1E7DC8::Release()
{
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aoRefs[i].Get();
        if (pModel) {
            m_aoRefs[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

TBOOL TUnk7F1E7DC8::IsActive()
{
    TBOOL bResult = TFALSE;
    if (m_aoRefs[0] && m_aoRefs[1])
        bResult = TTRUE;
    return bResult;
}

void Unk7F1E8978(TFLOAT a_fDeltaTime)
{
    s_oUnk7F1E8978.Unk7F1F6ED4(a_fDeltaTime);
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F1E7DC8_StrippedConstant()
{
    return -1.0f;
}
