/*
    LifeLua WIP
    Video library
*/

#include "lj_lifeinit.h"

#define FRAMEBUFFER_ALIGNMENT 0x40000

SceAvPlayerHandle avplayer;
Image *videobuf;
SceAvPlayerFrameInfo video_frame;
SceUID audio_thread;
int videobuf_ref = LUA_NOREF;
bool video_ready = false;
static bool have_frame = false;

static int vaudio_thread(SceSize args, void* argp){
	int ch = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_BGM, 1024, 48000, SCE_AUDIO_OUT_MODE_STEREO);
	sceAudioOutSetConfig(ch, -1, -1, (SceAudioOutMode)-1);
	
	SceAvPlayerFrameInfo audio_frame;
	memset(&audio_frame, 0, sizeof(SceAvPlayerFrameInfo));
	
	int vol_stereo[] = {SCE_AUDIO_OUT_MAX_VOL, SCE_AUDIO_OUT_MAX_VOL};
	sceAudioOutSetVolume(ch, (SceAudioOutChannelFlag)(SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH), vol_stereo);
	
	while (video_ready) {
		if (vol_stereo[0] != SCE_AUDIO_OUT_MAX_VOL) {
			vol_stereo[0] = vol_stereo[1] = SCE_AUDIO_OUT_MAX_VOL;
			sceAudioOutSetVolume(ch, (SceAudioOutChannelFlag)(SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH), vol_stereo);
		}
		if (sceAvPlayerIsActive(avplayer)) {
			if (sceAvPlayerGetAudioData(avplayer, &audio_frame)) {
				sceAudioOutSetConfig(ch, -1, audio_frame.details.audio.sampleRate, audio_frame.details.audio.channelCount == 1 ? SCE_AUDIO_OUT_MODE_MONO : SCE_AUDIO_OUT_MODE_STEREO);
				sceAudioOutOutput(ch, audio_frame.pData);
			} else {
				sceKernelDelayThread(1000);
			}
		} else {
			sceKernelDelayThread(1000);
		}
	}

	sceAudioOutReleasePort(ch);
	
	return sceKernelExitDeleteThread(0);
}

static void *memalloc(void *p, uint32_t alignment, uint32_t size)
{
    return memalign(alignment, size);
}

static void dealloc(void *p, void *ptr)
{
    free(ptr);
}

static void *gpu_alloc(void *p, uint32_t alignment, uint32_t size)
{
    void *res = NULL;

    if (alignment < FRAMEBUFFER_ALIGNMENT)
        alignment = FRAMEBUFFER_ALIGNMENT;

    size = ALIGN(size, alignment);
    SceKernelAllocMemBlockOpt opt;
    memset(&opt, 0, sizeof(opt));
    opt.size = sizeof(SceKernelAllocMemBlockOpt);
    opt.attr = SCE_KERNEL_ALLOC_MEMBLOCK_ATTR_HAS_ALIGNMENT;
    opt.alignment = alignment;
    SceUID memblock = sceKernelAllocMemBlock("Video Memblock", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, size, &opt);
    sceKernelGetMemBlockBase(memblock, &res);
    sceGxmMapMemory(res, size, (SceGxmMemoryAttribFlags)(SCE_GXM_MEMORY_ATTRIB_READ | SCE_GXM_MEMORY_ATTRIB_WRITE));
    return res;
}

static void gpu_dealloc(void *p, void *ptr)
{
    SceUID memblock = sceKernelFindMemBlockByAddr(ptr, 0);
    sceGxmUnmapMemory(ptr);
    sceKernelFreeMemBlock(memblock);
}

static int lua_videoload(lua_State *L){
    if (video_ready) return 0;

	const char *path = luaL_checkstring(L, 1);
	bool loop = lua_toboolean(L, 3); // 2nd param is autostart

	videobuf = (Image *)lua_newuserdata(L, sizeof(Image));
	luaL_getmetatable(L, "image");
    lua_setmetatable(L, -2);
	videobuf->tex = calloc(1, sizeof(vita2d_texture));
	videobuf_ref = luaL_ref(L, LUA_REGISTRYINDEX);

    SceAvPlayerInitData init_data;
    memset(&init_data, 0, sizeof(SceAvPlayerInitData));
    init_data.memoryReplacement.allocate = memalloc;
    init_data.memoryReplacement.deallocate = dealloc;
    init_data.memoryReplacement.allocateTexture = gpu_alloc;
    init_data.memoryReplacement.deallocateTexture = gpu_dealloc;
    init_data.basePriority = 125;
    init_data.numOutputVideoFrameBuffers = 6;
	init_data.debugLevel = 3;
    init_data.autoStart = lua_toboolean(L, 2);
    avplayer = sceAvPlayerInit(&init_data);
	if(avplayer < 0) sceClibPrintf("Video init FAILED: 0x%X", avplayer);

	memset(&video_frame, 0, sizeof(SceAvPlayerFrameInfo));

	int res = sceAvPlayerAddSource(avplayer, path);
	if (res < 0) {
		sceAvPlayerClose(avplayer);
		luaL_unref(L, LUA_REGISTRYINDEX, videobuf_ref);
		videobuf_ref = LUA_NOREF;
		return luaL_error(L, "sceAvPlayerAddSource failed: 0x%08X", res);
	}
	sceAvPlayerSetLooping(avplayer, loop);
	sceAvPlayerSetTrickSpeed(avplayer, 100);

	video_ready = true, have_frame = false;
	audio_thread = sceKernelCreateThread("LifeLua Video Audio Thread", &vaudio_thread, 0x10000100, 0x10000, 0, 0, NULL);
	sceKernelStartThread(audio_thread, 0, NULL);
	return 0;
}

static int video_start(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	if(!sceAvPlayerIsActive(avplayer))
		sceAvPlayerStart(avplayer);
	return 0;
}

static int lua_output(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	if (sceAvPlayerGetVideoData(avplayer, &video_frame)) {
    	sceGxmTextureInitLinear(&videobuf->tex->gxm_tex, video_frame.pData,
    	    SCE_GXM_TEXTURE_FORMAT_YVU420P2_CSC1,
    	    video_frame.details.video.width, video_frame.details.video.height, 0);
    	have_frame = true;
	}
	if (!have_frame) return lua_pushnil(L), 1;
	lua_rawgeti(L, LUA_REGISTRYINDEX, videobuf_ref);
	return 1;
}

static int lua_stop(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	sceAvPlayerStop(avplayer);
	return 0;
}

static int lua_active(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	lua_pushboolean(L, sceAvPlayerIsActive(avplayer));
	return 1;
}

static int lua_vpause(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	sceAvPlayerPause(avplayer);
	return 0;
}

static int lua_vresume(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	sceAvPlayerResume(avplayer);
	return 0;
}

static int lua_time(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	lua_pushnumber(L, sceAvPlayerCurrentTime(avplayer));
	return 1;
}

static int lua_seek(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	uint64_t offset = luaL_checknumber(L, 1); // in seconds
	sceAvPlayerJumpToTime(avplayer, offset*1000);
	if(offset*1000 < sceAvPlayerCurrentTime(avplayer)) sceKernelDelayThread(100000);
	return 0;
}

static int video_speed(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	SceAvPlayerTrickSpeeds speed = luaL_checkint(L, 1);
	sceAvPlayerSetTrickSpeed(avplayer, speed);
	return 0;
}

void video_shutdown(lua_State *L){
	if(!video_ready) return;
	video_ready = false;
	sceKernelWaitThreadEnd(audio_thread, NULL, NULL);
	sceKernelDeleteThread(audio_thread);
	vita2d_wait_rendering_done();
	sceAvPlayerClose(avplayer);
	luaL_unref(L, LUA_REGISTRYINDEX, videobuf_ref);
	videobuf_ref = LUA_NOREF;
	have_frame = false;
}

static int lua_videoclose(lua_State *L){
	if(!video_ready) return luaL_error(L, "Video isn't initialized");
	video_ready = false;
	sceKernelWaitThreadEnd(audio_thread, NULL, NULL);
	sceKernelDeleteThread(audio_thread);
	vita2d_wait_rendering_done();
	sceAvPlayerClose(avplayer);
	luaL_unref(L, LUA_REGISTRYINDEX, videobuf_ref);
	videobuf_ref = LUA_NOREF;
	have_frame = false;
	return 0;
}

static const luaL_Reg video_lib[] = {
    {"load", lua_videoload},
	{"start", video_start},
    {"output", lua_output},
	{"active", lua_active},
	{"pause", lua_vpause},
	{"resume", lua_vresume},
	{"elapsed", lua_time},
	{"seek", lua_seek},
	{"speed", video_speed},
    {"stop", lua_stop},
	{"close", lua_videoclose},
    {NULL, NULL}
};

/*static const luaL_Reg video_methods[] = {
    {"output", lua_output},
    {"stop", lua_stop},
    {"__gc", lua_vclose},
    {NULL, NULL}
};*/

LUALIB_API int luaL_openvideo(lua_State *L) {
	luaL_register(L, "video", video_lib);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_REWIND_32X);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_REWIND_16X);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_REWIND_8X);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_NORMAL);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_2X);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_4X);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_8X);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_16X);
	luaL_pushglobalint(L, SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_32X);
    return 1;
}