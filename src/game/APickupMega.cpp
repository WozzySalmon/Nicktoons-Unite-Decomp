// Unit 0x7F14562C-0x7F14644C: APickupMega, the parent of the mega health and
// power pickups. Its seven locator rays are fed by the pooled string name and
// orbit the pickup with a timer.

#include <new>
#include "toshi/TRenderName.h" // its inline SetName puts "[ERROR] ..." in .rodata
#include "toshi/TRef.h"
#include "toshi/TPString8.h"
#include "toshi/TModel.h"
#include "game/APickupMega.h"
#include "game/ATimmyWeapon.h"
#include "game/ANamedAnimationSet.h"
#include "game/AModelInstance.h"
#include "game/AWeaponGhostFist.h"

extern TPString8 g_strIdle __asm__("lbl_80196E60");

TDEFINE_CLASS_NORUNTIME(APickupMega, APickupSphere, 0x10000, 1);

APickupMega::APickupMega(TINT a_iUnk04, const TString8 &a_rStr1, const TString8 &a_rStr2,
                         const TVector4 &a_rVector, TPString8 *a_pStr, const TString8 &a_rStr3,
                         TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
    : APickupSphere(a_iUnk04, a_rStr1, a_rStr2,
                    TString8("", TNULL),
                    a_rVector, a_f1, a_f2, a_f3, 0.75f,
                    lbl_801984D0 * 0.167f, lbl_801984D0 * 0.167f,
                    lbl_801984D0 * 0.1f, lbl_801984D0 * -0.12f)
{
    m_pUnk244 = TNULL;
    m_pUnk240 = TNULL;
    m_fUnk2D4 = 0.0f;

    TUnk80195678 *pStrings = TUnk80195678::ms_pSingleton;
    void *pFound = pStrings->Unk7F021938(a_pStr);
    if (pFound == TNULL) {
        const TCHAR *szName = a_pStr->GetString8().m_pBuffer;
        m_pUnk240 = pStrings->Unk7F021524(szName, 0, 0);
    } else {
        m_pUnk240 = pStrings->Unk7F02149C(pFound, 0, 0);
    }

    {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk240->GetModelInstance();
        oRef->Unk7F05BBDC(TMatrix44::IDENTITY);
    }
    {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk240->GetModelInstance();
        oRef->m_uiUnk14 |= 0x10;
    }
    {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk240->GetModelInstance();
        oRef->Unk7F05C010(1);
    }
    {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk240->GetModelInstance();
        oRef->Unk7F05C808();
    }
    Unk7F145D10();

    for (TINT i = 0; i < 7; i++) {
        TString8 sLocator;
        sLocator.Format("locator_0%d", i + 1);
        TString8 sName(sLocator);
        TINT iBone = m_oUnkD0.m_pUnk2C->Unk7F05C1C0(sName);
        m_aUnk248[i].Unk7F1475A4(a_pStr->GetString8(), &m_oUnkD0,
                                 iBone, 2.0f * (TFLOAT)(i + 1) * (1.0f / 7.0f));
    }
}

void APickupMega::Unk7F082814(TBOOL a_bOn)
{
    if (Unk7F084614()) {
        APickupSphere::Unk7F082814(a_bOn);
        if (a_bOn)
            m_pUnk240->PlayAnimation(g_strIdle);
        else
            m_pUnk240->Unk7F0210AC();
    }
}

APickupMega::~APickupMega()
{
    if (m_pUnk240) {
        {
            m_pUnk240->m_oUnk18.m_pNamedAnimationSet->Unk7F023B6C(m_pUnk244);
        }
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk240);
    }
    delete m_pUnk244;

}

void APickupMega::Unk7F145D10()
{
    ANamedAnimationSet *pFirst = m_pUnk240->m_oUnk18.m_pNamedAnimationSet;
    {
        TRef<ANamedAnimationSet> oRef(pFirst);
    }
    m_pUnk244 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_oVec.w = 1.0f;
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk240->GetModelInstance();
        m_pUnk244->Unk7F02322C(&g_strIdle, oRef->Unk7F05BBAC(), oVec);
    }
    pFirst->Unk7F023B34(m_pUnk244);
}

void APickupMega::Unk7F084118(const TVector4 &a_rcPosition)
{
    APickupSphere::Unk7F084118(a_rcPosition);
    {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk240->GetModelInstance();
        oRef->Unk7F05BEC0(m_vTranslation);
    }
    for (TINT i = 0; i < 7; i++)
        m_aUnk248[i].Unk7F147674();
}

void APickupMega::Unk7F1428AC()
{
    APickupSphere::Unk7F1428AC();
}

void APickupMega::Unk7F142384()
{
    APickupSphere::Unk7F142384();
    m_pUnk240->PlayAnimation(g_strIdle);
    m_pUnk240->Unk7F021188(1);
    for (TINT i = 0; i < 7; i++)
        m_aUnk248[i].Unk7F1476B8();
}

void APickupMega::Unk7F1423E4()
{
    APickupSphere::Unk7F1423E4();
    m_pUnk240->Unk7F0210AC();
    m_pUnk240->Unk7F021188(0);
    for (TINT i = 0; i < 7; i++)
        m_aUnk248[i].Unk7F1476B8();
}

void APickupMega::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 == 0 && ((m_ucUnkB8 & 0x10) != 0 || m_iUnk130 == 2 || m_iUnk130 == 4)) {
        APickupSphere::Unk7F082B5C(a_fDeltaTime);
        {
            TRef<AModelInstance> oRef;
            oRef = m_pUnk240->GetModelInstance();
            oRef->Unk7F05BEC0(m_vTranslation);
        }
        m_pUnk240->Unk7F0206E8(a_fDeltaTime);
        m_fUnk2D4 += a_fDeltaTime;
        if (!(2.0f > m_fUnk2D4))
            m_fUnk2D4 -= 2.0f;
        for (TINT i = 0; i < 7; i++)
            m_aUnk248[i].Unk7F1476DC(m_fUnk2D4);
    }
}

void APickupMega::Unk7F083C50()
{
    APickupSphere::Unk7F083C50();
    if (m_ucUnkB8 & 0x10) {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk240->GetModelInstance();
        oRef->Unk7F05D8B4();
    }
}

void APickupMega::Unk7F142E48(TINT a_iUnk)
{
    APickupSphere::Unk7F142E48(a_iUnk);
    TBOOL bUnk = (m_iUnk130 != 4 && m_iUnk130 != 1);
    if (bUnk) {
        TINT iFlag = a_iUnk ^ 1;
        m_pUnk240->Unk7F021188(iFlag);
        for (TINT i = 0; i < 7; i++)
            m_aUnk248[i].Unk7F1476B8();
        m_pUnk240->Unk7F0210AC();
        if (a_iUnk == 0)
            m_pUnk240->PlayAnimation(g_strIdle);
    }
}
