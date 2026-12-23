/*
    LifeLua PS Vita
    Debug font library
*/

#include "lj_lifeinit.h"
#include "include/debugScreenFont.h"

static vita2d_texture *dbgfont_tex;
static bool dbgfont_inited = false;

static int debugfont_init(lua_State *L){
    if(dbgfont_inited) return luaL_error(L, "Debug font already initialized");
    dbgfont_tex = vita2d_create_empty_texture_format(128, 128, SCE_GXM_TEXTURE_FORMAT_A8B8G8R8);
    uint32_t *px = vita2d_texture_get_datap(dbgfont_tex);
    unsigned int stride = vita2d_texture_get_stride(dbgfont_tex) / 4;
    const unsigned char *g = msx;

    for (int c = 0; c < 256; c++){
        int cx = (c % 16) * 8, cy = (c / 16) * 8;
        for (int row = 0; row < 8; row++){
            unsigned char bits = g[c * 8 + row];
            for (int col = 0; col < 8; col++)
                px[(cy + row) * stride + cx + col] = (bits & (0x80 >> col)) ? 0xFFFFFFFF : 0x00000000;
        }
    }

    vita2d_texture_set_filters(dbgfont_tex, SCE_GXM_TEXTURE_FILTER_POINT, SCE_GXM_TEXTURE_FILTER_POINT);
    dbgfont_inited = true;
    return 0;
}

static int debugfont_draw(lua_State *L){
    if(!dbgfont_inited) return luaL_error(L, "Debug font not initialized");
    float x = luaL_checknumber(L, 1);
    float y = luaL_checknumber(L, 2);
    const char *text = luaL_checkstring(L, 3);
    Color *color = lua_tocolor(L, 4);
    float scale = luaL_optnumber(L, 5, 1);
    float sx = x;
    for (const unsigned char *p = (const unsigned char *)text; *p; p++){
        if (*p == '\n'){ x = sx; y += 8 * scale; continue; }
        vita2d_draw_texture_tint_part_scale(dbgfont_tex, x, y,
            (*p % 16) * 8, (*p / 16) * 8, 8, 8, scale, scale, color->color);
        x += 8 * scale;
    }
    return 0;
}

void debugfont_shutdown(){
    if(!dbgfont_inited) return;
    vita2d_free_texture(dbgfont_tex);
    dbgfont_inited = false;
}

static int debugfont_term(lua_State *L){
    if(!dbgfont_inited) return luaL_error(L, "Debug font not initialized");
    vita2d_free_texture(dbgfont_tex);
    dbgfont_inited = false;
    return 0;
}

static luaL_Reg debugfont_lib[] = {
    {"init", debugfont_init},
    {"draw", debugfont_draw},
    {"term", debugfont_term},
    {NULL, NULL}
};

LUALIB_API int luaL_opendebugfont(lua_State *L){
    luaL_register(L, "debugfont", debugfont_lib);
    return 1;
}