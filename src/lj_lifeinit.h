/*
	LifeLua WIP, a PS Vita LuaJIT interpreter
	by Harommel OddSock
*/

#ifndef LJ_LIFEINIT_H
#define LJ_LIFEINIT_H

#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <unistd.h>
#include <stdbool.h>

#include <vitasdk.h>
#include <taihen.h>
#include <vita2d.h>

#ifdef __cplusplus
#include <lua.hpp>
#else
#include <lua.h>
#include <luajit.h>
#include <lualib.h>
#include <lauxlib.h>
#endif
#define luaL_pushglobalint(L, value) lua_pushinteger(L, value); lua_setglobal(L, #value);
#define luaL_pushglobalint_as(L, value, var) lua_pushinteger(L, value); lua_setglobal(L, var);
#define luaL_pushglobalint_alsoas(L, value, var) luaL_pushglobalint(L, value); luaL_pushglobalint_as(L, value, var);
#define CLAMP(x, low, high)  (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ALIGN(x, a)	(((x) + ((a) - 1)) & ~((a) - 1))
#define lua_rawlen(L, i) lua_objlen(L, i)
#define LL_VERSION "26-12-24"

#ifdef __cplusplus
extern "C" {
#endif

extern char vita_ip[16];
extern unsigned short int vita_port;

extern SceCtrlData pad, oldpad;
extern SceCtrlActuator actuators[4];
extern SceTouchData fronttouch, reartouch, oldfronttouch, oldreartouch;
extern SceMotionSensorState motion;

extern bool unsafe;

extern vita2d_pgf *pgf;
extern vita2d_pvf *pvf;

typedef struct {
    unsigned int color;
} Color;

typedef struct {
	vita2d_pgf *pgf;
	vita2d_pvf *pvf;
	vita2d_font *font;
} Font;

typedef struct {
    vita2d_texture *tex;
} Image;

void audio_stopall(void);
void audio_shutdown(void);

void video_shutdown(lua_State *L);

void camera_shutdown(lua_State *L);

void debugfont_shutdown();

int string_ends_with(const char * str, const char * suffix);

int file_exists(const char* path);

void makeHeadBin(const char *dir);

void utf16_to_utf8(const uint16_t *src, uint8_t *dst);
void utf8_to_utf16(const uint8_t *src, uint16_t *dst);

Color *lua_tocolor(lua_State *L, int n);

void luaL_extend(lua_State *L);
LUALIB_API int luaL_opentimer(lua_State *L);
LUALIB_API int luaL_extendio(lua_State *L);
LUALIB_API int luaL_extendos(lua_State *L);
LUALIB_API int luaL_opennetwork(lua_State *L);
LUALIB_API int luaL_opencontrols(lua_State *L);
LUALIB_API int luaL_opensqlite3(lua_State *L);
LUALIB_API int luaL_opendraw(lua_State *L);
LUALIB_API int luaL_opencolor(lua_State *L);
LUALIB_API int luaL_openimage(lua_State *L);
LUALIB_API int luaL_openfont(lua_State *L);
LUALIB_API int luaL_opencamera(lua_State *L);
LUALIB_API int luaL_openthread(lua_State *L);
LUALIB_API int luaL_openimgui(lua_State *L);
LUALIB_API int luaL_openjson(lua_State *L);
LUALIB_API int luaL_opentoml(lua_State *L);
LUALIB_API int luaL_openutf8(lua_State *L);
LUALIB_API int luaL_openaudio(lua_State *L);
LUALIB_API int luaL_openvideo(lua_State *L);
LUALIB_API int luaL_openmp(lua_State *L);
LUALIB_API int luaL_openclipboard(lua_State *L);
LUALIB_API int luaL_opensocket(lua_State *L);
LUALIB_API int luaL_openime(lua_State *L);
LUALIB_API int luaL_openatomic(lua_State *L);
LUALIB_API int luaL_opentrophy(lua_State *L);
LUALIB_API int luaL_opendebugfont(lua_State *L);

#ifdef __cplusplus
}
#endif
#endif