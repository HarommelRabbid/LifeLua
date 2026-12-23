# LifeLua
LifeLua is a Lua interpreter (or a framework/engine) for the PS Vita.

<img src="bg0.png"></img>

## Features
* Camera support with effects and filters
* Full JIT support & syntax [extensions](https://luajit.org/extensions.html) (compound, customary, ternary & bitwise operators, `continue` statement, more)
* JSON, TOML, MessagePack and SQLite3 support
* Image support including PSD, TGA, DDS & HDR support
* Audio with support for MP3, WAV, OGG, OPUS, FLAC and tracker module formats (.MOD, .IT & more) and effects (such as reverb, EQ, pitch shift)
* QR code scanning & generation
* Shapes with solid colors and gradients
* Sockets & network downloading
* Timers, for chronometers and more
* Video playback
* Unlock & get information on trophies (NoTrpDrm is required to allow trophies to be used in homebrews)
## Documentation
https://harommelrabbid.github.io/LifeLua
## Samples
For a showcase of LifeLua's features go to the repository's `sample` folder.
## Compiling
* [libsqlite](https://github.com/VitaSmith/libsqlite): run `cd libsqlite && make`, move the library (ends with` *.a`) in the folder where the libraries are stored in the vitasdk, and run `make install`, see https://github.com/VitaSmith/libsqlite?tab=readme-ov-file#compiling
* Set up [vitasdk](https://github.com/vitasdk) if you haven't and build LifeLua with this command:

```
mkdir build && cd build && cmake .. && make
```

To make after your first build (assuming you are in the `build` folder):

```
find . -mindepth 1 -delete && cmake .. && make
```

## To do
* Online audio streaming
* libmpv video support, so that video streaming will work and also support for 1080p video quality
* 3D support with shading, shadows & reflections
* More shape drawing functions, such as drawing arches, and half-circles
* Adhoc support, and maybe PSN support as well
* SHA0, SHA224 & SHA384 support
* Channels for communicating between threads (like in LÖVE2D)
* USB support (maybe)
* GIF and WebP image support
## Credits
* TheFloW's VitaShell for video and image exporting
* [quirc-vita](https://github.com/cxziaho/quirc-vita) by [cxziaho](https://github.com/cxziaho)
* [QR-Code-generator](https://github.com/nayuki/QR-Code-generator) by [nayuki](https://github.com/nayuki)
* libvita2d & ftpvita by xerpi
* Base64 & IME implementation from [Cordless](https://github.com/Brendonm17/Cordless) by [Bren](https://github.com/Brendonm17).
* Inspiration from [Lua Player Plus Vita](https://github.com/Rinnegatamante/lpp-vita) by [Rinnegatamante](https://github.com/Rinnegatamante) and trophy code by him as well
* [luautf8](https://github.com/starwing/luautf8) & [lua-mp](https://github.com/starwing/lua-mp) by [starwing](https://github.com/starwing)
