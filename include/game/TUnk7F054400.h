#ifndef GAME_TUNK7F054400_H
#define GAME_TUNK7F054400_H

#include "game/AModelInstance.h"
#include "toshi/TVector4.h"

class TModelInstance;

// The user data of a model instance's custom render callback (RenderModelCallback):
// AModelInstance's 0x90 and 0x94, its scale vector (m_vUnk20) and itself.
class TUnk7F054400 {
public:
    TVector4 *m_pScale;       // 0x0
    AModelInstance *m_pModel; // 0x4
};

// The two custom render callbacks RenderModelCallback chooses between by the
// model's flag 8 (a TModelInstance's m_fnCustomRenderCb gets the instance
// and the user data). Their symbols still name them as AModelLighting
// members, an earlier guess.
void RenderSkinInTwoPasses(TModelInstance *a_pInstance, TUnk7F054400 *a_pData)
    __asm__("RenderSkinInTwoPasses__14AModelLightingP12TUnk7F054400");
void RenderWithSkin(TModelInstance *a_pInstance, TUnk7F054400 *a_pData)
    __asm__("RenderWithSkin__14AModelLightingP12TUnk7F054400");

#endif
