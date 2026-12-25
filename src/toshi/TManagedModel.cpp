// Unit 0x7F2A4778-0x7F2A49DC (was part of toshi/TCameraObject.cpp):
// TManagedModel (include/toshi/TManagedModel.h).

#include <new>
#include "toshi/TManagedModel.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TModel.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderName.h"

TManagedModel::TManagedModel()
{
    m_pModel = TNULL;
}

TManagedModel::~TManagedModel()
{
    Destroy();
}

TBOOL TManagedModel::Create(const TCHAR *a_szFileName)
{
    TINT iLength = TStringManager::String8Length(a_szFileName);

    if (a_szFileName[iLength - 3] == 't' && a_szFileName[iLength - 2] == 'r' &&
        (a_szFileName[iLength - 1] == 'b' || a_szFileName[iLength - 1] == 'z'))
        return CreateFromTRB(a_szFileName);

    m_pModel = TRenderInterface::GetSingleton()->CreateModel(a_szFileName, 1);
    if (m_pModel == TNULL)
        return TFALSE;
    return TTRUE;
}

TBOOL TManagedModel::Create2(void *a_pUnk)
{
    m_pModel = TRenderInterface::GetSingleton()->CreateModel2(a_pUnk, 1);
    if (m_pModel == TNULL)
        return TFALSE;
    return TTRUE;
}

TBOOL TManagedModel::CreateFromTRB(const TCHAR *a_szFileName)
{
    m_pModel = TRenderInterface::GetSingleton()->CreateModelTRB(a_szFileName, 1);
    if (m_pModel == TNULL)
        return TFALSE;
    return TTRUE;
}

TBOOL TManagedModel::SetModel(TModel *a_pModel)
{
    m_pModel = a_pModel;
    return TTRUE;
}

void TManagedModel::Destroy()
{
    if (m_pModel) {
        m_pModel->Delete();
        m_pModel = TNULL;
    }
}

TModelSceneObject *TManagedModel::CreateSceneObject(const TCHAR *a_szName)
{
    TModelSceneObject *pSceneObject = new TModelSceneObject();
    pSceneObject->Create(this);
    return pSceneObject;
}
