/*
    LifeLua PS Vita
    IME library
*/

#include "lj_lifeinit.h"

static uint8_t    s_work[SCE_IME_WORK_BUFFER_SIZE] __attribute__((aligned(4)));
static SceWChar16 s_initial[SCE_IME_MAX_TEXT_LENGTH + 1];
static SceWChar16 s_text16[SCE_IME_MAX_TEXT_LENGTH + 1];
static char       s_text8[(SCE_IME_MAX_TEXT_LENGTH + 1) * 4];

static int ime_update(lua_State *L){
    lua_pushboolean(L, sceImeUpdate() < 0);
    return 1;
}

static int ime_close(lua_State *L){
    sceImeClose();
    return 0;
}

static const luaL_Reg ime_lib[] = {
    {"open", NULL},
    {"update", ime_update},
    {"text", NULL},
    {"close", ime_close},
    {NULL, NULL}
};

LUALIB_API int luaL_openime(lua_State *L){
    luaL_register(L, "ime", ime_lib);
    return 1;
}