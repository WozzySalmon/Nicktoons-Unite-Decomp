// Unit 0x7F17BA28-0x7F17DB40 (was game/Unk7F17BA28.cpp): AProjectileDoodleBob
// (include/game/AProjectileDoodleBob.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ANamedAnimationSet.h"
#include "game/AAnimatableObject.h"
#include "game/ATimmyWeapon.h"
#include "game/AProjectileDoodleBob.h"
#include "game/APropSwitchPressure.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk8019599C.h"
#include "game/AEntityHash.h"
#include "game/TUnk7F12AB84.h"
#include "game/TUnk80195670.h"
#include "game/TUnk7F17BA28Hit.h"
#include "game/TUnk7F17BA28Vector.h"
#include "toshi/TMemory.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"

extern TPString8 lbl_80196CC0 __asm__("lbl_80196CC0");
extern TPString8 lbl_80196E88 __asm__("lbl_80196E88");
extern TPString8 lbl_8019709C __asm__("lbl_8019709C");
extern TPString8 lbl_80197144 __asm__("lbl_80197144");

extern T2GlobalAllocator lbl_80197624;

// Free functions in game/Unk7F129738.cpp, which keeps the original's code.

// The vector template's functions (game/Unk7F138780.cpp).

// A proximity test on an entity (game/Unk7F1B6EEC.cpp).

TDEFINE_CLASS(AProjectileDoodleBob, TObject, 0x10000, 16);

AProjectileDoodleBob::AProjectileDoodleBob()
    : AProjectile(0x12)
{
    m_pUnk50 = TNULL;
    m_vUnk60 = TVector4::VEC_ZERO;
    m_vUnk70 = TVector4::VEC_ZERO;
    m_pUnk88 = TNULL;
    m_fUnk80 = 0.0f;
    m_iUnk84 = 0;
    m_vUnk90 = TVector4::VEC_ZERO;
    m_vUnkA0 = TVector4::VEC_ZERO;
    m_fUnkB0 = 0.0f;
    m_aiFlagsB4[0] = 0;

    TUnk80195678 *pTable = TUnk80195678::ms_pSingleton;
    void *pFound = pTable->Unk7F021938(&lbl_80196E88);
    if (!pFound) {
        const TString8 *pString = &TPString8::ms_sEmpty;
        if (lbl_80196E88.m_pPtr)
            pString = &lbl_80196E88.m_pPtr->m_oString;
        m_pAnim40 = (AAnimatableObject *)pTable->Unk7F021524(pString->m_pBuffer, 0, 0);
    } else {
        m_pAnim40 = (AAnimatableObject *)pTable->Unk7F02149C(pFound, 0, 0);
    }
    m_pAnim40->Unk7F021188(0);
    Unk7F17BCF0();
    m_pAnim40->PlayAnimation(lbl_8019709C);
}

AProjectileDoodleBob::~AProjectileDoodleBob()
{
    if (m_pAnim40) {
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pAnim40);
        m_pAnim40 = TNULL;
    }
    if (m_pUnk88) {
        TUnk7F12AB84::ms_pSingleton->Unk7F12AD24(m_pUnk88);
        m_pUnk88 = TNULL;
    }
}

void AProjectileDoodleBob::Unk7F17BCF0()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet(TRef<ANamedAnimationSet>(m_pAnim40->m_oUnk18.m_pNamedAnimationSet));
        pSet = oSet.Get();
    }
    {
        TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
        m_pAnim44 = new TUnk7F022F6C(&lbl_80197624);
        TUnk7F023748 oVec;
        oVec.Initialise();
        oVec.m_iUnk10 = 1;
        m_pAnim44->Unk7F02322C(&lbl_8019709C, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pAnim44);

    {
        TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
        m_pAnim48 = new TUnk7F022F6C(&lbl_80197624);
        TUnk7F023748 oVec;
        oVec.Initialise();
        oVec.m_iUnk10 = 0;
        m_pAnim48->Unk7F02322C(&lbl_80196CC0, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pAnim48);

    {
        TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
        m_pAnim4C = new TUnk7F022F6C(&lbl_80197624);
        TUnk7F023748 oVec;
        oVec.Initialise();
        oVec.m_oVec.w = 0.13f;
        oVec.m_iUnk10 = 0;
        m_pAnim4C->Unk7F02322C(&lbl_80197144, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pAnim4C);
}

void AProjectileDoodleBob::Unk07()
{
    Unk06();
}

void AProjectileDoodleBob::Unk7F17C86C()
{
    TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
    oModel->Unk7F05C010(0);
}

void AProjectileDoodleBob::Unk7F17CC1C(TVector4 &a_rVelocity, const TVector4 &a_rcDirection, TFLOAT a_fUnk1, TFLOAT a_fDeltaTime)
{
    TVector4 v(a_rcDirection.x, 0.0f, a_rcDirection.z, 1.0f);
    v.Normalise();
    v.Multiply(a_fUnk1 * a_fDeltaTime);
    a_rVelocity.Add(v);
}

void AProjectileDoodleBob::Unk7F17CCCC(TVector4 &a_rVelocity, TFLOAT a_fUnk1, TFLOAT a_fDeltaTime)
{
    TFLOAT fAngle = a_fUnk1 + (ARandom::GetSingleton()->m_oRandom.GetFloat() * (0.1f - -0.1f) + -0.1f);
    TMath::Unk7F28FC74(fAngle, 0.0f, fAngle);
    TFLOAT fX = fAngle * ARandom::GetSingleton()->m_oRandom.GetFloat() * a_fDeltaTime;
    TFLOAT fY = fAngle * ARandom::GetSingleton()->m_oRandom.GetFloat() * a_fDeltaTime;
    TFLOAT fZ = fAngle * ARandom::GetSingleton()->m_oRandom.GetFloat() * a_fDeltaTime;
    TVector4 v(fX, fY, fZ, 1.0f);
    a_rVelocity.x += v.x;
    a_rVelocity.y += v.y;
    a_rVelocity.z += v.z;
}

void AProjectileDoodleBob::Unk7F17CF94(TVector4 &a_rVelocity, TFLOAT a_fAcceleration, TFLOAT a_fDeltaTime)
{
    a_rVelocity.y += a_fAcceleration * a_fDeltaTime;
}

void AProjectileDoodleBob::Unk7F17CFA4()
{
    m_pUnk88 = TUnk7F12AB84::ms_pSingleton->Unk7F12ACFC();
    m_pUnk88->m_pOwner = this;
    m_pUnk88->Unk7F12A244(m_vUnk90);
    m_pUnk88->Unk7F129C84();
    TBOOL bFlag = TTRUE;
    if (!(m_aiFlagsB4[0] & 0x20))
        bFlag = TFALSE;
    m_pUnk88->Unk7F12AA50(bFlag);
}

void AProjectileDoodleBob::Unk7F17D00C(TVector4 &a_rVelocity, const TVector4 &a_rcTarget)
{
    TFLOAT fMagnitude = a_rVelocity.Magnitude();
    TVector4 vDiff(a_rcTarget.x - m_vUnk10.x, a_rcTarget.y - m_vUnk10.y, a_rcTarget.z - m_vUnk10.z, a_rcTarget.w);
    TVector4 v(vDiff);
    v.Normalise();
    TVector4 vScaled;
    vScaled.Multiply(v, fMagnitude);
    a_rVelocity = vScaled;
}

TBOOL AProjectileDoodleBob::Unk7F17D104(TVector4 &a_rOut, TFLOAT a_fUnk)
{
    TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
    TUINT32 iCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vUnk10, &iCount, TNULL, 0, 0, 0x1E, a_fUnk);

    T2DynamicVector<ANTWorldEntity *> oVector(&lbl_80197624, 0, 4);
    for (TUINT32 i = 0; i < iCount; i++) {
        ANTWorldEntity *pEntity = pResults[i].m_pEntity;
        if (pEntity->Unk7F084614() == 1) {
            pEntity->Unk7F084640();
            if (pEntity->GetClass()->IsA(&APropSwitchPressure::ms_oClass) &&
                pEntity->Unk7F1B713C(&pEntity->m_vTranslation) &&
                !(m_vUnk20.y - pEntity->m_vTranslation.y <= -0.3f)) {
                ANTWorldEntity *pValue = pEntity;
                oVector.PushBack(pValue);
            }
        }
    }

    ANTWorldEntity *pBest = Unk7F17D584(&oVector);
    oVector.Clear();
    if (pBest) {
        pBest->Unk7F084640();
        if (pBest->GetClass()->IsA(&APropSwitchPressure::ms_oClass)) {
            TVector4 *pUnk = pBest->Unk7F084640();
            TVector4 v(0.0f, -pUnk->y, 0.0f, 1.0f);
            a_rOut = pBest->m_vTranslation + v;
            oVector.Reallocate(0, 4);
            return TTRUE;
        }
    }
    a_rOut = TVector4::VEC_ZERO;
    oVector.Reallocate(0, 4);
    return TFALSE;
}

ANTWorldEntity *AProjectileDoodleBob::Unk7F17D584(T2DynamicVector<ANTWorldEntity *> *a_pVector)
{
    TVector4 vDirection(m_vUnk20);
    vDirection.NormaliseXZ();
    TFLOAT fBestAngle = 3.402823466e38f;
    ANTWorldEntity *pBest = TNULL;
    TVector4 vTo = TVector4::VEC_ZERO;
    T2DynamicVector<ANTWorldEntity *>::Iterator it;
    T2DynamicVector<ANTWorldEntity *>::Iterator end;
    it = a_pVector->Begin();
    for (;;) {
        end = a_pVector->End();
        if (it.Index() == end.Index() && it.Get() == end.Get())
            break;
        ANTWorldEntity *pEntity = it.Value();
        vTo.x = pEntity->m_vTranslation.x - m_vUnk10.x;
        vTo.y = pEntity->m_vTranslation.y - m_vUnk10.y;
        vTo.z = pEntity->m_vTranslation.z - m_vUnk10.z;
        vTo.w = pEntity->m_vTranslation.w;
        vTo.NormaliseXZ();
        TFLOAT fAngle = vDirection.GetAngleBetweenVector(vTo);
        if (!(fAngle >= fBestAngle)) {
            pBest = pEntity;
            fBestAngle = fAngle;
        }
        it.m_iIndex++;
    }
    if (fBestAngle <= TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk38)
        return pBest;
    return TNULL;
}


void AProjectileDoodleBob::Unk7F17D768()
{
    m_aiFlagsB4[0] |= 1;
    TUnk8019599CEntry *pInner = TUnk8019599C::ms_pSingleton->m_pUnk08;
    m_fUnk54 = pInner->m_fUnk28;
    m_pAnim40->PlayAnimation(lbl_80197144);

    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
        oModel->Unk7F05BDBC(oMatrix);
    }
    oMatrix.Identity();

    TVector4 vPosition = m_vUnk90;
    AFreeCamera *pCamera = TUnk80195670::ms_pSingleton->GetUnk4();
    TVector4 vDirection(pCamera->m_vPosition.x - m_vUnk10.x,
                        pCamera->m_vPosition.y - m_vUnk10.y,
                        pCamera->m_vPosition.z - m_vUnk10.z, pCamera->m_vPosition.w);
    vDirection.Normalise();
    vDirection.RotateY(lbl_801984CC);
    oMatrix.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
    {
        TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
        oModel->Unk7F05BBDC(oMatrix);
    }
    m_vUnk20 = TVector4::VEC_ZERO;
    Unk7F16C540();
}

void AProjectileDoodleBob::Unk7F17D9FC()
{
    SetFlagBit(0, 0x10);
}

void AProjectileDoodleBob::Unk7F17DA14(TFLOAT a_fDeltaTime)
{
    TUnk8019599CEntry *pInner = TUnk8019599C::ms_pSingleton->m_pUnk08;
    Unk7F17CF94(m_vUnk20, pInner->m_fUnk2C, a_fDeltaTime);
}

void AProjectileDoodleBob::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk70 = a_rUnk10;
    m_vUnk60 = a_rUnk20;
    m_aiFlagsB4[0] &= ~0x2;
    {
        TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
        oModel->Unk7F05C010(1);
    }
    m_pAnim40->PlayAnimation(lbl_8019709C);
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk84 = 1;
    m_iUnk30 = 1;
    Unk7F16C540();
    Unk7F17D104(m_vUnkA0, TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk3C);
    m_aiFlagsB4[0] &= ~(0x8 | 0x70);
}

void AProjectileDoodleBob::Unk06()
{
    m_aiFlagsB4[0] &= ~0x1;
    m_aiFlagsB4[0] &= ~0x4;
    {
        TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
        oModel->Unk7F05C010(0);
    }
    if (m_pUnk88)
        TUnk7F12AB84::ms_pSingleton->Unk7F12AD24(m_pUnk88);
    m_pUnk88 = TNULL;
    AProjectile::Unk06();
}

void AProjectileDoodleBob::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    TUnk8019599CEntry *pInner = TUnk8019599C::ms_pSingleton->m_pUnk08;
    if (m_aiFlagsB4[0] & 0x1) {
        Unk7F16C540();
        if (m_pUnk88 == TNULL) {
            m_fUnk54 -= a_fDeltaTime;
            if (!(m_fUnk54 > 0.0f)) {
                if (!(m_aiFlagsB4[0] & 0x4)) {
                    Unk7F17CFA4();
                    m_aiFlagsB4[0] |= 0x4;
                }
            }
        }
        if (m_pAnim40->Unk7F020E64(lbl_80197144) == 0 &&
            m_pAnim40->Unk7F020ECC(lbl_80197144) == 1) {
            Unk7F17C86C();
        }
        if (m_pUnk88) {
            if (m_aiFlagsB4[0] & 0x10) {
                m_pUnk88->m_iUnk78 = 1;
                m_aiFlagsB4[0] &= ~0x10;
            }
            if (m_pUnk88->m_iUnk6C == 1) {
                Unk06();
                return;
            }
            m_pUnk88->Unk7F12A0D4();
            m_pUnk88->Unk7F129EBC(a_fDeltaTime);
        }
    } else {
        TVector4 *pVelocity = &m_vUnk20;
        if (m_aiFlagsB4[0] & 0x40) {
            Unk7F17DA14(a_fDeltaTime);
        } else {
            Unk7F17CF94(m_vUnk20, pInner->m_fUnk2C, a_fDeltaTime);
            TVector4 vDirection = m_vUnk60;
            vDirection.RotateY(m_fUnk80);
            Unk7F17CC1C(m_vUnk20, vDirection, pInner->m_fUnk30, a_fDeltaTime);
            Unk7F17CCCC(m_vUnk20, pInner->m_fUnk34, a_fDeltaTime);
            m_fUnkB0 += a_fDeltaTime;
            if (!(m_fUnkB0 > 0.2f)) {
                m_fUnkB0 = 0.0f;
                if (Unk7F17D104(m_vUnkA0, TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk3C))
                    m_aiFlagsB4[0] |= 0x8;
                else
                    m_aiFlagsB4[0] &= ~0x8;
            }
            if ((m_aiFlagsB4[0] & 0x8) && !(m_vUnk20.y <= -TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk98))
                Unk7F17D00C(m_vUnk20, m_vUnkA0);
        }

        TVector4 vDirection = m_vUnk20;
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
            oModel->Unk7F05BDBC(oMatrix);
        }
        TVector4 vStart(m_vUnk10);
        TVector4 vFlat(vDirection.x, 0.0f, vDirection.z, 1.0f);
        if (!(vFlat.y <= 0.0f)) {
            vFlat.Normalise();
            oMatrix.Unk7F2933F8(vFlat, TVector4::VEC_NEGY);
        } else {
            oMatrix.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
        }
        {
            TRef<AModelInstance> oModel(m_pAnim40->GetModelRef());
            oModel->Unk7F05BBDC(oMatrix);
        }

        TFLOAT fDistance = TVector4::Distance(vStart, *pVelocity);
        TUnk7F17BA28HitList oList;
        oList.m_pUnk0 = TNULL;
        TUnk7F0649Hit aHits[256];
        for (TINT i = 0; i < 256; i++) {
            aHits[i].m_iUnk0 = 0;
            aHits[i].m_iUnk4 = -1;
            aHits[i].m_iUnk8 = -1;
            aHits[i].m_fUnkC = -1.0f;
            aHits[i].m_iUnk10 = 0;
        }
        if (TUnk801958E8::ms_pSingleton->Unk7F063540(vStart, vDirection, fDistance, &oList, TNULL, TNULL, 0, 0xC1, 0x27)) {
            TVector4 vScaled;
            vScaled.Multiply(vDirection, fDistance);
            m_vUnk90 = vStart + vScaled;
            TUnk7F17BA28HitNode *pHit = oList.m_pUnk0;
            if (pHit->m_iUnk3C == 0 ||
                !pHit->m_pObj34->GetClass()->IsA(&APropSwitchPressure::ms_oClass)) {
                if (m_aiFlagsB4[0] & 0x40) {
                    m_aiFlagsB4[0] &= ~0x40;
                    Unk7F17D768();
                }
                m_vUnk20.x = -m_vUnk20.x;
                m_vUnk20.y = -m_vUnk20.y;
                m_vUnk20.z = -m_vUnk20.z;
                AProjectile::Unk03(a_fDeltaTime);
                m_vUnk20.x = -m_vUnk20.x;
                m_vUnk20.y = -m_vUnk20.y;
                m_vUnk20.z = -m_vUnk20.z;
                TVector4 vRotated = m_vUnk20;
                vRotated.RotateY(lbl_801984C8);
                m_vUnk20.z = 0.0f;
                m_vUnk20.x = 0.0f;
                Unk7F17CC1C(m_vUnk20, vRotated, pInner->m_fUnk40, a_fDeltaTime);
                m_aiFlagsB4[0] |= 0x40;
                return;
            }
            if (!pHit->m_pObj34->GetClass()->IsA(&ANTCharEntity::ms_oClass))
                Unk06();
        }
    }
}
