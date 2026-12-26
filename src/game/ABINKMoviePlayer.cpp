// Unit 0x7F0516D4-0x7F052674 (split from game/AMoviePlayer.cpp): the Bink
// movie player (OpenBarnyard's ABINKMoviePlayer, include/game/ABINKMoviePlayer.h).
// It decodes each frame into a 1024x512 texture and draws it over the whole
// screen with the sprite shader. The Bink functions are RAD's library, called
// by address.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/ABINKMoviePlayer.h"
#include "toshi/TUtil.h"
#include "toshi/TString8.h"
#include "toshi/TFile.h"
#include "toshi/TViewport.h"
#include "toshi/TGUIColour.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TStringManager.h"
#include "game/ASpriteShader.h"
#include "game/ASpriteMaterial.h"
#include "game/TLoadingCallback.h"
#include "game/TResetMonitor.h"
#include <string.h>
#include "dolphin/ar.h"
#include "dolphin/gxenum.h"

// RAD's Bink library (in .vmtext after the game code).
extern "C" {
void BinkSetMemory(void *(*a_pAlloc)(TUINT), void (*a_pFree)(void *)) __asm__("fn_7F2C1714");
TINT BinkSoundUseAX(void *a_pCallbacks) __asm__("fn_7F2BE5C0");
TINT BinkSetSoundSystem(TINT (*a_pOpen)(void *), void *a_pParam) __asm__("fn_7F2BE688");
HBINK BinkOpen(const TCHAR *a_szName, TUINT32 a_uiFlags) __asm__("fn_7F2BEE78");
const TCHAR *BinkGetError() __asm__("fn_7F2BE67C");
void BinkSetSoundTrack(TUINT32 a_uiTotalTracks, TUINT32 *a_puiTrackIDs) __asm__("fn_7F2BEC38");
void BinkClose(HBINK a_hBink) __asm__("fn_7F2C0FF0");
TINT BinkDoFrame(HBINK a_hBink) __asm__("fn_7F2C04A0");
TINT BinkCopyToBufferRect(HBINK a_hBink, void *a_pDest, TINT a_iDestPitch, TUINT32 a_uiDestHeight, TUINT32 a_uiDestX,
                          TUINT32 a_uiDestY, TUINT32 a_uiSrcX, TUINT32 a_uiSrcY, TUINT32 a_uiSrcW, TUINT32 a_uiSrcH,
                          TUINT32 a_uiFlags) __asm__("fn_7F2BFD5C");
void BinkNextFrame(HBINK a_hBink) __asm__("fn_7F2C0AA8");
TINT BinkWait(HBINK a_hBink) __asm__("fn_7F2C1200");
void BinkService(HBINK a_hBink) __asm__("fn_7F2C14A0");
TINT BinkPause(HBINK a_hBink, TINT a_iPause) __asm__("fn_7F2C13C0");
void BinkGoto(HBINK a_hBink, TUINT32 a_uiFrame, TINT a_iFlags) __asm__("fn_7F2C0DB4");
void BinkSetVolume(HBINK a_hBink, TUINT32 a_uiTrackID, TINT a_iVolume) __asm__("fn_7F2C151C");
void BinkSetSoundOnOff(HBINK a_hBink, TINT a_iOnOff) __asm__("fn_7F2C15A0");
}

// The memory functions of Bink's AX sound system call these two of the
// SDK (in main's .text; they look like ARAlloc and ARFree, which frees the
// last block and takes an optional pointer for its length).

void *BinkAlloc(TUINT a_uiSize);
void BinkFree(void *a_pMem);
void *BinkSoundAlloc(TUINT a_uiSize);
void BinkSoundFree(void *a_pMem);

AMoviePlayer *ABINKMoviePlayer::Create()
{
    return new ABINKMoviePlayer();
}

ABINKMoviePlayer::ABINKMoviePlayer()
{
    m_iVolume = 0x8000;
    m_bIsPlaying = TFALSE;
    m_bIsPaused = TFALSE;
    m_bLoop = TFALSE;
    m_hBink = TNULL;
    m_iFrame = 0;
    m_pTexture = TNULL;
    m_pMaterial = TNULL;
    m_pViewport = TNULL;
    TUtil::MemSet(m_szMovieName, 0, sizeof(m_szMovieName));
}

ABINKMoviePlayer::~ABINKMoviePlayer()
{
}

TBOOL ABINKMoviePlayer::OnCreate()
{
    BinkSetMemory(BinkAlloc, BinkFree);
    m_apSoundFuncs[0] = BinkSoundAlloc;
    m_apSoundFuncs[1] = BinkSoundFree;
    BinkSetSoundSystem(BinkSoundUseAX, m_apSoundFuncs);
    return AMoviePlayer::OnCreate();
}

void ABINKMoviePlayer::OnDestroy()
{
    if (IsMoviePlaying() == TTRUE)
        CloseMovie();
    AMoviePlayer::OnDestroy();
}

TBOOL ABINKMoviePlayer::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (IsMoviePlaying() == TTRUE && IsMoviePaused() == TFALSE) {
        if (m_bLoop == TTRUE && m_iFrame == m_hBink->Frames)
            ThrowEvent(TTRUE);

        if (m_bLoop == TFALSE && m_iFrame == m_hBink->Frames) {
            CloseMovie();
            ThrowEvent(TFALSE);
        } else {
            BinkService(m_hBink);
            if (BinkWait(m_hBink) == 0 && m_bIsHidden == TFALSE)
                DecodeFrame();
        }
    }
    return AMoviePlayer::OnUpdate(a_fDeltaTime);
}

void ABINKMoviePlayer::Render(TFLOAT a_fDeltaTime)
{
    if (IsMoviePlaying() == TTRUE) {
        TRenderInterface *pRenderer = TRenderInterface::ms_pSingleton;
        TViewport *pViewport = m_pViewport;
        TRenderContext *pOldContext = pRenderer->GetCurrentContext();
        pRenderer->SetCurrentContext(pViewport->m_pRenderCtx);
        pViewport->m_pRenderCtx->m_AmbientColor.Set(1.0f, 1.0f, 1.0f, 0.0f);
        pViewport->Begin();
        BeginRender(pViewport);
        DrawMovie(pViewport);
        EndRender(pViewport);
        pViewport->End();
        pRenderer->BeginEndSceneHAL();
        pRenderer->SetCurrentContext(pOldContext);
    }
}

TBOOL ABINKMoviePlayer::BeginRender(TViewport *a_pViewport)
{
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    ASpriteShader *pShader = ASpriteShader::ms_pSingleton;
    TFLOAT fScaleX = a_pViewport->GetWidth() * (1.0f / 640.0f);
    TFLOAT fScaleY = a_pViewport->GetHeight() * (1.0f / 448.0f);
    TRenderContext::PROJECTIONPARAMS oParams;
    oParams.m_Proj.x = fScaleX;
    oParams.m_Proj.y = fScaleY;
    oParams.m_Centre.x = 0.0f;
    oParams.m_Centre.y = 0.0f;
    oParams.m_fNearClip = -20.0f;
    oParams.m_fFarClip = 0.0f;
    pContext->SetCameraMode(1);
    pContext->SetProjectionParams(oParams);
    pContext->Update();
    pContext->SetModelViewMatrix(TMatrix44::IDENTITY);
    pShader->SetMaterial(TNULL);
    pShader->BeginMeshGeneration();
    return TTRUE;
}

TBOOL ABINKMoviePlayer::EndRender(TViewport *a_pViewport)
{
    TRenderInterface *pRenderer = TRenderInterface::ms_pSingleton;
    ASpriteShader::ms_pSingleton->EndMeshGeneration();
    pRenderer->BeginEndSceneHAL();
    return TTRUE;
}

TBOOL ABINKMoviePlayer::DrawMovie(TViewport *a_pViewport)
{
    if (IsMoviePlaying()) {
        ASpriteShader *pShader = ASpriteShader::ms_pSingleton;
        // Opaque white, built as a temporary in the call (ProDG takes the
        // address of a temporary): the shader's vtable is loaded before the
        // colour's stores, as in the original.
        pShader->SetColour(&TGUIColour(0xFFFFFFFF, TGUIColour::ARGB));
        for (TINT i = 0; i < 6; i++) {
            TVector2 vPos1 = m_oRect.Pos1;
            TVector2 vPos2 = m_oRect.Pos2;
            TVector2 vUV1 = m_oRect.UV1;
            TVector2 vUV2 = m_oRect.UV2;
            pShader->SetMaterial(m_oRect.pMaterial);
            pShader->RenderRectangle(vPos1.x, vPos1.y, vPos2.x, vPos2.y, -10.0f, vUV1.x, vUV1.y, vUV2.x, vUV2.y);
        }
    }
    return TTRUE;
}

TBOOL ABINKMoviePlayer::CreateSurfaces()
{
    // DEADLOCAL: 32 bytes of the original's frame that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused1;
    TVector4 vUnused2;
    ASpriteShader *pShader = ASpriteShader::ms_pSingleton;
    m_pTexture = ((TRenderGCInterface *)TRenderInterface::ms_pSingleton)->m_p6B4->CreateTexture(GX_TF_RGBA8, GX_TL_RGB565, 1024, 512, 8, 0, TNULL, TNULL, TNULL);
    m_pMaterial = (ASpriteMaterial *)pShader->CreateMaterial(TNULL);
    m_pMaterial->Create();
    m_pMaterial->m_pTextures[0] = m_pTexture;
    m_pMaterial->SetBlendMode(ASpriteMaterial::BLENDMODE_OPAQUE);
    m_oRect.Pos1.x = 0.0f;
    m_oRect.Pos1.y = 0.0f;
    m_oRect.UV1.x = 0.0f;
    m_oRect.UV1.y = 0.0f;
    m_oRect.Pos2.x = 640.0f;
    m_oRect.Pos2.y = 448.0f;
    m_oRect.UV2.x = 640.0f / 1024.0f;
    m_oRect.UV2.y = 448.0f / 512.0f;
    m_oRect.pTexture = m_pTexture;
    m_oRect.pMaterial = m_pMaterial;
    m_pViewport = new TViewport(TTRUE);
    // The display size (width and height as the first two words).
    const TINT *piMode = (const TINT *)TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    m_pViewport->SetX(0.0f);
    m_pViewport->SetY(0.0f);
    m_pViewport->SetWidth(piMode[0]);
    m_pViewport->SetHeight(piMode[1]);
    m_pViewport->SetMinZ(0.0f);
    m_pViewport->SetMaxZ(1.0f);
    m_pViewport->SetBackgroundColor(0, 0, 0, 0xFF);
    m_pViewport->AllowBackgroundClear(TFALSE);
    m_pViewport->AllowDepthClear(TTRUE);
    return TTRUE;
}

void ABINKMoviePlayer::DestroySurfaces()
{
    if (m_pTexture) {
        m_pTexture->DestroySelf();
        m_pTexture = TNULL;
        m_oRect.pTexture = TNULL;
    }
    if (m_pMaterial) {
        m_pMaterial->SetTexture(0, TNULL);
        ASpriteMaterial *pMaterial = m_pMaterial;
        pMaterial->OnDestroy();
        delete pMaterial;
        m_pMaterial = TNULL;
        m_oRect.pMaterial = TNULL;
    }
    if (m_pViewport) {
        delete m_pViewport;
        m_pViewport = TNULL;
    }
}

void ABINKMoviePlayer::GoToFrame(TUINT32 a_uiFrame)
{
    TString8 strName(m_szMovieName, TNULL);
    PlayMovie(strName.m_pBuffer, m_eFlags, m_fVolume);
    if (m_hBink) {
        m_iFrame = a_uiFrame;
        BinkGoto(m_hBink, a_uiFrame, 1);
    }
}

TBOOL ABINKMoviePlayer::PlayMovie(const TCHAR *a_szName, PLAYFLAGS a_eFlags, TFLOAT a_fVolume)
{
    m_eFlags = a_eFlags;
    m_fVolume = a_fVolume;

    if (IsMoviePlaying() == TTRUE) {
        CloseMovie();
        TUtil::MemSet(m_szMovieName, 0, sizeof(m_szMovieName));
    }

    if (CreateSurfaces() && a_szName) {
        TCHAR szFileName[0x100];
        strcpy(m_szMovieName, a_szName);
        GetMovieFileName(szFileName);
        m_iFrame = 0;
        TLoadingCallback::ms_pInstance->RunCallback();
        TResetMonitor::ms_pSingleton->CheckReset(1);

        TFile *pFile = TFile::Create(TString8(szFileName, TNULL), TFILEMODE_READ);
        if (pFile) {
            TUINT8 aHeader[8];
            pFile->Read(aHeader, sizeof(aHeader));
            TFile::Destroy(pFile);
        }

        m_hBink = BinkOpen(szFileName, 0);
        TResetMonitor::ms_pSingleton->CheckReset(0);

        if (m_hBink) {
            Mute((a_eFlags >> 1) & 1);
            m_bLoop = a_eFlags & 1;
            m_bIsHidden = TFALSE;
            m_bIsPaused = TFALSE;
            m_bIsPlaying = TTRUE;
            TUINT32 uiTrack = 1;
            BinkSetSoundTrack(1, &uiTrack);
            SetVolume(a_fVolume);
            return TTRUE;
        }

        BinkGetError();
    }

    return TFALSE;
}

void ABINKMoviePlayer::StopMovie()
{
    CloseMovie();
    ThrowEvent(2);
}

void ABINKMoviePlayer::PauseMovie(TBOOL a_bPause)
{
    if (a_bPause != m_bIsPaused) {
        HBINK hBink = m_hBink;
        TBOOL bPause;
        if (a_bPause)
            bPause = TTRUE;
        else
            bPause = TFALSE;
        BinkPause(hBink, bPause);
        m_bIsPaused = a_bPause;
    }
}

void ABINKMoviePlayer::SoundOff()
{
    if (m_hBink)
        BinkSetSoundOnOff(m_hBink, 0);
}

void ABINKMoviePlayer::SoundOn()
{
    if (m_hBink)
        BinkSetSoundOnOff(m_hBink, 1);
}

void ABINKMoviePlayer::CloseMovie()
{
    if (m_hBink) {
        BinkClose(m_hBink);
        m_hBink = TNULL;
    }
    DestroySurfaces();
    m_bIsPlaying = TFALSE;
    m_bIsPaused = TFALSE;
    m_bIsHidden = TTRUE;
}

TBOOL ABINKMoviePlayer::DecodeFrame()
{
    BinkDoFrame(m_hBink);
    TTextureResourceHAL *pTexture = m_oRect.pTexture;
    // What TTextureResourceHAL::LockAllMips fills in: the data, the number of mip
    // levels and the data of each level.
    struct {
        void *pData;
        TUINT32 uiLevels;
        void *apLevels[6];
    } oLock;
    pTexture->LockAllMips(&oLock);
    void *pPixels = oLock.pData;
    BinkCopyToBufferRect(m_hBink, pPixels, 0x1000, 0x1C0, 0, 0, 0, 0, 640, 448, 3);
    pTexture->Unlock();
    m_iFrame++;
    BinkNextFrame(m_hBink);
    return TTRUE;
}

void ABINKMoviePlayer::GetMovieFileName(void *a_pFileName)
{
    TStringManager::Unk80007FF0((TCHAR *)a_pFileName, "Data/Movies/%s.bik", m_szMovieName);
}

// BinkSetVolume wants a track's ID (trackIDs[trackindexes[i]]), but the original gives
// it the index, here and in SetVolume.
void ABINKMoviePlayer::Mute(TBOOL a_bMute)
{
    if (a_bMute == TTRUE) {
        for (TINT i = 0; i < m_hBink->NumTracks; i++)
            BinkSetVolume(m_hBink, m_hBink->trackindexes[i], 0);
    } else {
        for (TINT i = 0; i < m_hBink->NumTracks; i++)
            BinkSetVolume(m_hBink, m_hBink->trackindexes[i], 0x8000);
    }
    m_bIsMuted = a_bMute;
}

// The name is a guess. The conversion of the volume to an integer stays in the
// loop call below, so loop.c moves it behind the first loop test.
static inline TFLOAT GetTrackVolume(TFLOAT a_fVolume, TINT a_iMaxVolume)
{
    return a_fVolume * a_iMaxVolume;
}

void ABINKMoviePlayer::SetVolume(TFLOAT a_fVolume)
{
    m_fVolume = a_fVolume;
    TFLOAT fVolume = GetTrackVolume(a_fVolume, 0x10000);
    for (TINT i = 0; i < m_hBink->NumTracks; i++)
        BinkSetVolume(m_hBink, m_hBink->trackindexes[i], (TINT)fVolume);
}

void *BinkAlloc(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

void BinkFree(void *a_pMem)
{
    TFree(a_pMem);
}

void *BinkSoundAlloc(TUINT a_uiSize)
{
    return (void *)ARAlloc(a_uiSize);
}

void BinkSoundFree(void *a_pMem)
{
    ARFree(TNULL);
}
