/*
    LifeLua PS Vita
    Atomic library
*/

#include "lj_lifeinit.h"

typedef struct {
    SceInt32 val;
    SceInt32 refs;
    SceUInt8 is_bool;
    char name[64];
} Atomic;

Atomic **atomic_list = NULL;
static int atomic_count = 0;
static int atomic_cap   = 0;
SceKernelLwMutexWork atomic_mutex;

static Atomic *luaL_checkatomic(lua_State *L, int idx) {
    Atomic **ud = (Atomic **)luaL_checkudata(L, idx, "atomic");
    if (!*ud) luaL_error(L, "Atomic already released");
    return *ud;
}

static Atomic *find_atomic(const char *name) {
    for (int i = 0; i < atomic_count; i++)
        if (strcmp(atomic_list[i]->name, name) == 0) return atomic_list[i];
    return NULL;
}

static int atomic_new(lua_State *L){
    SceUInt8 is_bool = SCE_FALSE;
    SceInt32 initial_val = 0;
    const char *name = luaL_checkstring(L, 1);

    if(lua_isboolean(L, 2)){
        is_bool = SCE_TRUE;
        initial_val = lua_toboolean(L, 2);
    }else if(lua_isnumber(L, 2))
        initial_val = luaL_checkint(L, 2);
    else
        luaL_typerror(L, 2, "number or boolean");

    sceKernelLockLwMutex(&atomic_mutex, 1, NULL);

    if(find_atomic(name) != NULL){
        sceKernelUnlockLwMutex(&atomic_mutex, 1);
        return luaL_error(L, "Atomic already exists");
    }

    if (atomic_count == atomic_cap) {
        int ncap = atomic_cap ? atomic_cap * 2 : 8;
        Atomic **nl = realloc(atomic_list, ncap * sizeof(*nl));
        if (!nl){
            sceKernelUnlockLwMutex(&atomic_mutex, 1);
            return lua_pushnil(L), 1;
        }
        atomic_list = nl; atomic_cap = ncap;
    }
    Atomic *c = calloc(1, sizeof(*c));
    if (!c){
        sceKernelUnlockLwMutex(&atomic_mutex, 1);
        return lua_pushnil(L), 1;
    }
    sceClibStrncpy(c->name, name, 64 - 1);
    c->val = initial_val;
    c->is_bool = is_bool;
    c->refs = 1;
    atomic_list[atomic_count++] = c;

    if(c) sceKernelAtomicAddAndGet32(&c->refs, 1);

    sceKernelUnlockLwMutex(&atomic_mutex, 1);

    Atomic **val = (Atomic **)lua_newuserdata(L, sizeof(Atomic *));
    *val = c;

    luaL_getmetatable(L, "atomic");
    lua_setmetatable(L, -2);
    return 1;
}

static int atomic_find(lua_State *L){
    Atomic *c = NULL;
    const char *name = luaL_checkstring(L, 1);

    sceKernelLockLwMutex(&atomic_mutex, 1, NULL);

    int i;
    for (i = 0; i < atomic_count; i++)
        if (strcmp(atomic_list[i]->name, name) == 0) break;
    if(i == -1) return lua_pushnil(L), 1;
    c = atomic_list[i];
    if(c) sceKernelAtomicAddAndGet32(&c->refs, 1);

    sceKernelUnlockLwMutex(&atomic_mutex, 1);

    Atomic **val = (Atomic **)lua_newuserdata(L, sizeof(Atomic *));
    *val = c;

    luaL_getmetatable(L, "atomic");
    lua_setmetatable(L, -2);
    return 1;
}

static int atomic_get(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    if(a->is_bool)
        lua_pushboolean(L, __atomic_load_n(&a->val, __ATOMIC_SEQ_CST));
    else
        lua_pushinteger(L, __atomic_load_n(&a->val, __ATOMIC_SEQ_CST));
    return 1;
}

static int atomic_set(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    SceInt32 new_val;
    if(lua_isboolean(L, 2))
        new_val = lua_toboolean(L, 2);
    else if(lua_isnumber(L, 2))
        new_val = luaL_checkint(L, 2);
    else
        luaL_typerror(L, 2, "number or boolean");

    lua_pushinteger(L, sceKernelAtomicGetAndSet32(&a->val, new_val));
    return 1;
}

static int atomic_add(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    SceInt32 new_val;
    if(lua_isboolean(L, 2))
        new_val = lua_toboolean(L, 2);
    else if(lua_isnumber(L, 2))
        new_val = luaL_checkint(L, 2);
    else
        luaL_typerror(L, 2, "number or boolean");

    lua_pushinteger(L, sceKernelAtomicGetAndAdd32(&a->val, new_val));
    return 1;
}

static int atomic_sub(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    SceInt32 new_val;
    if(lua_isboolean(L, 2))
        new_val = lua_toboolean(L, 2);
    else if(lua_isnumber(L, 2))
        new_val = luaL_checkint(L, 2);
    else
        luaL_typerror(L, 2, "number or boolean");

    lua_pushinteger(L, sceKernelAtomicGetAndSub32(&a->val, new_val));
    return 1;
}

static int atomic_band(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    SceInt32 new_val;
    if(lua_isboolean(L, 2))
        new_val = lua_toboolean(L, 2);
    else if(lua_isnumber(L, 2))
        new_val = luaL_checkint(L, 2);
    else
        luaL_typerror(L, 2, "number or boolean");

    lua_pushinteger(L, sceKernelAtomicGetAndAnd32(&a->val, new_val));
    return 1;
}

static int atomic_bor(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    SceInt32 new_val;
    if(lua_isboolean(L, 2))
        new_val = lua_toboolean(L, 2);
    else if(lua_isnumber(L, 2))
        new_val = luaL_checkint(L, 2);
    else
        luaL_typerror(L, 2, "number or boolean");

    lua_pushinteger(L, sceKernelAtomicGetAndOr32(&a->val, new_val));
    return 1;
}

static int atomic_bxor(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    SceInt32 new_val;
    if(lua_isboolean(L, 2))
        new_val = lua_toboolean(L, 2);
    else if(lua_isnumber(L, 2))
        new_val = luaL_checkint(L, 2);
    else
        luaL_typerror(L, 2, "number or boolean");

    lua_pushinteger(L, sceKernelAtomicGetAndXor32(&a->val, new_val));
    return 1;
}

static int atomic_bclear(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    SceInt32 new_val;
    if(lua_isboolean(L, 2))
        new_val = lua_toboolean(L, 2);
    else if(lua_isnumber(L, 2))
        new_val = luaL_checkint(L, 2);
    else
        luaL_typerror(L, 2, "number or boolean");

    lua_pushinteger(L, sceKernelAtomicGetAndClear32(&a->val, new_val));
    return 1;
}

static int atomic_release(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);

    SceInt32 left = sceKernelAtomicSubAndGet32(&a->refs, 1);
    
    return 0;
}

static luaL_Reg atomic_lib[] = {
    {"new", atomic_new},
    {"find", atomic_find},
    {"get", atomic_get},
    {"set", atomic_set},
    {"add", atomic_add},
    {"sub", atomic_sub},
    {"band", atomic_band},
    {"bor", atomic_bor},
    {"bxor", atomic_bxor},
    {"bclear", atomic_bclear},
    {NULL, NULL}
};

static luaL_Reg atomic_methods[] = {
    {"get", atomic_get},
    {"set", atomic_set},
    {"add", atomic_add},
    {"sub", atomic_sub},
    {"band", atomic_band},
    {"bor", atomic_bor},
    {"bxor", atomic_bxor},
    {"bclear", atomic_bclear},
    {NULL, NULL}
};

LUALIB_API int luaL_openatomic(lua_State *L){
    sceKernelCreateLwMutex(&atomic_mutex, "LifeLua Global Atomic Lock", 0, 0, NULL);

    luaL_newmetatable(L, "atomic");
	lua_pushstring(L, "__index");
    lua_pushvalue(L, -2);  /* pushes the metatable */
    lua_settable(L, -3);  /* metatable.__index = metatable */
    
    luaL_register(L, NULL, atomic_methods);

    luaL_register(L, "atomic", atomic_lib);
    return 1;
}