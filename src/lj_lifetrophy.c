/*
    LifeLua PS Vita
    Trophy library
*/

#include "lj_lifeinit.h"

/* sizes */
#define SCE_NP_TROPHY_NUM_MAX							(128)

#define SCE_NP_TROPHY_GAME_TITLE_MAX_SIZE				(128)
#define SCE_NP_TROPHY_GAME_DESCR_MAX_SIZE				(1024)
#define SCE_NP_TROPHY_GROUP_TITLE_MAX_SIZE				(128)
#define SCE_NP_TROPHY_GROUP_DESCR_MAX_SIZE				(1024)
#define SCE_NP_TROPHY_NAME_MAX_SIZE						(128)
#define SCE_NP_TROPHY_DESCR_MAX_SIZE					(1024)

/* grade */
#define SCE_NP_TROPHY_GRADE_UNKNOWN						(0)
#define SCE_NP_TROPHY_GRADE_PLATINUM					(1)
#define SCE_NP_TROPHY_GRADE_GOLD						(2)
#define SCE_NP_TROPHY_GRADE_SILVER						(3)
#define SCE_NP_TROPHY_GRADE_BRONZE						(4)

/* types */
typedef SceInt32 SceNpTrophyHandle;
typedef SceInt32 SceNpTrophyContext;
typedef SceInt32 SceNpTrophyId;
typedef SceInt32 SceNpTrophyGroupId;
typedef SceInt32 SceNpTrophyGrade;

#define SCE_NP_TROPHY_INVALID_HANDLE		(-1)
#define SCE_NP_TROPHY_INVALID_CONTEXT		(-1)
#define SCE_NP_TROPHY_INVALID_TROPHY_ID		(-1)
#define SCE_NP_TROPHY_INVALID_GROUP_ID		(-2)
#define SCE_NP_TROPHY_BASE_GAME_GROUP_ID	(-1)

typedef struct SceNpTrophyGameDetails {
	SceSize size;
	SceUInt32 numGroups;
	SceUInt32 numTrophies;
	SceUInt32 numPlatinum;
	SceUInt32 numGold;
	SceUInt32 numSilver;
	SceUInt32 numBronze;
	SceChar8 title[SCE_NP_TROPHY_GAME_TITLE_MAX_SIZE];
	SceChar8 description[SCE_NP_TROPHY_GAME_DESCR_MAX_SIZE];
} SceNpTrophyGameDetails;

typedef struct SceNpTrophyGameData {
	SceSize size;
	SceUInt32 unlockedTrophies;
	SceUInt32 unlockedPlatinum;
	SceUInt32 unlockedGold;
	SceUInt32 unlockedSilver;
	SceUInt32 unlockedBronze;
	SceUInt32 progressPercentage;
} SceNpTrophyGameData;

typedef struct SceNpTrophyGroupDetails {
	SceSize size;
	SceNpTrophyGroupId groupId;
	SceUInt32 numTrophies;
	SceUInt32 numPlatinum;
	SceUInt32 numGold;
	SceUInt32 numSilver;
	SceUInt32 numBronze;
	SceChar8 title[SCE_NP_TROPHY_GROUP_TITLE_MAX_SIZE];
	SceChar8 description[SCE_NP_TROPHY_GROUP_DESCR_MAX_SIZE];
} SceNpTrophyGroupDetails;

typedef struct SceNpTrophyGroupData {
	SceSize size;
	SceNpTrophyGroupId groupId;
	SceUInt32 unlockedTrophies;
	SceUInt32 unlockedPlatinum;
	SceUInt32 unlockedGold;
	SceUInt32 unlockedSilver;
	SceUInt32 unlockedBronze;
	SceUInt32 progressPercentage;
} SceNpTrophyGroupData;

typedef struct SceNpTrophyDetails {
	SceSize size;
	SceNpTrophyId trophyId;
	SceNpTrophyGrade trophyGrade;
	SceNpTrophyGroupId groupId;
	SceBool hidden;
	SceChar8 name[SCE_NP_TROPHY_NAME_MAX_SIZE];
	SceChar8 description[SCE_NP_TROPHY_DESCR_MAX_SIZE];
} SceNpTrophyDetails;

typedef struct SceNpTrophyData {
	SceSize size;
	SceNpTrophyId trophyId;
	SceBool unlocked;
	SceUInt8 reserved[4];
	SceRtcTick timestamp;
} SceNpTrophyData;

/* trophy flag array */
#define SCE_NP_TROPHY_FLAG_SETSIZE			(128)
#define SCE_NP_TROPHY_FLAG_BITS				(sizeof(SceNpTrophyFlagMask) * 8)
#define SCE_NP_TROPHY_FLAG_BITS_ALL			((SceNpTrophyFlagMask)-1)
#define SCE_NP_TROPHY_FLAG_BITS_SHIFT		(5)
#define SCE_NP_TROPHY_FLAG_BITS_MASK		(SCE_NP_TROPHY_FLAG_BITS - 1)
#define SCE_NP_TROPHY_FLAG_BITS_MAX			(SCE_NP_TROPHY_FLAG_SETSIZE - 1)

typedef SceUInt32 SceNpTrophyFlagMask;
typedef struct SceNpTrophyFlagArray {
	SceNpTrophyFlagMask flagBits[SCE_NP_TROPHY_FLAG_SETSIZE >> SCE_NP_TROPHY_FLAG_BITS_SHIFT];
} SceNpTrophyFlagArray;

#define SCE_NP_TROPHY_FLAG_SET(n, p) \
	((p)->flagBits[(n) >> SCE_NP_TROPHY_FLAG_BITS_SHIFT] |= (1 << ((n) & SCE_NP_TROPHY_FLAG_BITS_MASK)))
#define SCE_NP_TROPHY_FLAG_CLR(n, p) \
	((p)->flagBits[(n) >> SCE_NP_TROPHY_FLAG_BITS_SHIFT] &= ~(1 << ((n) & SCE_NP_TROPHY_FLAG_BITS_MASK)))
#define SCE_NP_TROPHY_FLAG_ISSET(n, p) \
	((p)->flagBits[(n) >> SCE_NP_TROPHY_FLAG_BITS_SHIFT] & (1 << ((n) & SCE_NP_TROPHY_FLAG_BITS_MASK)))
#define SCE_NP_TROPHY_FLAG_ZERO(p) do { \
	SceNpTrophyFlagArray *__fa = (p); \
	SceNpTrophyFlagMask __i; \
	for(__i = 0; __i < (SCE_NP_TROPHY_FLAG_SETSIZE >> SCE_NP_TROPHY_FLAG_BITS_SHIFT); __i++) \
		__fa->flagBits[__i] = 0; \
	} while(0)
#define SCE_NP_TROPHY_FLAG_SET_ALL(p) do { \
	SceNpTrophyFlagArray *__fa = (p); \
	SceNpTrophyFlagMask __i; \
	for(__i = 0; __i < (SCE_NP_TROPHY_FLAG_SETSIZE >> SCE_NP_TROPHY_FLAG_BITS_SHIFT); __i++) \
		__fa->flagBits[__i] = SCE_NP_TROPHY_FLAG_BITS_ALL; \
	} while(0)

/* functions */
int sceNpTrophyInit(void *opt);

int sceNpTrophyTerm(void);

int sceNpTrophyCreateHandle(
	SceNpTrophyHandle *handle
	);

int sceNpTrophyDestroyHandle(
	SceNpTrophyHandle handle
	);

int sceNpTrophyAbortHandle(
	SceNpTrophyHandle handle
	);

int sceNpTrophyCreateContext(
	SceNpTrophyContext *context,
	const SceNpCommunicationId *commId,
	const SceNpCommunicationSignature *commSign,
	SceUInt64 options
	);

int sceNpTrophyDestroyContext(
	SceNpTrophyContext context
	);

int sceNpTrophyUnlockTrophy(
	SceNpTrophyContext context,
	SceNpTrophyHandle handle,
	SceNpTrophyId trophyId,
	SceNpTrophyId *platinumId
	);

int sceNpTrophyGetTrophyUnlockState(
	SceNpTrophyContext context,
	SceNpTrophyHandle handle,
	SceNpTrophyFlagArray *flags,
	SceUInt32 *count
	);

int sceNpTrophyGetGameInfo(
	SceNpTrophyContext context,
	SceNpTrophyHandle handle,
	SceNpTrophyGameDetails *details,
	SceNpTrophyGameData *data
	);

int sceNpTrophyGetGroupInfo(
	SceNpTrophyContext context,
	SceNpTrophyHandle handle,
	SceNpTrophyGroupId groupId,
	SceNpTrophyGroupDetails *details,
	SceNpTrophyGroupData *data
	);

int sceNpTrophyGetTrophyInfo(
	SceNpTrophyContext context,
	SceNpTrophyHandle handle,
	SceNpTrophyId trophyId,
	SceNpTrophyDetails *details,
	SceNpTrophyData *data
	);

int sceNpTrophyGetGameIcon(
	SceNpTrophyContext context,
	SceNpTrophyHandle handle,
	void *buffer,
	SceSize *size
	);

int sceNpTrophyGetGroupIcon(
	SceNpTrophyContext context,
	SceNpTrophyHandle handle,
	SceNpTrophyGroupId groupId,
	void *buffer,
	SceSize *size
	);

int sceNpTrophyGetTrophyIcon(
	SceNpTrophyContext context,
	SceNpTrophyHandle handle,
	SceNpTrophyId trophyId,
	void *buffer,
	SceSize *size
	);

#define SCE_NP_TROPHY_SETUP_DIALOG_ERROR_PARAM			(0x80102601)

typedef struct SceNpTrophySetupDialogParam {
	SceUInt32 sdkVersion;
	SceCommonDialogParam commonParam;
	SceNpTrophyContext context;
	SceUInt32 options;
	SceUInt8 reserved[128];
} SceNpTrophySetupDialogParam;

typedef struct SceNpTrophySetupDialogResult {
	SceInt32 result;
	SceUInt8 reserved[128];
} SceNpTrophySetupDialogResult;

#define SCE_NP_TROPHY_SETUP_DIALOG_OPTION_SHOW_PROCESSING_DIALOG 0x00000001

static inline
void sceNpTrophySetupDialogParamInit(SceNpTrophySetupDialogParam* param)
{
	sceClibMemset( param, 0x0, sizeof(SceNpTrophySetupDialogParam) );
	_sceCommonDialogSetMagicNumber( &param->commonParam );
	param->sdkVersion = PSP2_SDK_VERSION;
	param->context = SCE_NP_TROPHY_INVALID_CONTEXT;
	param->options = 0;
}

SceInt32 sceNpTrophySetupDialogInit(SceNpTrophySetupDialogParam* param);

SceCommonDialogStatus sceNpTrophySetupDialogGetStatus(void);

SceInt32 sceNpTrophySetupDialogAbort(void);

SceInt32 sceNpTrophySetupDialogGetResult(SceNpTrophySetupDialogResult* result);

SceInt32 sceNpTrophySetupDialogTerm(void);

static char signature[160] = {0xb9, 0xdd, 0xe1, 0x3b, 0x01, 0x00};

static SceNpTrophyContext trp_ctx;
static SceNpTrophyId platinum_id = -1;

bool trophy_lib_inited = false;

SceNpTrophyFlagArray trophies_unlocked;
SceUInt32 n_trophies;

SceUID trp_request_mutex;
SceUID tropies_unlocker_thd;

#define TRP_QUEUE_SIZE 128
static int trp_queue[TRP_QUEUE_SIZE];
static volatile int trp_head = 0, trp_tail = 0;

int trophies_unlocker(SceSize args, void *argp) {
	while(true) {
		sceKernelWaitSema(trp_request_mutex, 1, NULL);
		int id = trp_queue[trp_head];
		trp_head = (trp_head + 1) % TRP_QUEUE_SIZE;
		SceNpTrophyHandle trp_handle;
		sceNpTrophyCreateHandle(&trp_handle);
		sceNpTrophyUnlockTrophy(trp_ctx, trp_handle, id, &platinum_id);
		sceNpTrophyDestroyHandle(trp_handle);
	}
}

static int trophy_init(lua_State *L){
	if(trophy_lib_inited) return 0;
    const char *comm_id = luaL_checkstring(L, 1);
	sceNpTrophyInit(NULL);
	int res = sceNpTrophyCreateContext(&trp_ctx, (SceNpCommunicationId *)comm_id, (SceNpCommunicationSignature *)signature, 0);
	if (res < 0)
		return 0;
	SceNpTrophySetupDialogParam setupParam;
	sceNpTrophySetupDialogParamInit(&setupParam);
	if(lua_toboolean(L, 2)) setupParam.options = SCE_NP_TROPHY_SETUP_DIALOG_OPTION_SHOW_PROCESSING_DIALOG;
	setupParam.context = trp_ctx;
	sceNpTrophySetupDialogInit(&setupParam);
	while (sceNpTrophySetupDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
		lua_getglobal(L, "LifeLuaTrophySetupDialog");
		if (lua_isfunction(L, -1))
			lua_call(L, 0, 0);
		else lua_pop(L, 1);

        vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen();
    }
	sceNpTrophySetupDialogTerm();
	
	trp_request_mutex = sceKernelCreateSema("LifeLua Trophy Request Semaphore", 0, 0, TRP_QUEUE_SIZE, NULL);
	tropies_unlocker_thd = sceKernelCreateThread("LifeLua Trophy Unlocking Thread", &trophies_unlocker, 0x10000100, 0x10000, 0, 0, NULL);
	sceKernelStartThread(tropies_unlocker_thd, 0, NULL);
	
	SceNpTrophyHandle trp_handle;
	sceNpTrophyCreateHandle(&trp_handle);
	sceNpTrophyGetTrophyUnlockState(trp_ctx, trp_handle, &trophies_unlocked, &n_trophies);
	sceNpTrophyDestroyHandle(trp_handle);
	
	trophy_lib_inited = true;
    return 0;
}

static int trophy_isunlocked(lua_State *L) {
	SceUInt32 id = luaL_checkint(L, 1);
	if (trophy_lib_inited)
		return lua_pushboolean(L, SCE_NP_TROPHY_FLAG_ISSET(id, &trophies_unlocked)), 1;
	return luaL_error(L, "Trophy library hasn't been initialized");
}

static int trophy_unlock(lua_State *L) {
	SceInt32 id = luaL_checkint(L, 1);
	if (trophy_lib_inited && !SCE_NP_TROPHY_FLAG_ISSET(id, &trophies_unlocked)) {
		SCE_NP_TROPHY_FLAG_SET(id, &trophies_unlocked);
		trp_queue[trp_tail] = id;
    	trp_tail = (trp_tail + 1) % TRP_QUEUE_SIZE;
    	sceKernelSignalSema(trp_request_mutex, 1);
	}
	else if(!trophy_lib_inited) return luaL_error(L, "Trophy library hasn't been initialized");
	lua_pushboolean(L, platinum_id != -1);
	return 1;
}

static int trophy_count(lua_State *L){
	if(!trophy_lib_inited) return luaL_error(L, "Trophy library hasn't been initialized");

	lua_pushinteger(L, n_trophies);
	return 1;
}

static int trophy_info(lua_State *L){
	if(!trophy_lib_inited) return luaL_error(L, "Trophy library hasn't been initialized");
	SceNpTrophyHandle trp_handle;
	sceNpTrophyCreateHandle(&trp_handle);
	if(lua_isnoneornil(L, 1)){
		SceNpTrophyGameDetails details;
		details.size = sizeof(details);
		SceNpTrophyGameData data;
		data.size = sizeof(data);
		sceNpTrophyGetGameInfo(trp_ctx, trp_handle, &details, &data);

		lua_newtable(L);
		lua_pushinteger(L, details.numTrophies); lua_setfield(L, -2, "trophies");
		lua_pushinteger(L, details.numBronze); lua_setfield(L, -2, "bronze");
		lua_pushinteger(L, details.numSilver); lua_setfield(L, -2, "silver");
		lua_pushinteger(L, details.numGold); lua_setfield(L, -2, "gold");
		lua_pushinteger(L, details.numPlatinum); lua_setfield(L, -2, "platinum");
		lua_pushinteger(L, details.numGroups); lua_setfield(L, -2, "groups");
		lua_pushstring(L, (const char *)details.title); lua_setfield(L, -2, "title");
		lua_pushstring(L, (const char *)details.description); lua_setfield(L, -2, "description");
		lua_newtable(L);
		lua_pushinteger(L, data.unlockedTrophies); lua_setfield(L, -2, "trophies");
		lua_pushinteger(L, data.unlockedPlatinum); lua_setfield(L, -2, "platinum");
		lua_pushinteger(L, data.unlockedGold); lua_setfield(L, -2, "gold");
		lua_pushinteger(L, data.unlockedSilver); lua_setfield(L, -2, "silver");
		lua_pushinteger(L, data.unlockedBronze); lua_setfield(L, -2, "bronze");
		lua_pushinteger(L, data.progressPercentage); lua_setfield(L, -2, "percentage");
		lua_setfield(L, -2, "unlocked");
	}else{
		SceNpTrophyId id = luaL_checkint(L, 1);
		SceNpTrophyDetails details;
		details.size = sizeof(details);
		SceNpTrophyData data;
		data.size = sizeof(data);
		sceNpTrophyGetTrophyInfo(trp_ctx, trp_handle, id, &details, &data);
		lua_newtable(L);
		lua_pushinteger(L, details.trophyGrade); lua_setfield(L, -2, "grade");
		lua_pushinteger(L, details.groupId); lua_setfield(L, -2, "groupid");
		lua_pushstring(L, (const char *)details.name); lua_setfield(L, -2, "name");
		lua_pushstring(L, (const char *)details.description); lua_setfield(L, -2, "description");
		lua_pushboolean(L, details.hidden); lua_setfield(L, -2, "hidden");
		lua_pushboolean(L, data.unlocked); lua_setfield(L, -2, "unlocked");
	}
	sceNpTrophyDestroyHandle(trp_handle);
	return 1;
}

static int trophy_term(lua_State *L){
	sceKernelDeleteSema(trp_request_mutex);
	sceKernelDeleteThread(tropies_unlocker_thd);
    sceNpTrophyTerm();
    return 0;
}

static luaL_Reg trophy_lib[] = {
    {"init", trophy_init},
	{"isunlocked", trophy_isunlocked},
	{"unlock", trophy_unlock},
	{"count", trophy_count},
	{"info", trophy_info},
    {"term", trophy_term},
    {NULL, NULL}
};

LUALIB_API int luaL_opentrophy(lua_State *L){
    luaL_register(L, "trophy", trophy_lib);
	luaL_pushglobalint(L, SCE_NP_TROPHY_GRADE_UNKNOWN);
	luaL_pushglobalint(L, SCE_NP_TROPHY_GRADE_PLATINUM);
	luaL_pushglobalint(L, SCE_NP_TROPHY_GRADE_GOLD);
	luaL_pushglobalint(L, SCE_NP_TROPHY_GRADE_SILVER);
	luaL_pushglobalint(L, SCE_NP_TROPHY_GRADE_BRONZE);
    return 0;
}