/****************************************************************************
 * USB Loader GX Team
 *
 * libwiigui Template
 * by Tantric 2009
 *
 * menu.cpp
 * Menu flow routines - handles all menu logic
 ***************************************************************************/
#include <unistd.h>

#include "GUI/gui.h"
#include "homebrewboot/BootHomebrew.h"
#include "homebrewboot/HomebrewBrowser.hpp"
#include "prompts/ProgressWindow.h"
#include "menu/GameBrowseMenu.hpp"
#include "menu/menus.h"
#include "mload/mload.h"
#include "mload/mload_modules.h"
#include "network/networkops.h"
#include "patches/patchcode.h"
#include "settings/menus/GlobalSettings.hpp"
#include "settings/CGameSettings.h"
#include "SoundOperations/MusicPlayer.h"
#include "themes/CTheme.h"
#include "themes/ThemeMenu.h"
#include "usbloader/disc.h"
#include "usbloader/GameList.h"
#include "usbloader/MountGamePartition.h"
#include "usbloader/wdvd.h"
#include "mload/mload_modules.h"
#include "audio.h"
#include "gecko.h"
#include "menu.h"
#include "sys.h"
#include "wpad.h"
#include "settings/newtitles.h"
#include "usbloader/frag.h"
#include "usbloader/wbfs.h"
#include "wad/nandtitle.h"

/*** Variables that are also used extern ***/
GuiWindow * mainWindow = NULL;
WiiPointer * pointer[4] = { NULL, NULL, NULL, NULL };
#include "BlueBackground.hpp"
GuiImage * bgImg = NULL;
GuiImageData * background = NULL;
GuiSound *btnSoundClick = NULL;
GuiSound *btnSoundClick2 = NULL;
GuiSound *btnSoundOver = NULL;
GuiSound *homeout = NULL;
GuiSound *blueNG = NULL, *blueOK = NULL;

static int currentMenu = 0;

static lwp_t guithread = LWP_THREAD_NULL;
static bool guiHalt = true;
static bool ExitRequested = false;

/****************************************************************************
 * ResumeGui
 *
 * Signals the GUI thread to start, and resumes the thread. This is called
 * after finishing the removal/insertion of new elements, and after initial
 * GUI setup.
 ***************************************************************************/
void ResumeGui()
{
	guiHalt = false;
	LWP_ResumeThread(guithread);
}

/****************************************************************************
 * HaltGui
 *
 * Signals the GUI thread to stop, and waits for GUI thread to stop
 * This is necessary whenever removing/inserting new elements into the GUI.
 * This eliminates the possibility that the GUI is in the middle of accessing
 * an element that is being changed.
 ***************************************************************************/
void HaltGui()
{
	if (guiHalt) return;
	guiHalt = true;

	// wait for thread to finish
	while (!LWP_ThreadIsSuspended(guithread))
		usleep(100);
}

/****************************************************************************
 * UpdateGUI
 *
 * Primary thread to allow GUI to respond to state changes, and draws GUI
 ***************************************************************************/
static void * UpdateGUI(void *arg)
{
	u8 i;

	while (!ExitRequested)
	{
		if (guiHalt)
		{
			LWP_SuspendThread(guithread);
			continue;
		}

		UpdatePads();

		mainWindow->Draw();
		if (Settings.tooltips && Theme::ShowTooltips && mainWindow->GetState() != STATE_DISABLED)
			mainWindow->DrawTooltip(true);

		// Pointer modifies wpad data struct for easy implementation of "virtual pointer" with PAD-Sticks
		// That is why it has to be called right before updating other gui elements with the triggers
		i = 4;
		while(i--)
			pointer[i]->Draw(&userInput[i]);

		for (i = 0; i < 4; i++)
			mainWindow->Update(&userInput[i]);

		Menu_Render();
	}

	for (i = 5; i < 255; i += 10)
	{
		mainWindow->Draw();
		Menu_DrawRectangle(0, 0, screenwidth, screenheight, (GXColor) {0, 0, 0, i}, 1);
		Menu_Render();
	}

	mainWindow->RemoveAll();
	ShutoffRumble();

	return NULL;
}

/****************************************************************************
 * InitGUIThread
 *
 * Startup GUI threads
 ***************************************************************************/
void InitGUIThreads()
{
	ExitRequested = false;

	if(guithread == LWP_THREAD_NULL)
		LWP_CreateThread(&guithread, UpdateGUI, NULL, NULL, 65536, LWP_PRIO_HIGHEST);
}

void ExitGUIThreads()
{
	ExitRequested = true;

	if(guithread != LWP_THREAD_NULL)
	{
		ResumeGui();
		LWP_JoinThread(guithread, NULL);
		guithread = LWP_THREAD_NULL;
	}
}

/****************************************************************************
 * MainMenu
 ***************************************************************************/
// Wiistation: run before the GUI thread owns GX. The intro audio starts once
// through MusicPlayer and continues over the transition to the browser.
static float ramp(float x)
{
	if(x<=0) return 0;
	if(x>=1) return 1;
	return x*x*(3.f-2.f*x);
}

// Fade across the emblem and initials, with an independent subtitle.
static void DrawStartupTitle(GuiImageData *image, float seconds)
{
    const float scale = Settings.widescreen ? Settings.WSFactor : 1.f;
    const float center = Settings.widescreen ? 472.f : 434.f;
    GXTexObj logo;
    GX_InitTexObj(&logo, image->GetImage(), image->GetWidth(), image->GetHeight(),
                  GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GX_LoadTexObj(&logo,GX_TEXMAP0);
    GX_LoadPosMtxImm(FSModelView2D,GX_PNMTX0);
    for (int row=0;row<2;++row)
    {
        const float top = row ? 51.f : 0.f, bottom = row ? 80.f : 51.f;
        GX_Begin(GX_TRIANGLESTRIP, GX_VTXFMT0, 82);
        for(int i=0;i<=40;++i)
        {
            const float u=i/40.f;
            const float delay = row ? 1.03f : u*.86f;
            const float rise = ramp((seconds-2.34f-delay)/.68f);
            const float fall = ramp((seconds-4.62f-(row?.39f:u*.65f))/.58f);
            const u8 alpha = (u8)(255*rise*(1.f-fall));
            float x = center+(u-.5f)*324.f*scale;
            GX_Position3f32(x,211.f+top,0);GX_Color4u8(255,255,255,alpha);GX_TexCoord2f32(u,top/80.f);
            GX_Position3f32(x,211.f+bottom,0);GX_Color4u8(255,255,255,alpha);GX_TexCoord2f32(u,bottom/80.f);
        }
        GX_End();
    }
}

static void WiistationIntro()
{
	GuiImageData *markData = Resources::GetImageData("gxlogo.png");
	GuiImageData *skyData = Resources::GetImageData("background.png");
	if (markData && skyData && markData->GetImage() && skyData->GetImage())
	{
		GuiImage sky(skyData);
		MusicPlayer::Instance();
		const u64 start = gettime();
		for (;;)
		{
			const float s = ticks_to_millisecs(gettime()-start)*.001f;
			if (s >= 6.85f) break;
			UpdatePads();
			bool skip = false;
			for (int i=0; i<4; i++)
				if ((userInput[i].wpad.btns_d & (WPAD_BUTTON_A|WPAD_BUTTON_B|WPAD_CLASSIC_BUTTON_A|WPAD_CLASSIC_BUTTON_B)) ||
					(userInput[i].pad.btns_d & (PAD_BUTTON_A|PAD_BUTTON_B))) skip = true;
			if (skip && s>.35f) break;

			const float mix = ramp((s-4.65f)/2.2f);
			const float rise = ramp(s/2.4f);
			const float phase = Settings.BlueMotion ? (ticks_to_millisecs(gettime())%48000)*.000130899694f : 0;
			sky.Draw();
			Menu_DrawRectangle(0,0,640,480,(GXColor){0,1,9,(u8)((255-72*rise*ramp((s-1.8f)/3.f))*(1-mix))},1);
			GXBlue::blueSky(phase-.27f*(1-mix)*Settings.BlueMotion,
				(int)((120+135*mix)*rise), Settings.BlueMotion ? 1.f-mix : 0.f);
			DrawStartupTitle(markData,s);
			Menu_Render();
		}
	}
	delete markData;
	delete skyData;
}

int MainMenu(int menu)
{
	currentMenu = menu;
	WiistationIntro();

	InitNetworkThread();

	InitGUIThreads();

	InitProgressThread();

	btnSoundClick = new GuiSound(Resources::GetFile("button_click.ogg"), Resources::GetFileSize("button_click.ogg"), Settings.sfxvolume);
	btnSoundClick2 = new GuiSound(Resources::GetFile("button_click2.ogg"), Resources::GetFileSize("button_click2.ogg"), Settings.sfxvolume);
	btnSoundOver = new GuiSound(Resources::GetFile("button_over.ogg"), Resources::GetFileSize("button_over.ogg"), Settings.sfxvolume);
	const char *bluengFile = Resources::GetFileSize("blueng.ogg") ? "blueng.ogg" : "menuout.ogg";
	const char *blueokFile = Resources::GetFileSize("blueok.ogg") ? "blueok.ogg" : "button_click2.ogg";
	blueNG = new GuiSound(Resources::GetFile(bluengFile), Resources::GetFileSize(bluengFile), Settings.sfxvolume);
	blueOK = new GuiSound(Resources::GetFile(blueokFile), Resources::GetFileSize(blueokFile), Settings.sfxvolume);
	homeout = new GuiSound(Resources::GetFile("menuout.ogg"), Resources::GetFileSize("menuout.ogg"), Settings.sfxvolume);

	pointer[0] = new WiiPointer("player1_point.png");
	pointer[1] = new WiiPointer("player2_point.png");
	pointer[2] = new WiiPointer("player3_point.png");
	pointer[3] = new WiiPointer("player4_point.png");

	mainWindow = new GuiWindow(screenwidth, screenheight);

	background = Resources::GetImageData(Settings.widescreen ? "wbackground.png" : "background.png");

	bgImg = new BlueBackground(background);
	mainWindow->Append(bgImg);

	MountGamePartition();

	ResumeGui();

	MusicPlayer::Instance()->Load(Settings.ogg_path, true);
	MusicPlayer::Instance()->SetVolume(Settings.volume);
	MusicPlayer::Instance()->SetLoop(Settings.musicloopmode);

	WDVD_StopMotor();

	if (Settings.autonetwork)
		ResumeNetworkThread();

	while (currentMenu != MENU_EXIT)
	{
		switch (currentMenu)
		{
			case MENU_SETTINGS:
				currentMenu = GlobalSettings::Execute();
				break;
			case MENU_THEMEMENU:
				currentMenu = ThemeMenu::Execute();
				break;
			case MENU_HOMEBREWBROWSE:
				currentMenu = HomebrewBrowser::Execute();
				break;
			case MENU_DISCLIST:
			default: // unrecognized menu
				currentMenu = GameBrowseMenu::Execute();
				break;
		}
	}

	//! THIS SHOULD NEVER HAPPEN ANYMORE
	ExitApp();

	return -1;
}
