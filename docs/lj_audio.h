/**
 * @defgroup audio audio
 * @brief Playing music and sounds
 *
 * Supported formats: .MP3, .WAV, .OGG, .FLAC, .OPUS, .AT9 (ATRAC9) and tracker modules (.MOD, .XM, .IT, .S3M, ...).
 * The format is picked from the file extension. Any other file is played as raw 16-bit stereo PCM at 48000 Hz.
 * Files can be mono or stereo, at any sample rate.
 *
 * Every function that takes an `audio` as its first parameter can also be called as a method:
 * @code
 * local music = audio.load("app0:music.ogg")
 * music:play(true) -- loop forever
 * while true do
 *     draw.text(10, 10, string.format("%.1f / %.1f s", music:elapsed(), music:duration()), color.new(255, 255, 255))
 *     draw.swapbuffers()
 * end
 * @endcode
 *
 * ## Playing several sounds at once
 * Up to 16 sounds can play at the same time, plus 8 more .AT9 sounds. If you play another one when they're all in use,
 * the sound that started first is stopped. A single audio can't overlap itself: playing it again restarts it.
 *
 * .AT9 files are decoded by the hardware and loaded into memory completely, which makes them a good choice for
 * sound effects. All the other formats are read from the file while they play.
 *
 * ## Effects
 * Every audio has its own effects: audioꓸeq(), audioꓸfilter(), audioꓸfade() and audioꓸspeed(). They can be set before
 * or while playing. An audio keeps its EQ, filter and speed when it's stopped and played again.
 * Use `false` to turn an effect off, e.g. `snd:filter(false)`.
 *
 * @note Keep the audio in a variable for as long as it should play. An audio that isn't used anywhere anymore
 * is freed by Lua, which also stops it.
 * @{
*/
/**
 * Loads an audio file
 * @param path Path to the file (e.g. `"app0:music.mp3"`)
 * @return The loaded audio. Raises an error if the file can't be opened or has more than 2 channels.
*/
audio audioꓸload(string path) {}
/**
 * Starts playing an audio from the beginning. If it's already playing, it starts over.
 *
 * Method form: `snd:play(loop)`
 * @param audio The audio
 * @param loop `true` to start over every time it ends *(optional, default: false)*
*/
nil audioꓸplay(audio audio, boolean loop) {}
/**
 * Stops an audio, or every audio if you don't give one. Use audioꓸpause() if you want to continue later.
 *
 * Method form: `snd:stop(seconds)`
 * @param audio The audio to stop. Leave it out to stop everything: `audio.stop()` or `audio.stop(seconds)`.
 * @param seconds Fades out over this time before stopping. The audio counts as playing until then. *(optional, default: 0)*
 * @par Example:
 * @code
 * music:stop()  -- stops only the music
 * music:stop(2) -- fades the music out over 2 seconds, then stops it
 * audio.stop()  -- stops everything
 * @endcode
*/
nil audioꓸstop(audio audio, number seconds) {}
/**
 * Pauses or resumes an audio
 *
 * Method form: `snd:pause(pause, seconds)`
 * @param audio The audio
 * @param pause `true` to pause, `false` to resume
 * @param seconds Fades out over this time before pausing, or fades in when resuming *(optional, default: 0)*
 * @par Example:
 * @code
 * if controls.pressed(SCE_CTRL_START) then
 *     music:pause(not music:paused())
 * end
 * @endcode
*/
nil audioꓸpause(audio audio, boolean pause, number seconds) {}
/**
 * Checks if an audio is playing
 *
 * Method form: `snd:playing()`
 * @param audio The audio
 * @return `true` while the audio is playing (also while it's paused), `false` once it has finished
*/
boolean audioꓸplaying(audio audio) {}
/**
 * Checks if an audio is paused
 *
 * Method form: `snd:paused()`
 * @param audio The audio
 * @return `true` if paused (also while it's still fading out because of audioꓸpause())
*/
boolean audioꓸpaused(audio audio) {}
/**
 * Jumps to a position in an audio that is playing or paused (audioꓸplay() always starts from the beginning)
 *
 * Method form: `snd:seek(seconds)`
 * @param audio The audio
 * @param seconds Position to jump to, in seconds from the start
 * @note In tracker modules it jumps to the closest row, so it can be off by a fraction of a second.
 * Notes that started before that position stay silent until the next note.
*/
nil audioꓸseek(audio audio, number seconds) {}
/**
 * Gets or sets the volume of one audio, or of all of them
 *
 * The global volume and the audio's own volume are combined: with both at 50, the audio plays at 25% volume.
 * An audio keeps its volume when it's stopped and played again, and you can set it before playing.
 *
 * Method form: `snd:volume(left, right)`
 * @param audio The audio. Leave it out to use the global volume instead: `audio.volume(left, right)`.
 * @param left Volume from 0 to 100 *(optional)*
 * @param right Volume of the right speaker from 0 to 100 *(optional, default: same as left)*
 * @return If no volume is given, the current left and right volumes (two numbers)
 * @par Example:
 * @code
 * music:volume(50)          -- half volume, only for the music
 * music:volume(100, 0)      -- left speaker only
 * audio.volume(80)          -- global volume, for every audio
 * local l, r = music:volume() -- the music's current volume
 * @endcode
 * @note This doesn't change the volume of a @ref video "video".
*/
any audioꓸvolume(audio audio, number left, number right) {}
/**
 * Changes an audio's volume gradually, to fade it in or out
 *
 * If the audio isn't playing yet, the fade starts together with it. The next time it's played, it's back at full volume.
 *
 * Method form: `snd:fade(from, to, seconds)`
 * @param audio The audio
 * @param from Level to start at, from 0 to 100. Use `false` to cancel a fade and go back to full volume.
 * @param to Level to end at, from 0 to 100. The audio stays at this level afterwards.
 * @param seconds How long the fade takes
 * @par Example:
 * @code
 * music:fade(0, 100, 2) -- fade in over 2 seconds
 * music:play(true)
 * -- later, make it quieter while someone talks:
 * music:fade(100, 30, 0.5)
 * @endcode
 * @note The levels are a percentage of the audio's volume: with audioꓸvolume() at 50, fading to 100 ends at 50.
 * To fade out and stop, use audioꓸstop() with a time.
*/
nil audioꓸfade(audio audio, number from, number to, number seconds) {}
/**
 * Gets or sets the playback speed of an audio. Its pitch changes too, like a tape that runs faster or slower.
 *
 * Method form: `snd:speed(speed)`
 * @param audio The audio
 * @param speed From 0.25 to 4: 1 is normal, 2 is twice as fast (one octave higher), 0.5 is half as fast (one octave lower).
 * `false` also sets the normal speed. *(optional)*
 * @return The current speed if `speed` is omitted
 * @par Example:
 * @code
 * step:speed(0.9 + math.random() * 0.2) -- every footstep sounds a bit different
 * step:play()
 * @endcode
 * @note audioꓸelapsed() and audioꓸduration() are positions in the file, so at speed 2, audioꓸelapsed() counts twice as fast.
*/
number audioꓸspeed(audio audio, number speed) {}
/**
 * Filters an audio, e.g. to make it sound muffled or like it comes from a small radio
 *
 * Method form: `snd:filter(mode, frequency, q, gain)`
 * @param audio The audio
 * @param mode One of the filter mode constants, or `false` to turn the filter off
 * @param frequency The filter's frequency, from 20 to 20000 Hz
 * @param q How narrow or resonant the filter is, usually from 0.2 to 10. Only some modes use it. *(optional, default: 0.707)*
 * @param gain How much louder or quieter, in dB. Only some modes use it (like the shelf and peak ones). *(optional, default: 0)*
 * @par Example:
 * @code
 * music:filter(SCE_NGS_FILTER_LOWPASS_RESONANT, 800)   -- muffled, like behind a door or underwater
 * music:filter(SCE_NGS_FILTER_HIGHPASS_RESONANT, 2000) -- thin, like a small radio
 * music:filter(false)                                  -- off
 * @endcode
*/
nil audioꓸfilter(audio audio, SceUInt32 mode, number frequency, number q, number gain) {}
/**
 * Sets one of the 4 bands of an audio's equalizer. Each band is a filter like audioꓸfilter(), and they all work together.
 *
 * Method form: `snd:eq(band, mode, frequency, q, gain)`
 * @param audio The audio
 * @param band The band to set, from 1 to 4, or `false` to turn all of them off
 * @param mode One of the filter mode constants, or `false` to turn this band off
 * @param frequency The band's frequency, from 20 to 20000 Hz
 * @param q How narrow or resonant the band is, usually from 0.2 to 10. Only some modes use it. *(optional, default: 0.707)*
 * @param gain How much louder or quieter, in dB. Only some modes use it (like the shelf and peak ones). *(optional, default: 0)*
 * @par Example:
 * @code
 * music:eq(1, SCE_NGS_FILTER_LOWSHELF, 150, 0.707, 6)    -- more bass
 * music:eq(2, SCE_NGS_FILTER_HIGHSHELF, 5000, 0.707, -6) -- less treble
 * music:eq(2, false)                                     -- turns band 2 off
 * music:eq(false)                                        -- turns the whole equalizer off
 * @endcode
*/
nil audioꓸeq(audio audio, number band, SceUInt32 mode, number frequency, number q, number gain) {}
/**
 * Gets the total length of an audio
 *
 * Method form: `snd:duration()`
 * @param audio The audio
 * @return The length in seconds, or `nil` if it's unknown
*/
number audioꓸduration(audio audio) {}
/**
 * Gets how far an audio has played
 *
 * Method form: `snd:elapsed()`
 * @param audio The audio
 * @return The current position in seconds. After the audio has stopped, this is the position where it stopped.
*/
number audioꓸelapsed(audio audio) {}
/**
 * Gets the ID3v1 tag of an .MP3 file
 *
 * Method form: `snd:id3v1()`
 * @param audio The audio (.MP3 only)
 * @return `nil` if there is no ID3v1 tag, otherwise a table with these string fields (a field is missing if the tag doesn't have it):
 * * `title`
 * * `artist`
 * * `album`
 * * `comment`
 * * `year`
 * * `tag`
 * * `genre`
*/
table audioꓸid3v1(audio audio) {}
/**
 * Gets the ID3v2 tag of an .MP3 file
 *
 * Method form: `snd:id3v2()`
 * @param audio The audio (.MP3 only)
 * @return `nil` if there is no ID3v2 tag, otherwise a table with these fields (a field is missing if the tag doesn't have it):
 * * **string** `title`
 * * **string** `artist`
 * * **string** `album`
 * * **string** `comment`
 * * **string** `year`
 * * **string** `genre`
 * * **image** `cover`: The album cover (.JPG or .PNG). If the tag has several pictures, the front cover is used.
*/
table audioꓸid3v2(audio audio) {}
/**
 * Gets the Vorbis comments (tags) of an .OGG file
 *
 * Method form: `snd:comment()`
 * @param audio The audio (.OGG only)
 * @return `nil` if it isn't an .OGG file, otherwise a table with these string fields (a field is missing if the file doesn't have it):
 * * `title`
 * * `album`
 * * `artist`
 * * `year`
 * * `comment`
 * * `genre`
*/
table audioꓸcomment(audio audio) {}
/**
 * Gets the tags of an .OPUS file
 *
 * Method form: `snd:tags()`
 * @param audio The audio (.OPUS only)
 * @return `nil` if it isn't an .OPUS file, otherwise a table with these fields (a field is missing if the file doesn't have it):
 * * **string** `title`
 * * **string** `album`
 * * **string** `artist`
 * * **string** `date`
 * * **string** `comment`
 * * **string** `genre`
 * * **image** `image`: The front cover, if there is one
*/
table audioꓸtags(audio audio) {}
/**
 * Gets information about a tracker module (.MOD, .XM, .IT, .S3M, ...)
 *
 * Method form: `snd:trackerinfo()`
 * @param audio The audio (tracker modules only)
 * @return `nil` if it isn't a tracker module, otherwise a table with these fields:
 * * **string** `title`: The module's name
 * * **string** `format`: The module format, often with the tracker it was made with
 * * **string** `comment`: The module's comment, if it has one
 * * **number** `patterns`: Number of patterns
 * * **number** `tracks`: Number of tracks
 * * **number** `tracksperpattern`: Number of channels (tracks played at the same time)
 * * **number** `instruments`: Number of instruments
 * * **number** `samples`: Number of samples
 * * **number** `speed`: Initial speed
 * * **number** `bpm`: Initial tempo, in beats per minute
 * * **number** `length`: Length of the song, in patterns
 * * **number** `restartpos`: Position the song restarts from when it loops
 * * **number** `volume`: Global volume
 * * **number** `vol_base`: The volume scale used by the format
 * * **number** `nsequences`: Number of sequences (separate songs) in the module
*/
table audioꓸtrackerinfo(audio audio) {}

/** @name Filter modes
 * For audioꓸfilter() and audioꓸeq()
 * @{ */
SceUInt32 SCE_NGS_FILTER_MODE_OFF; ///< No filter, same as using `false`
SceUInt32 SCE_NGS_FILTER_LOWPASS_RESONANT; ///< Removes everything above the frequency. Uses `q`.
SceUInt32 SCE_NGS_FILTER_HIGHPASS_RESONANT; ///< Removes everything below the frequency. Uses `q`.
SceUInt32 SCE_NGS_FILTER_BANDPASS_PEAK; ///< Keeps only the area around the frequency. Uses `gain` at the frequency.
SceUInt32 SCE_NGS_FILTER_BANDPASS_ZERO; ///< Keeps only the area around the frequency, never louder than the original. Uses `q`.
SceUInt32 SCE_NGS_FILTER_NOTCH; ///< Removes only the area around the frequency. Uses `q`.
SceUInt32 SCE_NGS_FILTER_PEAK; ///< Makes the area around the frequency louder or quieter. Uses `gain`.
SceUInt32 SCE_NGS_FILTER_HIGHSHELF; ///< Makes everything above the frequency louder or quieter. Uses `gain`.
SceUInt32 SCE_NGS_FILTER_LOWSHELF; ///< Makes everything below the frequency louder or quieter. Uses `gain`.
SceUInt32 SCE_NGS_FILTER_LOWPASS_ONEPOLE; ///< Softer version of the low-pass filter
SceUInt32 SCE_NGS_FILTER_HIGHPASS_ONEPOLE; ///< Softer version of the high-pass filter
SceUInt32 SCE_NGS_FILTER_ALLPASS; ///< Keeps all frequencies, only shifts their phase
SceUInt32 SCE_NGS_FILTER_LOWPASS_RESONANT_NORMALIZED; ///< Variant of the resonant low-pass filter
/** @} */
/** @} */
