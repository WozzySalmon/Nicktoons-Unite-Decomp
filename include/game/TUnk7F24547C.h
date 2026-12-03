#ifndef GAME_TUNK7F24547C_H
#define GAME_TUNK7F24547C_H

#include "toshi/Defines.h"

// A view of a GameCube TPL file (a texture palette) held in memory: the
// first word of the object points at the file. The file starts with a
// magic, the image count and the offset of the image table (at 8); the
// table has 8 bytes per image (the offsets of its header and of its
// palette header) and an image header holds the offset of the image data
// at 8. Code in game/Unk7F24547C.cpp; the save game code uses it to read
// the memory card's icon and banner (game/Unk7F240B04.cpp).
class TUnk7F24547C {
public:
    // The header of image a_iImage (TNULL if there is none).
    void *GetImageHeader(TINT a_iImage);
    // The data of an image, from its header.
    void *GetImageData(const void *a_pImageHeader);
    void *GetBase();
    void *GetImageTable();
    void *GetImageEntry(TINT a_iImage);
    // The file's address plus the offset at *a_pOffset (TNULL for offset 0).
    void *Resolve(const TINT *a_pOffset);

    void *m_pFile; // 0x0
};

#endif
