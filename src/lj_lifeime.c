/*
    LifeLua PS Vita
    IME library
*/

#include "lj_lifeinit.h"

static uint8_t    s_work[SCE_IME_WORK_BUFFER_SIZE] __attribute__((aligned(4)));
static SceWChar16 s_initial[SCE_IME_MAX_TEXT_LENGTH + 1];
static SceWChar16 s_text16[SCE_IME_MAX_TEXT_LENGTH + 1];
static char       s_text8[(SCE_IME_MAX_TEXT_LENGTH + 1) * 4];

static bool ime_is_open = false;
static SceUInt32 ime_caret_i, ime_x, ime_y, ime_width, ime_height, ime_event_id;

// UTF-8 byte length of the first `units` UTF-16 code units of `s`. Maps the
// caret index (UTF-16 units) to a byte offset in the UTF-8 text.
static int u16_prefix_bytes(const SceWChar16 *s, int units)
{
    int bytes = 0;
    for (int i = 0; i < units && s[i]; i++) {
        SceWChar16 c = s[i];
        if ((c & 0xFC00) == 0xD800 && i + 1 < units && (s[i + 1] & 0xFC00) == 0xDC00) {
            bytes += 4; i++;  // surrogate pair: 2 units, 4 bytes
        } else if (c < 0x80)  bytes += 1;
        else if (c < 0x800)   bytes += 2;
        else                  bytes += 3;
    }
    return bytes;
}

static void lifelua_ime_handler(void *arg, const SceImeEventData *e){
    (void)arg;
    ime_event_id = e->id;
    switch (e->id) {
        case SCE_IME_EVENT_UPDATE_TEXT:
            utf16_to_utf8(s_text16, (uint8_t *)s_text8);  // whole buffer -> UTF-8 view
            ime_caret_i = u16_prefix_bytes(s_text16, (int)e->param.text.caretIndex);
            break;
        case SCE_IME_EVENT_UPDATE_CARET:  // arrow keys move the caret
            ime_caret_i = u16_prefix_bytes(s_text16, (int)e->param.caretIndex);
            break;
        case SCE_IME_EVENT_OPEN:
        case SCE_IME_EVENT_CHANGE_SIZE:  // keyboard panel geometry
        case SCE_IME_EVENT_PRESS_CLOSE:
            ime_x = e->param.rect.x;
            ime_y = e->param.rect.y;
            ime_width = e->param.rect.width;
            ime_height = e->param.rect.height;
            break;
        default:
            break;
    }
}

static int ime_open(lua_State *L){
    if(ime_is_open) return 0;

    const char *initial_text = luaL_optstring(L, 1, "");
    utf8_to_utf16((const uint8_t *)initial_text, s_initial);
    utf16_to_utf8(s_initial, (uint8_t *)s_text8);
    ime_caret_i = strlen(s_text8);
    ime_event_id = SCE_IME_EVENT_OPEN;
    
    SceImeParam p;
    sceImeParamInit(&p);
    p.supportedLanguages = 0;
    p.languagesForced    = SCE_FALSE;
    p.type               = luaL_optint(L, 2, SCE_IME_TYPE_DEFAULT);
    p.option             = luaL_optint(L, 3, 0);
    p.work               = s_work;
    p.arg                = NULL;
    p.handler            = lifelua_ime_handler;
    p.filter             = NULL;
    p.initialText        = s_initial;
    p.maxTextLength      = SCE_IME_MAX_TEXT_LENGTH;
    p.inputTextBuffer    = s_text16;
    p.enterLabel         = luaL_optint(L, 4, SCE_IME_ENTER_LABEL_DEFAULT);

    int r = sceImeOpen(&p);
    if (r < 0) return luaL_error(L, "Failed to open IME (0x%08X)", r);
    ime_is_open = true;
    return 0;
}

static int ime_update(lua_State *L){
    lua_pushboolean(L, sceImeUpdate() < 0);
    return 1;
}

static int ime_text(lua_State *L){
    if(lua_isnone(L, 1))
        lua_pushstring(L, s_text8);
    else{
        size_t len;
        const char *text = luaL_checklstring(L, 1, &len);
        SceWChar16 text16[len + 1];
        utf8_to_utf16((const uint8_t *)text, text16);
        utf8_to_utf16((const uint8_t *)text, s_text16);
        sceClibStrncpy(s_text8, text, SCE_IME_MAX_TEXT_LENGTH);
        ime_caret_i = len;
        sceImeSetText(text16, len);
        return 0;
    }
    return 1;
}

static int ime_caret(lua_State *L){
    if(lua_isnone(L, 1))
        lua_pushinteger(L, ime_caret_i);
    else{
        SceImeCaret caret;
        caret.x = luaL_checkint(L, 1);
        caret.y = luaL_checkint(L, 2);
        caret.height = luaL_checkint(L, 3);
        caret.index = ime_caret_i = MIN(luaL_checkint(L, 4), strlen(s_text8));
        sceImeSetCaret(&caret);
        return 0;
    }
    return 1;
}

static int ime_dimensions(lua_State *L){
    lua_newtable(L);
    lua_pushinteger(L, ime_x); lua_setfield(L, -2, "x");
    lua_pushinteger(L, ime_y); lua_setfield(L, -2, "y");
    lua_pushinteger(L, ime_width); lua_setfield(L, -2, "width");
    lua_pushinteger(L, ime_height); lua_setfield(L, -2, "height");
    return 1;
}

static int ime_event(lua_State *L){
    lua_pushinteger(L, ime_event_id);
    return 1;
}

static int ime_isopened(lua_State *L){
    lua_pushboolean(L, ime_is_open);
    return 1;
}

static int ime_close(lua_State *L){
    sceImeClose();
    ime_is_open = false;
    return 0;
}

static const luaL_Reg ime_lib[] = {
    {"open", ime_open},
    {"isopened", ime_isopened},
    {"update", ime_update},
    {"text", ime_text},
    {"event", ime_event},
    {"caret", ime_caret},
    {"dimensions", ime_dimensions},
    {"close", ime_close},
    {NULL, NULL}
};

LUALIB_API int luaL_openime(lua_State *L){
    luaL_register(L, "ime", ime_lib);
    luaL_pushglobalint(L, SCE_IME_TYPE_DEFAULT);
    luaL_pushglobalint(L, SCE_IME_TYPE_BASIC_LATIN);
    luaL_pushglobalint(L, SCE_IME_TYPE_NUMBER);
    luaL_pushglobalint(L, SCE_IME_TYPE_EXTENDED_NUMBER);
    luaL_pushglobalint(L, SCE_IME_TYPE_URL);
    luaL_pushglobalint(L, SCE_IME_TYPE_MAIL);
    luaL_pushglobalint(L, SCE_IME_ENTER_LABEL_DEFAULT);
    luaL_pushglobalint(L, SCE_IME_ENTER_LABEL_SEND);
    luaL_pushglobalint(L, SCE_IME_ENTER_LABEL_SEARCH);
    luaL_pushglobalint(L, SCE_IME_ENTER_LABEL_GO);
    luaL_pushglobalint(L, SCE_IME_OPTION_MULTILINE);
    luaL_pushglobalint(L, SCE_IME_OPTION_NO_AUTO_CAPITALIZATION);
    luaL_pushglobalint(L, SCE_IME_OPTION_NO_ASSISTANCE);
    luaL_pushglobalint(L, SCE_IME_EVENT_OPEN);
	luaL_pushglobalint(L, SCE_IME_EVENT_UPDATE_TEXT);
	luaL_pushglobalint(L, SCE_IME_EVENT_UPDATE_CARET);
	luaL_pushglobalint(L, SCE_IME_EVENT_CHANGE_SIZE);
	luaL_pushglobalint(L, SCE_IME_EVENT_PRESS_CLOSE);
	luaL_pushglobalint(L, SCE_IME_EVENT_PRESS_ENTER);
    return 1;
}