// Unit 0x7F0805A8-0x7F081F8C: ANTEntityManager. The class name comes from
// its TClass; method names keep their original addresses.

#include <new>
#include "toshi/TRenderName.h"
#include "game/ANTEntityManager.h"
#include "game/ANTWorldEntity.h"
#include "game/AWorldPropStatic.h"
#include "game/AWorldPropAnimated.h"
#include "game/APropTrigger.h"
#include "game/AEnemyTrigger.h"
#include "game/ATimer.h"
#include "game/ATriggerCounter.h"
#include "game/APickup2.h"
#include "game/AEntityParams.h"
#include "game/AEntityParamList.h"
#include "game/AModelLighting.h"
#include "game/ATriggerUtil.h"
#include "game/AEntityHash.h"
#include "game/AEnemyManager.h"
#include "game/ALevelPieceManager.h"
#include "game/AModelManager.h"
#include "game/AModelInstance.h"
#include "toshi/TModel.h"
#include "toshi/TTRB.h"
#include "toshi/TStringManager.h"

extern void *MallocPool2(TTRB::AllocType, TUINT32, TINT16, TUINT32, void *) __asm__("MallocPool2__FUcUlsUlPv");
extern void FreePool2(TTRB::AllocType, void *, TINT16, TUINT32, void *) __asm__("FreePool2__FUcPvsUlT1");
extern void *AStaticMeshItem_Construct(void *a_pThis, const TCHAR *a_szName, const TMatrix44 &a_rTransform) __asm__("__15AStaticMeshItemPCcRC9TMatrix44");
extern void ScaleBoundingRadius(AModelInstance *a_pModel, TFLOAT a_fUnk) __asm__("ScaleBoundingRadius__14AModelInstancef");
extern void GetEnemyClass(TINT a_iKey);

extern AModelManager *g_pModelManager __asm__("g_pModelManager");
extern const TFLOAT g_afBoundingRadiusScales[2] __asm__("g_afBoundingRadiusScales");

TDEFINE_CLASS(ANTEntityManager, TObject, 0x10000, 4);

template <> ANTEntityManager *TSingleton<ANTEntityManager>::ms_pSingleton = TNULL;
TINT ANTEntityManager::ms_iUnk04 = 0;

ANTEntityManager::ANTEntityManager() : m_oTree(&g_oGlobalAllocator)
{
    ms_iUnk04 = 1;
    AEntityHash::ms_pSingleton->Init(this, -1000.0f, -1000.0f, 1000.0f, 1000.0f,
                                            0xC, 0xC);
}

ANTEntityManager::~ANTEntityManager()
{
    m_oTree.Clear();
    while (!m_oEntities.IsEmpty()) {
        ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_oEntities.T2GenericSList::PopBack());
        pEntity->m_ucEntityBits &= ~0x20;
        delete pEntity;
    }
    ms_iUnk04 = 0;
}

ANTWorldEntity *ANTEntityManager::CreateEntity(TClass *a_pClass)
{
    ANTWorldEntity *pEntity = EntityFromObject(*a_pClass->CreateObject());
    pEntity->GetEntityNode()->InsertAfter(&m_oEntities.m_oRoot);
    AEntityHash::ms_pSingleton->InsertEntity(pEntity, 0);
    pEntity->m_ucEntityBits |= 0x20;
    return pEntity;
}

void ANTEntityManager::HideEntity(ANTWorldEntity *a_pEntity)
{
    a_pEntity->SetVisible(0);
    a_pEntity->SetInHash(TFALSE);
}

void ANTEntityManager::AddEntity(ANTWorldEntity *a_pEntity)
{
    m_oEntities.T2GenericSList::PushBack(a_pEntity->GetEntityNode());
    a_pEntity->m_ucEntityBits |= 0x20;
    AEntityHash::ms_pSingleton->InsertEntity(a_pEntity, 0);
}

void ANTEntityManager::RemoveEntity(ANTWorldEntity *a_pEntity)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it == a_pEntity) {
            a_pEntity->m_ucEntityBits &= ~0x20;
            m_oEntities.Erase(it);
            return;
        }
    }
}

TBOOL ANTEntityManager::HasEntityOfClass(TClass *a_pClass)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (*it->GetClass() == *a_pClass)
            return TTRUE;
    }
    return TFALSE;
}

void ANTEntityManager::Update(TFLOAT a_fDeltaTime)
{
    AEntityHash *pSearch = AEntityHash::ms_pSingleton;
    TFLOAT fZero = 0.0f;
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    while (it != T2SList<ANTWorldEntity>::Iterator(m_oEntities.End())) {
        ANTWorldEntity *pEntity = it;
        it++;
        if ((pEntity->m_ucEntityBits & 4) && (pEntity->TestEntityBits(0x40) || pEntity->m_iLOD != 2)) {
            const TVector4 &rPosition = pEntity->m_vTranslation;
            TVector4 vOldPosition;
            vOldPosition = rPosition;
            pEntity->Tick(a_fDeltaTime);
            if (pEntity->m_ucEntityBits & 4) {
                TFLOAT fX = rPosition.x - vOldPosition.x;
                TFLOAT fZ = rPosition.z - vOldPosition.z;
                if (fX * fX + fZ * fZ > fZero)
                    pSearch->InsertEntity(pEntity, 0);
            }
        }
    }
}

void ANTEntityManager::SetAllTimeStamps(TUINT a_uiUnk)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++)
        it->m_uiQueryStamp = a_uiUnk;
}

// Loads a level's entity file: the detail meshes, section volumes and lights
// are handled here, every other entry makes the entity of its class.
void ANTEntityManager::LoadEntities(const TString8 &a_rName)
{
    m_oTree.Clear();
    TTRB trb;
    trb.SetMemoryFunctions(MallocPool2, FreePool2, TNULL);
    trb.Load(a_rName, 0);
    AModelLighting::ms_pSingleton->ClearLights();
    AEntityParamList *pTable = (AEntityParamList *)trb.GetSymbolAddress("Main");

    {
        TPString8 strUnk;
        for (TINT i = 0; i < pTable->m_iCount;) {
            AEntityParams &rEntry = pTable->m_pEntries[i];
            // DEADLOCAL: 32 bytes of the original's frame that no instruction
            // touches; the function matches only with an unused local here.
            // Its type and name are guesses.
            TVector4 vUnused1;
            TVector4 vUnused2;
            if (TStringManager::String8CompareNoCase("ADetailInstanceMesh", rEntry.m_szClassName, -1) == 0) {
                const TCHAR *szModel;
                rEntry.GetValue(szModel, "Model");
                i++;
                TMatrix44 transform = *rEntry.m_pMatrix;
                transform.SetTranslation(*rEntry.m_pVector);
                void *pMesh = TMalloc(0x60, TNULL, TNULL, -1);
                AStaticMeshItem_Construct(pMesh, szModel, transform);
            } else if (TStringManager::String8CompareNoCase("AWorldSectionVolume", rEntry.m_szClassName, -1) == 0) {
                TVector4 vDimensions;
                TVector4 vPosition = *rEntry.m_pVector;
                rEntry.GetValue(vDimensions, "AABBDimensions");
                AEntityParam *pSections = rEntry.FindParam("Sections");
                const char **ppNames;
                TINT iCount;
                if (pSections->m_iType == 7) {
                    ppNames = pSections->m_pNames;
                    iCount = pSections->m_iCount;
                } else {
                    ppNames = pSections->m_pNames;
                    iCount = 1;
                }
                ALevelPieceManager::ms_pSingleton->AddArea(vPosition, vDimensions, ppNames, iCount);
                i++;
            } else if (TStringManager::String8CompareNoCase("ALightAmbient", rEntry.m_szClassName, -1) == 0) {
                TVector4 vRadius;
                rEntry.GetValue(vRadius, "Radius");
                i++;
                TINT iRed, iGreen, iBlue;
                rEntry.GetValue(iRed, "Red");
                rEntry.GetValue(iGreen, "Green");
                rEntry.GetValue(iBlue, "Blue");
                vRadius.Abs4();
                AModelLighting::ms_pSingleton->AddLight(0, vRadius.x, *rEntry.m_pVector, iRed, iGreen, iBlue);
            } else if (TStringManager::String8CompareNoCase("ALightPointSource", rEntry.m_szClassName, -1) == 0) {
                TVector4 vRadius;
                rEntry.GetValue(vRadius, "Radius");
                i++;
                TINT iRed, iGreen, iBlue;
                rEntry.GetValue(iRed, "Red");
                rEntry.GetValue(iGreen, "Green");
                rEntry.GetValue(iBlue, "Blue");
                vRadius.Abs4();
                AModelLighting::ms_pSingleton->AddLight(1, vRadius.x, *rEntry.m_pVector, iRed, iGreen, iBlue);
            } else {
                i++;
                const TClass *pClass = TClass::Find(rEntry.m_szClassName, &ANTWorldEntity::ms_oClass);
                if (pClass) {
                    ANTWorldEntity *pEntity = CreateEntity((TClass *)pClass);
                    if (rEntry.HasProperties())
                        pEntity->ProcessParams(&rEntry);
                    if (rEntry.HasMatrix()) {
                        TMatrix44 transform = *rEntry.m_pMatrix;
                        Unk7F081A60(transform);
                        pEntity->SetMatrix(transform);
                    }
                    if (rEntry.HasVector())
                        pEntity->SetPosition(*rEntry.m_pVector);
                    AEntityHash::ms_pSingleton->InsertEntity(pEntity, 0);
                }
            }
        }
    }

    for (T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin(); it != m_oEntities.End(); it++)
        it->PostCreate();

    LinkTargets();
    trb.Close();
    CreateReservedEnemies();

    // The models that get a value of their own.
    static const TCHAR *s_aszModels[2] = { "PowerupMega", "healthmega" };
    static TINT s_iNumModels = 2;
    AModelManager *pModels = g_pModelManager;
    for (TINT i = 0; i < s_iNumModels; i++) {
        if (pModels->HasModel(TString8(s_aszModels[i]))) {
            AModelInstance *pInstance = g_pModelManager->CreateInstance(TString8(s_aszModels[i]));
            ScaleBoundingRadius(pInstance, g_afBoundingRadiusScales[i]);
            g_pModelManager->DestroyInstance(pInstance);
        }
    }
}

// Links each prop and trigger to the entities named in its target list
// (up to 33 names; an empty first name is skipped, a later one ends it).
void ANTEntityManager::LinkTargets()
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->IsA(&AWorldPropStatic::ms_oClass) == TTRUE ||
            it->IsA(&AWorldPropAnimated::ms_oClass) == TTRUE ||
            it->IsA(&APropTrigger::ms_oClass) == TTRUE ||
            it->IsA(&AEnemyTrigger::ms_oClass) == TTRUE ||
            it->IsA(&ATimer::ms_oClass) == TTRUE ||
            it->IsA(&ATriggerCounter::ms_oClass) == TTRUE) {
            ATriggerUtil *pList;
            if (it->IsA(&AWorldPropStatic::ms_oClass) == TTRUE)
                pList = static_cast<AWorldPropStatic *>((ANTWorldEntity *)it);
            else if (it->IsA(&AWorldPropAnimated::ms_oClass) == TTRUE)
                pList = static_cast<AWorldPropAnimated *>((ANTWorldEntity *)it);
            else if (it->IsA(&APropTrigger::ms_oClass) == TTRUE)
                pList = static_cast<APropTrigger *>((ANTWorldEntity *)it);
            else if (it->IsA(&AEnemyTrigger::ms_oClass) == TTRUE)
                pList = static_cast<AEnemyTrigger *>((ANTWorldEntity *)it);
            else if (it->IsA(&ATimer::ms_oClass) == TTRUE)
                pList = static_cast<ATimer *>((ANTWorldEntity *)it);
            else
                pList = static_cast<ATriggerCounter *>((ANTWorldEntity *)it);

            TString8 strName;
            for (TINT i = 0; i <= 0x20; i++) {
                strName = pList->GetTargetName(i);
                if (strName.Length()) {
                    ANTWorldEntity *pFound = FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), strName, TNULL));
                    if (pFound)
                        pList->SetTargetEntity(pFound, i);
                } else if (i > 0) {
                    break;
                }
            }
        }
    }
}

void ANTEntityManager::UpdateVisibility(void *a_pUnk, TINT a_iUnk)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++)
        it->UpdateVisibility(a_pUnk, a_iUnk);
}

ANTWorldEntity *ANTEntityManager::FindById(TINT a_iId)
{
    ANTWorldEntity *pResult = TNULL;
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->m_iEntityId == a_iId) {
            pResult = it;
            break;
        }
    }
    return pResult;
}

ANTWorldEntity *ANTEntityManager::FindByName(const TString8 &a_rName)
{
    ANTWorldEntity *pResult = TNULL;
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->GetActorName()->CompareNoCase(a_rName, -1) == 0) {
            pResult = it;
            break;
        }
    }
    return pResult;
}

void ANTEntityManager::ReserveEnemyType(TINT a_iKey, TINT a_iCount, TBOOL a_bAdd)
{
    TUnk7F0805A8Tree::Iterator it;
    it = m_oTree.Find(a_iKey);
    if (it != m_oTree.End()) {
        if (a_bAdd) {
            AEntityTypeCount &rData = it->m_Second;
            rData.m_iCount += a_iCount;
        } else {
            AEntityTypeCount &rData = it->m_Second;
            if (rData.m_iCount < a_iCount)
                rData.m_iCount = a_iCount;
        }
        AEntityTypeCount &rData = it->m_Second;
        rData.m_iTotal += a_iCount;
    } else {
        AEntityTypeCount data;
        data.m_iCount = a_iCount;
        data.m_iTotal = a_iCount;
        m_oTree.Insert(a_iKey, data);
    }
}

void ANTEntityManager::CreateReservedEnemies()
{
    TUnk7F0805A8Tree::Iterator it;
    TUnk7F0805A8Tree::Iterator end = m_oTree.End();
    AEnemyManager *pUnk = AEnemyManager::ms_pSingleton;
    it = m_oTree.Begin();
    while (it != end) {
        GetEnemyClass(it->m_First);
        pUnk->CreateEnemies(it->m_First, it->m_Second.m_iCount);
        ++it;
    }
    m_oTree.Clear();
}

ANTWorldEntity *ANTEntityManager::FindEntity(const TPString8 &a_rName)
{
    return ANTWorldEntity::FindEntity(a_rName);
}

void ANTEntityManager::Unk7F081A60(TMatrix44 &a_rMatrix) {}

TFLOAT ANTEntityManager::UnkStripped04() { return 6.0f; }
TFLOAT ANTEntityManager::UnkStripped05() { return 6.0f; }

void ANTEntityManager::SetPickupsFrozen(TINT a_iUnk)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->GetClass()->IsA(&APickup2::ms_oClass) && it->TestEntityBits(4))
            ((APickup2 *)(ANTWorldEntity *)it)->SetPickupFrozen(a_iUnk);
    }
}
