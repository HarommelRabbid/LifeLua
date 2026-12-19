/*
	LifeLua WIP, a PS Vita LuaJIT interpreter
	by Harommel OddSock
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <unistd.h>
#include <stdbool.h>
#include <zlib.h>

#include <vitasdk.h>
#include <taihen.h>
#include <vita2d.h>
#include <ftpvita.h>
#include "include/vitaaudiolib.h"

#include "lj_lifeinit.h"

vita2d_pgf *pgf;
vita2d_pvf *pvf;
vita2d_pvf *psexchar;
SceCtrlData pad, oldpad;
SceCtrlActuator actuators[4];
SceTouchData fronttouch, reartouch, oldfronttouch, oldreartouch;
SceMotionSensorState motion;
SceCommonDialogConfigParam cmnDlgCfgParam;
bool unsafe = true;
char vita_ip[16];
unsigned short int vita_port = 0;

extern const unsigned char _binary_ext_init_lua_start[];
extern const unsigned char _binary_ext_init_lua_end[];

int sceAppUtilExtVideoMount(void);
int sceAppUtilExtVideoUmount(void);

int string_ends_with(const char * str, const char * suffix){
	int str_len = strlen(str);
	int suffix_len = strlen(suffix);

	return 
	(str_len >= suffix_len) &&
	(0 == strcasecmp(str + (str_len-suffix_len), suffix));
}

void luaL_lifelua_dofile(lua_State *L){
	bool error = false;
	if (luaL_dofile(L, "main.lua") != LUA_OK) {
		vita2d_end_drawing();
		vita2d_swap_buffers();
		sceAppMgrSetInfobarState(SCE_APPMGR_INFOBAR_VISIBILITY_INVISIBLE, SCE_APPMGR_INFOBAR_COLOR_BLACK, SCE_APPMGR_INFOBAR_TRANSPARENCY_OPAQUE);
		if(audio_active){
			vitaAudioSetChannelCallback(0, NULL, NULL);
			vitaAudioEndPre();
			vitaAudioEnd();
			audio_active = false;
		}
		lua_gc(L, LUA_GCCOLLECT, 0);
		error = true;
		const char *error_str = lua_tostring(L, -1) != NULL ? lua_tostring(L, -1) : "Unknown error";
		if (vita_port != 0) {
			ftpvita_fini();
			vita_port = 0;
		}
		sceCtrlPeekBufferPositive(0, &pad, 1);
		//sceKernelDelayThread(10000); // wait 10ms

		oldpad = pad; // Reset oldpad to current state
		while(error){
			sceCtrlPeekBufferPositive(0, &pad, 1);
			vita2d_start_drawing();
			vita2d_clear_screen();
			vita2d_set_clear_color(RGBA8(0, 0, 0, 255));
			vita2d_pvf_draw_text(pvf, 2, 20, RGBA8(255, 255, 255, 255), 1.0f, "LifeLua has encountered an error:");
			vita2d_pvf_draw_text(pvf, 2, 40, RGBA8(255, 255, 255, 255), 1.0f, error_str);

			vita2d_pvf_draw_text(psexchar, 2, 80, RGBA8(255, 255, 255, 255), 1.0f, "\"");
			vita2d_pvf_draw_text(pvf, 2+vita2d_pvf_text_width(psexchar, 1.0f, "\""), 80, RGBA8(255, 255, 255, 255), 1.0f, " Retry");

			vita2d_pvf_draw_text(psexchar, 2, 100, RGBA8(255, 255, 255, 255), 1.0f, "#");
			if (vita_port == 0) {
				sceShellUtilUnlock(SCE_SHELL_UTIL_LOCK_TYPE_PS_BTN | SCE_SHELL_UTIL_LOCK_TYPE_QUICK_MENU);
				vita2d_pvf_draw_text(pvf, 2+vita2d_pvf_text_width(psexchar, 1.0f, "#"), 100, RGBA8(255, 255, 255, 255), 1.0f, " Enable FTP");
			}else{
				sceShellUtilLock(SCE_SHELL_UTIL_LOCK_TYPE_PS_BTN | SCE_SHELL_UTIL_LOCK_TYPE_QUICK_MENU);
				vita2d_pvf_draw_text(pvf, 2+vita2d_pvf_text_width(psexchar, 1.0f, "#"), 100, RGBA8(255, 255, 255, 255), 1.0f, " Disable FTP");
			}

			vita2d_pvf_draw_text(psexchar, 2, 120, RGBA8(255, 255, 255, 255), 1.0f, "!");
			vita2d_pvf_draw_text(pvf, 2+vita2d_pvf_text_width(psexchar, 1.0f, "!"), 120, RGBA8(255, 255, 255, 255), 1.0f, " Close app");

			if (vita_port != 0) {
				vita2d_pvf_draw_textf(pvf, 2, 160, RGBA8(255, 255, 255, 255), 1.0f, "FTP is now enabled at: %s:%u", vita_ip, vita_port);
			}

			if(!(pad.buttons == SCE_CTRL_CROSS) && (oldpad.buttons == SCE_CTRL_CROSS)){
				if (vita_port != 0) {
					ftpvita_fini();
					vita_port = 0;
				}
				error = false;
				luaL_lifelua_dofile(L);
			}
			else if(!(pad.buttons == SCE_CTRL_CIRCLE) && (oldpad.buttons == SCE_CTRL_CIRCLE)){
				if (vita_port != 0) {
					ftpvita_fini();
					vita_port = 0;
				}
				lua_close(L);
				sceKernelExitProcess(0);
			}
			else if(!(pad.buttons == SCE_CTRL_SQUARE) && (oldpad.buttons == SCE_CTRL_SQUARE)){
				if(vita_port == 0){
					ftpvita_init(vita_ip, &vita_port);
					ftpvita_add_device("app0:");
					ftpvita_add_device("ux0:");
					ftpvita_add_device("ur0:");
				}else{
					ftpvita_fini();
					vita_port = 0;
				}
			};

			vita2d_end_drawing();
			vita2d_swap_buffers();
			oldpad = pad;
		}
	}
}

void luaL_extend(lua_State *L){
	size_t size = (size_t)(_binary_ext_init_lua_end - _binary_ext_init_lua_start);

	if((luaL_loadbuffer(L, (const char *)_binary_ext_init_lua_start, size, "=LL init.lua") || lua_pcall(L, 0, 0, 0)) != LUA_OK){
		vita2d_end_drawing();
		vita2d_swap_buffers();
		const char *error = lua_tostring(L, -1) != NULL ? lua_tostring(L, -1) : "Unknown error";
		while(true){
			vita2d_start_drawing();
			vita2d_clear_screen();
			vita2d_set_clear_color(RGBA8(0, 0, 0, 255));
			vita2d_pvf_draw_text(pvf, 2, 20, RGBA8(255, 255, 255, 255), 1.0f, "LifeLua has encountered an error at initialization (you can't fix this):");
			vita2d_pvf_draw_text(pvf, 2, 40, RGBA8(255, 255, 255, 255), 1.0f, error);
			vita2d_end_drawing();
			vita2d_swap_buffers();
		}
	}
}

int main(){
	sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
	sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT, SCE_TOUCH_SAMPLING_STATE_START);
	sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK, SCE_TOUCH_SAMPLING_STATE_START);
	sceTouchEnableTouchForce(SCE_TOUCH_PORT_FRONT);
	sceTouchEnableTouchForce(SCE_TOUCH_PORT_BACK);
	sceMotionStartSampling();
	sceMotionMagnetometerOn();

	sceSysmoduleLoadModule(SCE_SYSMODULE_NET);
	sceSysmoduleLoadModule(SCE_SYSMODULE_SSL);
	sceSysmoduleLoadModule(SCE_SYSMODULE_HTTP);
	sceSysmoduleLoadModule(SCE_SYSMODULE_SHUTTER_SOUND);
	sceSysmoduleLoadModule(SCE_SYSMODULE_SCREEN_SHOT);
	sceSysmoduleLoadModule(SCE_SYSMODULE_NOTIFICATION_UTIL);
	sceSysmoduleLoadModule(SCE_SYSMODULE_MUSIC_EXPORT);
	sceSysmoduleLoadModule(SCE_SYSMODULE_PHOTO_EXPORT);
	sceSysmoduleLoadModule(SCE_SYSMODULE_VIDEO_EXPORT);
	sceSysmoduleLoadModule(SCE_SYSMODULE_SQLITE);
	sceSysmoduleLoadModule(SCE_SYSMODULE_AVPLAYER);
	sceSysmoduleLoadModule(SCE_SYSMODULE_CLIPBOARD);
	sceSysmoduleLoadModule(SCE_SYSMODULE_IME);
	sceSysmoduleLoadModule(SCE_SYSMODULE_APPUTIL_EXT);
	sceSysmoduleLoadModule(SCE_SYSMODULE_NP_TROPHY);
	sceSysmoduleLoadModule(SCE_SYSMODULE_LIVEAREA);
	sceSysmoduleLoadModule(SCE_SYSMODULE_NGS);
	sqlite3_rw_init();
	SceAppUtilInitParam appUtilParam;
	SceAppUtilBootParam appUtilBootParam;
	memset(&appUtilParam, 0, sizeof(SceAppUtilInitParam));
	memset(&appUtilBootParam, 0, sizeof(SceAppUtilBootParam));
	sceAppUtilInit(&appUtilParam, &appUtilBootParam);
	sceCommonDialogConfigParamInit(&cmnDlgCfgParam);
	sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_LANG, (int *)&cmnDlgCfgParam.language);
	sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_ENTER_BUTTON, (int *)&cmnDlgCfgParam.enterButtonAssign);
	sceCommonDialogSetConfigParam(&cmnDlgCfgParam);
	sceShellUtilInitEvents(0);
	sceAppUtilPhotoMount();
	sceAppUtilMusicMount();
	sceAppUtilCacheMount();
	sceAppUtilExtVideoMount();
	SceNetInitParam netInitParam;
	netInitParam.memory = malloc(1*1024*1024);
	netInitParam.size = 1*1024*1024;
	netInitParam.flags = 0;
	sceNetInit(&netInitParam);
	sceNetCtlInit();
	sceHttpInit(1*1024*1024);
	sceSslInit(1*1024*1024);

	if (sceIoDevctl("ux0:", 0x3001, NULL, 0, NULL, 0) == 0x80010030) unsafe = false;

	vita2d_init();
	vita2d_set_clear_color(RGBA8(0, 0, 0, 255));
	pgf = vita2d_load_default_pgf();
	pvf = vita2d_load_default_pvf();
	psexchar = vita2d_load_custom_pvf("sa0:data/font/pvf/psexchar.pvf");

	lua_State *L = luaL_newstate();
	lua_pushstring(L, LL_VERSION); lua_setglobal(L, "LL_VERSION"); 
	luaL_openlibs(L);
	luaL_openutf8(L);
	luaL_extendos(L);
	luaL_opendraw(L);
	luaL_opencolor(L);
	luaL_opencontrols(L);
	luaL_extendio(L);
	luaL_opennetwork(L);
	luaL_opentimer(L);
	luaL_openimage(L);
	luaL_openfont(L);
	luaL_opensqlite3(L);
	luaL_opencamera(L);
	luaL_openthread(L);
	luaL_openimgui(L);
	luaL_openjson(L);
	luaL_opentoml(L);
	luaL_openaudio(L);
	luaL_openvideo(L);
	luaL_openmp(L);
	luaL_openclipboard(L);
	luaL_opensocket(L);
	luaL_openime(L);
	luaL_openatomic(L);
	luaL_opentrophy(L);
	luaL_extend(L);
	
	vita2d_start_drawing();
	vita2d_clear_screen();

	luaL_lifelua_dofile(L);

	//vita2d_end_drawing();
	//vita2d_common_dialog_update();
    //vita2d_swap_buffers();
	//sceDisplayWaitVblankStart();

	lua_close(L);
	vita2d_fini();
	vita2d_free_pgf(pgf);
	vita2d_free_pvf(pvf);
	vita2d_free_pvf(psexchar);
	sceSslTerm();
	sceHttpTerm();
	sceNetCtlTerm();
	sceNetTerm();
	sqlite3_rw_exit();
	if(audio_active){
		vitaAudioSetChannelCallback(0, NULL, NULL);
		vitaAudioEndPre();
		vitaAudioEnd();
		audio_active = false;
	}
	sceSysmoduleUnloadModule(SCE_SYSMODULE_NGS);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_LIVEAREA);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_NP_TROPHY);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_APPUTIL_EXT);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_IME);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_CLIPBOARD);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_AVPLAYER);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_SQLITE);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_MUSIC_EXPORT);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_VIDEO_EXPORT);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_PHOTO_EXPORT);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_NOTIFICATION_UTIL);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_SCREEN_SHOT);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_SHUTTER_SOUND);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_HTTP);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_SSL);
	sceSysmoduleUnloadModule(SCE_SYSMODULE_NET);
	//sceAppUtilExtVideoUmount();
	sceAppUtilCacheUmount();
	sceAppUtilMusicUmount();
	sceAppUtilPhotoUmount();

	sceMotionMagnetometerOff();
	sceMotionStopSampling();
	sceAppUtilShutdown();
	sceKernelExitProcess(0);
	return 0;
}