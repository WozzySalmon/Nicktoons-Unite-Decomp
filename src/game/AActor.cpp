// Unit 0x7F19D478-0x7F19DE10: AActor, the base of the animated actors that
// plays a sound, listens to an animatable object's model and handles the
// c_r_hand animation breakpoint (include/game/AActor.h).

#include <new>
#include "game/AActor.h"
#include "game/ASoundManager.h"
#include "game/AProjectileVlad.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk7F19D954.h"
#include "toshi/TStringManager.h"

// The string table and the singleton objects are owned by other units.
extern TPString8 g_strUnk80197220 __asm__("lbl_80197220");

TDEFINE_CLASS(AActor, ANTWorldEntityAnimated, 0x10000, 16);

AActor::AActor() : m_iUnk164(-1)
{
}

AActor::~AActor()
{
}

TBOOL AActor::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (TStringManager::String8CompareNoCase(m_strUnk8.m_pBuffer, "harvester_SS") == 0 ||
        TStringManager::String8CompareNoCase(m_strUnk8.m_pBuffer, "harvester_SS_02") == 0) {
        if (a_iUnk1 == 1)
            Unk7F19DCA8(1, 0x104);
        else
            Unk7F19DCA8(0, -1);
    }
    return ANTWorldEntityAnimated::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
}

TBOOL AActor::Unk7F19D670(const TString8 &a_rString, TINT a_iId)
{
    TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_rString);
    void *pFound = TUnk80195678::ms_pSingleton->Unk7F021938(&strName);
    AAnimatableObject *pAnim;
    TRef<AModelInstance> oModel;

    if (pFound == TNULL) {
        pAnim = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F021524(a_rString.m_pBuffer, (TINT)this, 0);
        m_pAnimD0 = pAnim;
        if (pAnim == TNULL)
            return TFALSE;
        oModel = pAnim->GetModelInstance();
    } else {
        pAnim = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F02149C(pFound, (TINT)this, 0);
        m_pAnimD0 = pAnim;
        oModel = pAnim->GetModelInstance();
    }

    m_oListenerD4.Connect(&oModel.Get()->m_oEmitter8, this, ANTWorldEntityAnimated::Unk7F084F6C, 0);
    {
        TRef<AModelInstance> oModel2(m_pAnimD0->GetModelInstance());
        oModel2->Unk7F05D948(ANTWorldEntity::Unk7F083E9C, this);
    }

    m_iUnk04 = a_iId;
    Unk7F08461C(0);
    m_oListener.Connect(&m_pAnimD0->m_oEmitter44, this, Unk7F19D934, 0);
    return TTRUE;
}

TBOOL AActor::Unk7F19D934(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return Unk7F19D954(a_pCaller, a_pOwner, a_pData);
}

TBOOL AActor::Unk7F19D954(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    TUnk7F19D954Data *pData = (TUnk7F19D954Data *)a_pData;
    TINT iCount = pData->GetCount();
    TUnk7F19D954Entry *pEntry = &pData->m_aEntries[0];

    for (TINT i = 0; i < iCount; i++, pEntry++) {
        if (pEntry->m_iType == 2)
            ((AActor *)a_pCaller)->Unk7F19D9CC((AAnimatableObject *)a_pOwner, pEntry->m_pBreakpoint);
    }
    return TTRUE;
}

void AActor::Unk7F19D9CC(AAnimatableObject *a_pObject, AAnimationBreakpointFrame *a_pBreakpoint)
{
    TVector4 vPosition;
    TVector4 vDirection;
    TMatrix44 oMatrix;
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (a_pBreakpoint->GetClass() != pClass ||
        a_pBreakpoint->m_strName.m_pPtr != g_strUnk80197220.m_pPtr)
        return;

    TRef<AModelInstance> oModel;
    oModel = m_pAnimD0->GetModelInstance();
    TString8 strBone("c_r_hand");
    TINT iBone = oModel->Unk7F05C1C0(strBone);

    oModel = m_pAnimD0->GetModelInstance();
    oModel->Unk7F05C25C(iBone, oMatrix);

    vPosition = oMatrix.GetTranslation();
    vDirection.Set(oMatrix.m_f21, oMatrix.m_f22, oMatrix.m_f23, 1.0f);
    vDirection.Normalise();
    vDirection.Multiply(g_pUnk80195B1C->m_pUnk10->m_fUnk8);
    AProjectileVlad *pProjectile = (AProjectileVlad *)
        TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x13, vPosition, vDirection);
    if (pProjectile)
        pProjectile->Unk7F174A54(this);
}

void AActor::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk164 != -1)
        ASoundManager::ms_pSingleton->Unk7F03D92C(m_iUnk164, m_vTranslation.AsVector3(), 0.0f);
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
}

void AActor::Unk7F19DCA8(TINT a_iEnable, TINT a_iSound)
{
    if (a_iEnable == 1) {
        if (m_iUnk164 == -1)
            m_iUnk164 = ASoundManager::ms_pSingleton->Unk7F03CE84(
                a_iSound, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iUnk164 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk164);
        m_iUnk164 = -1;
    }
}
