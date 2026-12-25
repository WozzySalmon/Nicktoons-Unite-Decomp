// Unit 0x7F021D50-0x7F022AB0: AAnimatableObjectType (split from game/AAnimatableObjectManager.cpp).
#include <new>
#include "game/AAnimationBreakpoint.h"
#include "game/AAnimationBreakpointSound.h"
#include "game/AApplication.h"
#include "game/AAnimatableObjectType.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
#include "game/ATimmyWeapon.h"
#include "game/ANamedAnimationSet.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "toshi/TFile.h"
#include "toshi/TManagedModel.h"
#include "toshi/TModel.h"
#include "toshi/T2DList.h"

// The pooled property names, filled in by TPString8Initialiser tables.
extern TPString8 g_strInclude __asm__("g_strInclude");
extern TPString8 g_strName __asm__("g_strName");
extern TPString8 g_strNamedAnimation __asm__("g_strModel");
extern TPString8 g_strNamedAnimationSet __asm__("g_strNamedAnimationSet");
extern TPString8 g_strSound __asm__("g_strSound");
extern TPString8 g_strType __asm__("g_strType");
extern TPString8 g_strTime __asm__("g_strTime");
extern TPString8 g_strAnimatableObjectType __asm__("g_strAnimatableObjectType");

template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::PushBack(const TRef<ANamedAnimationSet> &a_rItem);
template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::Clear();

AAnimatableObjectType::AAnimatableObjectType()
{
    m_pModel = TNULL;
}

AAnimatableObjectType::~AAnimatableObjectType()
{
    ClearSets();
}

// The model and model type folders.
const TCHAR *g_szModelsFolder __asm__("g_szModelsFolder") = "data\\models\\";
const TCHAR *g_szModelTypeFolder __asm__("g_szModelTypeFolder") = "data\\modeltypes\\";

TBOOL AAnimatableObjectType::Load(TFile *a_pFile, const TCHAR *a_szName)
{
    TTRB oTrb;
    if (oTrb.Load(a_pFile, 0) != TTRB::ERROR_OK)
        return TFALSE;
    void *pSymbol = oTrb.GetSymbolAddress("Main");
    if (pSymbol == TNULL)
        return TFALSE;
    PProperties oProps;
    AModelManager *pModels = AModelManager::ms_pModelManager;
    if (((const TString8 *)m_strName)->Length() <= 0)
        m_strName = TPString8::Create(TStringPools::GetTPString8Pool(), a_szName, 0);
    if (PProperties::LoadFromSymbol(pSymbol, oProps)) {
        PProperties *pType = oProps.GetPropertiesNamed(g_strAnimatableObjectType);
        TPString8 strName;
        pType->GetRequiredPropertyValue(strName, g_strName);
        {
            TPString8 strModel = strName;
            pType->GetOptionalPropertyValue(strModel, g_strNamedAnimation);
            TString8 strPath;
            strPath.Format("%s", strModel.GetString8().m_pBuffer);
            TPString8 strPooled;
            strPooled = TPString8::Create(TStringPools::GetTPString8Pool(), strPath, 0);
            m_pModel = pModels->FindModel(TString8(strPooled.GetString8().m_pBuffer, 0));
        }
        TBOOL bFound = TFALSE;
        PProperties *pSet;
        TQList<PProperty>::Iterator it(pType->m_llProperties.Begin());
        TPString8 strInclude;
        if (pType->GetOptionalPropertyValue(strInclude, g_strInclude)) {
            TString8 strPath;
            strPath.Format("%s%s.ini", g_szModelTypeFolder, strInclude.GetString8().m_pBuffer);
            PPropertyReader oReader;
            PProperties oIncluded;
            if (oReader.Load(strPath, oIncluded, TFALSE)) {
                it = oIncluded.m_llProperties.Begin();
                while ((pSet = oIncluded.GetNextProperties(g_strNamedAnimationSet, (void **)&it)) != TNULL) {
                    CreateSet(pSet);
                    bFound = TTRUE;
                }
                it = oIncluded.m_llProperties.Begin();
            }
        }
        it = pType->m_llProperties.Begin();
        while ((pSet = pType->GetNextProperties(g_strNamedAnimationSet, (void **)&it)) != TNULL) {
            CreateSet(pSet);
            bFound = TTRUE;
        }
        if (!bFound)
            CreateSet(TNULL);
    } else {
        TString8 strPath;
        strPath.Format("%s%s", g_szModelsFolder, m_strName.GetString8().m_pBuffer);
        TPString8 strPooled;
        strPooled = TPString8::Create(TStringPools::GetTPString8Pool(), strPath, 0);
        m_pModel = pModels->FindModel(TString8(strPooled.GetString8().m_pBuffer, 0));
        CreateSet(TNULL);
    }
    return TTRUE;
}

// The original's .rodata has this format and a 0.0f after Load's,
// from functions the linker stripped.
static TSTRIPPED const TCHAR *AAnimatableObjectType_StrippedFormat()
{
    return "%s.trb";
}

static TSTRIPPED TFLOAT AAnimatableObjectType_StrippedZero()
{
    return 0.0f;
}

TBOOL AAnimatableObjectType::CreateSet(PProperties *a_pProperties)
{
    TSkeleton *pSkeleton = m_pModel->m_pModel->GetModel()->m_pSkeleton;
    TRef<ANamedAnimationSet> oSet;

    if (a_pProperties != TNULL) {
        TPString8 strName;
        a_pProperties->GetRequiredPropertyValue(strName, g_strName);
        oSet = FindSet(&strName);
    }
    if (IsSameSet(TNULL, oSet)) {
        oSet = new ANamedAnimationSet(&g_oGlobalAllocator);
        m_oSets.PushBack(oSet);
    }
    if (a_pProperties != TNULL)
        return oSet->Create(a_pProperties, pSkeleton);
    return TTRUE;
}

void AAnimatableObjectType::ClearSets()
{
    for (TINT i = 0; i < m_oSets.Size(); i++) {
    }
    m_oSets.Clear();
}

TRef<ANamedAnimationSet> AAnimatableObjectType::GetFirstSet()
{
    return TRef<ANamedAnimationSet>(m_oSets.m_aItems[0]);
}

AAnimatableObjectType::SetRef AAnimatableObjectType::FindSet(const TPString8 *a_pName)
{
    // Never read: the original still stores its two zeros (index and
    // vector) on entry.
    TUnk7F021D50Sets::Iterator it;
    for (TINT i = 0; i < m_oSets.Size(); i++) {
        TRef<ANamedAnimationSet> *pItems = m_oSets.m_aItems;
        if (pItems[i]->m_strName == *a_pName)
            return pItems[i];
    }
    return SetRef();
}

TBOOL IsSameSet(ANamedAnimationSet *a_pSet, const TRef<ANamedAnimationSet> &a_rRef)
{
    return a_rRef.Get() == a_pSet;
}

template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::PushBack(const TRef<ANamedAnimationSet> &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = TRef<ANamedAnimationSet>((ANamedAnimationSet *)TNULL);
    m_iNumElements = 0;
}
