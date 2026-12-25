// Unit 0x7F060BF0-0x7F060D94.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "game/AMaterialLibraryManagerList.h"

AMaterialLibraryManagerList *AMaterialLibraryManagerList::ms_pSingleton = TNULL;
TINT AMaterialLibraryManagerList::ms_iTextureNameCheck = 0;

// --- The scene loader: the graphics files and their textures.

// The list's instances, written after the loader's functions as in the original.
template<> void T2DList<AMaterialLibrary>::PushBack(AMaterialLibrary *a_pItem);
template<> T2DList<AMaterialLibrary>::Iterator T2DList<AMaterialLibrary>::Begin() const;
template<> T2DList<AMaterialLibrary>::Iterator T2DList<AMaterialLibrary>::End() const;

AMaterialLibrary *AMaterialLibraryManagerList::LoadTextures(TTRB *a_pTRB, const TCHAR *a_szName)
{
    AMaterialLibrary *pFile = new AMaterialLibrary;
    pFile->m_oName = a_szName;
    if (pFile->Load(a_pTRB) == TFALSE) {
        delete pFile;
        pFile = TNULL;
    }
    m_oFiles.PushBack(pFile);
    return pFile;
}

AMaterialLibraryTexture *AMaterialLibraryManagerList::FindTexture(const TCHAR *a_szName, AMaterialLibrary **a_ppFile, TINT *a_piIndex)
{
    T2DList<AMaterialLibrary>::Iterator it = m_oFiles.Begin();
    while (it != m_oFiles.End()) {
        AMaterialLibrary *pFile = it;
        TINT iIndex = pFile->FindTextureIndex(a_szName);
        if (iIndex != -1) {
            AMaterialLibraryTexture *pTexture = pFile->GetTextureAt(iIndex);
            if (a_ppFile != TNULL)
                *a_ppFile = pFile;
            if (a_piIndex != TNULL)
                *a_piIndex = iIndex;
            return pTexture;
        }
        ++it;
    }
    return TNULL;
}

template<> void T2DList<AMaterialLibrary>::PushBack(AMaterialLibrary *a_pItem)
{
    T2DList<AMaterialLibrary>::Node *pRoot = static_cast<T2DList<AMaterialLibrary>::Node *>(&m_oRoot);
    a_pItem->InsertBefore(pRoot);
}

template<> T2DList<AMaterialLibrary>::Iterator T2DList<AMaterialLibrary>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template<> T2DList<AMaterialLibrary>::Iterator T2DList<AMaterialLibrary>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
