// Unit 0x7F1E3E68-0x7F1E4F50: TUnk7F1E3E68 (include/game/TUnk7F1E3E68.h), the
// fleabot boss's shockwave ring, and the static animated value it shares.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1E3E68.h"
#include "game/AShield.h"
#include "game/APlayerEntity.h"
#include "game/AMotorComponent.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk8019599C.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_80198388;

static TUnk7F1F6E64 s_oUnk7F1E3E68(0.0f, -0.5f);

TUnk7F1E3E68::TUnk7F1E3E68()
    : m_fUnk10(0.0f)
    , m_fUnk14(0.0f)
    , m_fUnk18(0.0f)
    , m_oUnk1C(0.25f, 0.0f)
{
    m_iUnk30 = 0;
}

TUnk7F1E3E68::~TUnk7F1E3E68()
{
    Unk7F1E4D84();
}

void TUnk7F1E3E68::Unk7F1E3FBC(const TVector4 &a_rPosition, void *a_pFilter, TINT a_iMode, void *a_pOwner)
{
    m_iUnk30 = a_iMode;
    m_vUnk40 = a_rPosition;
    m_pUnk50 = a_pOwner;

    if (!m_aModels[0]) {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_flearobotshockwave", 0);
        m_aModels[0] = pManager->Unk7F05F25C(oName);
    }
    if (!m_aModels[1]) {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_fleabossvolumelight", 0);
        m_aModels[1] = pManager->Unk7F05F25C(oName);
    }
    if (!m_aModels[2]) {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_fleabossshockwave", 0);
        m_aModels[2] = pManager->Unk7F05F25C(oName);
    }
    if (!m_aModels[3]) {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_fleabossshockwaveadd", 0);
        m_aModels[3] = pManager->Unk7F05F25C(oName);
    }

    if (m_aModels[0] && m_aModels[1] && m_aModels[2] && m_aModels[3]) {
        m_aModels[0]->Unk7F05C010(0);
        m_aModels[0]->Unk7F05CBEC();
        m_aModels[0]->Unk7F05C5A0(0.0f);
        m_aModels[0]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        switch (m_iUnk30) {
        case 0:
            m_aModels[1]->Unk7F05C010(1);
            break;
        case 1:
            m_aModels[1]->Unk7F05C010(0);
            break;
        }

        m_aModels[1]->Unk7F05C808();
        m_aModels[1]->Unk7F05C5A0(0.0f);
        m_aModels[1]->Unk7F05CD80(0);
        m_aModels[1]->Unk7F05CEC8(0, 0);
        m_aModels[1]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        m_aModels[2]->Unk7F05C010(1);
        m_aModels[2]->Unk7F05CBEC();
        m_aModels[2]->Unk7F05C5A0(0.0f);
        m_aModels[2]->Unk7F05CEC8(0, 0);
        m_aModels[2]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        m_aModels[3]->Unk7F05C010(1);
        m_aModels[3]->Unk7F05CBEC();
        m_aModels[3]->Unk7F05C5A0(0.0f);
        m_aModels[3]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 10.0f));

        TVector4 vHit;
        TVector4 vNormal;
        TFLOAT fDistance = 5.0f;
        TUnk801958E8 *pCollision = TUnk801958E8::ms_pSingleton;
        TVector4 vStart = a_rPosition + TVector4::VEC_NEGY;
        if (pCollision->Unk7F063950(fDistance, a_pFilter, &vStart, &vHit, &vNormal) == 1) {
            if (!(TMath::Abs(vNormal.Unk7F299154(TVector4::VEC_POSZ)) >= 0.9f)) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.Unk7F2933F8(vNormal, TVector4::VEC_POSZ);

                TVector4 vPosition = vHit;
                vPosition.y += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk08;
                oMatrix.SetTranslation(vPosition);
                vHit.y += -0.02f;
                oMatrix.GetTranslation() = vHit;
                m_aModels[1]->Unk7F05BBDC(oMatrix);

                TVector4 vForward;
                TVector4 vUp;
                oMatrix.GetBasisVector4(BASISVECTOR_FORWARD, vUp);
                vUp.Negate3(vUp);
                oMatrix.GetBasisVector4(BASISVECTOR_UP, vForward);
                oMatrix.SetBasisVector4(BASISVECTOR_UP, vUp);
                oMatrix.SetBasisVector4(BASISVECTOR_FORWARD, vForward);

                m_aModels[0]->Unk7F05BBDC(oMatrix);
                m_aModels[2]->Unk7F05BBDC(oMatrix);
                m_aModels[3]->Unk7F05BBDC(oMatrix);
            } else {
                m_aModels[0]->Unk7F05C010(0);
                m_aModels[1]->Unk7F05C010(0);
                m_aModels[2]->Unk7F05C010(0);
                m_aModels[3]->Unk7F05C010(0);
            }
        } else {
            m_aModels[0]->Unk7F05C010(0);
            m_aModels[1]->Unk7F05C010(0);
            m_aModels[2]->Unk7F05C010(0);
            m_aModels[3]->Unk7F05C010(0);
        }
    }

    m_fUnk10 = 0.0f;
    switch (m_iUnk30) {
    case 0:
        m_fUnk14 = g_pUnk80195B1C->m_pUnk10->m_fUnk54;
        break;
    case 1:
        m_fUnk14 = 3.0f;
        break;
    }
    m_fUnk18 = 0.1f;
    m_oUnk1C.Set(0.25f, 0.0f);
}

void TUnk7F1E3E68::Unk7F1E47F4(TFLOAT a_fDeltaTime)
{
    if (!Unk7F1E4E2C())
        return;

    TBOOL bStart = (m_fUnk18 == 0.1f);
    m_fUnk10 += a_fDeltaTime;
    switch (m_iUnk30) {
    case 0:
        m_fUnk14 += a_fDeltaTime * g_pUnk80195B1C->m_pUnk10->m_fUnk58;
        break;
    case 1:
        m_fUnk14 += a_fDeltaTime * -1.5f;
        break;
    }

    if (!(m_fUnk10 <= 2.0f)) {
        Unk7F1E4D84();
        return;
    }

    TFLOAT fAlpha;
    if (!(m_fUnk10 >= 0.5f))
        fAlpha = m_fUnk10 + m_fUnk10;
    else
        fAlpha = 1.0f - (m_fUnk10 - 0.5f) * 0.6666667f;
    if (m_iUnk30 == 1)
        fAlpha *= 0.25f;

    m_aModels[0]->Unk7F05C5A0(fAlpha);
    m_aModels[1]->Unk7F05C5A0(fAlpha);
    m_aModels[2]->Unk7F05C5A0(fAlpha);
    m_aModels[3]->Unk7F05C5A0(fAlpha);

    m_fUnk18 = m_fUnk14 * a_fDeltaTime + m_fUnk18;
    SetModelUnk20(m_aModels[0], m_fUnk18);
    TVector4 vScale = TVector4::VEC_ZERO;
    vScale.x = vScale.z = m_fUnk18 * 1.65f;
    vScale.y = 1.5f;
    m_aModels[1]->m_vUnk20 = vScale;
    m_aModels[2]->m_vUnk20.Set(m_fUnk18, m_fUnk18, m_fUnk18, 1.0f);
    m_aModels[3]->m_vUnk20.Set(m_fUnk18, m_fUnk18, m_fUnk18, 1.0f);

    if (m_iUnk30 != 1) {
        TFLOAT fValue = m_oUnk1C.GetUnkC() + a_fDeltaTime * -0.125f;
        if (!(fValue >= 0.0f))
            fValue = 0.0f;
        m_oUnk1C.Set(fValue, 0.0f);
        m_oUnk1C.Unk7F1F6ED4(a_fDeltaTime);
        m_aModels[1]->Unk7F05CFAC(m_oUnk1C.m_fUnk0, 0, m_oUnk1C.m_fUnk4, 0);
    }
    m_aModels[2]->Unk7F05CFAC(s_oUnk7F1E3E68.m_fUnk0, 0, s_oUnk7F1E3E68.m_fUnk4, 0);

    TFLOAT fMax = m_fUnk18 * (g_pUnk80195B1C->m_pUnk10->m_fUnk5C * 1.65f);
    TFLOAT fMin;
    if (bStart)
        fMin = 0.0f;
    else
        fMin = TMath::Max(fMax - g_pUnk80195B1C->m_pUnk10->m_fUnk60, 0.0f);

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
        if (!pPlayer->m_oComponents.m_pMotor->Unk15())
            continue;

        TFLOAT fDist = TVector4::DistanceXZ(pPlayer->m_vTranslation, m_vUnk40);
        if (fMax < fDist || fMin > fDist)
            continue;

        AShield *pShield = pPlayer->Unk7F0A5660();
        if (pShield->Unk7F1ED4DC()) {
            if (!pShield->Unk7F1ED4D4()) {
                TVector4 vShield;
                vShield = pShield->m_vTranslation;
                TVector4 vDirection;
                vDirection = m_vUnk40;
                vDirection.x -= vShield.x;
                vDirection.y -= vShield.y;
                vDirection.z -= vShield.z;
                vDirection.w = 0.0f;
                vDirection.Normalise();
                TVector4 vTarget = vShield + vDirection * lbl_80198388;
                pShield->Unk7F084650(static_cast<TObject *>(static_cast<ANTWorldEntity *>(m_pUnk50)), 0x57, &vTarget);
            }
        } else if (!pPlayer->Unk7F0803B8()) {
            pPlayer->Unk7F084650(static_cast<TObject *>(static_cast<ANTWorldEntity *>(m_pUnk50)), 0x57, &m_vUnk40);
        }
    }
}

void TUnk7F1E3E68::Unk7F1E4D84()
{
    for (TINT i = 0; i <= 3; i++) {
        AModelInstance *pModel = m_aModels[i];
        if (pModel) {
            m_aModels[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

TBOOL TUnk7F1E3E68::Unk7F1E4E2C()
{
    return m_aModels[0] && m_aModels[1] && m_aModels[2] && m_aModels[3];
}

void TUnk7F1E3E68::Unk7F1E4E6C(TFLOAT a_fDeltaTime)
{
    s_oUnk7F1E3E68.Unk7F1F6ED4(a_fDeltaTime);
}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT Unk7F1E3E68_StrippedMinusOne() { return -1.0f; }
