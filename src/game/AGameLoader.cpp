// Unit 0x7F00FCD0-0x7F010164: AGameLoader (include/game/AGameLoader.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TGCBuffer.h"
#include "game/AGameLoader.h"
#include "game/AApplication.h"
#include "game/AAIWaypoint.h"
#include "game/ADeathZone.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AFrontEndMovieState.h"
#include "game/AFrontEndPreLevelMovieState.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "game/ANickToonsWorldState.h"
#include "game/AShieldTimmy.h"
#include "game/AModelManager.h"
#include "game/AMusicManager.h"
#include "game/AWeaponManager.h"
#include "game/ALevelPieceManager.h"
#include "game/TLevelEntry.h"

TDEFINE_CLASS_NORUNTIME(AGameLoader, TObject, 0x10000, 1);

// Other units' functions, named after their addresses.
void InitNodePool() __asm__("InitNodePool__Fv");
void DestroyNodePool() __asm__("DestroyNodePool__Fv");
void CreateSparkPool();
void DestroySparkPool();
void CreateRefPool() __asm__("CreateRefPool__Fv");
void DestroyRefPool() __asm__("DestroyRefPool__Fv");
void CreateStreamPools() __asm__("CreateStreamPools__Fv");
void DestroyStreamPools() __asm__("DestroyStreamPools__Fv");

// AAIMoveProbe.cpp's collision cache (g_pCollisionCache).
class ACollisionCacheResetView {
public:
    void Clear() __asm__("Clear__17ACollisionHitPool");

    static ACollisionCacheResetView *ms_pSingleton __asm__("g_pCollisionCache");
};

void AGameLoader::Unk7F00FCF4()
{
}

void AGameLoader::Unk7F00FCF8()
{
}

void AGameLoader::StartFrontEnd()
{
    AGameStateController::ms_pSingleton->Unk7F011918(new AFrontEndMovieState());
}

void AGameLoader::LoadLevel(const void *a_pLevel)
{
    AGameStateController::ms_pSingleton->Shutdown();
    g_oTheApp.IsUnkReady();
    CreateLevelPools();
    AWeaponManager::ms_pSingleton->LoadFromSave(g_oTheApp.m_pProgress);
    ALoadingScreenState *pState = new ALoadingScreenState((void *)a_pLevel, 1, &ANickToonsWorldState::ms_oClass);
    AGUISystemView::ms_pSingleton->m_pUnk38->ValidateAll();
    AGameStateController::ms_pSingleton->Unk7F011918(pState);
}

void AGameLoader::CreateLevelPools()
{
    ADeathZone::CreateVictims();
    InitNodePool();
    CreateSparkPool();
    ATimmySparkList::CreatePool();
    CreateRefPool();
    CreateStreamPools();
}

void AGameLoader::DestroyLevelPools()
{
    ADeathZone::DeleteVictims();
    ACollisionCacheResetView::ms_pSingleton->Clear();
    AAIWaypoint::sm_FreeList.DeleteAll();
    DestroyNodePool();
    ATimmySparkList::DestroyPool();
    DestroySparkPool();
    TGCBuffer::Unk7F2B3964();
    DestroyRefPool();
    DestroyStreamPools();
}

void AGameLoader::EndLevel(TINT a_iLevel, TBOOL a_bUnk)
{
    AAssetStreaming *pJobs = AAssetStreaming::ms_pSingleton;
    pJobs->m_iCancelled = 1;
    while (pJobs->HasJobs())
        pJobs->RunJobs();

    AModelManager *pModels = AModelManager::ms_pUnk801958A0;
    while (pModels->UpdateLoading())
        ;

    ALevelPieceManager *pUnk = ALevelPieceManager::ms_pSingleton;
    while (pUnk->UpdateLoading())
        ;

    AGameStateController::ms_pSingleton->Shutdown();
    g_oTheApp.IsUnkReady();
    AGUISystemView::ms_pSingleton->Shutdown();

    while (AMusicManager::ms_pSingleton->IsBusy())
        AMusicManager::ms_pSingleton->Update(1.0f);

    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();

    DestroyLevelPools();
    ARenderer::ms_pSingleton->Unk7F057484();
    AGUISystemView::ms_pSingleton->m_pUnk38->ValidateAll();

    if (a_bUnk) {
        g_oTheApp.m_pProgress->m_aUnk00[3] |= 1;
        AFrontEndPreLevelMovieState *pMovie = new AFrontEndPreLevelMovieState(TTRUE);
        pMovie->SetLevel(0x12);
        AGameStateController::ms_pSingleton->Unk7F011918(pMovie);
        return;
    }

    switch (a_iLevel) {
    case 0x12:
        AGameStateController::ms_pSingleton->Unk7F011918(new AFrontEndMainMenuState());
        break;
    case 0x11:
    case 4: {
        AFrontEndPreLevelMovieState *pMovie = new AFrontEndPreLevelMovieState(TFALSE);
        pMovie->SetLevel(a_iLevel);
        AGameStateController::ms_pSingleton->Unk7F011918(pMovie);
        break;
    }
    default:
        LoadLevel(GetLevelEntry(a_iLevel));
        break;
    }
}

// The original's .rodata has a -1.0f after the 1.0f above that no function
// in this unit uses: a function removed by the linker left it behind.
static TSTRIPPED TFLOAT AGameLoader_StrippedConstant() { return -1.0f; }
