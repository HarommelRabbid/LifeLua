/*
    LifeLua WIP
    OS library extension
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

// Newer vitasdk ships its own (incomplete) photo import/review dialog headers;
// skip them so the full definitions below are used instead.
#define _PSP2_COMMON_DIALOG_PHOTO_IMPORT_DIALOG_H
#define _PSP2_COMMON_DIALOG_PHOTO_REVIEW_DIALOG_H
#include <vitasdk.h>
#include <taihen.h>
#include <vita2d.h>

#include "lj_lifeinit.h"

#define SCE_NOTIFICATION_UTIL_TEXT_MAX                     (0x3F)

typedef struct SceNotificationUtilSendParam {
    SceWChar16 text[SCE_NOTIFICATION_UTIL_TEXT_MAX];         // must be null-terminated
    SceInt16 separator;                                      // must be 0
    SceChar8 unknown[0x3F0];
} SceNotificationUtilSendParam;

//photo import dialog
#define SCE_PHOTOIMPORT_DIALOG_CATEGORY_DEFAULT				(0x00000007U)
#define SCE_PHOTOIMPORT_DIALOG_CATEGORY_ALBUM_ALL			(0x00000001U)
#define SCE_PHOTOIMPORT_DIALOG_CATEGORY_ALBUM_CAMERA		(0x00000002U)
#define SCE_PHOTOIMPORT_DIALOG_CATEGORY_ALBUM_SCREENSHOT	(0x00000004U)

#define SCE_PHOTOIMPORT_DIALOG_MAX_FS_PATH					(1024)

#define SCE_PHOTOIMPORT_DIALOG_MAX_PHOTO_TITLE_LENGTH		(64)

#define SCE_PHOTOIMPORT_DIALOG_MAX_PHOTO_TITLE_SIZE			(SCE_PHOTOIMPORT_DIALOG_MAX_PHOTO_TITLE_LENGTH*4)

#define SCE_PHOTOIMPORT_DIALOG_MAX_ITEM_NUM					(1)

typedef enum ScePhotoImportDialogFormatType {
	SCE_PHOTOIMPORT_DIALOG_FORMAT_TYPE_UNKNOWN = 0,
	SCE_PHOTOIMPORT_DIALOG_FORMAT_TYPE_JPEG,
	SCE_PHOTOIMPORT_DIALOG_FORMAT_TYPE_PNG,
	SCE_PHOTOIMPORT_DIALOG_FORMAT_TYPE_GIF,
	SCE_PHOTOIMPORT_DIALOG_FORMAT_TYPE_BMP,
	SCE_PHOTOIMPORT_DIALOG_FORMAT_TYPE_TIFF,
	SCE_PHOTOIMPORT_DIALOG_FORMAT_TYPE_MPO
} ScePhotoImportDialogFormatType;

typedef SceInt32 ScePhotoImportDialogMode;
#define SCE_PHOTOIMPORT_DIALOG_MODE_DEFAULT		(0)

typedef enum ScePhotoImportDialogOrientation {
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_UNKNOWN = 0,
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_TOP_LEFT,
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_TOP_RIGHT,
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_BOTTOM_RIGHT,
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_BOTTOM_LEFT,
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_LEFT_TOP,
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_RIGHT_TOP,
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_RIGHT_BOTTOM,
	SCE_PHOTOIMPORT_DIALOG_ORIENTATION_LEFT_BOTTOM
} ScePhotoImportDialogOrientation;

typedef struct ScePhotoImportDialogFileDataSub {
	SceUInt32 width;
	SceUInt32 height;
	ScePhotoImportDialogFormatType format;
	ScePhotoImportDialogOrientation orientation;
	SceChar8 reserved[32];
} ScePhotoImportDialogFileDataSub;

typedef struct ScePhotoImportDialogFileData {
	SceChar8 fileName[SCE_PHOTOIMPORT_DIALOG_MAX_FS_PATH];
	SceChar8 photoTitle[SCE_PHOTOIMPORT_DIALOG_MAX_PHOTO_TITLE_SIZE];
	SceChar8 reserved[32];
} ScePhotoImportDialogFileData;

typedef struct ScePhotoImportDialogItemData {
	ScePhotoImportDialogFileData fileData;
	ScePhotoImportDialogFileDataSub dataSub;
	SceChar8 reserved[32];
} ScePhotoImportDialogItemData;

typedef struct ScePhotoImportDialogResult {
	SceInt32 result;
	SceUInt32 importedItemNum;
	SceChar8 reserved[32];
} ScePhotoImportDialogResult;

typedef struct ScePhotoImportDialogParam {
	SceUInt32 sdkVersion;
	SceCommonDialogParam commonParam;
	ScePhotoImportDialogMode mode;
	SceUInt32 visibleCategory;
	SceUInt32 itemCount;
	ScePhotoImportDialogItemData *itemData;
	SceChar8 reserved[32];
} ScePhotoImportDialogParam;

static inline
void scePhotoImportDialogParamInit( ScePhotoImportDialogParam *param ){
	sceClibMemset( param, 0x0, sizeof(ScePhotoImportDialogParam) );
	_sceCommonDialogSetMagicNumber( &param->commonParam );
	param->sdkVersion = PSP2_SDK_VERSION;
}

SceInt32 scePhotoImportDialogInit( const ScePhotoImportDialogParam *param );

SceCommonDialogStatus scePhotoImportDialogGetStatus( void );

SceInt32 scePhotoImportDialogGetResult( ScePhotoImportDialogResult* result );

SceInt32 scePhotoImportDialogTerm( void );

SceInt32 scePhotoImportDialogAbort( void );

static ScePhotoImportDialogItemData s_itemData[SCE_PHOTOIMPORT_DIALOG_MAX_ITEM_NUM];

//video import dialog
typedef SceInt32 SceVideoImportDialogMode;
#define SCE_VIDEOIMPORT_DIALOG_MODE_DEFAULT		(0)

#define SCE_VIDEOIMPORT_DIALOG_CATEGORY_DEFAULT				(0x00000003U)
#define SCE_VIDEOIMPORT_DIALOG_CATEGORY_ALL					(0x00000001U)
#define SCE_VIDEOIMPORT_DIALOG_CATEGORY_FOLDER				(0x00000002U)

#define SCE_VIDEOIMPORT_DIALOG_FILTER_NONE				(0x00000000U)
#define SCE_VIDEOIMPORT_DIALOG_FILTER_SELF_RECORDING	(0x00000001U)
#define SCE_VIDEOIMPORT_DIALOG_FILTER_TITLE_ID			(0x00000002U)


#define SCE_VIDEOIMPORT_DIALOG_MAX_TITLE_ID_FILTER_NUM			(10)
#define SCE_VIDEOIMPORT_DIALOG_TITLE_ID_DATA_SIZE			(10)
#define SCE_VIDEOIMPORT_DIALOG_MAX_FS_PATH					(1024)
#define SCE_VIDEOIMPORT_DIALOG_MAX_VIDEO_TITLE_LENGTH		(128)
#define SCE_VIDEOIMPORT_DIALOG_MAX_VIDEO_TITLE_SIZE			(SCE_VIDEOIMPORT_DIALOG_MAX_VIDEO_TITLE_LENGTH*4)
#define SCE_VIDEOIMPORT_DIALOG_MAX_ITEM_NUM					(1)
typedef struct SceVideoImportDialogItemData {
	SceChar8 fileName[SCE_VIDEOIMPORT_DIALOG_MAX_FS_PATH];
	SceChar8 videoTitle[SCE_VIDEOIMPORT_DIALOG_MAX_VIDEO_TITLE_SIZE];
	SceUInt32 width;
	SceUInt32 height;
	SceUInt32 fileSize;
	SceUInt32 duration;
	SceUInt64 updated;
	SceChar8 titleId[SCE_VIDEOIMPORT_DIALOG_TITLE_ID_DATA_SIZE];
	SceChar8 reserved[38];
} SceVideoImportDialogItemData;
typedef struct SceVideoImportDialogResult {
	SceInt32 result;
	SceUInt32 importedItemNum;
	SceChar8 reserved[32];
} SceVideoImportDialogResult;
typedef struct SceVideoImportDialogParam {
	SceUInt32 sdkVersion;
	SceCommonDialogParam commonParam;
	SceVideoImportDialogMode mode;
	SceUInt32 visibleCategory;
	SceUInt32 itemCount;
	SceUInt32 filterType;
	SceUInt32 filterTitleIdNum;
	SceChar8 filterTitleId[SCE_VIDEOIMPORT_DIALOG_MAX_TITLE_ID_FILTER_NUM][SCE_VIDEOIMPORT_DIALOG_TITLE_ID_DATA_SIZE];
	SceVideoImportDialogItemData *itemData;
	SceChar8 reserved[32];
} SceVideoImportDialogParam;
static inline
void sceVideoImportDialogParamInit( SceVideoImportDialogParam *param )
{
	sceClibMemset( param, 0x0, sizeof(SceVideoImportDialogParam) );
	_sceCommonDialogSetMagicNumber( &param->commonParam );
	param->sdkVersion = PSP2_SDK_VERSION;
}
SceInt32 sceVideoImportDialogInit( const SceVideoImportDialogParam *param );
SceCommonDialogStatus sceVideoImportDialogGetStatus( void );
SceInt32 sceVideoImportDialogGetResult( SceVideoImportDialogResult* result );
SceInt32 sceVideoImportDialogTerm( void );
SceInt32 sceVideoImportDialogAbort( void );
static SceVideoImportDialogItemData s_itemData1[SCE_VIDEOIMPORT_DIALOG_MAX_ITEM_NUM];

//photo review
#define SCE_PHOTOREVIEW_DIALOG_ERROR_DECODE							0x80103701
#define SCE_PHOTOREVIEW_DIALOG_ERROR_NO_SPACE						0x80103702
#define SCE_PHOTOREVIEW_DIALOG_ERROR_REGISTRATION					0x80103703
#define SCE_PHOTOREVIEW_DIALOG_ERROR_INTERNAL						0x80103704
#define SCE_PHOTOREVIEW_DIALOG_ERROR_UNSUPPORTED_FILE				0x80103705
#define SCE_PHOTOREVIEW_DIALOG_ERROR_FILE_CORRUPTED					0x80103706
#define SCE_PHOTOREVIEW_DIALOG_ERROR_MEMORY							0x80103707
#define SCE_PHOTOREVIEW_DIALOG_ERROR_REQUIRED_PRX_IS_NOT_LOADED		0x80103708

#define SCE_PHOTOREVIEW_DIALOG_MAX_FS_PATH			(1024)

#define SCE_PHOTOREVIEW_DIALOG_DEFAULT_WORKMEMORY_SIZE	(6 * 1024 * 1024)

#define SCE_PHOTOREVIEW_DIALOG_MAX_PHOTO_TITLE_LENGTH	(64)

#define SCE_PHOTOREVIEW_DIALOG_MAX_PHOTO_TITLE_SIZE	(SCE_PHOTOREVIEW_DIALOG_MAX_PHOTO_TITLE_LENGTH*4)

#define SCE_PHOTOREVIEW_DIALOG_MAX_GAME_TITLE_LENGTH	(64)

#define SCE_PHOTOREVIEW_DIALOG_MAX_GAME_COMMENT_LENGTH	(128)

#define SCE_PHOTOREVIEW_DIALOG_MAX_GAME_COMMENT_SIZE	(SCE_PHOTOREVIEW_DIALOG_MAX_GAME_COMMENT_LENGTH*4)

typedef SceInt32 ScePhotoReviewDialogMode;
#define SCE_PHOTOREVIEW_DIALOG_MODE_DEFAULT			(0)
#define SCE_PHOTOREVIEW_DIALOG_MODE_ONLY_REVIEW		(1)

typedef struct ScePhotoReviewDialogExportParam {
	const SceChar8			*photoTitle;
	const SceChar8			*gameTitle;
	const SceChar8			*gameComment;
	SceChar8				reserved[32];
} ScePhotoReviewDialogExportParam;

typedef struct ScePhotoReviewDialogParam {
	SceUInt32 sdkVersion;
	SceCommonDialogParam commonParam;
	ScePhotoReviewDialogMode mode;
	SceChar8 fileName[SCE_PHOTOREVIEW_DIALOG_MAX_FS_PATH];
	ScePVoid workMemory;
	SceUInt32 workMemorySize;
	const ScePhotoReviewDialogExportParam *exportParam;
	SceChar8 reserved[28];
} ScePhotoReviewDialogParam;

typedef struct ScePhotoReviewDialogResult {
	SceInt32 result;
	SceChar8 reserved[32];
} ScePhotoReviewDialogResult;


static inline
void scePhotoReviewDialogParamInit( ScePhotoReviewDialogParam *param ){
	sceClibMemset( param, 0x0, sizeof(ScePhotoReviewDialogParam) );
	_sceCommonDialogSetMagicNumber( &param->commonParam );
	param->sdkVersion = PSP2_SDK_VERSION;
	param->mode = SCE_PHOTOREVIEW_DIALOG_MODE_DEFAULT;
}

SceInt32 scePhotoReviewDialogInit( const ScePhotoReviewDialogParam *param );

SceCommonDialogStatus scePhotoReviewDialogGetStatus( void );

SceInt32 scePhotoReviewDialogGetResult( ScePhotoReviewDialogResult* result );

SceInt32 scePhotoReviewDialogTerm( void );

SceInt32 scePhotoReviewDialogAbort( void );

//camera import
#define SCE_CAMERAIMPORT_DIALOG_ERROR_CAMERA_ALREADY_USED			(0x80104701)
#define SCE_CAMERAIMPORT_DIALOG_ERROR_INVALID_WORKING_BUFFER		(0x80104702)
#define SCE_CAMERAIMPORT_DIALOG_ERROR_REQUIRED_PRX_IS_NOT_LOADED	(0x80104703)
#define SCE_CAMERAIMPORT_DIALOG_ERROR_REQUIRED_DEVICE_CANNOT_USE	(0x80104704)

#define SCE_CAMERAIMPORT_DIALOG_OUTPUT_MODE_MEMORY_RAW				(0x00000000U)
#define SCE_CAMERAIMPORT_DIALOG_OUTPUT_MODE_MEMORY_JPEG				(0x00000001U)

#define SCE_CAMERAIMPORT_DIALOG_RAW_U8U8U8U8_SIZE_640X480			(640*480*4)
#define SCE_CAMERAIMPORT_DIALOG_RAW_U8U8U8U8_SIZE_640X360			(640*360*4)
#define SCE_CAMERAIMPORT_DIALOG_RAW_U8U8U8U8_SIZE_480X480			(480*480*4)

#define SCE_CAMERAIMPORT_DIALOG_JPEG_MAX_SIZE_640X480				(640*480*4+(96*1024))
#define SCE_CAMERAIMPORT_DIALOG_JPEG_MAX_SIZE_640X360				(640*360*4+(96*1024))
#define SCE_CAMERAIMPORT_DIALOG_JPEG_MAX_SIZE_480X480				(480*480*4+(96*1024))

#define SCE_CAMERAIMPORT_DIALOG_WORKING_BUFFER_SIZE					(2*1024*1024)

#define SCE_CAMERAIMPORT_DIALOG_CAMERA_RESOLUTION_640X480			(0x00000001U)
#define SCE_CAMERAIMPORT_DIALOG_CAMERA_RESOLUTION_640X360			(0x00000002U)
#define SCE_CAMERAIMPORT_DIALOG_CAMERA_RESOLUTION_480X480			(0x00000004U)

#define SCE_CAMERAIMPORT_DIALOG_CAMERA_DEVICE_FRONT					(0x00000001U)
#define SCE_CAMERAIMPORT_DIALOG_CAMERA_DEVICE_REAR					(0x00000002U)

#define SCE_CAMERAIMPORT_DIALOG_ROTATION_MODE_DISABLE				(0x00000000U)
#define SCE_CAMERAIMPORT_DIALOG_ROTATION_MODE_ENABLE				(0x00000001U)

#define SCE_CAMERAIMPORT_DIALOG_MAX_OVERLAY_IMAGE_WIDTH				(848)
#define SCE_CAMERAIMPORT_DIALOG_MAX_OVERLAY_IMAGE_HEIGHT			(480)

#define SCE_CAMERAIMPORT_DIALOG_OVERLAY_MODE_NOT_USE				(0x00000000U)
#define SCE_CAMERAIMPORT_DIALOG_OVERLAY_MODE_DISPLAY				(0x00000001U)
#define SCE_CAMERAIMPORT_DIALOG_OVERLAY_MODE_PRINT					(0x00000002U)
#define SCE_CAMERAIMPORT_DIALOG_OVERLAY_MODE_DISPLAY_AND_PRINT		(0x00000003U)

#define SCE_CAMERAIMPORT_DIALOG_IMAGE_ORIENTATION_NORMAL			(0x00000000U)
#define SCE_CAMERAIMPORT_DIALOG_IMAGE_ORIENTATION_CLOCKWISE_90		(0x00000001U)
#define SCE_CAMERAIMPORT_DIALOG_IMAGE_ORIENTATION_CLOCKWISE_180		(0x00000002U)
#define SCE_CAMERAIMPORT_DIALOG_IMAGE_ORIENTATION_CLOCKWISE_270		(0x00000003U)

typedef struct SceCameraImportDialogMemoryRawParam {

	void* buffer;
	SceSize bufferSize;
	SceGxmTextureType texType;
	SceGxmTextureFormat texFormat;
	SceChar8 reserved[32];
} SceCameraImportDialogMemoryRawParam;

typedef struct SceCameraImportDialogMemoryJpegParam {

	void* buffer;
	SceSize bufferSize;
	SceChar8 reserved[32];
} SceCameraImportDialogMemoryJpegParam;

typedef struct SceCameraImportDialogOverlayImage {

	void *buffer;
	SceSize bufferSize;
	SceUInt32 width;
	SceUInt32 height;
	SceUInt32 stride;
	SceGxmTextureType texType;
	SceGxmTextureFormat texFormat;
	SceChar8 reserved[32];
} SceCameraImportDialogOverlayImage;

typedef struct SceCameraImportDialogParam {
	SceUInt32 sdkVersion;
	SceCommonDialogParam commonParam;
	SceUInt32 outputMode;
	SceCameraImportDialogMemoryRawParam *memRawParam;
	SceCameraImportDialogMemoryJpegParam *memJpegParam;
	SceChar8 reserved1[8];
	void *workingBuffer;
	SceInt32 workingBufferSize;
	SceUInt32 availableResolution;
	SceUInt32 initialResolution;
	SceUInt32 availableDevice;
	SceUInt32 initialDevice;
	SceUInt32 rotationMode;
	SceUInt32 overlayMode;
	SceCameraImportDialogOverlayImage *overlayImage;
	SceChar8 reserved2[48];
} SceCameraImportDialogParam;

typedef struct SceCameraImportDialogOutputParam {
	SceSize size;
	SceUInt32 width;
	SceUInt32 height;
	SceUInt32 device;
	SceUInt32 orientation;
	SceChar8 reserved[32];
} SceCameraImportDialogOutputParam;

typedef struct SceCameraImportDialogResult {
	SceInt32 result;
	SceCameraImportDialogOutputParam output;
	SceChar8 reserved[32];
} SceCameraImportDialogResult;

static inline
void sceCameraImportDialogParamInit( SceCameraImportDialogParam *param ){
	sceClibMemset( param, 0x0, sizeof(SceCameraImportDialogParam) );
	_sceCommonDialogSetMagicNumber( &param->commonParam );
	param->sdkVersion = PSP2_SDK_VERSION;
}

SceInt32 sceCameraImportDialogInit( const SceCameraImportDialogParam *param );

SceCommonDialogStatus sceCameraImportDialogGetStatus( void );

SceInt32 sceCameraImportDialogGetResult( SceCameraImportDialogResult* result );

SceInt32 sceCameraImportDialogTerm( void );

SceInt32 sceCameraImportDialogAbort( void );

#define SCE_CROSS_CONTROLLER_DIALOG_ERROR_PARAM					(0x80107401)
#define SCE_CROSS_CONTROLLER_DIALOG_ERROR_INTERNAL				(0x80107402)
#define SCE_CROSS_CONTROLLER_DIALOG_ERROR_MISMATCH_APP			(0x80107403)
#define SCE_CROSS_CONTROLLER_DIALOG_ERROR_NEED_UPDATE_VITA_SYS	(0x80107404)
#define SCE_CROSS_CONTROLLER_DIALOG_ERROR_NEED_UPDATE_VITA_APP	(0x80107405)
#define SCE_CROSS_CONTROLLER_DIALOG_ERROR_NEED_UPDATE_PS3_SYS	(0x80107406)
#define SCE_CROSS_CONTROLLER_DIALOG_ERROR_NEED_UPDATE_PS3_APP	(0x80107407)

typedef struct SceCrossControllerDialogParam {
	SceUInt32 sdkVersion;
	SceCommonDialogParam commonParam;
	char ps3TitleId[9+1];
	char ps3AppMinVer[5+1];
	SceBool isNoCancel;
	SceUInt8 reserved[12];
} SceCrossControllerDialogParam;

typedef struct SceCrossControllerDialogResult {
	SceInt32 result;
	SceNetInAddr inaddr;
	SceUInt8 reserved[24];
} SceCrossControllerDialogResult;

static inline
void sceCrossControllerDialogParamInit(SceCrossControllerDialogParam *param)
{
	sceClibMemset( param, 0x0, sizeof(SceCrossControllerDialogParam) );
	_sceCommonDialogSetMagicNumber( &param->commonParam );
	param->sdkVersion = PSP2_SDK_VERSION;
}

SceInt32 sceCrossControllerDialogInit(const SceCrossControllerDialogParam *initParam);

SceCommonDialogStatus sceCrossControllerDialogGetStatus(void);

SceInt32 sceCrossControllerDialogAbort(void);

SceInt32 sceCrossControllerDialogGetResult(SceCrossControllerDialogResult *result);

SceInt32 sceCrossControllerDialogTerm(void);

static uint16_t title[SCE_IME_DIALOG_MAX_TITLE_LENGTH];
static uint16_t initial_text[SCE_IME_DIALOG_MAX_TEXT_LENGTH];
static uint16_t input_text[SCE_IME_DIALOG_MAX_TEXT_LENGTH + 1];

void utf16_to_utf8(const uint16_t *src, uint8_t *dst) {
  int i;
  for (i = 0; src[i]; i++) {
    if ((src[i] & 0xFF80) == 0) {
      *(dst++) = src[i] & 0xFF;
    } else if((src[i] & 0xF800) == 0) {
      *(dst++) = ((src[i] >> 6) & 0xFF) | 0xC0;
      *(dst++) = (src[i] & 0x3F) | 0x80;
    } else if((src[i] & 0xFC00) == 0xD800 && (src[i + 1] & 0xFC00) == 0xDC00) {
      *(dst++) = (((src[i] + 64) >> 8) & 0x3) | 0xF0;
      *(dst++) = (((src[i] >> 2) + 16) & 0x3F) | 0x80;
      *(dst++) = ((src[i] >> 4) & 0x30) | 0x80 | ((src[i + 1] << 2) & 0xF);
      *(dst++) = (src[i + 1] & 0x3F) | 0x80;
      i += 1;
    } else {
      *(dst++) = ((src[i] >> 12) & 0xF) | 0xE0;
      *(dst++) = ((src[i] >> 6) & 0x3F) | 0x80;
      *(dst++) = (src[i] & 0x3F) | 0x80;
    }
  }

  *dst = '\0';
}

void utf8_to_utf16(const uint8_t *src, uint16_t *dst) {
  int i;
  for (i = 0; src[i];) {
    if ((src[i] & 0xE0) == 0xE0) {
      *(dst++) = ((src[i] & 0x0F) << 12) | ((src[i + 1] & 0x3F) << 6) | (src[i + 2] & 0x3F);
      i += 3;
    } else if ((src[i] & 0xC0) == 0xC0) {
      *(dst++) = ((src[i] & 0x1F) << 6) | (src[i + 1] & 0x3F);
      i += 2;
    } else {
      *(dst++) = src[i];
      i += 1;
    }
  }

  *dst = '\0';
}

int file_exists(const char* path) {
	SceIoStat stat;
	int res = sceIoGetstat(path, &stat);
	if(res >= 0) return 1;
	else return 0;
}

// Taken from modoru, thanks to TheFloW
void firmware_string(char string[8], unsigned int version) {
	char a = (version >> 24) & 0xf;
	char b = (version >> 20) & 0xf;
	char c = (version >> 16) & 0xf;
	char d = (version >> 12) & 0xf;

	sceClibMemset(string, 0, 8);
	string[0] = '0' + a;
	string[1] = '.';
	string[2] = '0' + b;
	string[3] = '0' + c;
	string[4] = '\0';

	if (d) {
		string[4] = '0' + d;
		string[5] = '\0';
	}
}

static void loadPromoter() {
  	static uint32_t argp[] = { 0x180000, -1, -1, 1, -1, -1 };

  	int result = -1;

  	uint32_t buf[4];
  	buf[0] = sizeof(buf);
  	buf[1] = (uint32_t)&result;
  	buf[2] = -1;
  	buf[3] = -1;

  	sceSysmoduleLoadModuleInternalWithArg(SCE_SYSMODULE_INTERNAL_PAF, sizeof(argp), argp, (const SceSysmoduleOpt *)buf);
	sceSysmoduleLoadModuleInternal(SCE_SYSMODULE_INTERNAL_PROMOTER_UTIL);
	scePromoterUtilityInit();
}

static void unloadPromoter() {
	scePromoterUtilityExit();
	sceSysmoduleUnloadModuleInternal(SCE_SYSMODULE_INTERNAL_PROMOTER_UTIL);
  	uint32_t buf = 0;
  	sceSysmoduleUnloadModuleInternalWithArg(SCE_SYSMODULE_INTERNAL_PAF, 0, NULL, (const SceSysmoduleOpt *)&buf);
}

static int lua_delay(lua_State *L) {
	double secs = luaL_optnumber(L, 1, 0);
    sceKernelDelayThread(secs * 1000*1000);
    return 0;
}

static int lua_delaycb(lua_State *L) {
	double secs = luaL_optnumber(L, 1, 0);
    sceKernelDelayThreadCB(secs * 1000*1000);
    return 0;
}

static int lua_uri(lua_State *L) {
	const char *uri_string = luaL_checkstring(L, 1);
	int flag = luaL_optinteger(L, 2, 0xFFFFF);
	sceAppMgrLaunchAppByUri(flag, uri_string);
	return 0;
}

static int lua_unsafe(lua_State *L){
	lua_pushboolean(L, unsafe);
	return 1;
}

static int lua_bootparams(lua_State *L) {
	//if (!unsafe) return luaL_error(L, "os.launchparams() requires unsafe mode to be activated from the HENkaku settings");
	char bootparams[1024];
	bootparams[0] = 0;
	sceAppMgrGetAppParam(bootparams);
	lua_pushstring(L, bootparams);
	return 1;
}

static int lua_shuttersound(lua_State *L) {
	SceShutterSoundType type = luaL_checkinteger(L, 1);
	sceShutterSoundPlay(type);
	return 0;
}

static int lua_selfexecute(lua_State *L){
	const char* path = luaL_checkstring(L, 1);
	int argc = lua_gettop(L);

    // number of extra args after path
    int arg_count = argc - 1;

    // allocate space for all args + NULL terminator
    char* argv[arg_count + 1];

    for(int i = 2; i <= argc; i++) {
        argv[i - 2] = (char*)luaL_checkstring(L, i);
    }

    argv[arg_count] = NULL;  // terminate argv list
	sceAppMgrLoadExec(path, argv, NULL);
	return 0;
}

static int lua_keyboard(lua_State *L){
	const char* title1 = luaL_checkstring(L, 1);
	const char* default_text = luaL_optstring(L, 2, "");
	SceUInt32 type = luaL_optinteger(L, 3, SCE_IME_TYPE_DEFAULT);
	SceUInt32 mode = luaL_optinteger(L, 4, SCE_IME_DIALOG_TEXTBOX_MODE_DEFAULT);
	SceUInt32 option = luaL_optinteger(L, 5, 0);
	//SceUInt32 button = luaL_optinteger(L, 7, SCE_IME_DIALOG_BUTTON_ENTER);
	SceUInt32 dialog_mode = luaL_optinteger(L, 6, SCE_IME_DIALOG_DIALOG_MODE_DEFAULT);
	SceUInt32 enter_label = luaL_optinteger(L, 7, SCE_IME_ENTER_LABEL_DEFAULT);
	SceUInt32 length = luaL_optinteger(L, 8, SCE_IME_DIALOG_MAX_TEXT_LENGTH);

	if (strlen(title1) > SCE_IME_DIALOG_MAX_TITLE_LENGTH) return luaL_error(L, "Title is too long! Try to shorten it");

	utf8_to_utf16((const uint8_t *)default_text, initial_text);
	utf8_to_utf16((const uint8_t *)title1, title);

	SceImeDialogParam param;
	sceImeDialogParamInit(&param);
	param.supportedLanguages = 0;
	param.languagesForced = SCE_FALSE;
	param.type = type;
	param.title = title;
	param.textBoxMode = mode;
	param.maxTextLength = length;
	param.initialText = initial_text;
	param.inputTextBuffer = input_text;
	if (option > 0) param.option = option;
	param.dialogMode = dialog_mode;
	param.enterLabel = enter_label;
	sceImeDialogInit(&param);

	while (sceImeDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
        //vita2d_start_drawing();

		lua_getglobal(L, "LifeLuaIMEDialog");
		if (lua_isfunction(L, -1)) {
			lua_call(L, 0, 0);
		}

        vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen(); // Clear for next frame
    }

    SceImeDialogResult result;
	sceClibMemset(&result, 0, sizeof(SceImeDialogResult));
    sceImeDialogGetResult(&result);

    if (!((option & SCE_IME_OPTION_MULTILINE && result.button == SCE_IME_DIALOG_BUTTON_CLOSE) || (option != SCE_IME_OPTION_MULTILINE && result.button == SCE_IME_DIALOG_BUTTON_ENTER))) {
		lua_pushnil(L);
	}else{
		char res[SCE_IME_DIALOG_MAX_TEXT_LENGTH+1];
		utf16_to_utf8(input_text, (uint8_t *)res);
		lua_pushstring(L, res);
	}

	sceImeDialogTerm();
	return 1;
}

static int lua_message(lua_State *L) {
	const char *msg = luaL_checkstring(L, 1);
	int type = luaL_optinteger(L, 2, SCE_MSG_DIALOG_BUTTON_TYPE_OK);
	const char *msg1;
	const char *msg2;
	const char *msg3;
	int size1, size2, size3;
	if (type == SCE_MSG_DIALOG_BUTTON_TYPE_3BUTTONS){
		msg1 = luaL_checkstring(L, 3);
		size1 = luaL_checkinteger(L, 4);
		msg2 = luaL_checkstring(L, 5);
		size2 = luaL_checkinteger(L, 6);
		msg3 = luaL_checkstring(L, 7);
		size3 = luaL_checkinteger(L, 8);
	}

	SceMsgDialogUserMessageParam msg_param;
	SceMsgDialogButtonsParam button_param;
  	sceClibMemset(&msg_param, 0, sizeof(msg_param));
	if (type == SCE_MSG_DIALOG_BUTTON_TYPE_3BUTTONS) sceClibMemset(&button_param, 0, sizeof(button_param));
  	msg_param.buttonType = type;
  	msg_param.msg = (SceChar8 *)msg;
	if (type == SCE_MSG_DIALOG_BUTTON_TYPE_3BUTTONS){
		button_param.msg1 = msg1;
		button_param.msg2 = msg2;
		button_param.msg3 = msg3;
		button_param.fontSize1 = size1;
		button_param.fontSize2 = size2;
		button_param.fontSize3 = size3;
	}

  	SceMsgDialogParam param;
  	sceMsgDialogParamInit(&param);
  	_sceCommonDialogSetMagicNumber(&param.commonParam);
  	param.mode = SCE_MSG_DIALOG_MODE_USER_MSG;
	if (type == SCE_MSG_DIALOG_BUTTON_TYPE_3BUTTONS) msg_param.buttonParam = &button_param;
  	param.userMsgParam = &msg_param;
	sceMsgDialogInit(&param);

	while (sceMsgDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
        //vita2d_start_drawing();

		lua_getglobal(L, "LifeLuaMessageDialog");
		if (lua_isfunction(L, -1)) {
			lua_call(L, 0, 0);
		}

        vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen(); // Clear for next frame
    }

	SceMsgDialogResult result;
	sceClibMemset(&result, 0, sizeof(SceMsgDialogResult));
	sceMsgDialogGetResult(&result);
	if(type != SCE_MSG_DIALOG_BUTTON_TYPE_3BUTTONS){
		if ((result.buttonId == SCE_MSG_DIALOG_BUTTON_ID_NO) || (result.buttonId == SCE_MSG_DIALOG_MODE_INVALID)) lua_pushboolean(L, false);
		else lua_pushboolean(L, true);
	}else{
		switch (result.buttonId) {
			case SCE_MSG_DIALOG_BUTTON_ID_BUTTON1:
				lua_pushstring(L, msg1); break;
			case SCE_MSG_DIALOG_BUTTON_ID_BUTTON2:
				lua_pushstring(L, msg2); break;
			case SCE_MSG_DIALOG_BUTTON_ID_BUTTON3:
				lua_pushstring(L, msg3); break;
			default:
				lua_pushnil(L);
		}
	}
	sceMsgDialogTerm();
  	return 1;
}

static int lua_sysmessage(lua_State *L) {
	int type = luaL_checkinteger(L, 1);

	SceMsgDialogSystemMessageParam msg_param;
  	sceClibMemset(&msg_param, 0, sizeof(msg_param));
  	msg_param.sysMsgType = type;
	if(!lua_isnoneornil(L, 2)) msg_param.value = luaL_checkint(L, 2);

  	SceMsgDialogParam param;
  	sceMsgDialogParamInit(&param);
  	_sceCommonDialogSetMagicNumber(&param.commonParam);
  	param.mode = SCE_MSG_DIALOG_MODE_SYSTEM_MSG;
  	param.sysMsgParam = &msg_param;
	sceMsgDialogInit(&param);

	while (sceMsgDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
        //vita2d_start_drawing();

		lua_getglobal(L, "LifeLuaSystemMessageDialog");
		if (lua_isfunction(L, -1)) {
			lua_call(L, 0, 0);
		}

        vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen(); // Clear for next frame
    }

	SceMsgDialogResult result;
	sceClibMemset(&result, 0, sizeof(SceMsgDialogResult));
	sceMsgDialogGetResult(&result);
	if ((result.buttonId == SCE_MSG_DIALOG_BUTTON_ID_NO) || (result.buttonId == SCE_MSG_DIALOG_MODE_INVALID)) lua_pushboolean(L, false);
	else lua_pushboolean(L, true);
	sceMsgDialogTerm();
  	return 1;
}

static int lua_errormessage(lua_State *L) {
	int errorcode = luaL_checkinteger(L, 1);

	SceMsgDialogErrorCodeParam msg_param;
  	sceClibMemset(&msg_param, 0, sizeof(msg_param));
  	msg_param.errorCode = errorcode;

  	SceMsgDialogParam param;
  	sceMsgDialogParamInit(&param);
  	_sceCommonDialogSetMagicNumber(&param.commonParam);
  	param.mode = SCE_MSG_DIALOG_MODE_ERROR_CODE;
  	param.errorCodeParam = &msg_param;
	sceMsgDialogInit(&param);

	while (sceMsgDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
        //vita2d_start_drawing();

		lua_getglobal(L, "LifeLuaErrorCodeDialog");
		if (lua_isfunction(L, -1)) {
			lua_call(L, 0, 0);
		}

        vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen(); // Clear for next frame
    }

	SceMsgDialogResult result;
	sceClibMemset(&result, 0, sizeof(SceMsgDialogResult));
	sceMsgDialogGetResult(&result);
	if ((result.buttonId == SCE_MSG_DIALOG_BUTTON_ID_NO) || (result.buttonId == SCE_MSG_DIALOG_MODE_INVALID)) lua_pushboolean(L, false);
	else lua_pushboolean(L, true);
	sceMsgDialogTerm();
  	return 1;
}

static int lua_progressmessage(lua_State *L) {
	const char *msg = luaL_checkstring(L, 1);

	SceMsgDialogProgressBarParam msg_param;
  	sceClibMemset(&msg_param, 0, sizeof(msg_param));
	msg_param.msg = (const SceChar8 *)msg;
	msg_param.barType = SCE_MSG_DIALOG_PROGRESSBAR_TYPE_PERCENTAGE;

  	SceMsgDialogParam param;
  	sceMsgDialogParamInit(&param);
  	_sceCommonDialogSetMagicNumber(&param.commonParam);
  	param.mode = SCE_MSG_DIALOG_MODE_PROGRESS_BAR;
  	param.progBarParam = &msg_param;
	sceMsgDialogInit(&param);

	while (sceMsgDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
        //vita2d_start_drawing();

		lua_getglobal(L, "LifeLuaProgressMessageDialog");
		if (lua_isfunction(L, -1)) {
			lua_call(L, 0, 0);
		}

        vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen(); // Clear for next frame
    }

	SceMsgDialogResult result;
	sceClibMemset(&result, 0, sizeof(SceMsgDialogResult));
	sceMsgDialogGetResult(&result);
	if ((result.buttonId == SCE_MSG_DIALOG_BUTTON_ID_NO) || (result.buttonId == SCE_MSG_DIALOG_MODE_INVALID)) lua_pushboolean(L, false);
	else lua_pushboolean(L, true);
	sceMsgDialogTerm();
  	return 1;
}

static int lua_progmsg(lua_State *L){
	const char *msg = luaL_checkstring(L, 1);
	sceMsgDialogProgressBarSetMsg(SCE_MSG_DIALOG_PROGRESSBAR_TARGET_BAR_DEFAULT, (SceChar8 *)msg);
	return 0;
}

static int lua_proginc(lua_State *L){
	int inc = luaL_checkinteger(L, 1);
	sceMsgDialogProgressBarInc(SCE_MSG_DIALOG_PROGRESSBAR_TARGET_BAR_DEFAULT, inc);
	return 0;
}

static int lua_progset(lua_State *L){
	int inc = luaL_checkinteger(L, 1);
	sceMsgDialogProgressBarSetValue(SCE_MSG_DIALOG_PROGRESSBAR_TARGET_BAR_DEFAULT, inc);
	return 0;
}

static int lua_closemessage(lua_State *L){
	sceMsgDialogClose();
	return 0;
}

static int lua_abortmessage(lua_State *L){
	sceMsgDialogAbort();
	return 0;
}

static int lua_abortime(lua_State *L){
	sceImeDialogAbort();
	return 0;
}

static int lua_realfirmware(lua_State *L) {
	char fw_str[8];
	SceKernelFwInfo info;
	info.size = sizeof(SceKernelFwInfo);
	_vshSblGetSystemSwVersion(&info);
	firmware_string(fw_str, info.version);
	lua_pushstring(L, fw_str);
	return 1;
}

static int lua_spoofedfirmware(lua_State *L) {
	char fw_str[8];
	SceKernelFwInfo info;
	info.size = sizeof(SceKernelFwInfo);
	sceKernelGetSystemSwVersion(&info);
	firmware_string(fw_str, info.version);
	lua_pushstring(L, fw_str);
	return 1;
}

static int lua_factoryfirmware(lua_State *L) {
	char fw_str[8];
	SceUInt32 ver;
	_vshSblAimgrGetSMI(&ver);
	firmware_string(fw_str, ver);
	lua_pushstring(L, fw_str);
	return 1;
}

static int lua_cex(lua_State *L) {
	lua_pushboolean(L, vshSblAimgrIsCEX());
	return 1;
}

static int lua_dex(lua_State *L) {
	lua_pushboolean(L, vshSblAimgrIsDEX());
	return 1;
}

static int lua_vita(lua_State *L) {
	lua_pushboolean(L, vshSblAimgrIsVITA());
	return 1;
}

static int lua_pstv(lua_State *L) {
	lua_pushboolean(L, vshSblAimgrIsDolce());
	return 1;
}

static int lua_tool(lua_State *L) {
	lua_pushboolean(L, vshSblAimgrIsTool());
	return 1;
}

static int lua_test(lua_State *L) {
	lua_pushboolean(L, vshSblAimgrIsTest());
	return 1;
}

static int lua_username(lua_State *L){
	static SceChar8 username[SCE_SYSTEM_PARAM_USERNAME_MAXSIZE];
	sceAppUtilSystemParamGetString(SCE_SYSTEM_PARAM_ID_USERNAME, username, SCE_SYSTEM_PARAM_USERNAME_MAXSIZE);
	lua_pushstring(L, (char *)username);
	return 1;
}

static int lua_timeformat(lua_State *L){
	int tf;
	sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_TIME_FORMAT, &tf);
	lua_pushinteger(L, tf);
	return 1;
}

static int lua_dateformat(lua_State *L){
	int df;
	sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_DATE_FORMAT, &df);
	lua_pushinteger(L, df);
	return 1;
}

static int lua_closeotherapps(lua_State *L){
	sceAppMgrDestroyOtherApp();
	return 0;
}

static int lua_closeotherapp(lua_State *L){
	const char *name = luaL_checkstring(L, 1);
	sceAppMgrDestroyAppByName(name);
	return 0;
}

static int lua_infobar(lua_State *L){
	SceAppMgrInfoBarVisibility state = luaL_optinteger(L, 1, SCE_APPMGR_INFOBAR_VISIBILITY_INVISIBLE);
	SceAppMgrInfoBarColor color = luaL_optinteger(L, 2, SCE_APPMGR_INFOBAR_COLOR_BLACK);
	SceAppMgrInfoBarTransparency transparency = luaL_optinteger(L, 3, SCE_APPMGR_INFOBAR_TRANSPARENCY_OPAQUE);
	sceAppMgrSetInfobarState(state, color, transparency);
	return 0;
}

static int lua_lock(lua_State *L){
	int argc = lua_gettop(L);
	bool enable = lua_toboolean(L, 1);
	if(enable){
		for (int i = 2; i <= argc; i++) {
			if (lua_type(L, i) == LUA_TNUMBER){
				SceShellUtilLockType type = luaL_checkinteger(L, i);
				sceShellUtilLock(type);
			}
		}
	}else{
		for (int i = 2; i <= argc; i++) {
			if (lua_type(L, i) == LUA_TNUMBER){
				SceShellUtilLockType type = luaL_checkinteger(L, i);
				sceShellUtilUnlock(type);
			}
		}
	}
	return 0;
}

static int lua_ischarging(lua_State *L){
	lua_pushboolean(L, scePowerIsBatteryCharging());
	return 1;
}

static int lua_percent(lua_State *L){
	lua_pushinteger(L, scePowerGetBatteryLifePercent());
	return 1;
}

static int lua_lifetime(lua_State *L){
	lua_pushinteger(L, scePowerGetBatteryLifeTime());
	return 1;
}

static int lua_voltage(lua_State *L){
	lua_pushinteger(L, scePowerGetBatteryVolt());
	return 1;
}

static int lua_soh(lua_State *L){
	lua_pushinteger(L, scePowerGetBatterySOH());
	return 1;
}

static int lua_cyclecount(lua_State *L){
	lua_pushinteger(L, scePowerGetBatteryCycleCount());
	return 1;
}

static int lua_temperature(lua_State *L){
	lua_pushinteger(L, scePowerGetBatteryTemp() / 100); // to celsius
	return 1;
}

static int lua_capacity(lua_State *L){
	lua_pushinteger(L, scePowerGetBatteryFullCapacity());
	return 1;
}

static int lua_remainingcapacity(lua_State *L){
	lua_pushinteger(L, scePowerGetBatteryRemainCapacity());
	return 1;
}

static int lua_externalpower(lua_State *L){
	lua_pushboolean(L, scePowerIsPowerOnline());
	return 1;
}

static int lua_isbatterylow(lua_State *L){
	lua_pushboolean(L, scePowerIsLowBattery());
	return 1;
}

static int lua_tick(lua_State *L){
	SceKernelPowerTickType tick = luaL_optinteger(L, 1, SCE_KERNEL_POWER_TICK_DEFAULT);
	sceKernelPowerTick(tick);
	return 0;
}

static int lua_powerlock(lua_State *L){
	SceKernelPowerTickType tick = luaL_optinteger(L, 1, SCE_KERNEL_POWER_TICK_DEFAULT);
	sceKernelPowerLock(tick);
	return 0;
}

static int lua_powerunlock(lua_State *L){
	SceKernelPowerTickType tick = luaL_optinteger(L, 1, SCE_KERNEL_POWER_TICK_DEFAULT);
	sceKernelPowerUnlock(tick);
	return 0;
}

static int lua_suspendneeded(lua_State *L){
	lua_pushboolean(L, scePowerIsSuspendRequired());
	return 1;
}

static int lua_restart(lua_State *L){
	scePowerRequestColdReset();
	return 0;
}

static int lua_standby(lua_State *L){
	scePowerRequestStandby();
	return 0;
}

static int lua_suspend(lua_State *L){
	scePowerRequestSuspend();
	return 0;
}

static int lua_screenshot(lua_State *L){
	bool enable = lua_toboolean(L, 1);
	if (!enable) sceScreenShotDisable();
	else sceScreenShotEnable();
	return 0;
}

static int lua_screenshotoverlay(lua_State *L){
	const char *path = luaL_checkstring(L, 1);
	int offset_x = luaL_optinteger(L, 2, 0);
	int offset_y = luaL_optinteger(L, 3, 0);
	sceScreenShotDisable();
	if(sceScreenShotSetOverlayImage(path, offset_x, offset_y) < 0) return luaL_error(L, "Doesn't work");
	sceScreenShotEnable();
	return 0;
}

static int lua_screenshotinfo(lua_State *L){
	SceScreenShotParam param;
    sceClibMemset(&param, 0, sizeof(SceScreenShotParam));
	const char *phototitle;
	const char *gametitle;
	const char *gamecomment;
	if (!lua_isnoneornil(L, 1)) phototitle = luaL_checkstring(L, 1);
	if (!lua_isnoneornil(L, 2)) gametitle = luaL_checkstring(L, 2);
	if (!lua_isnoneornil(L, 3)) gamecomment = luaL_checkstring(L, 3);
	if (!lua_isnoneornil(L, 1)) param.photoTitle = (const SceWChar32 *)phototitle;
	if (!lua_isnoneornil(L, 2)) param.gameTitle = (const SceWChar32 *)gametitle;
	if (!lua_isnoneornil(L, 3)) param.gameComment = (const SceWChar32 *)gamecomment;
	sceScreenShotSetParam(&param);
	return 0;
}

/* Mode for screenshot capture */
typedef enum SceScreenShotCaptureMode {
	SCE_SCREENSHOT_CAPTURE_MODE_NORMAL           = 0,
	SCE_SCREENSHOT_CAPTURE_MODE_FORCE_CAPTURE    = 1,
} SceScreenShotCaptureMode;

/* Screenshot capture file information */
typedef struct SceScreenShotCaptureFileInfo {
	SceChar8 path[SCE_SCREENSHOT_MAX_FS_PATH];    /* path of capture file */
} SceScreenShotCaptureFileInfo;

/* Disable screenshot notification */
SceInt32 sceScreenShotDisableNotification(void);

/* Enable screenshot notification */
SceInt32 sceScreenShotEnableNotification(void);

/* Callback function */
typedef SceBool (*SceScreenShotCaptureCancelFunc)(void*);

/* Capture screenshot */
SceInt32 sceScreenShotCapture(
	SceScreenShotCaptureMode mode,
	SceScreenShotCaptureFileInfo *captureFileInfo,
	SceScreenShotCaptureCancelFunc cancelFunc,
	void *userdata);

static int lua_screenshotnotif(lua_State *L){
    bool enable = lua_toboolean(L, 1);
    if (enable) sceScreenShotEnableNotification();
    else sceScreenShotDisableNotification();
    return 0;
}

static int lua_screenshotcapture(lua_State *L){
    SceScreenShotCaptureMode mode = luaL_optinteger(L, 1, SCE_SCREENSHOT_CAPTURE_MODE_FORCE_CAPTURE);
    SceScreenShotCaptureFileInfo captureFileInfo;
    sceClibMemset(&captureFileInfo, 0, sizeof(SceScreenShotCaptureFileInfo));
    sceScreenShotCapture(mode, &captureFileInfo, 0, 0);
    return 0;
}

static int os_mountgamedata(lua_State *L){
	char mp[32] = "";
	const char *app = luaL_checkstring(L, 1);
	const char *patch = luaL_optstring(L, 2, NULL);

	int res = sceAppMgrGameDataMount(app, patch, NULL, mp);
	if(res < 0)
		lua_pushnil(L);
	else
		lua_pushstring(L, mp);
	return 1;
}

static int lua_mountpointunmount(lua_State *L){
	const char *mountpoint = luaL_checkstring(L, 1);
	sceAppMgrUmount(mountpoint);
	return 0;
}

static int lua_systemevent(lua_State *L){
	SceAppMgrSystemEvent sysevent;
	sceAppMgrReceiveSystemEvent(&sysevent);
	lua_pushinteger(L, sysevent.systemEvent);
	return 1;
}

static int lua_cpu(lua_State *L){
	if (lua_gettop(L) >= 1){
		int freq = luaL_checkinteger(L, 1);
		scePowerSetArmClockFrequency(freq);
		return 0;
	}else{
		lua_pushinteger(L, scePowerGetArmClockFrequency());
		return 1;
	}
}

static int lua_bus(lua_State *L){
	if (lua_gettop(L) >= 1){
		int freq = luaL_checkinteger(L, 1);
		scePowerSetBusClockFrequency(freq);
		return 0;
	}else{
		lua_pushinteger(L, scePowerGetBusClockFrequency());
		return 1;
	}
}

static int lua_gpu(lua_State *L){
	if (lua_gettop(L) >= 1){
		int freq = luaL_checkinteger(L, 1);
		scePowerSetGpuXbarClockFrequency(freq);
		return 0;
	}else{
		lua_pushinteger(L, scePowerGetGpuClockFrequency());
		return 1;
	}
}

static int lua_xbar(lua_State *L){
	if (lua_gettop(L) >= 1){
		int freq = luaL_checkinteger(L, 1);
		scePowerSetGpuClockFrequency(freq);
		return 0;
	}else{
		lua_pushinteger(L, scePowerGetGpuXbarClockFrequency());
		return 1;
	}
}

static int lua_title(lua_State *L){
	char title[256];
	sceAppMgrAppParamGetString(0, 9, title , 256);
	lua_pushstring(L, title);
	return 1;
}

static int lua_titleid(lua_State *L){
	char titleid[256];
	sceAppMgrAppParamGetString(0, 12, titleid , 256);
	lua_pushstring(L, titleid);
	return 1;
}

static int lua_appexists(lua_State *L){
	loadPromoter();
	const char *titleid = luaL_checkstring(L, 1);
	int res;
	lua_pushboolean(L, !scePromoterUtilityCheckExist(titleid, &res));
	unloadPromoter();
	return 1;
}

static int lua_deleteapp(lua_State *L) {
	loadPromoter();
	const char *titleid = luaL_checkstring(L, 1);
	scePromoterUtilityDeletePkg(titleid);
	
	int state = 0;
	do {
		int ret = scePromoterUtilityGetState(&state);
		if (ret < 0)
			break;
		sceKernelDelayThread(150 * 1000);
	} while (state);
	unloadPromoter();
	return 0;
}

static int lua_installdir(lua_State *L) {
	loadPromoter();
	const char *dir = luaL_checkstring(L, 1);
    bool headbin = lua_toboolean(L, 2);
    if(!headbin) makeHeadBin(dir);
	scePromoterUtilityPromotePkgWithRif(dir, 1);
	
	int state = 0;
	do {
		int ret = scePromoterUtilityGetState(&state);
		if (ret < 0)
			break;
		sceKernelDelayThread(150 * 1000);
	} while (state);
	unloadPromoter();
	return 0;
}

static int lua_notification(lua_State *L){
	const char *text = luaL_checkstring(L, 1);
	SceNotificationUtilSendParam param;
	memset(&param, 0, sizeof(SceNotificationUtilSendParam));
	utf8_to_utf16((const uint8_t *)text, param.text);
	sceNotificationUtilSendNotification((void *)&param);
	return 0;
}

static int lua_importphoto(lua_State *L){
	ScePhotoImportDialogParam pidParam;
	scePhotoImportDialogParamInit(&pidParam);

	pidParam.mode = SCE_PHOTOIMPORT_DIALOG_MODE_DEFAULT;
	pidParam.itemData = s_itemData;
	pidParam.visibleCategory = SCE_PHOTOIMPORT_DIALOG_CATEGORY_DEFAULT;
	pidParam.itemCount = 1;

	scePhotoImportDialogInit(&pidParam);

	while (scePhotoImportDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
		//vita2d_start_drawing();

		lua_getglobal(L, "LifeLuaPhotoImportDialog");
		if (lua_isfunction(L, -1)) {
			lua_call(L, 0, 0);
		}

 		vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen(); // Clear for next frame
	}

	ScePhotoImportDialogResult pidResult;

	memset(&pidResult, 0x0, sizeof(ScePhotoImportDialogResult));
	scePhotoImportDialogGetResult(&pidResult);

	if (pidResult.result == SCE_COMMON_DIALOG_RESULT_OK) {
		for (int i = 0; i < pidResult.importedItemNum && i < SCE_PHOTOIMPORT_DIALOG_MAX_ITEM_NUM; ++i) {
			lua_pushstring(L, (char *)s_itemData[i].fileData.fileName);
		}
	}else if (pidResult.result == SCE_COMMON_DIALOG_RESULT_USER_CANCELED){
		lua_pushnil(L);
	}else if (pidResult.result == SCE_COMMON_DIALOG_RESULT_ABORTED){
		lua_pushnil(L);
	}

	scePhotoImportDialogTerm();
	return 1;
}

static int lua_photodialogabort(lua_State *L){
	scePhotoImportDialogAbort();
	return 0;
}

static int lua_importvideo(lua_State *L){
	SceVideoImportDialogParam pidParam;
	sceVideoImportDialogParamInit(&pidParam);

	pidParam.mode = SCE_VIDEOIMPORT_DIALOG_MODE_DEFAULT;
	pidParam.itemData = s_itemData1;
	pidParam.visibleCategory = SCE_VIDEOIMPORT_DIALOG_CATEGORY_DEFAULT;
	pidParam.itemCount = 1;

	sceVideoImportDialogInit(&pidParam);

	while (sceVideoImportDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
		//vita2d_start_drawing();

		lua_getglobal(L, "LifeLuaVideoImportDialog");
		if (lua_isfunction(L, -1)) {
			lua_call(L, 0, 0);
		}

 		vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen(); // Clear for next frame
	}

	SceVideoImportDialogResult pidResult;

	memset(&pidResult, 0x0, sizeof(SceVideoImportDialogResult));
	sceVideoImportDialogGetResult(&pidResult);

	if (pidResult.result == SCE_COMMON_DIALOG_RESULT_OK) {
		for (int i = 0; i < pidResult.importedItemNum && i < SCE_VIDEOIMPORT_DIALOG_MAX_ITEM_NUM; ++i) {
			lua_pushstring(L, (char *)s_itemData1[i].fileName);
		}
	}else if (pidResult.result == SCE_COMMON_DIALOG_RESULT_USER_CANCELED){
		lua_pushnil(L);
	}else if (pidResult.result == SCE_COMMON_DIALOG_RESULT_ABORTED){
		lua_pushnil(L);
	}

	sceVideoImportDialogTerm();
	return 1;
}

static int lua_videodialogabort(lua_State *L){
	sceVideoImportDialogAbort();
	return 0;
}

static int lua_photoreview(lua_State *L){
    const char *path = luaL_checkstring(L, 1);

    static ScePVoid s_workMemory = 0;
    static SceUID s_heapId = 0;

    s_heapId = sceKernelAllocMemBlock("LifeLuaPhotoReviewHeap", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW, SCE_PHOTOREVIEW_DIALOG_DEFAULT_WORKMEMORY_SIZE, NULL);
    sceKernelGetMemBlockBase( s_heapId, &s_workMemory );

	ScePhotoReviewDialogParam prdParam;
	scePhotoReviewDialogParamInit(&prdParam);

	prdParam.mode = (!lua_toboolean(L, 2)) ? SCE_PHOTOREVIEW_DIALOG_MODE_DEFAULT : SCE_PHOTOREVIEW_DIALOG_MODE_ONLY_REVIEW;
    strncpy((char *)prdParam.fileName, path, SCE_PHOTOREVIEW_DIALOG_MAX_FS_PATH);
	prdParam.workMemory = s_workMemory;
	prdParam.workMemorySize = SCE_PHOTOREVIEW_DIALOG_DEFAULT_WORKMEMORY_SIZE;

	scePhotoReviewDialogInit(&prdParam);

	while (scePhotoReviewDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
		//vita2d_start_drawing();

		lua_getglobal(L, "LifeLuaPhotoReviewDialog");
		if (lua_isfunction(L, -1)) {
			lua_call(L, 0, 0);
		}

 		vita2d_end_drawing();
        vita2d_common_dialog_update();
		vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
		vita2d_start_drawing();
    	vita2d_clear_screen(); // Clear for next frame
	}

	ScePhotoReviewDialogResult prdResult;

	memset(&prdResult, 0x0, sizeof(ScePhotoReviewDialogResult));
	scePhotoReviewDialogGetResult(&prdResult);

	scePhotoReviewDialogTerm();
    if (s_heapId) {
		sceKernelFreeMemBlock(s_heapId);
		s_heapId = 0;
	}
	return 1;
}

static int lua_abortphotoreview(lua_State *L){
    scePhotoReviewDialogAbort();
    return 0;
}

static int lua_vol(lua_State *L){
	if(!lua_isnone(L, 1)){
		int vol = luaL_checkinteger(L, 1);
		sceAVConfigSetSystemVol(CLAMP(vol, 0, 30));
		return 0;
	}else{
		int vol;
		sceAVConfigGetSystemVol(&vol);
		lua_pushinteger(L, vol);
		return 1;
	}
}

static int lua_mute(lua_State *L){
	sceAVConfigMuteOn();
	return 0;
}

static int lua_colorspace(lua_State *L){
	int colorspace = luaL_optinteger(L, 1, SCE_AVCONFIG_COLOR_SPACE_MODE_DEFAULT);
	sceAVConfigSetDisplayColorSpaceMode(colorspace);
	return 0;
}

static int lua_displayon(lua_State *L){
	scePowerRequestDisplayOn();
	return 0;
}

static int lua_displayoff(lua_State *L){
	scePowerRequestDisplayOff();
	return 0;
}

static int lua_exportphoto(lua_State *L){
    char outPath[256];
	const char *path = luaL_checkstring(L, 1);
	static char buf[64 * 1024];

    PhotoExportParam param;
    memset(&param, 0, sizeof(PhotoExportParam));
    int res = scePhotoExportFromFile(
        path,
        &param,
        buf,
        NULL,
        NULL,
        outPath,
        sizeof(outPath)
    );
	if (res < 0) lua_pushboolean(L, false);
    else lua_pushboolean(L, true);

	return 1;
}

static int lua_exportmusic(lua_State *L){
    char outPath[256];
	const char *path = luaL_checkstring(L, 1);
	static char buf[64 * 1024];

    MusicExportParam param;
    memset(&param, 0, sizeof(MusicExportParam));
    int res = sceMusicExportFromFile(
        path,
        &param,
        buf,
        NULL,
        NULL,
		NULL,
        outPath,
        sizeof(outPath)
    );
	if (res < 0) lua_pushboolean(L, false);
    else lua_pushboolean(L, true);

	return 1;
}

static int lua_exportvideo(lua_State *L){
	const char *path = luaL_checkstring(L, 1);
	static char buf[64 * 1024];

	VideoExportInputParam in_param;
    memset(&in_param, 0, sizeof(VideoExportInputParam));
    strncpy(in_param.path, path, 1024);
    in_param.path[1024] = '\0';

    VideoExportOutputParam out_param;
    memset(&out_param, 0, sizeof(VideoExportOutputParam));

    int res = sceVideoExportFromFile(&in_param, 1, buf, NULL, NULL, NULL, 0, &out_param);
	if (res < 0) lua_pushboolean(L, false);
    else lua_pushboolean(L, true);

	return 1;
}

static int lua_language(lua_State *L){
    int lang;
	sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_LANG, &lang);
	lua_pushinteger(L, lang);
    return 1;
}

static int lua_getreg(lua_State *L){
	char buf[256];
	int val;
	const char *cat = luaL_checkstring(L, 1);
	const char *name = luaL_checkstring(L, 2);
	if(sceRegMgrGetKeyStr(cat, name, buf, 256) >= 0) lua_pushstring(L, buf);
	else if(sceRegMgrGetKeyBin(cat, name, buf, 256) >= 0) lua_pushlstring(L, buf, 256);
	else if(sceRegMgrGetKeyInt(cat, name, &val) >= 0) lua_pushinteger(L, val);
	else lua_pushnil(L);
	return 1;
}

static int lua_setreg(lua_State *L){
	char *buf;
	int val;
	const char *cat = luaL_checkstring(L, 1);
	const char *name = luaL_checkstring(L, 2);
	size_t size = luaL_optinteger(L, 4, 0);
	if(lua_isnumber(L, 3)){
		val = luaL_checkinteger(L, 3);
		sceRegMgrSetKeyInt(cat, name, val);
	}else if(lua_isstring(L, 3)){
		buf = size ? (char *)luaL_checkstring(L, 3) : (char *)luaL_checklstring(L, 3, &size);
		if(sceRegMgrSetKeyStr(cat, name, buf, size) < 0) sceRegMgrSetKeyBin(cat, name, (void *)buf, size);
	}else return luaL_typerror(L, 3, "number or string");
	return 0;
}

static int lua_cameraimport(lua_State *L) {
    static ScePVoid s_workMemory = NULL;
    static SceUID s_heapId = -1;
    static ScePVoid s_outputMemory = NULL;
    static SceUID s_outputHeapId = -1;

    s_heapId = sceKernelAllocMemBlock("LifeLuaCameraImportHeap",
        SCE_KERNEL_MEMBLOCK_TYPE_USER_MAIN_PHYCONT_NC_RW,
        SCE_CAMERAIMPORT_DIALOG_WORKING_BUFFER_SIZE, NULL);
    if (s_heapId < 0) return luaL_error(L, "Failed to allocate working buffer");
    sceKernelGetMemBlockBase(s_heapId, &s_workMemory);

    sceGxmMapMemory(s_workMemory,
        SCE_CAMERAIMPORT_DIALOG_WORKING_BUFFER_SIZE,
        SCE_GXM_MEMORY_ATTRIB_READ);

    s_outputHeapId = sceKernelAllocMemBlock("LifeLuaCameraImportOut",
    	SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,
    	SCE_CAMERAIMPORT_DIALOG_RAW_U8U8U8U8_SIZE_640X480, NULL);
    if (s_outputHeapId < 0) return luaL_error(L, "Failed to allocate raw buffer");
    sceKernelGetMemBlockBase(s_outputHeapId, &s_outputMemory);

    SceCameraImportDialogParam param;
    sceCameraImportDialogParamInit(&param);

    SceCameraImportDialogMemoryRawParam rawParam;
    memset(&rawParam, 0, sizeof(rawParam));
    rawParam.buffer = s_outputMemory;
    rawParam.bufferSize = SCE_CAMERAIMPORT_DIALOG_RAW_U8U8U8U8_SIZE_640X480;
	rawParam.texType = SCE_GXM_TEXTURE_LINEAR;
	rawParam.texFormat = SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR;

    param.outputMode = SCE_CAMERAIMPORT_DIALOG_OUTPUT_MODE_MEMORY_RAW;
    param.memRawParam = &rawParam;
    param.memJpegParam = NULL;
    param.workingBuffer = s_workMemory;
    param.workingBufferSize = SCE_CAMERAIMPORT_DIALOG_WORKING_BUFFER_SIZE;
    param.overlayMode = SCE_CAMERAIMPORT_DIALOG_OVERLAY_MODE_NOT_USE;
    param.overlayImage = NULL;

    param.availableResolution = SCE_CAMERAIMPORT_DIALOG_CAMERA_RESOLUTION_640X480
										| SCE_CAMERAIMPORT_DIALOG_CAMERA_RESOLUTION_640X360
										| SCE_CAMERAIMPORT_DIALOG_CAMERA_RESOLUTION_480X480;
    param.initialResolution = SCE_CAMERAIMPORT_DIALOG_CAMERA_RESOLUTION_640X480;
    param.availableDevice = SCE_CAMERAIMPORT_DIALOG_CAMERA_DEVICE_FRONT |
                            SCE_CAMERAIMPORT_DIALOG_CAMERA_DEVICE_REAR;
    param.initialDevice = SCE_CAMERAIMPORT_DIALOG_CAMERA_DEVICE_REAR;
    param.rotationMode = SCE_CAMERAIMPORT_DIALOG_ROTATION_MODE_ENABLE;

    SceInt32 res = sceCameraImportDialogInit(&param);
    if (res < 0) {
        sceKernelFreeMemBlock(s_heapId);
        sceKernelFreeMemBlock(s_outputHeapId);
        return luaL_error(L, "sceCameraImportDialogInit failed: 0x%08X", res);
    }

    while (sceCameraImportDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
        lua_getglobal(L, "LifeLuaCameraImportDialog");
        if (lua_isfunction(L, -1)) {
            lua_call(L, 0, 0);
        }

        vita2d_end_drawing();
        vita2d_common_dialog_update();
        vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
        vita2d_start_drawing();
        vita2d_clear_screen();
    }

    SceCameraImportDialogResult result;
    memset(&result, 0, sizeof(result));
    sceCameraImportDialogGetResult(&result);
    sceCameraImportDialogTerm();

    if (result.result == SCE_COMMON_DIALOG_RESULT_OK) {
        Image *image = (Image *)lua_newuserdata(L, sizeof(Image));
        image->tex = vita2d_create_empty_texture_format(
            result.output.width, result.output.height,
            SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR
        );

        if (!image->tex) {
            sceKernelFreeMemBlock(s_heapId);
            sceKernelFreeMemBlock(s_outputHeapId);
            return luaL_error(L, "Failed to create texture");
        }

        memcpy(vita2d_texture_get_datap(image->tex), s_outputMemory,
               result.output.width * result.output.height * 4);

        luaL_getmetatable(L, "image");
        lua_setmetatable(L, -2);
    } else {
        lua_pushnil(L);  // canceled or aborted
    }

    sceKernelFreeMemBlock(s_heapId);
    sceKernelFreeMemBlock(s_outputHeapId);
    s_heapId = -1;
    s_outputHeapId = -1;

    return 1;
}

static int lua_cameradialogabort(lua_State *L){
	sceCameraImportDialogAbort();
	return 0;
}

static int os_crosscontroller(lua_State *L){
	SceCrossControllerDialogParam cParam;
	sceCrossControllerDialogParamInit(&cParam);
	
	const char *titleid = luaL_checkstring(L, 1);
	const char *version = luaL_checkstring(L, 2);
	sceClibStrncpy(cParam.ps3TitleId, titleid, 9);
	sceClibStrncpy(cParam.ps3AppMinVer, version, 5);
	cParam.isNoCancel = lua_toboolean(L, 3);

	sceCrossControllerDialogInit(&cParam);

	while (sceCrossControllerDialogGetStatus() != SCE_COMMON_DIALOG_STATUS_FINISHED) {
        lua_getglobal(L, "LifeLuaCrossControllerDialog");
        if (lua_isfunction(L, -1)) {
            lua_call(L, 0, 0);
        }

        vita2d_end_drawing();
        vita2d_common_dialog_update();
        vita2d_wait_rendering_done();
        vita2d_swap_buffers();
        sceDisplayWaitVblankStart();
        vita2d_start_drawing();
        vita2d_clear_screen();
    }

	SceCrossControllerDialogResult result;
	sceCrossControllerDialogGetResult(&result);

    if(result.result == 0){
    	char ip_str[16];
        sceNetInetNtop(SCE_NET_AF_INET, &result.inaddr, ip_str, sizeof(ip_str));

    	lua_pushstring(L, ip_str);
    }else
        lua_pushnil(L);
    
    sceCrossControllerDialogTerm();
	return 1;
}

static int os_crosscontrollerabort(lua_State *L){
	sceCrossControllerDialogAbort();
	return 0;
}

SceInt32 sceLiveAreaReplaceAllSync(const char* dirpath);

SceInt32 sceLiveAreaReplaceAllAsync(const char* dirpath);

SceInt32 sceLiveAreaGetStatus();

static int os_liveareareplace(lua_State *L){
	const char *path = luaL_checkstring(L, 1);
	bool async = lua_toboolean(L, 2);
	SceInt32 ret;

	if(!file_exists(path)) return luaL_error(L, "Path for LiveArea resources doesn't exist");
	if(async)
		ret = sceLiveAreaReplaceAllAsync(path);
	else
		ret = sceLiveAreaReplaceAllSync(path);

	lua_pushboolean(L, ret == 0);
	return 1;
}

SceInt32 sceLiveAreaUpdateFrameSync(const char* formatVer, const char* frameXmlStr, SceInt32 frameXmlLen, const char* dirpathTop, SceUInt32 flag);

SceInt32 sceLiveAreaUpdateFrameAsync(const char* formatVer, const char* frameXmlStr, SceInt32 frameXmlLen, const char* dirpathTop, SceUInt32 flag);

static int os_liveareaupdateframe(lua_State *L){
	size_t len;
	const char *frame = luaL_checklstring(L, 1, &len);
    const char *path = luaL_checkstring(L, 2);
	bool async = lua_toboolean(L, 3);
	SceInt32 ret;
	bool temp = lua_toboolean(L, 4);

	if(async)
		ret = sceLiveAreaUpdateFrameAsync("01.00", frame, (SceInt32)len, path, temp ? 1 : 0);
	else
		ret = sceLiveAreaUpdateFrameSync("01.00", frame, (SceInt32)len, path, temp ? 1 : 0);

	lua_pushboolean(L, ret == 0);
	return 1;
}

static int os_liveareastatus(lua_State *L){
    SceInt32 status = sceLiveAreaGetStatus();
    lua_pushboolean(L, status == 0);
    return 1;
}

static int os_freememory(lua_State *L){
	SceKernelFreeMemorySizeInfo info;
	info.size = sizeof(info);
	if (sceKernelGetFreeMemorySize(&info) >= 0) {
		lua_newtable(L);
		lua_pushinteger(L, info.size_user); lua_setfield(L, -2, "user");
		lua_pushinteger(L, info.size_phycont); lua_setfield(L, -2, "phycont");
		lua_pushinteger(L, info.size_cdram); lua_setfield(L, -2, "cdram");
	} else lua_pushnil(L);
	return 1;
}

static int os_safememory(lua_State *L){
	char buf[2048] = {0};
	if(lua_isnone(L, 1)){
		if(sceAppUtilLoadSafeMemory(buf, 2047, 0) < 0) return lua_pushnil(L), 1;
		lua_pushstring(L, buf);
		return 1;
	}
	size_t len;
	const char *data = luaL_checklstring(L, 1, &len);
	if(len > 2047) return luaL_error(L, "Safe memory text is too long (max 2047 bytes)");
	sceClibMemcpy(buf, data, len);
	sceAppUtilSaveSafeMemory(buf, 2048, 0);
	return 0;
}

static int lua_bgmacquire(lua_State *L){
	bool acq = lua_toboolean(L, 1);
	if(acq) sceAppMgrAcquireBgmPort();
	else sceAppMgrReleaseBgmPort();
	return 0;
}

/*static int lua_mrequire(lua_State *L){
	const char *path = luaL_checkstring(L, 1);
	sceKernelLoadStartModule(path, sizeof(lua_State), L, 0, 0, 0);
	return 0;
}*/

static const luaL_Reg os_lib[] = {
    {"delay", lua_delay},
	{"uri", lua_uri},
	{"unsafe", lua_unsafe},
	{"launchparams", lua_bootparams},
	{"execute", lua_selfexecute},
	{"realfirmware", lua_realfirmware},
	{"spoofedfirmware", lua_spoofedfirmware},
	{"factoryfirmware", lua_factoryfirmware},
	{"closeotherapps", lua_closeotherapps},
	{"closeapp", lua_closeotherapp},
	{"infobar", lua_infobar},
	{"keyboard", lua_keyboard},
	{"message", lua_message},
	{"systemmessage", lua_sysmessage},
	{"errormessage", lua_errormessage},
	{"progressmessage", lua_progressmessage},
	{"progressmessagetext", lua_progmsg},
	{"setprogressmessage", lua_progset},
	{"incprogressmessage", lua_proginc},
	{"closemessage", lua_closemessage},
	{"abortmessage", lua_abortmessage},
	{"abortime", lua_abortime},
	{"shuttersound", lua_shuttersound},
	{"lock", lua_lock},
	{"isbatterycharging", lua_ischarging},
	{"batterypercent", lua_percent},
	{"batterySOH", lua_soh},
	{"batterylifetime", lua_lifetime},
	{"batteryvoltage", lua_voltage},
	{"batterycyclecount", lua_cyclecount},
	{"batterytemperature", lua_temperature},
	{"batterycapacity", lua_capacity},
	{"remainingbatterycapacity", lua_remainingcapacity},
	{"externalbattery", lua_externalpower},
	{"isbatterylow", lua_isbatterylow},
	{"powertick", lua_tick},
	{"powerlock", lua_powerlock},
	{"powerunlock", lua_powerunlock},
	{"cpu", lua_cpu},
	{"bus", lua_bus},
	{"gpu", lua_gpu},
	{"xbar", lua_xbar},
	{"appexists", lua_appexists},
    {"appdelete", lua_deleteapp},
    {"installdir", lua_installdir},
	{"title", lua_title},
	{"titleid", lua_titleid},
	{"screenshot", lua_screenshot},
	{"screenshotoverlay", lua_screenshotoverlay},
	{"screenshotinfo", lua_screenshotinfo},
    {"screenshotnotification", lua_screenshotnotif},
    {"screenshotcapture", lua_screenshotcapture},
	{"mountgamedata", os_mountgamedata},
	{"unmountmountpoint", lua_mountpointunmount},
	{"systemevent", lua_systemevent},
	{"importphoto", lua_importphoto},
	{"abortphotoimport", lua_photodialogabort},
    {"importvideo", lua_importvideo},
    {"abortimportvideo", lua_videodialogabort},
    {"photoreview", lua_photoreview},
    {"abortphotoreview", lua_abortphotoreview},
	{"cameraimport", lua_cameraimport},
    {"abortcameraimport", lua_cameradialogabort},
	{"crosscontroller", os_crosscontroller},
	{"crosscontrollerabort", os_crosscontrollerabort},
	{"volume", lua_vol},
	{"mute", lua_mute},
	{"acquirebgm", lua_bgmacquire},
	{"colorspace", lua_colorspace},
	{"restart", lua_restart},
	{"suspend", lua_suspend},
	{"shutdown", lua_suspend},
	{"standby", lua_standby},
	{"suspendneeded", lua_suspendneeded},
	{"displayon", lua_displayon},
	{"displayoff", lua_displayoff},
	{"notification", lua_notification},
	{"photoexport", lua_exportphoto},
	{"musicexport", lua_exportmusic},
	{"videoexport", lua_exportvideo},
	{"delaycb", lua_delaycb},
    {"language", lua_language},
	{"getregkey", lua_getreg},
	{"setregkey", lua_setreg},
	{"username", lua_username},
	{"timeformat", lua_timeformat},
	{"dateformat", lua_dateformat},
	{"istest", lua_test},
	{"istool", lua_tool},
	{"ispstv", lua_pstv},
	{"isvita", lua_vita},
	{"iscex", lua_cex},
	{"isdex", lua_dex},
	{"liveareareplace", os_liveareareplace},
	{"liveareaupdateframe", os_liveareaupdateframe},
    {"liveareastatus", os_liveareastatus},
	{"freememory", os_freememory},
	{"safememory", os_safememory},
	//{"requiremodule", lua_mrequire},
    {NULL, NULL}
};

LUALIB_API int luaL_extendos(lua_State *L) {
	luaL_register(L, "os", os_lib);
	luaL_pushglobalint_alsoas(L, SCE_APPMGR_INFOBAR_VISIBILITY_INVISIBLE, "INFOBAR_VISIBILITY_INVISIBLE");
	luaL_pushglobalint_alsoas(L, SCE_APPMGR_INFOBAR_VISIBILITY_VISIBLE, "INFOBAR_VISIBILITY_VISIBLE");
	luaL_pushglobalint_alsoas(L, SCE_APPMGR_INFOBAR_COLOR_BLACK, "INFOBAR_COLOR_BLACK");
	luaL_pushglobalint_alsoas(L, SCE_APPMGR_INFOBAR_COLOR_WHITE, "INFOBAR_COLOR_WHITE");
	luaL_pushglobalint_alsoas(L, SCE_APPMGR_INFOBAR_TRANSPARENCY_OPAQUE, "INFOBAR_TRANSPARENCY_OPAQUE");
	luaL_pushglobalint_alsoas(L, SCE_APPMGR_INFOBAR_TRANSPARENCY_TRANSLUCENT, "INFOBAR_TRANSPARENCY_TRANSLUCENT");
	luaL_pushglobalint(L, SCE_SHUTTER_SOUND_TYPE_SAVE_IMAGE);
	luaL_pushglobalint(L, SCE_SHUTTER_SOUND_TYPE_SAVE_VIDEO_START);
	luaL_pushglobalint(L, SCE_SHUTTER_SOUND_TYPE_SAVE_VIDEO_END);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_PS_BTN);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_QUICK_MENU);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_POWEROFF_MENU);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_UNK8);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_USB_CONNECTION);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_MC_INSERTED);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_MC_REMOVED);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_UNK80);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_UNK100);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_UNK200);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_MUSIC_PLAYER);
	luaL_pushglobalint(L, SCE_SHELL_UTIL_LOCK_TYPE_PS_BTN_2);
	luaL_pushglobalint(L, SCE_IME_TYPE_DEFAULT);
	luaL_pushglobalint(L, SCE_IME_TYPE_BASIC_LATIN);
	luaL_pushglobalint(L, SCE_IME_TYPE_NUMBER);
	luaL_pushglobalint(L, SCE_IME_TYPE_EXTENDED_NUMBER);
	luaL_pushglobalint(L, SCE_IME_TYPE_URL);
	luaL_pushglobalint(L, SCE_IME_TYPE_MAIL);
	luaL_pushglobalint(L, SCE_IME_DIALOG_TEXTBOX_MODE_DEFAULT);
	luaL_pushglobalint(L, SCE_IME_DIALOG_TEXTBOX_MODE_PASSWORD);
	luaL_pushglobalint(L, SCE_IME_DIALOG_TEXTBOX_MODE_WITH_CLEAR);
	luaL_pushglobalint(L, SCE_IME_DIALOG_DIALOG_MODE_DEFAULT);
	luaL_pushglobalint(L, SCE_IME_DIALOG_DIALOG_MODE_WITH_CANCEL);
	luaL_pushglobalint(L, SCE_IME_ENTER_LABEL_DEFAULT);
	luaL_pushglobalint(L, SCE_IME_ENTER_LABEL_SEND);
	luaL_pushglobalint(L, SCE_IME_ENTER_LABEL_SEARCH);
	luaL_pushglobalint(L, SCE_IME_ENTER_LABEL_GO);
	luaL_pushglobalint(L, SCE_IME_OPTION_MULTILINE);
	luaL_pushglobalint(L, SCE_IME_OPTION_NO_AUTO_CAPITALIZATION);
	luaL_pushglobalint(L, SCE_IME_OPTION_NO_ASSISTANCE);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_BUTTON_TYPE_OK);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_BUTTON_TYPE_YESNO);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_BUTTON_TYPE_NONE);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_BUTTON_TYPE_OK_CANCEL);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_BUTTON_TYPE_CANCEL);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_BUTTON_TYPE_3BUTTONS);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_FONT_SIZE_DEFAULT);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_FONT_SIZE_SMALL);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_WAIT);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_NOSPACE);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_MAGNETIC_CALIBRATION);
	luaL_pushglobalint_as(L, 4, "SCE_MSG_DIALOG_SYSMSG_TYPE_MIC_DISABLED");
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_WAIT_SMALL);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_WAIT_CANCEL);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_NEED_MC_CONTINUE);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_NEED_MC_OPERATION);
	luaL_pushglobalint_as(L, 9, "SCE_MSG_DIALOG_SYSMSG_TYPE_NOSPACE_CONTINUABLE");
	luaL_pushglobalint_as(L, 10, "SCE_MSG_DIALOG_SYSMSG_TYPE_LOCATION_DATA_OBTAINING");
	luaL_pushglobalint_as(L, 11, "SCE_MSG_DIALOG_SYSMSG_TYPE_LOCATION_DATA_FAILURE");
	luaL_pushglobalint_as(L, 12, "SCE_MSG_DIALOG_SYSMSG_TYPE_LOCATION_DATA_FAILURE_RETRY");
	luaL_pushglobalint_as(L, 13, "SCE_MSG_DIALOG_SYSMSG_TYPE_PATCH_FOUND");
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_TRC_MIC_DISABLED);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_TRC_WIFI_REQUIRED_OPERATION);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_TRC_WIFI_REQUIRED_APPLICATION);
	luaL_pushglobalint(L, SCE_MSG_DIALOG_SYSMSG_TYPE_TRC_EMPTY_STORE);
	luaL_pushglobalint_as(L, 104, "SCE_MSG_DIALOG_SYSMSG_TYPE_TRC_PSN_AGE_RESTRICTION");
	luaL_pushglobalint_as(L, 105, "SCE_MSG_DIALOG_SYSMSG_TYPE_TRC_PSN_CHAT_RESTRICTION");
	luaL_pushglobalint_as(L, 106, "SCE_MSG_DIALOG_SYSMSG_TYPE_TRC_MIC_DISABLED_CONTINUABLE");
	luaL_pushglobalint(L, SCE_KERNEL_POWER_TICK_DEFAULT);
	luaL_pushglobalint(L, SCE_KERNEL_POWER_TICK_DISABLE_AUTO_SUSPEND);
	luaL_pushglobalint(L, SCE_KERNEL_POWER_TICK_DISABLE_OLED_OFF);
	luaL_pushglobalint(L, SCE_KERNEL_POWER_TICK_DISABLE_OLED_DIMMING);
	luaL_pushglobalint(L, SCE_APPMGR_SYSTEMEVENT_ON_RESUME);
	luaL_pushglobalint(L, SCE_APPMGR_SYSTEMEVENT_ON_STORE_PURCHASE);
	luaL_pushglobalint(L, SCE_APPMGR_SYSTEMEVENT_ON_NP_MESSAGE_ARRIVED);
	luaL_pushglobalint(L, SCE_APPMGR_SYSTEMEVENT_ON_STORE_REDEMPTION);
	luaL_pushglobalint(L, SCE_AVCONFIG_COLOR_SPACE_MODE_DEFAULT);
	luaL_pushglobalint(L, SCE_AVCONFIG_COLOR_SPACE_MODE_HIGH_CONTRAST);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_JAPANESE);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_ENGLISH_US);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_FRENCH);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_SPANISH);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_GERMAN);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_ITALIAN);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_DUTCH);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_PORTUGUESE_PT);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_RUSSIAN);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_KOREAN);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_CHINESE_T);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_CHINESE_S);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_FINNISH);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_SWEDISH);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_DANISH);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_NORWEGIAN);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_POLISH);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_PORTUGUESE_BR);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_ENGLISH_GB);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_LANG_TURKISH);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_DATE_FORMAT_YYYYMMDD);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_DATE_FORMAT_DDMMYYYY);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_DATE_FORMAT_MMDDYYYY);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_TIME_FORMAT_12HR);
	luaL_pushglobalint(L, SCE_SYSTEM_PARAM_TIME_FORMAT_24HR);
    return 1;
}