/**
 * @defgroup video video
 * @brief Playing videos (uses the system's AvPlayer)
 *
 * Plays .MP4 videos (H.264 video with AAC audio). Only one video can be loaded at a time,
 * so these functions don't take a video object; they all control the currently loaded video.
 * All the functions except videoꓸload() raise an error if no video is loaded.
 *
 * @code
 * video.load("ux0:data/myapp/intro.mp4", true) -- load and start playing
 * while video.active() do
 *     controls.update()
 *     local frame = video.output() -- the current frame, as an image
 *     if frame then
 *         frame:scaledisplay(0, 0, 960 / frame:width(), 544 / frame:height()) -- stretch it to fill the screen
 *     end
 *     if controls.pressed(SCE_CTRL_CROSS) then video.stop() end
 *     draw.swapbuffers()
 * end
 * video.close()
 * @endcode
 *
 * @note Videos have their own sound output, so sounds from the @ref audio "audio" library can play at the same time.
 * @{
*/
/**
 * Loads a video. Does nothing if a video is already loaded (close it first with videoꓸclose()).
 * Raises an error if the file can't be opened.
 * @param path Path to the video file
 * @param autostart `true` to start playing right away. Otherwise, start it with videoꓸstart(). *(optional, default: false)*
 * @param loop `true` to start over every time it ends *(optional, default: false)*
*/
nil videoꓸload(string path, boolean autostart, boolean loop) {}
/**
 * Starts playing a video that was loaded without `autostart`. Does nothing if the video is already playing.
 * @par Example:
 * @code
 * video.load("ux0:data/myapp/intro.mp4")
 * -- do something else...
 * video.start()
 * @endcode
*/
nil videoꓸstart() {}
/**
 * Gets the current video frame as an image, which you draw yourself with the image functions
 * (imageꓸdisplay(), imageꓸscaledisplay(), imageꓸrotatedisplay(), ...), like the camera's image.
 * Call it every frame: the video decides when the next frame is due, so it returns the same frame until then.
 *
 * It's always the same image object, updated in place, so you don't need to free it.
 * @return The frame as an image, or `nil` if no frame has been decoded yet
 * @warning The image holds the video's own frame data (in YUV, not RGBA), so only draw it.
 * Functions that read or change the pixels (imageꓸsave(), imageꓸpixel(), imageꓸdata(), imageꓸcopy(), imageꓸcrop(),
 * imageꓸresize(), imageꓸinvert(), imageꓸgrayscale(), imageꓸqrscan(), ...) won't work correctly on it.
 * Don't draw it after videoꓸclose() either, its frame memory is freed.
*/
image videoꓸoutput() {}
/**
 * Checks if the video is playing
 * @return `true` while the video is playing, `false` once it has ended or was stopped
*/
boolean videoꓸactive() {}
/**
 * Pauses the video
*/
nil videoꓸpause() {}
/**
 * Resumes a paused video
*/
nil videoꓸresume() {}
/**
 * Gets how far the video has played
 * @return The current position in **milliseconds**
*/
number videoꓸelapsed() {}
/**
 * Jumps to a position in the video
 * @param seconds Position to jump to, in seconds from the start
*/
nil videoꓸseek(number seconds) {}
/**
 * Sets the playback speed, for fast forwarding and rewinding
 * @param speed One of the playback speed constants
 * @par Example:
 * @code
 * if controls.pressed(SCE_CTRL_RTRIGGER) then video.speed(SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_2X) end
 * if controls.released(SCE_CTRL_RTRIGGER) then video.speed(SCE_AVPLAYER_TRICK_SPEED_NORMAL) end
 * @endcode
*/
nil videoꓸspeed(SceAvPlayerTrickSpeeds speed) {}
/**
 * Stops the video. Call videoꓸclose() afterwards to free it.
*/
nil videoꓸstop() {}
/**
 * Closes the video and frees its memory, so another one can be loaded
*/
nil videoꓸclose() {}

/** @name Playback speeds
 * For videoꓸspeed()
 * @{ */
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_REWIND_32X; ///< Rewind at 32x speed
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_REWIND_16X; ///< Rewind at 16x speed
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_REWIND_8X; ///< Rewind at 8x speed
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_NORMAL; ///< Normal speed
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_2X; ///< Fast forward at 2x speed
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_4X; ///< Fast forward at 4x speed
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_8X; ///< Fast forward at 8x speed
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_16X; ///< Fast forward at 16x speed
SceAvPlayerTrickSpeeds SCE_AVPLAYER_TRICK_SPEED_FAST_FORWARD_32X; ///< Fast forward at 32x speed
/** @} */
/** @} */
