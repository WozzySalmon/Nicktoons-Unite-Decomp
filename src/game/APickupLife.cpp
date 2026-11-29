// Unit 0x7F1448EC-0x7F14562C (was game/Unk7F1448EC.cpp):
// APickupLife (include/game/APickupLife.h), an extra-life pickup.

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] ..." string after
// "bad_alloc": a header this unit includes has that inline function.
#include "toshi/TRenderName.h"
#include "game/APickupLife.h"
#include "toshi/TStringManager.h"
#include "toshi/TMath.h"
#include "toshi/TPString8.h"
#include "toshi/TModel.h"

TINT Unk7F1AAE10(TINT a_iMin, TINT a_iMax) __asm__("fn_7F1AAE10");
// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strUnk80196E60 __asm__("lbl_80196E60");
// The colour the pickup's constructor passes to APickupSphere. It is
// initialised after the TClass (the definition follows TDEFINE_CLASS).
extern TVector4 g_vUnk8012A970;

TDEFINE_CLASS(APickupLife, APickupSphere, 0x10000, 16);

TVector4 g_vUnk8012A970(0.52f, 0.96f, 0.0f, 1.0f);

APickupLife::APickupLife()
    : APickupSphere(0x82, TString8("LifePickUp"), TString8("LifePickUpGlow"),
                    TString8("[ERROR] %s is to long, needs to be less then %d characters\n"),
                    g_vUnk8012A970, 1.75f, 0.0f, 0.02f,
                    0.5f, 0.0f, 0.0f, 0.0f, 0.0f)
{
    m_fUnk248 = 1.0f;
    m_pUnk240 = TNULL;
    m_pUnk244 = TNULL;
    m_oUnkD0.m_pUnk2C->m_uiUnk14 = (TUINT8)(m_oUnkD0.m_pUnk2C->m_uiUnk14 | 0x10);
    Unk7F149230(0.78f);
    Unk7F149254(0.0f);
    {
        TString8 strName("LifePickUp");
        Unk7F144D98(strName);
    }
    m_uiUnk15C = 0xB;
}

APickupLife::~APickupLife()
{
    if (m_pUnk240 != TNULL) {
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk240);
        m_pUnk240 = TNULL;
    }
}

void APickupLife::Unk7F142384()
{
    APickupSphere::Unk7F142384();
    m_fUnk248 = 1.0f;
    m_pUnk240->Unk7F021188(1);
    m_pUnk240->PlayAnimation(g_strUnk80196E60);
    {
        TRef<AModelInstance> oModel(m_pUnk240->GetModelInstance());
        oModel->Unk7F05C808();
    }
    {
        TRef<AModelInstance> oModel(m_pUnk240->GetModelInstance());
        oModel->m_uiUnk14 = (TUINT8)(oModel->m_uiUnk14 | 0x10);
    }
}

void APickupLife::Unk7F1423E4()
{
    APickupSphere::Unk7F1423E4();
}

void APickupLife::Unk7F142E48(TINT a_iUnk)
{
    APickupSphere::Unk7F142E48(a_iUnk);
    TBOOL bFlag = TFALSE;
    if (m_iUnk130 != 4 && m_iUnk130 != 1)
        bFlag = TTRUE;
    if (bFlag)
        m_pUnk240->Unk7F021188(a_iUnk ^ 1);
}

void APickupLife::Unk7F144D98(const TString8 &a_rName)
{
    void *pFound;
    {
        TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_rName.m_pBuffer, 0);
        pFound = TUnk80195678::ms_pSingleton->Unk7F021938(&strName);
    }
    if (pFound == TNULL)
        m_pUnk240 = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F021524(a_rName.m_pBuffer, 0, 0);
    else
        m_pUnk240 = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F02149C(pFound, 0, 0);

    {
        TRef<AModelInstance> oModel(m_pUnk240->GetModelInstance());
        oModel->Unk7F05C808();
    }
    {
        TRef<AModelInstance> oModel(m_pUnk240->GetModelInstance());
        oModel->m_uiUnk14 = (TUINT8)(oModel->m_uiUnk14 | 0x10);
    }
    Unk7F145064();
    m_pUnk240->Unk7F021188(0);
    m_pUnk240->PlayAnimation(g_strUnk80196E60);
    {
        TRef<AModelInstance> oModel(m_pUnk240->GetModelInstance());
        oModel->m_uiUnk14 = (TUINT8)(oModel->m_uiUnk14 | 0x10);
    }
}

void APickupLife::Unk7F145064()
{
    ANamedAnimationSet *pAnim;
    {
        TRef<ANamedAnimationSet> oSet(m_pUnk240->m_oUnk18.m_pNamedAnimationSet);
        pAnim = oSet.Get();
    }

    m_pUnk244 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oModel(m_pUnk240->GetModelInstance());
        m_pUnk244->Unk7F02322C(&g_strUnk80196E60, oModel->Unk7F05BBAC(), oVec);
    }
    pAnim->Unk7F023B34(m_pUnk244);
}

void APickupLife::Unk7F084118(const TVector4 &a_rcPosition)
{
    APickupSphere::Unk7F084118(a_rcPosition);
    TVector4 vPos(m_vTranslation.x, m_vTranslation.y, m_vTranslation.z, m_vTranslation.w);
    m_pUnk240->Unk7F021188(1);
    {
        TRef<AModelInstance> oModel(m_pUnk240->GetModelInstance());
        oModel->Unk7F05BD54(vPos, TVector4::VEC_POSX);
    }
}

void APickupLife::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 == 0) {
        TINT iFlag = m_ucUnkB8 & 0x10;
        if (iFlag == 0)
            return;
        if (Unk7F1AAE10(0, 2) == 0)
            m_fUnk248 -= a_fDeltaTime * 0.5f;
        else
            m_fUnk248 += a_fDeltaTime * 0.5f;
        TMath::Unk7F28FC74(m_fUnk248, 1.0f, 1.5f);
        (*(AModelInstance **)&m_aUnk180)->m_vUnk20.Set(m_fUnk248, m_fUnk248, m_fUnk248, 1.0f);
        APickupSphere::Unk7F082B5C(a_fDeltaTime);
    }
}

void APickupLife::Unk7F1428AC()
{
    if (m_pUnk240 != TNULL) {
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk240);
        m_pUnk240 = TNULL;
    }
    APickupSphere::Unk7F1428AC();
}

void APickupLife::Unk7F083C50()
{
    if (m_pUnk240 != TNULL) {
        TRef<AModelInstance> oModel(m_pUnk240->GetModelInstance());
        oModel->Unk7F05D8B4();
    }
    APickupSphere::Unk7F083C50();
}

// Inline: the original emits it after the static initialiser.
inline TINT APickupLife::Unk73() { return 1; }
