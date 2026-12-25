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
#include "game/ACameraController.h"
#include "game/ANTEntityManager.h"
#include "game/AActor.h"
#include "game/ASSeqState.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TFile.h"
#include "game/AEnemyManager.h"
#include "game/ACalamitous.h"
#include "game/ACalamitousTurret.h"
#include "game/APropPortal.h"
#include "game/AActorFlyingDutchmanShip.h"
#include "game/AActorHarvesterSuck.h"
#include "game/AGameStateController.h"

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

// The singleton pointer comes first in .sdata, then the next slot id the
// sequences' actor slots take.
template <> ASSeqController *TSingleton<ASSeqController>::ms_pSingleton = TNULL;
TUINT8 ASSeqController::ms_iNextSlotId = 0;

TPString8Static s_strASSeqControllerActorList = s_strASSeqControllerActorListText;
TPString8Static s_strASSeqControllerMesh = s_strASSeqControllerMeshText;
TPString8Static s_strASSeqControllerId = s_strASSeqControllerIdText;

ASSeqController::ASSeqController()
    : m_vecScripts(&g_oGlobalAllocator, 8, 8), m_vecPlaying(&g_oGlobalAllocator, 2, 2), m_iNumActors(0),
      m_apActors(TNULL), m_puiActorBits(TNULL), m_vecActors(&g_oGlobalAllocator, 4, 4), m_pFade(TNULL),
      m_bStartNextSequence(TFALSE), m_iUnk70(0), m_iFirstActor(-1), m_iLastActor(-1), m_iOverridesFog(0), m_oTree(&g_oGlobalAllocator)
{
    m_vecScripts.Clear();
    m_vecPlaying.Clear();
    m_vecActors.Clear();
    m_pFade = new ASSeqFade;
    LoadList(s_strASSeqControllerIni);
}

ASSeqController::~ASSeqController()
{
    DeleteScripts();
    delete m_pFade;
    m_pFade = TNULL;
}

void ASSeqController::Update(TFLOAT a_fDeltaTime)
{
    if (m_bStartNextSequence) {
        m_bStartNextSequence = TFALSE;
        AGameStateController::ms_pSingleton->PushState(new ASSeqState(m_strNextSequence, 0));
        return;
    }
    if (!m_vecPlaying.IsEmpty()) {
        for (TINT i = 0; i < m_iNumActors; i++) {
            if (IsActorFlagSet(i, 1))
                m_apActors[i]->TickActor(a_fDeltaTime);
        }
        T2DynamicVector<ASSeq *>::Iterator it = m_vecPlaying.Begin();
        while (it != m_vecPlaying.End()) {
            ASSeq *pScript = it.Value();
            pScript->Update(a_fDeltaTime);
            if (!pScript->m_bPlaying) {
                m_vecPlaying.Erase(it);
                m_vecScripts.PushBack(pScript);
                break;
            }
            ++it;
        }
    }
    if (m_pFade != TNULL)
        m_pFade->Update(a_fDeltaTime);
}

void ASSeqController::DeleteScripts()
{
    T2DynamicVector<ASSeq *>::Iterator it = m_vecPlaying.Begin();
    T2DynamicVector<ASSeq *>::Iterator itEnd = m_vecPlaying.End();
    for (; it != itEnd; ++it)
        delete it.Value();
    m_vecPlaying.Clear();

    it = m_vecScripts.Begin();
    itEnd = m_vecScripts.End();
    for (; it != itEnd; ++it)
        delete it.Value();
    m_vecScripts.Clear();

    while (!m_vecActors.IsEmpty()) {
        T2DynamicVector<ASSeqActor *>::Iterator itActor = m_vecActors.Begin();
        ASSeqActor *pActor = itActor.Value();
        m_vecActors.Erase(itActor);
        delete pActor;
    }

    DestroyActors();
    m_oTree.Clear();
    m_iOverridesFog = 0;
    m_iUnk70 = 0;
}

// A script pack: a count, then the offset and size of each script.
struct ASSeqPackEntry {
    TUINT32 m_uiOffset;
    TUINT32 m_uiSize;
};

TBOOL ASSeqController::LoadScript(const TCHAR *a_szFileName)
{
    ASSeq *pScript = FindScriptByFile(m_vecScripts, a_szFileName);
    ASSeq *pPlaying = FindScriptByFile(m_vecPlaying, a_szFileName);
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
    ASSeqPackEntry *pEntries = new ASSeqPackEntry[uiCount];
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (pFile->Read(&pEntries[i], sizeof(ASSeqPackEntry)) != sizeof(ASSeqPackEntry)) {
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
        m_vecScripts.PushBack(pScript);
        delete[] pData;
    }

    delete[] pEntries;
    TFile::Destroy(pFile);
    RemoveUnusedActors();
    return TTRUE;
}

ASSeq *ASSeqController::StartScript(const TCHAR *a_szName)
{
    ASSeq *pScript = FindScriptByName(m_vecScripts, a_szName);
    if (pScript != TNULL) {
        T2DynamicVector<ASSeq *>::Iterator it = m_vecScripts.Find(pScript);
        m_vecScripts.Erase(it);
        m_vecPlaying.PushBack(pScript);
        pScript->Start();
        return pScript;
    }
    FindScriptByName(m_vecPlaying, a_szName);
    return TNULL;
}

TBOOL ASSeqController::IsPlaying() { return m_vecPlaying.IsEmpty() ? TFALSE : TTRUE; }

ASSeq *ASSeqController::FindScript(const TCHAR *a_szName)
{
    ASSeq *pScript = FindScriptByName(m_vecScripts, a_szName);
    if (pScript == TNULL)
        pScript = FindScriptByName(m_vecPlaying, a_szName);
    return pScript;
}

ASSeq *ASSeqController::FindScriptByName(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szName)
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

ASSeq *ASSeqController::FindScriptByFile(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szFileName)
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

void ASSeqController::CreateActors(TINT a_iCount)
{
    m_iNumActors = a_iCount;
    m_apActors = (ASSeqActor **)TMalloc(a_iCount * 4);
    for (TINT i = 0; i < m_iNumActors; i++)
        m_apActors[i] = TNULL;
    m_puiActorBits = (TUINT *)TMalloc(m_iNumActors * 4);
}

void ASSeqController::DestroyActors()
{
    if (m_apActors != TNULL)
        TFree(m_apActors);
    m_apActors = TNULL;
    TFree(m_puiActorBits);
    m_puiActorBits = TNULL;
    m_iNumActors = 0;
}

void ASSeqController::SetActor(TINT a_iIndex, ANTWorldEntity *a_pActor, TBOOL a_bUpdate)
{
    m_apActors[a_iIndex] = a_pActor;
    if (a_bUpdate) {
        T2DynamicVector<ASSeqActor *>::Iterator it = m_vecActors.Begin();
        T2DynamicVector<ASSeqActor *>::Iterator itEnd = m_vecActors.End();
        TBOOL bFound = TFALSE;
        for (; it != itEnd; ++it) {
            if (it.Value() == m_apActors[a_iIndex]) {
                bFound = TTRUE;
                break;
            }
        }
        if (!bFound)
            m_vecActors.PushBack(m_apActors[a_iIndex]);
    }
}

ANTWorldEntity *ASSeqController::GetActor(TINT a_iIndex) { return static_cast<ANTWorldEntity *>(m_apActors[a_iIndex]); }

void ASSeqController::ClearActorFlags()
{
    for (TINT i = 0; i < m_iNumActors; i++)
        m_puiActorBits[i] = 0;
}

TBOOL ASSeqController::IsActorFlagSet(TINT a_iIndex, TINT a_iFlag) const
{
    TINT iMask = 1 << a_iFlag;
    if (m_puiActorBits[a_iIndex] & iMask)
        return 1;
    return 0;
}

void ASSeqController::SetActorFlag(TINT a_iIndex, TINT a_iFlag)
{
    m_puiActorBits[a_iIndex] |= 1 << a_iFlag;
}

void ASSeqController::TakeActor(TINT a_iActor, TINT a_iUnk)
{
    T2DynamicVector<ASSeqActor *>::Iterator it = m_vecActors.Begin();
    T2DynamicVector<ASSeqActor *>::Iterator itEnd = m_vecActors.End();
    for (; it != itEnd; ++it) {
        if (it.Value() == m_apActors[a_iActor])
            SetActorFlag(a_iActor, 1);
    }
}

void ASSeqController::FindActors()
{
    for (TINT i = 0; i < m_iNumActors; i++) {
        if (i >= m_iFirstActor && i <= m_iLastActor) {
            SetActor(i, static_cast<ANTWorldEntity *>(ACameraController::ms_pSingleton), 0);
        } else if (i == 0) {
            SetActor(i, TNULL, 0);
        } else {
            ANTWorldEntity *pFound = ANTEntityManager::ms_pSingleton->FindById(i);
            ANTWorldEntity *pActor = GetActor(i);
            SetActor(i, pFound ? pFound : pActor, 0);
        }
    }
}

// Stripped functions' constants (2.0, then 1.0) sit before LoadList's
// strings.
static TSTRIPPED TFLOAT ASSeqController_StrippedTwo() { return 2.0f; }
static TSTRIPPED TFLOAT ASSeqController_StrippedOne() { return 1.0f; }

void ASSeqController::LoadList(const TCHAR *a_szFileName)
{
    TString8 strUnused1;
    TString8 strUnused2("");
    ASSeqActorInfo oValue;
    m_oTree.Clear();
    TQList<PProperty>::Iterator it;
    TQList<PProperty>::Iterator itEnd;
    PPropertyReader *pReader = new PPropertyReader;
    PProperties oProperties;
    if (!pReader->Load(TString8(a_szFileName), oProperties, TFALSE))
        delete pReader;

    PProperties *pActors = oProperties.GetPropertiesNamed(s_strASSeqControllerActorList.m_oString);
    TINT iIndex = 0;
    for (TQList<PProperty>::Iterator it = pActors->m_llProperties.Begin(),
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
            m_iFirstActor = iIndex;
        else if (oId.GetString8().Compare("SS_CAM_END", -1) == 0)
            m_iLastActor = iIndex;
    }

    delete pReader;
    CreateActors(m_oTree.Size());
}

void ASSeqController::RemoveUnusedActors()
{
    if (m_vecPlaying.Size() != 0)
        return;

    T2DynamicVector<ASSeq *>::Iterator it = m_vecScripts.Begin();
    T2DynamicVector<ASSeq *>::Iterator itEnd = m_vecScripts.End();
    for (; it != itEnd; ++it) {
        TINT iNumTracks = it.Value()->m_pScriptHeader->m_iNumTracks;
        for (TINT i = 0; i < iNumTracks; i++) {
            TINT iActor = it.Value()->m_pScriptHeader->m_apTrackActors[i];
            if (iActor == -1)
                continue;
            ANTWorldEntity *pEntity = ANTEntityManager::ms_pSingleton->FindById(iActor);
            if (pEntity != TNULL)
                continue;

            TUnk7F23C050::Iterator itActor = m_oTree.Begin();
            for (TINT j = 0; j < iActor; j++)
                ++itActor;

            pEntity = ANTEntityManager::ms_pSingleton->FindByName(itActor->GetSecond().m_strId);
            if (pEntity == TNULL) {
                if (AEnemyManager::ms_pSingleton->FindWaitingEnemy(iActor) != TNULL)
                    continue;
                pEntity = AEnemyManager::ms_pSingleton->FindWaitingEnemy(itActor->GetSecond().m_strId);
            }
            if (pEntity != TNULL) {
                pEntity->m_iEntityId = iActor;
                SetActor(iActor, pEntity, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetIdString(), "dutchmanShip_rig", -1) == 0) {
                ANTWorldEntity *pShip = ANTEntityManager::ms_pSingleton->CreateEntity(&AActorFlyingDutchmanShip::ms_oClass);
                pShip->m_iEntityId = iActor;
                SetActor(iActor, pShip, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetIdString(), "CalamitousB1", -1) == 0) {
                ACalamitous *pBoss = static_cast<ACalamitous *>(AEnemyManager::ms_pSingleton->FindWaitingEnemy(TString8("CalamitousBoss")));
                if (pBoss == TNULL)
                    pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->FindByName(TString8("CalamitousBoss")));
                ACalamitousTurret *pTurret = pBoss->GetTurret(3);
                pTurret->m_iEntityId = iActor;
                SetActor(iActor, pTurret, 0);
                continue;
            } else if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetIdString(), "CalamitousB2", -1) == 0) {
                ACalamitous *pBoss = static_cast<ACalamitous *>(AEnemyManager::ms_pSingleton->FindWaitingEnemy(TString8("CalamitousBoss")));
                if (pBoss == TNULL)
                    pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->FindByName(TString8("CalamitousBoss")));
                ACalamitousTurret *pTurret = pBoss->GetTurret(0);
                pTurret->m_iEntityId = iActor;
                SetActor(iActor, pTurret, 0);
                continue;
            } else if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetIdString(), "CalamitousB3", -1) == 0) {
                ACalamitous *pBoss = static_cast<ACalamitous *>(AEnemyManager::ms_pSingleton->FindWaitingEnemy(TString8("CalamitousBoss")));
                if (pBoss == TNULL)
                    pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->FindByName(TString8("CalamitousBoss")));
                ACalamitousTurret *pTurret = pBoss->GetTurret(2);
                pTurret->m_iEntityId = iActor;
                SetActor(iActor, pTurret, 0);
                continue;
            } else if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetIdString(), "CalamitousB4", -1) == 0) {
                ACalamitous *pBoss = static_cast<ACalamitous *>(AEnemyManager::ms_pSingleton->FindWaitingEnemy(TString8("CalamitousBoss")));
                if (pBoss == TNULL)
                    pBoss = static_cast<ACalamitous *>(ANTEntityManager::ms_pSingleton->FindByName(TString8("CalamitousBoss")));
                ACalamitousTurret *pTurret = pBoss->GetTurret(1);
                pTurret->m_iEntityId = iActor;
                SetActor(iActor, pTurret, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetIdString(), "portal", -1) == 0) {
                pEntity = ANTEntityManager::ms_pSingleton->CreateEntity(&APropPortal::ms_oClass);
                pEntity->PostCreate();
                pEntity->SetVisible(0);
                pEntity->m_iEntityId = iActor;
                SetActor(iActor, pEntity, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetIdString(), "suck", -1) == 0) {
                pEntity = ANTEntityManager::ms_pSingleton->CreateEntity(&AActorHarvesterSuck::ms_oClass);
                pEntity->SetVisible(0);
                pEntity->m_iEntityId = iActor;
                SetActor(iActor, pEntity, 0);
                continue;
            }
            if (TStringManager::String8CompareNoCase(itActor->GetSecond().GetIdString(), "suck02", -1) == 0) {
                pEntity = ANTEntityManager::ms_pSingleton->CreateEntity(&AActorHarvesterSuck::ms_oClass);
                pEntity->SetVisible(0);
                pEntity->m_iEntityId = iActor;
                SetActor(iActor, pEntity, 0);
                continue;
            }
            itActor->GetSecond();
            if (itActor->GetSecond().m_strMesh.m_iStrLen > 0) {
                AActor *pActor = static_cast<AActor *>(ANTEntityManager::ms_pSingleton->CreateEntity(&AActor::ms_oClass));
                if (pActor->ConnectToModel(itActor->GetSecond().m_strMesh, iActor) == TTRUE) {
                    SetActor(iActor, pActor, 0);
                    pActor->SetActorName(itActor->GetSecond().m_strId.m_pBuffer);
                } else {
                    ANTEntityManager::ms_pSingleton->HideEntity(pActor);
                }
            }
        }
    }
}

ASSeqActorSlot *ASSeqController::TakeSlot()
{
    for (TINT i = 0; i < 16; i++) {
        if (m_aActorSlots[i].m_iTaken == 0) {
            m_aActorSlots[i].m_iTaken = 1;
            return &m_aActorSlots[i];
        }
    }
    return TNULL;
}

void ASSeqController::FreeSlot(ASSeqActorSlot *a_pSlot)
{
    for (TINT i = 0; i < 16; i++) {
        if (m_aActorSlots[i].m_cId == a_pSlot->m_cId) {
            m_aActorSlots[i].m_iTaken = 0;
            break;
        }
    }
}

void ASSeqController::OnScriptEnded(ASSeq *a_pScript)
{
    if (TStringManager::String8CompareNoCase(a_pScript->GetName(), "L1_CS1") == 0) {
        m_bStartNextSequence = 1;
        m_strNextSequence = "L1_CS_TXT1";
    }
}
