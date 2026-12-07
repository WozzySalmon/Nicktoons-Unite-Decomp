// Unit 0x7F23A0D8-0x7F23C9A4: ASSeqController. It loads the scripts named
// in an .ini file, plays them, hands actors to them and fades the screen.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "game/ANTWorldEntity.h"
#include "game/AApplication.h"
#include "game/ASSeqController.h"
#include "game/TUnk80195960.h"
#include "game/ANTEntityManager.h"
#include "game/AActor.h"
#include "game/ASSeqState.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TFile.h"
#include "game/TUnk80195AE0.h"
#include "game/ACalamitous.h"
#include "game/ACalamitousTurret.h"
#include "game/APropPortal.h"
#include "game/AActorFlyingDutchmanShip.h"
#include "game/AActorHarvesterSuck.h"

// The inline virtual functions of TUnk7F23A0D8 (ANTWorldEntity's first base).
TUnk7F23A0D8::~TUnk7F23A0D8() {}

TString8 *TUnk7F23A0D8::Unk7F23A12C() { return &m_strUnk8; }

void TUnk7F23A0D8::Unk7F23A134(const TCHAR *a_szName) { m_strUnk8 = a_szName; }

TINT TUnk7F23A0D8::Unk7F23A158() { return 0; }

void TUnk7F23A0D8::Unk7F23A160(ANTWorldEntity *a_pEntity) {}

// Strings owned by this unit.
const TCHAR s_strASSeqControllerIni[] = "Data/Common/Actors.ini";
const TCHAR s_strASSeqControllerName[] = "ASSeqController";
const TCHAR s_strASSeqControllerActorListText[] = "ActorList";
const TCHAR s_strASSeqControllerMeshText[] = "mesh";
const TCHAR s_strASSeqControllerIdText[] = "id";

TClass *ASSeqController::GetClass() const { return &ms_oClass; }
TObject *ASSeqController::CreateTObject() { return new ASSeqController(); }
TObject *ASSeqController::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASSeqController(); }
void ASSeqController::InitialiseClass() {}
void ASSeqController::DeinitialiseClass() {}
TClass ASSeqController::ms_oClass(s_strASSeqControllerName, &TObject::ms_oClass,
                                  ASSeqController::CreateTObject,
                                  ASSeqController::CreateTObjectInPlace,
                                  ASSeqController::InitialiseClass,
                                  ASSeqController::DeinitialiseClass, 0x10000,
                                  sizeof(ASSeqController), 16);

TPString8Static s_strASSeqControllerActorList = s_strASSeqControllerActorListText;
TPString8Static s_strASSeqControllerMesh = s_strASSeqControllerMeshText;
TPString8Static s_strASSeqControllerId = s_strASSeqControllerIdText;

ASSeqController::ASSeqController()
    : m_vecUnk08(&lbl_80197624, 8, 8), m_vecUnk20(&lbl_80197624, 2, 2), m_iNumActors(0),
      m_apActors(TNULL), m_apUnk40(TNULL), m_vecUnk44(&lbl_80197624, 4, 4), m_pFade(TNULL),
      m_bUnk60(TFALSE), m_iUnk70(0), m_iUnk74(-1), m_iUnk78(-1), m_iUnk7C(0), m_oTree(&lbl_80197624)
{
    m_vecUnk08.Clear();
    m_vecUnk20.Clear();
    m_vecUnk44.Clear();
    m_pFade = new ASSeqFade;
    Unk7F23B224(s_strASSeqControllerIni);
}

ASSeqController::~ASSeqController()
{
    Unk7F23A678();
    delete m_pFade;
    m_pFade = TNULL;
}

void ASSeqController::Unk7F23A4AC(TFLOAT a_fDeltaTime)
{
    if (m_bUnk60) {
        m_bUnk60 = TFALSE;
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(new ASSeqState(m_strUnk64, 0));
        return;
    }
    if (!m_vecUnk20.IsEmpty()) {
        for (TINT i = 0; i < m_iNumActors; i++) {
            if (Unk7F23B050(i, 1))
                m_apActors[i]->Unk4(a_fDeltaTime);
        }
        T2DynamicVector<ASSeq *>::Iterator it = m_vecUnk20.Begin();
        while (it != m_vecUnk20.End()) {
            ASSeq *pScript = it.Value();
            pScript->Update(a_fDeltaTime);
            if (!pScript->m_bPlaying) {
                m_vecUnk20.Erase(it);
                m_vecUnk08.PushBack(pScript);
                break;
            }
            ++it;
        }
    }
    if (m_pFade != TNULL)
        m_pFade->Update(a_fDeltaTime);
}

void ASSeqController::Unk7F23A678()
{
    T2DynamicVector<ASSeq *>::Iterator it = m_vecUnk20.Begin();
    T2DynamicVector<ASSeq *>::Iterator itEnd = m_vecUnk20.End();
    for (; it != itEnd; ++it)
        delete it.Value();
    m_vecUnk20.Clear();

    it = m_vecUnk08.Begin();
    itEnd = m_vecUnk08.End();
    for (; it != itEnd; ++it)
        delete it.Value();
    m_vecUnk08.Clear();

    while (!m_vecUnk44.IsEmpty()) {
        T2DynamicVector<TUnk7F23A0D8 *>::Iterator itActor = m_vecUnk44.Begin();
        TUnk7F23A0D8 *pActor = itActor.Value();
        m_vecUnk44.Erase(itActor);
        delete pActor;
    }

    Unk7F23AECC();
    m_oTree.Clear();
    m_iUnk7C = 0;
    m_iUnk70 = 0;
}

// A script pack: a count, then the offset and size of each script.
struct TUnk7F23A89CEntry {
    TUINT32 m_uiOffset;
    TUINT32 m_uiSize;
};

TBOOL ASSeqController::Unk7F23A89C(const TCHAR *a_szFileName)
{
    ASSeq *pScript = Unk7F23AD7C(m_vecUnk08, a_szFileName);
    ASSeq *pPlaying = Unk7F23AD7C(m_vecUnk20, a_szFileName);
    if (pScript != TNULL || pPlaying != TNULL)
        return TTRUE;

    TString8 strFileName(a_szFileName);
    if (strFileName.Length() == 0)
        return TFALSE;

    TFile *pFile = TFileManager::ms_pSingleton->CreateFile(strFileName, TFILEMODE_READ);
    if (pFile == TNULL)
        return TFALSE;

    TUINT32 uiCount = 0;
    pFile->Read(&uiCount, sizeof(uiCount));
    TUnk7F23A89CEntry *pEntries = new TUnk7F23A89CEntry[uiCount];
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (pFile->Read(&pEntries[i], sizeof(TUnk7F23A89CEntry)) != sizeof(TUnk7F23A89CEntry)) {
            delete[] pEntries;
            TFile::Destroy(pFile);
            return TFALSE;
        }
    }

    for (TUINT32 i = 0; i < uiCount; i++) {
        pFile->Seek(pEntries[i].m_uiOffset, TSEEK_SET);
        TUINT8 *pData = new TUINT8[pEntries[i].m_uiSize];
        if (pFile->Read(pData, pEntries[i].m_uiSize) != pEntries[i].m_uiSize) {
            delete[] pData;
            delete[] pEntries;
            TFile::Destroy(pFile);
            return TFALSE;
        }
        pScript = new ASSeq(this);
        if (!pScript->Load(a_szFileName, pData, pEntries[i].m_uiSize)) {
            delete[] pData;
            delete[] pEntries;
            TFile::Destroy(pFile);
            delete pScript;
            return TFALSE;
        }
        m_vecUnk08.PushBack(pScript);
        delete[] pData;
    }

    delete[] pEntries;
    TFile::Destroy(pFile);
    Unk7F23B5A0();
    return TTRUE;
}

ASSeq *ASSeqController::Unk7F23AB94(const TCHAR *a_szName, const TCHAR *a_szFileName)
{
    ASSeq *pScript = Unk7F23ACBC(m_vecUnk08, a_szName);
    if (pScript != TNULL) {
        T2DynamicVector<ASSeq *>::Iterator it = m_vecUnk08.Find(pScript);
        m_vecUnk08.Erase(it);
        m_vecUnk20.PushBack(pScript);
        pScript->Start();
        return pScript;
    }
    Unk7F23ACBC(m_vecUnk20, a_szName);
    return TNULL;
}

TBOOL ASSeqController::Unk7F23AC40() { return m_vecUnk20.IsEmpty() ? TFALSE : TTRUE; }

ASSeq *ASSeqController::Unk7F23AC6C(const TCHAR *a_szName)
{
    ASSeq *pScript = Unk7F23ACBC(m_vecUnk08, a_szName);
    if (pScript == TNULL)
        pScript = Unk7F23ACBC(m_vecUnk20, a_szName);
    return pScript;
}

ASSeq *ASSeqController::Unk7F23ACBC(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szName)
{
    T2DynamicVector<ASSeq *>::Iterator it = a_rScripts.Begin();
    T2DynamicVector<ASSeq *>::Iterator itEnd = a_rScripts.End();
    for (; it != itEnd; ++it) {
        ASSeq *pScript = it.Value();
        if (TStringManager::String8CompareNoCase(pScript->GetName(), a_szName, -1) == 0)
            return pScript;
    }
    return TNULL;
}

ASSeq *ASSeqController::Unk7F23AD7C(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szFileName)
{
    T2DynamicVector<ASSeq *>::Iterator it = a_rScripts.Begin();
    T2DynamicVector<ASSeq *>::Iterator itEnd = a_rScripts.End();
    for (; it != itEnd; ++it) {
        ASSeq *pScript = it.Value();
        if (TStringManager::String8CompareNoCase(pScript->m_szFileName, a_szFileName, -1) == 0)
            return pScript;
    }
    return TNULL;
}

void ASSeqController::Unk7F23AE38(TINT a_iCount)
{
    m_iNumActors = a_iCount;
    m_apActors = (TUnk7F23A0D8 **)TMalloc(a_iCount * 4);
    for (TINT i = 0; i < m_iNumActors; i++)
        m_apActors[i] = TNULL;
    m_apUnk40 = (TUINT *)TMalloc(m_iNumActors * 4);
}

void ASSeqController::Unk7F23AECC()
{
    if (m_apActors != TNULL)
        TFree(m_apActors);
    m_apActors = TNULL;
    TFree(m_apUnk40);
    m_apUnk40 = TNULL;
    m_iNumActors = 0;
}

void ASSeqController::Unk7F23AF1C(TINT a_iIndex, ANTWorldEntity *a_pActor, TBOOL a_bUpdate)
{
    m_apActors[a_iIndex] = a_pActor;
    if (a_bUpdate) {
        T2DynamicVector<TUnk7F23A0D8 *>::Iterator it = m_vecUnk44.Begin();
        T2DynamicVector<TUnk7F23A0D8 *>::Iterator itEnd = m_vecUnk44.End();
        TBOOL bFound = TFALSE;
        for (; it != itEnd; ++it) {
            if (it.Value() == m_apActors[a_iIndex]) {
                bFound = TTRUE;
                break;
            }
        }
        if (!bFound)
            m_vecUnk44.PushBack(m_apActors[a_iIndex]);
    }
}

ANTWorldEntity *ASSeqController::GetActor(TINT a_iIndex) { return static_cast<ANTWorldEntity *>(m_apActors[a_iIndex]); }

void ASSeqController::Unk7F23B018()
{
    for (TINT i = 0; i < m_iNumActors; i++)
        m_apUnk40[i] = 0;
}

TBOOL ASSeqController::Unk7F23B050(TINT a_iIndex, TINT a_iFlag) const
{
    TINT iMask = 1 << a_iFlag;
    if (m_apUnk40[a_iIndex] & iMask)
        return 1;
    return 0;
}

void ASSeqController::Unk7F23B078(TINT a_iIndex, TINT a_iFlag)
{
    m_apUnk40[a_iIndex] |= 1 << a_iFlag;
}

void ASSeqController::Unk7F23B098(TINT a_iActor, TINT a_iUnk)
{
    T2DynamicVector<TUnk7F23A0D8 *>::Iterator it = m_vecUnk44.Begin();
    T2DynamicVector<TUnk7F23A0D8 *>::Iterator itEnd = m_vecUnk44.End();
    for (; it != itEnd; ++it) {
        if (it.Value() == m_apActors[a_iActor])
            Unk7F23B078(a_iActor, 1);
    }
}

void ASSeqController::Unk7F23B15C()
{
    for (TINT i = 0; i < m_iNumActors; i++) {
        if (i >= m_iUnk74 && i <= m_iUnk78) {
            Unk7F23AF1C(i, static_cast<ANTWorldEntity *>(TUnk80195960::ms_pSingleton), 0);
        } else if (i == 0) {
            Unk7F23AF1C(i, TNULL, 0);
        } else {
            ANTWorldEntity *pFound = ANTEntityManager::ms_pSingleton->Unk7F081718(i);
            ANTWorldEntity *pActor = GetActor(i);
            Unk7F23AF1C(i, pFound ? pFound : pActor, 0);
        }
    }
}

void ASSeqController::Unk7F23B224(const TCHAR *a_szFileName)
{
    TString8 strUnused1;
    TString8 strUnused2("");
    TUnk7F23B224Value oValue;
    m_oTree.Clear();
    TDList<PProperty>::Iterator it;
    TDList<PProperty>::Iterator itEnd;
    PPropertyReader *pReader = new PPropertyReader;
    PProperties oProperties;
    if (!pReader->Load(TString8(a_szFileName), oProperties, TFALSE))
        delete pReader;

    PProperties *pActors = oProperties.Unk7F2862CC(s_strASSeqControllerActorList.m_oString);
    TINT iIndex = 0;
    for (TDList<PProperty>::Iterator it = pActors->m_llProperties.Begin(),
                                     itEnd = (PProperty *)pActors->m_llProperties.End();
         it != itEnd; ++it, iIndex++) {
        TPString8 oId;
        TPString8 oMesh;
        PProperties *pActor = it->m_oValue.GetProperties();
        pActor->GetOptionalPropertyValue(oId, s_strASSeqControllerId.m_oString);
        TBOOL bHasMesh = pActor->GetOptionalPropertyValue(oMesh, s_strASSeqControllerMesh.m_oString);
        oValue.m_strId = oId.GetString8();
        if (bHasMesh)
            oValue.m_strMesh = oMesh.GetString8();
        else
            oValue.m_strMesh = "";
        m_oTree.Insert(iIndex, oValue);
        if (oId.GetString8().Compare("SS_CAM_START", -1) == 0)
            m_iUnk74 = iIndex;
        else if (oId.GetString8().Compare("SS_CAM_END", -1) == 0)
            m_iUnk78 = iIndex;
    }

    delete pReader;
    Unk7F23AE38(m_oTree.Size());
}

// Calamitous: the waiting enemy of that name, or the entity.
static inline ACalamitous *GetCalamitousBoss()
{
    ACalamitous *pBoss = static_cast<ACalamitous *>(TUnk80195AE0::ms_pSingleton->Unk7F0C4AF8(TString8("CalamitousBoss")));
    if (pBoss == TNULL)
        pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->Unk7F081798(TString8("CalamitousBoss")));
    return pBoss;
}

// Near miss: the copies and the branches are the original's, but GCC here
// hoists more stack addresses out of the inner loop and merges the turret
// tails, so the registers and the frame size differ.
void ASSeqController::Unk7F23B5A0()
{
    if (m_vecUnk20.Size() != 0)
        return;

    T2DynamicVector<ASSeq *>::Iterator it = m_vecUnk08.Begin();
    T2DynamicVector<ASSeq *>::Iterator itEnd = m_vecUnk08.End();
    for (; it != itEnd; ++it) {
        TINT iNumTracks = it.Value()->m_pScriptHeader->m_iNumTracks;
        for (TINT i = 0; i < iNumTracks; i++) {
            TINT iActor = it.Value()->m_pScriptHeader->m_apTrackActors[i];
            if (iActor == -1)
                continue;
            ANTWorldEntity *pEntity = ANTEntityManager::ms_pSingleton->Unk7F081718(iActor);
            if (pEntity != TNULL)
                continue;

            TUnk7F23C050::Iterator itActor = m_oTree.Begin();
            for (TINT j = 0; j < iActor; j++)
                ++itActor;

            pEntity = ANTEntityManager::ms_pSingleton->Unk7F081798(itActor->GetSecond().m_strId);
            if (pEntity == TNULL) {
                if (TUnk80195AE0::ms_pSingleton->Unk7F0C4A30(iActor) != TNULL)
                    continue;
                pEntity = TUnk80195AE0::ms_pSingleton->Unk7F0C4AF8(itActor->GetSecond().m_strId);
            }
            if (pEntity != TNULL) {
                pEntity->m_iUnk04 = iActor;
                Unk7F23AF1C(iActor, pEntity, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().m_strId.m_pBuffer, "dutchmanShip_rig", -1) == 0) {
                ANTWorldEntity *pShip = ANTEntityManager::ms_pSingleton->Unk7F080774(&AActorFlyingDutchmanShip::ms_oClass);
                pShip->m_iUnk04 = iActor;
                Unk7F23AF1C(iActor, pShip, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetId().m_pBuffer, "CalamitousB1", -1) == 0) {
                ACalamitous *pBoss = static_cast<ACalamitous *>(TUnk80195AE0::ms_pSingleton->Unk7F0C4AF8(TString8("CalamitousBoss")));
                if (pBoss == TNULL)
                    pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->Unk7F081798(TString8("CalamitousBoss")));
                ACalamitousTurret *pTurret = pBoss->Unk7F11A3B0(3);
                pTurret->m_iUnk04 = iActor;
                Unk7F23AF1C(iActor, pTurret, 0);
                continue;
            } else if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetId().m_pBuffer, "CalamitousB2", -1) == 0) {
                ACalamitous *pBoss = static_cast<ACalamitous *>(TUnk80195AE0::ms_pSingleton->Unk7F0C4AF8(TString8("CalamitousBoss")));
                if (pBoss == TNULL)
                    pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->Unk7F081798(TString8("CalamitousBoss")));
                ACalamitousTurret *pTurret = pBoss->Unk7F11A3B0(0);
                pTurret->m_iUnk04 = iActor;
                Unk7F23AF1C(iActor, pTurret, 0);
                continue;
            } else if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetId().m_pBuffer, "CalamitousB3", -1) == 0) {
                ACalamitous *pBoss = static_cast<ACalamitous *>(TUnk80195AE0::ms_pSingleton->Unk7F0C4AF8(TString8("CalamitousBoss")));
                if (pBoss == TNULL)
                    pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->Unk7F081798(TString8("CalamitousBoss")));
                ACalamitousTurret *pTurret = pBoss->Unk7F11A3B0(2);
                pTurret->m_iUnk04 = iActor;
                Unk7F23AF1C(iActor, pTurret, 0);
                continue;
            } else if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetId().m_pBuffer, "CalamitousB4", -1) == 0) {
                ACalamitous *pBoss = static_cast<ACalamitous *>(TUnk80195AE0::ms_pSingleton->Unk7F0C4AF8(TString8("CalamitousBoss")));
                if (pBoss == TNULL)
                    pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->Unk7F081798(TString8("CalamitousBoss")));
                ACalamitousTurret *pTurret = pBoss->Unk7F11A3B0(1);
                pTurret->m_iUnk04 = iActor;
                Unk7F23AF1C(iActor, pTurret, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().m_strId.m_pBuffer, "portal", -1) == 0) {
                pEntity = ANTEntityManager::ms_pSingleton->Unk7F080774(&APropPortal::ms_oClass);
                pEntity->Unk7F084654();
                pEntity->Unk7F08461C(0);
                pEntity->m_iUnk04 = iActor;
                Unk7F23AF1C(iActor, pEntity, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().m_strId.m_pBuffer, "suck", -1) == 0) {
                pEntity = ANTEntityManager::ms_pSingleton->Unk7F080774(&AActorHarvesterSuck::ms_oClass);
                pEntity->Unk7F08461C(0);
            } else if (TStringManager::String8CompareNoCase(itActor->GetSecond().m_strId.m_pBuffer, "suck02", -1) == 0) {
                pEntity = ANTEntityManager::ms_pSingleton->Unk7F080774(&AActorHarvesterSuck::ms_oClass);
                pEntity->Unk7F08461C(0);
            } else {
                itActor->GetSecond();
                if (itActor->GetSecond().GetMesh().Length() > 0) {
                    AActor *pActor = static_cast<AActor *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&AActor::ms_oClass));
                    if (pActor->Unk7F19D670(itActor->GetSecond().m_strMesh, iActor) == TTRUE) {
                        Unk7F23AF1C(iActor, pActor, 0);
                        pActor->Unk7F23A134(itActor->GetSecond().GetId().m_pBuffer);
                    } else {
                        ANTEntityManager::ms_pSingleton->Unk7F0807D8(pActor);
                    }
                }
                continue;
            }
            pEntity->m_iUnk04 = iActor;
            Unk7F23AF1C(iActor, pEntity, 0);
        }
    }
}

TUnk7F23BF28 *ASSeqController::Unk7F23BF28()
{
    for (TINT i = 0; i < 16; i++) {
        if (m_aUnkA0[i].m_iUnk04 == 0) {
            m_aUnkA0[i].m_iUnk04 = 1;
            return &m_aUnkA0[i];
        }
    }
    return TNULL;
}

void ASSeqController::Unk7F23BF64(TUnk7F23BF28 *a_pSlot)
{
    TUnk7F23BF28 *pSlot = m_aUnkA0;
    if (pSlot->m_cUnk00 == a_pSlot->m_cUnk00) {
        pSlot->m_iUnk04 = 0;
        return;
    }
    for (TINT i = 1; i <= 15; i++) {
        pSlot = &m_aUnkA0[i];
        if (pSlot->m_cUnk00 == a_pSlot->m_cUnk00) {
            pSlot->m_iUnk04 = 0;
            return;
        }
    }
}

void ASSeqController::Unk7F23BFB0(ASSeq *a_pScript)
{
    if (TStringManager::String8CompareNoCase(a_pScript->GetName(), "L1_CS1") == 0) {
        m_bUnk60 = 1;
        m_strUnk64 = "L1_CS_TXT1";
    }
}

TUnk7F23C050::TUnk7F23C050(T2Allocator *a_pAllocator)
    : T2RedBlackTree<TUnk7F23B224, TUnk7F23B224>(a_pAllocator)
{
}

TUnk7F23C050::~TUnk7F23C050() {}

TUnk7F23C050::Iterator TUnk7F23C050::Begin() { return Tree::Begin(); }

TUnk7F23C050::Iterator TUnk7F23C050::End() { return Tree::End(); }

void TUnk7F23C050::Clear()
{
    Iterator it = Begin();
    Iterator itEnd = End();
    DeleteNodes(&it, &itEnd);
}

TUnk7F23C050::Iterator TUnk7F23C050::Insert(const TINT &a_rIndex, const TUnk7F23B224Value &a_rValue)
{
    return Tree::Insert(TUnk7F23B224(a_rIndex, a_rValue));
}

TINT TUnk7F23C050::Size() const { return m_iNumElements; }

