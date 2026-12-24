// Unit 0x7F134934-0x7F135324: APropPrismMain
// (include/game/APropPrismMain.h).

#include <new>
// No code here uses this, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"
#include "game/APropPrismMain.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195670.h"
#include "game/TUnk7F059C10.h"

extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

TDEFINE_CLASS(APropPrismMain, AWorldPropStatic, 0x10000, 16);

APropPrismMain::APropPrismMain()
    : AWorldPropStatic(TPString8::Create(TUnk80196050::GetTPString8Pool(), "tt_clpriswll")),
      m_pModel110(TNULL), m_pModel114(TNULL), m_fUnk118(0.0f),
      m_oUnk11C(0.13333f, 0.13333f), m_oUnk130(0.13333f, 0.0f), m_iSound144(-1)
{
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("tt_clprisin", 0);
        TString8 *pName = &oName;
        m_pModel110 = pManager->Unk7F05F25C(*pName);
    }
    m_pModel110->Unk7F05C010(0);
    m_pModel110->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel110->Unk7F05CEC8(0, 0);
    m_pModel110->Unk7F05CD80(1);

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("tt_clprisfl", 0);
        TString8 *pName = &oName;
        m_pModel114 = pManager->Unk7F05F25C(*pName);
    }
    m_pModel114->Unk7F05C010(0);
    m_pModel114->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel114->Unk7F05CD80(0);
    m_pModel114->Unk7F05C808();
}

APropPrismMain::~APropPrismMain()
{
    Unk7F1351BC(TFALSE);

    if (m_pModel110) {
        AModelInstance *pModel = m_pModel110.Get();
        m_pModel110 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }

    if (m_pModel114) {
        AModelInstance *pModel = m_pModel114.Get();
        m_pModel114 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void APropPrismMain::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);

    TVector4 vUnk(1.0f, 1.0f, 1.0f, 1.0f);
    Unk7F082B04(vUnk);
    Unk7F0827A0();
    if (m_pUnk20)
        m_pUnk20->m_vUnk20 = vUnk;

    TUnk7F059C10 *pUnk = &m_oUnkD0;
    pUnk->m_pUnk2C->Unk7F05C808();
    pUnk->m_pUnk2C->Unk7F05CEC8(0, 0);
    pUnk->m_pUnk2C->Unk7F05CD80(0);
}

void APropPrismMain::Unk7F084654()
{
    if (m_pModel110) {
        AModelInstance *pModel = m_pModel110;
        TMatrix44 mTransform = Unk7F083F24();
        pModel->Unk7F05BBDC(mTransform);
        m_pModel110->Unk7F05C010(1);
    }
    if (m_pModel114) {
        AModelInstance *pModel = m_pModel114;
        TMatrix44 mTransform = Unk7F083F24();
        pModel->Unk7F05BBDC(mTransform);
        m_pModel114->Unk7F05C010(1);
    }
}

void APropPrismMain::Unk7F082B5C(TFLOAT a_fDelta)
{
    if (!(TVector4::DistanceSq(TUnk80195670::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation) <= 625.0f))
        Unk7F1351BC(TFALSE);
    else
        Unk7F1351BC(TTRUE);

    AWorldPropStatic::Unk7F082B5C(a_fDelta);
    TUnk7F1F6E64 *pUnk130 = &m_oUnk130;
    pUnk130->TUnk7F1F6E64::Unk7F1F6ED4(a_fDelta);

    TUnk7F059C10 *pUnk = &m_oUnkD0;
    pUnk->m_pUnk2C->Unk7F05CFAC(pUnk130->m_fUnk0, 0, pUnk130->m_fUnk4, 0);
    m_fUnk118 += a_fDelta;
    TFLOAT fT = m_fUnk118 * 0.066666f;
        TFLOAT fAngle = g_fTwoPi * fT;
    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.Unk7F2932B8(-fAngle);
    TVector4 *pTranslation = &m_vTranslation;
    mTransform.GetTranslation() = *pTranslation;
    TUnk7F1F6E64 *pUnk11C = &m_oUnk11C;
    pUnk11C->TUnk7F1F6E64::Unk7F1F6ED4(a_fDelta);

    if (m_pModel110) {
        m_pModel110->Unk7F05BBDC(mTransform);
        m_pModel110->Unk7F05CFAC(pUnk11C->m_fUnk0, 0, pUnk11C->m_fUnk4, 0);
    }
    if (m_pModel114)
        m_pModel114->Unk7F05BBDC(mTransform);
}

void APropPrismMain::Unk7F1351BC(TBOOL a_bEnable)
{
    if (a_bEnable == TTRUE) {
        if (m_iSound144 == -1)
            m_iSound144 = ASoundManager::ms_pSingleton->Unk7F03CE84(0x273, *(const TVector3 *)&m_vTranslation, -1.0f);
    } else if (m_iSound144 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound144);
        m_iSound144 = -1;
    }
}

// The original's .rodata has a -1.0f after the functions' constants that no
// function here uses: a function the linker removed left it behind.
static TSTRIPPED TFLOAT APropPrismMain_StrippedConstant() { return -1.0f; }
