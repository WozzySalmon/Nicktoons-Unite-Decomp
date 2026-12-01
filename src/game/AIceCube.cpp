// Unit 0x7F1FBA84-0x7F1FD52C (was game/Unk7F1FBA84.cpp): the crystal
// pools and AIceCube (include/game/AIceCube.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AIceCube.h"
#include "game/ANTCharEntity.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACrystalFire.h"
#include "game/ACrystalFireCrack.h"
#include "game/ACrystalIce.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk8019599C.h"
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk7F1FBFBC.h"
#include "game/AProjectileDebris.h"
#include "game/Unk7F1AA84C.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

extern TPString8 lbl_80196ED0 __asm__("lbl_80196ED0");
extern TPString8 lbl_8019700C __asm__("lbl_8019700C");
extern TPString8 lbl_80197094 __asm__("lbl_80197094");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TINT Unk7F0776EC(TINT a_iUnk) __asm__("fn_7F0776EC");
TINT Unk7F077714(TINT a_iUnk) __asm__("fn_7F077714");

TUnk7F1FBFBC *TUnk7F1FBFBC::ms_pSingleton = TNULL;

TUnk7F1FBFBC::TUnk7F1FBFBC()
{
    ms_pSingleton = this;
    m_pUnk284 = TNULL;

    for (TINT i = 0; i < 0x60; i++) {
        ACrystalIce *pIce = static_cast<ACrystalIce *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&ACrystalIce::ms_oClass));
        m_apUnk04[i] = pIce;
        TString8 oName("fx_icecrystal03");
        pIce->Unk7F1FA050();
    }

    for (ACrystalFire **p = m_apUnk184; p != m_apUnk184 + 0x20; p++) {
        ACrystalFire *pFire = static_cast<ACrystalFire *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&ACrystalFire::ms_oClass));
        *p = pFire;
        TString8 oName("fx_cleftguyfire");
        pFire->Unk7F1FA050();
    }

    for (ACrystalFireCrack **p = m_apUnk204; p != m_apUnk204 + 0x20; p++) {
        ACrystalFireCrack *pCrack = static_cast<ACrystalFireCrack *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&ACrystalFireCrack::ms_oClass));
        *p = pCrack;
        TString8 oName("fx_cleftguycrack");
        pCrack->Unk7F1FA050();
    }
}

TUnk7F1FBFBC::~TUnk7F1FBFBC()
{
    ms_pSingleton = TNULL;
}

void TUnk7F1FBFBC::Unk7F1FBC1C(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2)
{
    ACrystalIce *pIce = Unk7F1FBEB4();
    if (pIce)
        pIce->Unk7F1FB784(a_rUnk1, a_rUnk2);
}

void TUnk7F1FBFBC::Unk7F1FBC74(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3)
{
    ACrystalFire *pFire = Unk7F1FBF64();
    if (!pFire)
        return;

    if (!m_pUnk284) {
        void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80196ED0, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pEffect)
            m_pUnk284 = static_cast<AParticleSystemGeneric *>(pEffect)->Unk7F22CE88(lbl_80196ED0);
    }

    if (m_pUnk284) {
        AParticle *pParticle = m_pUnk284->Unk7F233D80();
        if (pParticle)
            pFire->Unk7F1FAB30(a_rUnk1, a_rUnk2, a_rUnk3, pParticle);
    }
}

void TUnk7F1FBFBC::Unk7F1FBD28(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3)
{
    ACrystalFireCrack *pCrack = Unk7F1FBF90();
    if (pCrack)
        pCrack->Unk7F1FB274(a_rUnk1, a_rUnk2, a_rUnk3);
}

void TUnk7F1FBFBC::Unk7F1FBD74(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 0x60; i++)
        m_apUnk04[i]->Unk7F082B5C(a_fDeltaTime);
    for (TINT i = 0; i < 0x20; i++)
        m_apUnk204[i]->Unk7F082B5C(a_fDeltaTime);

    if (m_pUnk284) {
        for (TINT i = 0; i < 0x20; i++)
            m_apUnk184[i]->Unk7F082B5C(a_fDeltaTime);

        TBOOL bActive = m_apUnk184[0]->m_iUnk188 != 0;
        TINT i = 1;
        while (!bActive && i <= 0x1F) {
            bActive = m_apUnk184[i]->m_iUnk188 != 0;
            i++;
        }

        if (!bActive && m_pUnk284) {
            m_pUnk284->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_pUnk284 = TNULL;
        }
    }
}

ACrystalIce *TUnk7F1FBFBC::Unk7F1FBEB4()
{
    TINT iFree = 0;
    for (TINT i = 0; i < 0x60; i++) {
        if (!m_apUnk04[i]->m_iUnk188)
            iFree++;
    }
    if (!iFree)
        return TNULL;

    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TINT iIndex = pRandom->GetInt(iFree);
    TINT iFreeIndex = 0;
    for (TINT i = 0; i < 0x60; i++) {
        if (!m_apUnk04[i]->m_iUnk188) {
            if (iIndex == iFreeIndex)
                return m_apUnk04[i];
            iFreeIndex++;
        }
    }
    return TNULL;
}

ACrystalFire *TUnk7F1FBFBC::Unk7F1FBF64()
{
    for (TINT i = 0; i < 0x20; i++) {
        if (!m_apUnk184[i]->m_iUnk188)
            return m_apUnk184[i];
    }
    return TNULL;
}

ACrystalFireCrack *TUnk7F1FBFBC::Unk7F1FBF90()
{
    for (TINT i = 0; i < 0x20; i++) {
        if (!m_apUnk204[i]->m_iUnk188)
            return m_apUnk204[i];
    }
    return TNULL;
}

TDEFINE_CLASS(AIceCube, ANTWorldEntityStaticMesh, 0x10000, 16);

AIceCube::AIceCube()
    : ANTWorldEntityStaticMesh(lbl_8019700C), m_oUnk100(0.0f), m_oUnk144(1.0f), m_oUnk188(0.0f), m_oUnk1CC(1.0f)
{
    m_pUnk210 = TNULL;
    m_vUnk220.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_fUnk234 = 0.0f;
    m_iUnk230 = -1;
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), 0);

    m_oUnk100.Unk7F1E4F90(4.0f, 1.0f);
    m_oUnk100.Unk7F1E4F90(-2.5f, 0.8f);
    m_oUnk100.Unk7F1E4F90(2.5f, 1.0f);
    m_oUnk144.Unk7F1E4F90(-0.01f, 0.98f);
    m_oUnk144.Unk7F1E4F90(-0.2f, 0.0f);
    m_oUnk188.Unk7F1E4F90(0.2f, 0.4f);
    m_oUnk188.Unk7F1E4F90(0.05f, 1.0f);
    m_oUnk1CC.Unk7F1E4F90(-0.2f, 0.0f);

    TUnk7F059C10 *pMesh = &m_oUnkD0;
    pMesh->m_pUnk2C->Unk7F05C808();
    pMesh->m_pUnk2C->Unk7F05CD80(1);
    TVector4 oVec(0.0f, 0.0f, 0.5f, 1.0f);
    pMesh->m_pUnk2C->Unk7F05D2F0(oVec);
    oVec.Set(1.0f, 1.0f, 1.0f, 1.0f);
    Unk7F082B04(oVec);
    Unk7F083FF4(TMatrix44::IDENTITY);
    Unk7F08461C(0);

    TString8 oName("fx_waterpool");
    m_pUnk238 = lbl_801958A0->Unk7F05F25C(oName);
    m_pUnk238->Unk7F05C010(0);
    m_pUnk238->m_vUnk20.Set(0.1f, 0.1f, 0.1f, 1.0f);
    m_pUnk238->Unk7F05C808();
}

AIceCube::~AIceCube()
{
    delete m_pUnk20;
    if (m_pUnk238) {
        AModelInstance *pModel = m_pUnk238;
        m_pUnk238 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void AIceCube::Unk7F082B04(const TVector4 &a_rcColour)
{
    ANTWorldEntityStaticMesh::Unk7F082B04(a_rcColour);
    m_pUnk20->m_vUnk20 = a_rcColour;
    TVector4 oVec = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oVec;
    Unk7F0827A0();
}

void AIceCube::Unk7F1FC59C(ANTWorldEntity *a_pEntity)
{
    m_pUnk210 = a_pEntity;
    m_iUnk230 = 0;

    {
        TVector4 oPosition(a_pEntity->m_vTranslation);
        a_pEntity->Unk7F084650(static_cast<TObject *>(this), 0x11, &oPosition);
        TMatrix44 oTransform = a_pEntity->Unk7F083F24();
        Unk7F083FF4(oTransform);
    }

    m_pUnk20->m_iUnk38 = a_pEntity->Unk7F08469C() ? 0x80 : -1;
    {
        a_pEntity->Unk7F083758(m_vUnk220);
        m_oUnkD0.m_vUnk10 = m_vUnk220 * 0.001f;
        m_oUnkD0.m_vUnk10 = a_pEntity->Unk7F0847A8();

        TVector4 oColour = m_vUnk220;
        oColour.w = 1.0f;
        oColour.Multiply(0.5f);
        Unk7F082B04(oColour);
        m_vUnk240 = oColour;
    }

    Unk7F1FC928();
    Unk7F08461C(1);
    Unk7F0823C4(TTRUE);
    m_oUnk100.Unk7F1E5038();
    m_oUnk144.Unk7F1E5038();
    m_oUnk188.Unk7F1E5038();
    m_oUnk1CC.Unk7F1E5038();

    {
        TMatrix44 oTransform = m_pUnk210->Unk7F083F24();
        m_pUnk238->Unk7F05BBDC(oTransform);
    }
    m_pUnk238->m_vUnk20.Set(0.1f, 0.1f, 0.1f, 1.0f);
    m_pUnk238->Unk7F05C5A0(1.0f);
    m_pUnk238->Unk7F05C010(m_pUnk210->Unk7F08471C() ? 1 : 0);

    {
        TVector4 oPosition = a_pEntity->Unk7F0847A8();
        TUnk7F21D4E8 *pParticles = TUnk7F21D4E8::ms_pSingleton;
        pParticles->Unk7F21D4E8(lbl_80197094, oPosition, TVector4::VEC_NEGY, TTRUE);
    }
}

void AIceCube::Unk7F1FC89C()
{
    Unk7F1FC928();
    m_oUnk100.Unk7F1E5038();
    m_oUnk144.Unk7F1E5038();
    m_oUnk188.Unk7F1E5038();
    m_oUnk1CC.Unk7F1E5038();
    TUnk7F21D4E8 *pParticles = TUnk7F21D4E8::ms_pSingleton;
    TVector4 oPosition = m_pUnk210->Unk7F0847A8();
    pParticles->Unk7F21D4E8(lbl_80197094, oPosition, TVector4::VEC_NEGY, TTRUE);
}

void AIceCube::Unk7F1FC928()
{
    if (m_pUnk210->Unk7F08469C())
        return;

    TFLOAT fRadius = m_pUnk210->Unk7F084640()->x >= m_pUnk210->Unk7F084640()->z
                        ? m_pUnk210->Unk7F084640()->x
                        : m_pUnk210->Unk7F084640()->z;
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vTranslation, &uiCount, TNULL, 0, 0x1F4, 0, fRadius);

    AEntityHashResult *pFound = apFound;
    for (TUINT32 i = 0; i < uiCount; i++, pFound++) {
        ANTWorldEntity *pEntity = pFound->m_pEntity;
        if (pEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass)
            && (pEntity->Unk7F0846AC() || pEntity->Unk7F0846BC())) {
            TVector4 oPosition(pEntity->m_vTranslation);
            if (!(oPosition.w < -m_vUnk240.y))
                oPosition.w -= m_vUnk240.y;
            pEntity->Unk7F084118(oPosition);
        }
    }
}

void AIceCube::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk230 == -1)
        return;

    switch (m_iUnk230) {
    case 0: {
        TUnk7F1E4F50 *pUnk = &m_oUnk100;
        pUnk->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fGrow = pUnk->m_fUnk38;
        TMath::Unk7F28FC74(fGrow, 0.001f, 1.0f);
        m_oUnkD0.m_vUnk10 = m_vUnk220 * fGrow;
        m_oUnkD0.m_fUnk28 = 1.0f;
        if (!(fGrow < 1.0f) && pUnk->m_uiUnk3C > 1) {
            m_iUnk230 = 1;
            m_fUnk234 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk14;
        }
        break;
    }
    case 1: {
        TUnk7F1E4F50 *pUnk = &m_oUnk100;
        m_fUnk234 -= a_fDeltaTime;
        if (!(m_fUnk234 > 0.0f)) {
            pUnk->m_fUnk34 = 1.0f;
            pUnk->Unk7F1E5010();
            pUnk->Unk7F1E4F90(0.1f, 1.0f);
            pUnk->Unk7F1E4F90(-0.05f, 0.7f);
            pUnk->Unk7F1E4F90(-0.07f, 0.5f);
            pUnk->Unk7F1E4F90(-0.11f, 0.1f);
            m_iUnk230 = 2;
        }
        break;
    }
    case 2: {
        TUnk7F1E4F50 *pUnk100 = &m_oUnk100;
        TUnk7F1E4F50 *pUnk188 = &m_oUnk188;
        pUnk100->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fGrow = pUnk100->m_fUnk38;
        TMath::Unk7F28FC74(fGrow, 0.001f, 1.0f);
        // The original keeps this scaled temporary although the colour below
        // is rebuilt from m_vUnk220 with only y scaled.
        TVector4 oScaled = m_vUnk220 * fGrow;
        TVector4 oColour = m_vUnk220;
        oColour.y *= fGrow;
        oColour.w = 1.0f;
        m_oUnkD0.m_vUnk10 = oColour;
        Unk7F082B04(oColour);

        oColour = m_vUnk240;
        oColour.y *= fGrow;
        oColour.w = 1.0f;
        Unk7F082B04(oColour);

        pUnk188->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fFade = pUnk188->m_fUnk38;
        TMath::Unk7F28FC74(fFade, 0.001f, 1.0f);
        m_pUnk238->m_vUnk20 = m_vUnk220 * fFade;
        if (fFade > 0.7f) {
            m_oUnk144.Unk7F1E504C(a_fDeltaTime);
            m_oUnkD0.m_fUnk28 = m_oUnk144.m_fUnk38;
        }
        if (fGrow > 0.3f) {
            m_oUnk1CC.Unk7F1E504C(a_fDeltaTime);
            TFLOAT fAlpha = m_oUnk1CC.m_fUnk38;
            m_pUnk238->Unk7F05C5A0(fAlpha);
            if (m_pUnk210)
                Unk7F1FCF00();
            if (!(fAlpha > 0.0f)) {
                Unk7F1FCF6C();
                return;
            }
        }
        break;
    }
    }

    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
}

void AIceCube::Unk7F1FCF00()
{
    if (m_pUnk210) {
        m_pUnk210->Unk7F084714(0);
        Unk7F0823C4(TFALSE);
        m_pUnk210 = TNULL;
        m_pUnk20->m_iUnk38 = 0;
    }
}

void AIceCube::Unk7F1FCF6C()
{
    TUnk7F1E4F50 *pUnk = &m_oUnk100;
    Unk7F1FCF00();
    Unk7F08461C(0);
    m_iUnk230 = -1;
    pUnk->m_fUnk34 = 0.0f;
    pUnk->Unk7F1E5010();
    pUnk->Unk7F1E4F90(4.0f, 1.0f);
    pUnk->Unk7F1E4F90(-2.5f, 0.8f);
    pUnk->Unk7F1E4F90(2.5f, 1.0f);
    m_pUnk238->Unk7F05C010(0);
}

void AIceCube::Unk7F1FD024()
{
    Unk7F1FD130();
    m_pUnk210->Unk7F084718();
    ASoundManager::ms_pSingleton->Unk7F03CE84(0x54, m_vTranslation.AsVector3(), -1.0f);
    Unk7F1FCF6C();
}

void AIceCube::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    ANTWorldEntity::Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
}

void AIceCube::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    TBOOL bActive = m_iUnk230 != -1;
    if (bActive) {
        if (a_iUnk == 0x11) {
            Unk7F1FC89C();
            return;
        }
        if (Unk7F0776EC(a_iUnk) || Unk7F077714(a_iUnk))
            Unk7F1FD024();
    }
}

void AIceCube::Unk7F1FD130()
{
    TVector4 oPosition = Unk7F0847A8();
    TVector4 oRandom = TVector4::VEC_ZERO;
    TVector4 oDirection(3.0f, 3.0f, 3.0f, 1.0f);
    TVector4 oBaseDirection = oDirection;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;

    for (TINT i = 0; i < 10; i++) {
        TVector4 *pBounds = Unk7F084640();
        Unk7F1AAA8C(oRandom, 2, 4, pBounds->x + 7.0f, pBounds->y + 10.0f);
        oDirection.Multiply(0.01f + (1.0f - 0.01f) * pRandom->GetFloat());

        TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(7, oPosition, oRandom);
        if (pProjectile) {
            TVector4 oScale = oDirection;
            TVector4 oZero = TVector4::VEC_ZERO;
            TString8 oName("fx_iceshred");
            // fn_7F16D5C4 made an AProjectileDebris (type 7).
            ((AProjectileDebris *)pProjectile)->Unk7F17AFBC(oName, oScale, oZero);
            pProjectile->m_pUnk40 = this;
        }
        oDirection = oBaseDirection;
    }
}

TFLOAT AIceCube::Unk7F082CE0()
{
    return Unk7F084640()->y * 0.5f;
}

TBOOL AIceCube::Unk7F084694()
{
    return TTRUE;
}
