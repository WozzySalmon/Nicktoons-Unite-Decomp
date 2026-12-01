// Unit 0x7F00FCD0-0x7F010164: AGameLoader (include/game/AGameLoader.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TUnk7F2B38EC.h"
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
#include "game/TUnk7F05EF50.h"
#include "game/TUnk80195710.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195C50.h"

TDEFINE_CLASS_NORUNTIME(AGameLoader, TObject, 0x10000, 1);

// Other units' functions, named after their addresses.
void Unk7F13F0E4() __asm__("fn_7F13F0E4");
void Unk7F13F178() __asm__("fn_7F13F178");
void Unk7F1EF144() __asm__("fn_7F1EF144");
void Unk7F1EF1AC() __asm__("fn_7F1EF1AC");
void Unk7F025878() __asm__("fn_7F025878");
void Unk7F0258CC() __asm__("fn_7F0258CC");
void Unk7F1ABE3C() __asm__("fn_7F1ABE3C");
void Unk7F1ABF0C() __asm__("fn_7F1ABF0C");
const void *Unk7F06D3C0(TINT a_iLevel) __asm__("fn_7F06D3C0");
// Frees every node of a list (a T2DList template copy).
void Unk7F00FC28(T2GenericDList *a_pList) __asm__("fn_7F00FC28");

// The object in lbl_80195CD4 (its unit is still the original's code).
class TUnk80195CD4 {
public:
    void Unk7F062B1C() __asm__("fn_7F062B1C");

    static TUnk80195CD4 *ms_pSingleton __asm__("lbl_80195CD4");
};

void AGameLoader::Unk7F00FCF4()
{
}

void AGameLoader::Unk7F00FCF8()
{
}

void AGameLoader::Unk7F00FCFC()
{
    TUnk7F0115C4::ms_pSingleton->Unk7F011918(new AFrontEndMovieState());
}

void AGameLoader::Unk7F00FD48(const void *a_pLevel)
{
    TUnk7F0115C4::ms_pSingleton->Shutdown();
    g_oTheApp.IsUnkReady();
    Unk7F00FDDC();
    TUnk80195C40::ms_pSingleton->Unk7F1967B8(g_oTheApp.m_pUnk6C);
    ALoadingScreenState *pState = new ALoadingScreenState((void *)a_pLevel, 1, &ANickToonsWorldState::ms_oClass);
    TUnk801956D8::ms_pSingleton->m_pUnk38->Unk7F037188();
    TUnk7F0115C4::ms_pSingleton->Unk7F011918(pState);
}

void AGameLoader::Unk7F00FDDC()
{
    ADeathZone::Unk7F15E834();
    Unk7F13F0E4();
    Unk7F1EF144();
    TUnk7F1EF680List::Unk7F1EFD44();
    Unk7F025878();
    Unk7F1ABE3C();
}

void AGameLoader::Unk7F00FE10()
{
    ADeathZone::Unk7F15E88C();
    TUnk80195CD4::ms_pSingleton->Unk7F062B1C();
    Unk7F00FC28(&AAIWaypoint::sm_FreeList);
    Unk7F13F178();
    TUnk7F1EF680List::Unk7F1EFDAC();
    Unk7F1EF1AC();
    TUnk7F2B38EC::Unk7F2B3964();
    Unk7F0258CC();
    Unk7F1ABF0C();
}

void AGameLoader::Unk7F00FE58(TINT a_iLevel, TBOOL a_bUnk)
{
    TUnk80195F10 *pJobs = TUnk80195F10::ms_pSingleton;
    pJobs->m_iUnk414 = 1;
    while (pJobs->Unk7F23F120())
        pJobs->Unk7F23F04C();

    TUnk7F05EF50 *pModels = TUnk7F05EF50::ms_pUnk801958A0;
    while (pModels->Unk7F05F9DC())
        ;

    TUnk80195C50 *pUnk = TUnk80195C50::ms_pSingleton;
    while (pUnk->Unk7F1ABFCC())
        ;

    TUnk7F0115C4::ms_pSingleton->Shutdown();
    g_oTheApp.IsUnkReady();
    TUnk801956D8::ms_pSingleton->Shutdown();

    while (TUnk80195710::ms_pSingleton->IsBusy())
        TUnk80195710::ms_pSingleton->Update(1.0f);

    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();

    Unk7F00FE10();
    TUnk7F055728::ms_pSingleton->Unk7F057484();
    TUnk801956D8::ms_pSingleton->m_pUnk38->Unk7F037188();

    if (a_bUnk) {
        g_oTheApp.m_pUnk6C->m_aUnk00[3] |= 1;
        AFrontEndPreLevelMovieState *pMovie = new AFrontEndPreLevelMovieState(TTRUE);
        pMovie->SetLevel(0x12);
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMovie);
        return;
    }

    switch (a_iLevel) {
    case 0x12:
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(new AFrontEndMainMenuState());
        break;
    case 0x11:
    case 4: {
        AFrontEndPreLevelMovieState *pMovie = new AFrontEndPreLevelMovieState(TFALSE);
        pMovie->SetLevel(a_iLevel);
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMovie);
        break;
    }
    default:
        Unk7F00FD48(Unk7F06D3C0(a_iLevel));
        break;
    }
}

// The original's .rodata has a -1.0f after the 1.0f above that no function
// in this unit uses: a function removed by the linker left it behind.
static TSTRIPPED TFLOAT AGameLoader_StrippedConstant() { return -1.0f; }
