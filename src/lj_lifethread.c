/*
    LifeLua PS Vita
    Thread library
*/

#include "lj_lifeinit.h"

typedef enum {
    LL_TYPE_UNKNOWN = -1,
    LL_TYPE_NUMBER,
    LL_TYPE_STRING,
    LL_TYPE_BOOLEAN,
    LL_TYPE_LIGHTUSERDATA,
    LL_TYPE_IMAGE,
    LL_TYPE_TABLE
} ThreadOptItemType;

typedef struct {
    ThreadOptItemType type;
    union {
        double number;
        bool boolean;
        struct {
            char *str;
            size_t str_len;
        };
        void *light_ud;
        vita2d_texture *img;
    };
} ThreadOptItem;

typedef struct {
    SceUID thread;
    char *script;
    size_t script_len;
    char *error;
    volatile bool running;
    bool is_file;
    ThreadOptItem *opt_argp;
    int opt_argn;
} Thread;

static int thread_getargs(lua_State *L){
    lua_getfield(L, LUA_REGISTRYINDEX, "LL_THREAD_ARGS");

    if(!lua_istable(L, -1)){
        lua_pop(L, 1);
        lua_newtable(L);
    }
    return 1;
}

static char *strldup(const char *s, size_t len){
    char *copy = malloc(len + 1);
    if(copy == NULL) return NULL;
    memcpy(copy, s, len);
    copy[len] = '\0';
    return copy;
}

static int lua_lifelua_thread(SceSize args, void *argp) {
    (void)args;
    Thread *thread_data = *(Thread **)argp;

    lua_State *T = luaL_newstate();
    lua_pushstring(T, LL_VERSION); lua_setglobal(T, "LL_VERSION"); 
    luaL_openlibs(T);
    luaL_openjson(T);
    luaL_openmp(T);
    luaL_opentoml(T);
    luaL_openutf8(T);
    luaL_opennetwork(T);
    luaL_opensocket(T);
    luaL_openclipboard(T);
    luaL_opencolor(T);
    luaL_extendio(T);
    luaL_extendos(T);
    luaL_opentimer(T);
    luaL_opensqlite3(T);
    luaL_openfont(T);
    luaL_opencontrols(T);
    luaL_openatomic(T);
    luaL_openimage(T);

    lua_newtable(T);
    for(int i = 0; i < thread_data->opt_argn; i++){
        ThreadOptItemType type = thread_data->opt_argp[i].type;
        switch(type){
            case LL_TYPE_NUMBER:
                lua_pushnumber(T, thread_data->opt_argp[i].number);
                break;
            case LL_TYPE_BOOLEAN:
                lua_pushboolean(T, thread_data->opt_argp[i].boolean);
                break;
            case LL_TYPE_STRING:
                lua_pushlstring(T, thread_data->opt_argp[i].str, thread_data->opt_argp[i].str_len);
                free(thread_data->opt_argp[i].str);
                break;
            case LL_TYPE_LIGHTUSERDATA:
                lua_pushlightuserdata(T, thread_data->opt_argp[i].light_ud);
                break;
            case LL_TYPE_IMAGE: {
                Image *img = (Image *)lua_newuserdata(T, sizeof(Image));
                img->tex = thread_data->opt_argp[i].img;
                luaL_getmetatable(T, "image");
                lua_setmetatable(T, -2);
                break;
            }
            case LL_TYPE_UNKNOWN:
            default:
                break;
        }
        lua_rawseti(T, -2, i+1);
    }
    lua_setfield(T, LUA_REGISTRYINDEX, "LL_THREAD_ARGS");

    static luaL_Reg thread_lib_enclosed[] = {
        {"getargs", thread_getargs},
        {NULL, NULL}
    };
    luaL_register(T, "thread", thread_lib_enclosed);
    luaL_extend(T);

    int ret;
    if(thread_data->is_file)
        ret = (luaL_loadfile(T, thread_data->script) || lua_pcall(T, 0, 0, 0));
    else
        ret = (luaL_loadbuffer(T, thread_data->script, thread_data->script_len, "=LifeLua Thread") || lua_pcall(T, 0, 0, 0));

    if(ret != LUA_OK){
        size_t err_len;
        const char *error = lua_tolstring(T, -1, &err_len);
        if(error != NULL){
            thread_data->error = strldup(error, err_len);
        }else thread_data->error = strdup("Unknown error");
    }

    lua_close(T);

    thread_data->running = false;

    sceKernelExitThread(0);
    return 0;
}

static int thread_new(lua_State *L) {
    size_t script_len = 0;
    const char *script = luaL_checklstring(L, 1, &script_len);
    bool is_file = lua_toboolean(L, 2);
    const char *name = luaL_optstring(L, 3, "LifeLua Thread");
    Thread *thread = (Thread *)lua_newuserdata(L, sizeof(Thread));
    thread->running = false;
    thread->is_file = is_file;
    thread->opt_argn = 0;
    thread->opt_argp = NULL;
    thread->script = strldup(script, script_len);
    thread->script_len = script_len;
    thread->error = NULL;
    thread->thread = sceKernelCreateThread(name, &lua_lifelua_thread, 0x10000100, 0x100000, 0, 0, NULL);
    luaL_getmetatable(L, "thread");
    lua_setmetatable(L, -2);
    return 1;
}

static int thread_start(lua_State *L){
    Thread *thread = (Thread *)luaL_checkudata(L, 1, "thread");

    int argn = lua_gettop(L);

    if(argn >= 2){
        int real_argn = 0;
        thread->opt_argp = malloc(argn * sizeof(ThreadOptItem));
        for(int i = 2; i <= argn; i++){
            int type = lua_type(L, i);

            switch(type){
                case LUA_TNUMBER: {
                    double val = (double)luaL_checknumber(L, i);
                    thread->opt_argp[real_argn].type = LL_TYPE_NUMBER;
                    thread->opt_argp[real_argn].number = val;
                    real_argn++;
                    break;
                }
                case LUA_TBOOLEAN: {
                    bool val = (bool)lua_toboolean(L, i);
                    thread->opt_argp[real_argn].type = LL_TYPE_BOOLEAN;
                    thread->opt_argp[real_argn].boolean = val;
                    real_argn++;
                    break;
                }
                case LUA_TSTRING: {
                    size_t len;
                    const char *val = luaL_checklstring(L, i, &len);
                    thread->opt_argp[real_argn].type = LL_TYPE_STRING;
                    thread->opt_argp[real_argn].str = strldup(val, len);
                    thread->opt_argp[real_argn].str_len = len;
                    real_argn++;
                    break;
                }
                case LUA_TLIGHTUSERDATA: {
                    void *val = lua_touserdata(L, i);
                    thread->opt_argp[real_argn].type = LL_TYPE_LIGHTUSERDATA;
                    thread->opt_argp[real_argn].light_ud = val;
                    real_argn++;
                    break;
                }
                case LUA_TUSERDATA: {
                    Image *val = (Image *)luaL_checkudata(L, i, "image");
                    thread->opt_argp[real_argn].type = LL_TYPE_IMAGE;
                    thread->opt_argp[real_argn].img = val->tex;
                    val->tex = NULL;
                    real_argn++;
                    break;
                }
                case LUA_TNIL:
                case LUA_TNONE:
                default:
                    break;
            }
        }
        if(real_argn > 0){
            thread->opt_argp = realloc(thread->opt_argp, real_argn * sizeof(ThreadOptItem));
            thread->opt_argn = real_argn;
        }else{
            free(thread->opt_argp);
            thread->opt_argp = NULL;
        }
    }

    thread->running = true;
    
    int res = sceKernelStartThread(thread->thread, sizeof(Thread *), &thread);
    if (res < 0){
        thread->running = false;
        return luaL_error(L, "Failed to start thread (err: 0x%08X)", res);
    }
    return 0;
}

static int thread_error(lua_State *L){
    Thread *thread = (Thread *)luaL_checkudata(L, 1, "thread");
    if(thread->error != NULL) lua_pushstring(L, thread->error);
    else lua_pushnil(L);
    return 1;
}

static int thread_running(lua_State *L){
    Thread *thread = (Thread *)luaL_checkudata(L, 1, "thread");
    lua_pushboolean(L, thread->running);
    return 1;
}

static int lua_wait(lua_State *L){
    Thread *thread = (Thread *)luaL_checkudata(L, 1, "thread");
    sceKernelWaitThreadEnd(thread->thread, NULL, NULL);
    return 0;
}

static int lua_waitcb(lua_State *L){
    Thread *thread = (Thread *)luaL_checkudata(L, 1, "thread");
    sceKernelWaitThreadEndCB(thread->thread, NULL, NULL);
    return 0;
}

static int thread_delete(lua_State *L){
    Thread *thread = (Thread *)luaL_checkudata(L, 1, "thread");
    SceKernelThreadInfo info;
    info.size = sizeof(info);
    int ret = sceKernelGetThreadInfo(thread->thread, &info);
    if (ret == 0)
        sceKernelDeleteThread(thread->thread);
    thread->thread = -1;
    return 0;
}

static int thread_gc(lua_State *L){
    Thread *thread = (Thread *)luaL_checkudata(L, 1, "thread");
    if(!thread->running){
        if(thread->error != NULL) free(thread->error);
        if(thread->script != NULL) free(thread->script);
        if(thread->opt_argp != NULL) free(thread->opt_argp);
        SceKernelThreadInfo info;
        info.size = sizeof(info);
        int ret = sceKernelGetThreadInfo(thread->thread, &info);
        if (ret == 0)
            sceKernelDeleteThread(thread->thread);
        thread->thread = -1;
    }
    return 0;
}

static const luaL_Reg thread_lib[] = {
    {"new", thread_new},
    {"start", thread_start},
    {"error", thread_error},
    {"running", thread_running},
    {"wait", lua_wait},
    {"waitcb", lua_waitcb},
    {"delete", thread_delete},
    {NULL, NULL}
};

static const luaL_Reg thread_methods[] = {
    {"start", thread_start},
    {"error", thread_error},
    {"running", thread_running},
    {"wait", lua_wait},
    {"waitcb", lua_waitcb},
    {"delete", thread_delete},
    {"__gc", thread_gc},
    {NULL, NULL}
};

LUALIB_API int luaL_openthread(lua_State *L){
    luaL_newmetatable(L, "thread");
    lua_pushstring(L, "__index");
    lua_pushvalue(L, -2);  /* pushes the metatable */
    lua_settable(L, -3);  /* metatable.__index = metatable */
    
    luaL_register(L, NULL, thread_methods);
    luaL_register(L, "thread", thread_lib);
    return 1;
}