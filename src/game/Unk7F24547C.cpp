// Unit 0x7F24547C-0x7F245558: the reader of a TPL file in memory
// (include/game/TUnk7F24547C.h). No data but "bad_alloc".

#include <new>
#include "game/TUnk7F24547C.h"

void *TUnk7F24547C::GetImageHeader(TINT a_iImage)
{
    return Resolve((const TINT *)GetImageEntry(a_iImage));
}

void *TUnk7F24547C::GetBase()
{
    return m_pFile;
}

void *TUnk7F24547C::GetImageTable()
{
    return (TUINT8 *)m_pFile + *(TINT *)((TUINT8 *)GetBase() + 8);
}

void *TUnk7F24547C::GetImageEntry(TINT a_iImage)
{
    return (TUINT8 *)GetImageTable() + a_iImage * 8;
}

void *TUnk7F24547C::Resolve(const TINT *a_pOffset)
{
    TINT iOffset = *a_pOffset;
    return iOffset != 0 ? (TUINT8 *)m_pFile + iOffset : TNULL;
}

void *TUnk7F24547C::GetImageData(const void *a_pImageHeader)
{
    return (TUINT8 *)m_pFile + *(TINT *)((const TUINT8 *)a_pImageHeader + 8);
}
