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
 * audioꓸreverb() and audioꓸdelay() are shared by all audios: there's one reverb and one delay, and you choose
 * how much of each audio goes through them.
 *
 * audioꓸdistortion() and audioꓸcompressor() change everything you hear at once. audioꓸpitch() and audioꓸeq() can do
 * that too, or change only one audio.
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
 *
 * Without an audio, like `audio.eq(band, mode, frequency, q, gain)`, it sets a separate equalizer for everything you hear.
 * @param audio The audio *(optional)*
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
 *
 * audio.eq(1, SCE_NGS_FILTER_LOWSHELF, 150, 0.707, 6)    -- more bass for everything
 * audio.eq(false)                                        -- off
 * @endcode
*/
nil audioꓸeq(audio audio, number band, SceUInt32 mode, number frequency, number q, number gain) {}
/**
 * Turns the reverb on or off, or sets how much of one audio goes through it.
 * Reverb makes sounds ring out, as if they were played in a room, a hall or a cave.
 *
 * There are two ways to use it:
 * - `audio.reverb(settings)` sets the reverb for every audio.
 * - `audio.reverb(audio, amount)` or `snd:reverb(amount)` sets how much of one audio goes through it, from 0 (none) to 100
 *   (the default). Without an amount, it returns the current one.
 *
 * @param settings One of the reverb preset constants, `false` to turn the reverb off, or a table with your own settings.
 * All the table's fields are optional; the ones you leave out come from the preset:
 * * **SceUInt32** `preset`: The preset to start from *(default: SCE_NGS_REVERB_PRESET_GENERIC)*
 * * **number** `decay`: How long the reverb rings out, from 0.1 to 20 seconds
 * * **number** `decayhf`: How long high sounds ring compared to low ones, from 0.1 to 2
 * * **number** `room`: Volume of the whole reverb, from -100 to 0 dB
 * * **number** `roomhf`, `roomlf`: Volume of the high and low sounds in the reverb, from -100 to 0 dB
 * * **number** `reflections`: Volume of the first reflections from the walls, from -100 to 10 dB
 * * **number** `reflectionsdelay`: Time until the first reflection, from 0 to 0.3 seconds
 * * **number** `reflectionsspread`: How spread out the first reflections are, from 0 to 100
 * * **number** `reverb`: Volume of the part that rings out, from -100 to 20 dB
 * * **number** `reverbdelay`: Time from the first reflection until that part starts, from 0 to 0.1 seconds
 * * **number** `diffusion`, `density`: How smooth the reverb sounds, from 0 to 100
 * * **number** `hfreference`, `lfreference`: What counts as a high and a low sound, from 20 to 20000 Hz
 * @return Without any parameters, `true` if the reverb is on
 * @par Example:
 * @code
 * audio.reverb(SCE_NGS_REVERB_PRESET_CAVE) -- every audio sounds like it's in a cave
 * music:reverb(0)                          -- except the music
 * steps:reverb(40)                         -- only a bit on the footsteps
 *
 * audio.reverb({preset = SCE_NGS_REVERB_PRESET_CAVE, decay = 8}) -- a much bigger cave
 * audio.reverb(false)                      -- off
 * @endcode
*/
any audioꓸreverb(any settings) {}
/**
 * Turns the delay on or off, or sets how much of one audio goes through it. It's used for echoes, chorus and flanger.
 *
 * There are two ways to use it:
 * - `audio.delay(settings)` sets the delay for every audio.
 * - `audio.delay(audio, amount)` or `snd:delay(amount)` sets how much of one audio goes through it, from 0 (none) to 100
 *   (the default). Without an amount, it returns the current one.
 *
 * @param settings One of the delay preset constants, `false` to turn the delay off, or a table with an echo.
 * For up to 4 echoes, use a list of these tables. All the fields are optional:
 * * **number** `time`: Time until the echo, in seconds
 * * **number** `volume`: Volume of the echo, from 0 to 100 *(default: 50)*
 * * **number** `feedback`: How much of the echo is repeated again, from 0 to 99 *(default: 0, a single echo)*
 * * **SceUInt32** `filter`: One of the delay filter constants, to change how the echo sounds
 *   *(default: SCE_NGS_DELAY_FILTER_MODE_OFF)*
 * * **number** `frequency`: The filter's frequency, in Hz
 * * **number** `width`: How far the time moves back and forth, in seconds (for chorus-like effects) *(default: 0)*
 * * **number** `phase`: Where that movement starts, in degrees *(default: 0)*
 *
 * The outer table can also have a **number** `rate`: how fast the time moves back and forth, in Hz.
 * @return Without any parameters, `true` if the delay is on
 * @par Example:
 * @code
 * audio.delay({time = 0.4, volume = 60, feedback = 50})                   -- an echo that repeats and dies out
 * audio.delay({{time = 0.2, volume = 60}, {time = 0.7, volume = 30}})     -- two single echoes
 * audio.delay(SCE_NGS_DELAY_PRESET_STEREO_CHORUS)
 * music:delay(0)                                                          -- not on the music
 * audio.delay(false)                                                      -- off
 * @endcode
*/
any audioꓸdelay(any settings) {}
/**
 * Gets or sets the pitch without changing the speed, for everything or for one audio
 *
 * There are two ways to use it:
 * - `audio.pitch(semitones)` changes the pitch of everything you hear.
 * - `audio.pitch(audio, semitones)` or `snd:pitch(semitones)` changes the pitch of one audio. Only 2 audios can have their
 *   own pitch at once. An audio counts until you call `snd:pitch(false)` or it's freed, even while it's stopped.
 *
 * @param semitones From -12 (one octave lower) to 12 (one octave higher). Values in between like 3.5 work too.
 * 0 or `false` turns it off. *(optional)*
 * @return The current pitch if `semitones` is omitted. When setting the pitch of one audio, `true`, or `false` if 2 other
 * audios already have their own pitch.
 * @par Example:
 * @code
 * voice:pitch(-5)    -- a deeper voice
 * voice:pitch(false) -- back to normal
 * audio.pitch(3)     -- everything is higher
 * @endcode
 * @note The pitch isn't exact: notes can come out up to a few semitones wrong, and the sound wobbles a bit. This is how the
 * Vita's own pitch effect works. It's good for voices and sound effects, but music can sound out of tune.
 * @note If the length of the sound may change too, use audioꓸspeed(), which is exact: `snd:speed(2 ^ (semitones / 12))`.
*/
any audioꓸpitch(number semitones) {}
/**
 * Turns the distortion on or off, for everything you hear. It makes sounds rough, like an electric guitar or a broken radio.
 * @param settings `false` to turn the distortion off, or a table. All the fields are optional:
 * * **number** `drive`: How much louder the sound gets before it's cut off, from 0 to 10. More is rougher. *(default: 10)*
 * * **number** `clip`: The level where the sound is cut off, from 0 to 100. Lower is rougher, but also quieter. *(default: 50)*
 * * **number** `gate`: Everything quieter than this level becomes silent, from 0 to 100 *(default: 0)*
 * * **number** `wet`: Volume of the distorted sound, from 0 to 100 *(default: 100)*
 * * **number** `dry`: Volume of the normal sound, from 0 to 100 *(default: 0)*
 * @return Without any parameters, `true` if the distortion is on
 * @par Example:
 * @code
 * audio.distortion({drive = 3})           -- a bit rough
 * audio.distortion({wet = 40, dry = 60})  -- mixed with the normal sound
 * audio.distortion(false)                 -- off
 * @endcode
*/
any audioꓸdistortion(table settings) {}
/**
 * Turns the compressor on or off, for everything you hear. It makes loud sounds quieter, so that loud and quiet sounds are
 * closer together. With `gain`, you can then make everything louder again.
 * @param settings `false` to turn the compressor off, or a table. All the fields are optional:
 * * **number** `threshold`: Only sounds louder than this are made quieter, in dB. 0 is the loudest possible sound.
 *   *(default: -20)*
 * * **number** `ratio`: How much quieter they get, at least 1. With 4, a sound that's 4 dB above the threshold ends up 1 dB
 *   above it. *(default: 4)*
 * * **number** `attack`: How fast it reacts when it gets loud, in seconds *(default: 0.01)*
 * * **number** `release`: How fast it stops when it gets quiet again, in seconds *(default: 0.2)*
 * * **number** `gain`: Makes everything louder afterwards, in dB *(default: 0)*
 * * **number** `knee`: How gradually it starts around the threshold, in dB. 0 is sudden. *(default: 6)*
 * * **boolean** `link`: Treats the left and right side the same way, so the sound doesn't move to one side *(default: true)*
 * * **boolean** `peak`: Reacts to short peaks instead of the average level *(default: false)*
 * @return Without any parameters, `true` if the compressor is on
 * @par Example:
 * @code
 * audio.compressor({threshold = -30, ratio = 4, gain = 10}) -- quiet sounds are easier to hear
 * audio.compressor(false)                                   -- off
 * @endcode
 * @note If a value isn't allowed, the error message tells you the range.
*/
any audioꓸcompressor(table settings) {}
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

/** @name Reverb presets
 * For audioꓸreverb()
 * @{ */
SceUInt32 SCE_NGS_REVERB_PRESET_DEFAULT; ///< The module's default settings
SceUInt32 SCE_NGS_REVERB_PRESET_GENERIC; ///< A general reverb that fits most sounds
SceUInt32 SCE_NGS_REVERB_PRESET_PADDED_CELL; ///< Padded cell
SceUInt32 SCE_NGS_REVERB_PRESET_ROOM; ///< Room
SceUInt32 SCE_NGS_REVERB_PRESET_BATHROOM; ///< Bathroom
SceUInt32 SCE_NGS_REVERB_PRESET_LIVING_ROOM; ///< Living room
SceUInt32 SCE_NGS_REVERB_PRESET_STONE_ROOM; ///< Stone room
SceUInt32 SCE_NGS_REVERB_PRESET_AUDITORIUM; ///< Auditorium
SceUInt32 SCE_NGS_REVERB_PRESET_CONCERT_HALL; ///< Concert hall
SceUInt32 SCE_NGS_REVERB_PRESET_CAVE; ///< Cave
SceUInt32 SCE_NGS_REVERB_PRESET_ARENA; ///< Arena
SceUInt32 SCE_NGS_REVERB_PRESET_HANGAR; ///< Hangar
SceUInt32 SCE_NGS_REVERB_PRESET_CARPETED_HALLWAY; ///< Carpeted hallway
SceUInt32 SCE_NGS_REVERB_PRESET_HALLWAY; ///< Hallway
SceUInt32 SCE_NGS_REVERB_PRESET_STONE_CORRIDOR; ///< Stone corridor
SceUInt32 SCE_NGS_REVERB_PRESET_ALLEY; ///< Alley
SceUInt32 SCE_NGS_REVERB_PRESET_FOREST; ///< Forest
SceUInt32 SCE_NGS_REVERB_PRESET_CITY; ///< City
SceUInt32 SCE_NGS_REVERB_PRESET_MOUNTAINS; ///< Mountains
SceUInt32 SCE_NGS_REVERB_PRESET_QUARRY; ///< Quarry
SceUInt32 SCE_NGS_REVERB_PRESET_PLAIN; ///< Plain
SceUInt32 SCE_NGS_REVERB_PRESET_PARKING_LOT; ///< Parking lot
SceUInt32 SCE_NGS_REVERB_PRESET_SEWER_PIPE; ///< Sewer pipe
SceUInt32 SCE_NGS_REVERB_PRESET_UNDERWATER; ///< Underwater
SceUInt32 SCE_NGS_REVERB_PRESET_SMALL_ROOM; ///< Small room
SceUInt32 SCE_NGS_REVERB_PRESET_MEDIUM_ROOM; ///< Medium room
SceUInt32 SCE_NGS_REVERB_PRESET_LARGE_ROOM; ///< Large room
SceUInt32 SCE_NGS_REVERB_PRESET_MEDIUM_HALL; ///< Medium hall
SceUInt32 SCE_NGS_REVERB_PRESET_LARGE_HALL; ///< Large hall
SceUInt32 SCE_NGS_REVERB_PRESET_PLATE; ///< A metal plate reverb, often used for music
/** @} */

/** @name Delay presets
 * For audioꓸdelay()
 * @{ */
SceUInt32 SCE_NGS_DELAY_PRESET_DEFAULT; ///< The module's default settings
SceUInt32 SCE_NGS_DELAY_PRESET_MONO_CHORUS; ///< Chorus: sounds like several of the same instrument at once
SceUInt32 SCE_NGS_DELAY_PRESET_STEREO_CHORUS; ///< Chorus that is different on the left and right
SceUInt32 SCE_NGS_DELAY_PRESET_MONO_FLANGER; ///< Flanger: a slow swooshing sound
SceUInt32 SCE_NGS_DELAY_PRESET_STEREO_FLANGER; ///< Flanger that is different on the left and right
/** @} */

/** @name Delay filters
 * For the `filter` field in audioꓸdelay()
 * @{ */
SceUInt32 SCE_NGS_DELAY_FILTER_MODE_OFF; ///< No filter
SceUInt32 SCE_NGS_DELAY_FILTER_MODE_LOWPASS_ONEPOLE; ///< Removes high sounds from the echo, so it sounds duller
SceUInt32 SCE_NGS_DELAY_FILTER_MODE_HIGHPASS_ONEPOLE; ///< Removes low sounds from the echo, so it sounds thinner
SceUInt32 SCE_NGS_DELAY_FILTER_MODE_ALLPASS; ///< Keeps all frequencies, only shifts their phase
/** @} */
/** @} */
