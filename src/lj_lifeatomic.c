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
static bool atomic_mutex_on = false;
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
    if(a->is_bool)
        new_val = lua_toboolean(L, 2);
    else
        new_val = luaL_checkint(L, 2);

    if(a->is_bool)
        lua_pushboolean(L, sceKernelAtomicGetAndSet32(&a->val, new_val));
    else
        lua_pushinteger(L, sceKernelAtomicGetAndSet32(&a->val, new_val));
    return 1;
}

static int atomic_add(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    if(a->is_bool) return 0;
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
    if(a->is_bool) return 0;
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
    if(a->is_bool) return 0;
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
    if(a->is_bool) return 0;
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
    if(a->is_bool) return 0;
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
    if(a->is_bool) return 0;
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

static int atomic_cas(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    SceInt32 expected, new;
    if(a->is_bool)
        expected = lua_toboolean(L, 2), new = lua_toboolean(L, 3);
    else
        expected = luaL_checkint(L, 2), new = luaL_checkint(L, 3);

    if(a->is_bool)
        lua_pushboolean(L, sceKernelAtomicCompareAndSet32(&a->val, expected, new));
    else
        lua_pushinteger(L, sceKernelAtomicCompareAndSet32(&a->val, expected, new));
    return 1;
}

static int atomic_mul32(SceInt32 *p, SceInt32 n, SceInt32 *out) {
    SceInt32 old = __atomic_load_n(p, __ATOMIC_SEQ_CST), new_val;
    for (;;) {
        if (__builtin_mul_overflow(old, n, &new_val)) return -1;
        SceInt32 seen = sceKernelAtomicCompareAndSet32(p, old, new_val);
        if (seen == old) {
            *out = new_val; return 0;
        }
        old = seen;
    }
}

static int atomic_div32(SceInt32 *p, SceInt32 n, SceInt32 *out) {
    if (n == 0) return -2;
    SceInt32 old = __atomic_load_n(p, __ATOMIC_SEQ_CST), new_val;
    for (;;) {
        if (old == INT32_MIN && n == -1) return -1;
        new_val = old / n;
        SceInt32 seen = sceKernelAtomicCompareAndSet32(p, old, new_val);
        if (seen == old) { *out = new_val; return 0; }
        old = seen;
    }
}

static int atomic_mul(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    if(a->is_bool) return 0;
    SceInt32 n = luaL_checkint(L, 2);
    SceInt32 res;
    int rc = atomic_mul32(&a->val, n, &res);
    if (rc == -1) return luaL_error(L, "Atomic integer overflow");
    lua_pushinteger(L, res);
    return 1;
}

static int atomic_div(lua_State *L){
    Atomic *a = luaL_checkatomic(L, 1);
    if(a->is_bool) return 0;
    SceInt32 n = luaL_checkint(L, 2);
    SceInt32 res;
    int rc = atomic_div32(&a->val, n, &res);
    if (rc == -1) return luaL_error(L, "Atomic integer overflow");
    else if (rc == -2) return luaL_error(L, "Atomic division by zero");
    lua_pushinteger(L, res);
    return 1;
}

static void atomic_unref(Atomic *a){
    SceInt32 left = sceKernelAtomicSubAndGet32(&a->refs, 1);
    if(left == 0) free(a);
}

static int atomic_release(lua_State *L){
    Atomic **ud = (Atomic **)luaL_checkudata(L, 1, "atomic");

    if(*ud) atomic_unref(*ud), *ud = NULL;
    return 0;
}

static int atomic_remove(lua_State *L){
    const char *name = luaL_checkstring(L, 1);
    Atomic *c = NULL;

    sceKernelLockLwMutex(&atomic_mutex, 1, NULL);
    for (int i = 0; i < atomic_count; i++) {
        if (strcmp(atomic_list[i]->name, name) == 0) {
            c = atomic_list[i];
            atomic_list[i] = atomic_list[--atomic_count];
            break;
        }
    }
    sceKernelUnlockLwMutex(&atomic_mutex, 1);

    if (c) atomic_unref(c);
    lua_pushboolean(L, c != NULL);
    return 1;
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
    {"cas", atomic_cas},
    {"mul", atomic_mul},
    {"div", atomic_div},
    {"release", atomic_release},
    {"remove", atomic_remove},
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
    {"cas", atomic_cas},
    {"mul", atomic_mul},
    {"div", atomic_div},
    {"release", atomic_release},
    {"__gc", atomic_release},
    {NULL, NULL}
};

LUALIB_API int luaL_openatomic(lua_State *L){
    if(!atomic_mutex_on){
        sceKernelCreateLwMutex(&atomic_mutex, "LifeLua Global Atomic Lock", 0, 0, NULL);
        atomic_mutex_on = true;
    }

    luaL_newmetatable(L, "atomic");
	lua_pushstring(L, "__index");
    lua_pushvalue(L, -2);  /* pushes the metatable */
    lua_settable(L, -3);  /* metatable.__index = metatable */
    
    luaL_register(L, NULL, atomic_methods);

    luaL_register(L, "atomic", atomic_lib);
    return 1;
}