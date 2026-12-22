/**
 * @defgroup thread thread
 * @brief Running Lua code at the same time as your main loop
 *
 * A thread runs its own Lua code, given as text or as a file, alongside your main code. Use it for slow work
 * (extracting an archive, downloading, parsing a big file) so your main loop can keep drawing.
 *
 * Every thread runs in its **own, separate Lua state**: it can't see your main code's variables or functions,
 * and your main code can't see its variables. To pass values in, give them to threadꓸstart() and read them
 * with threadꓸgetargs() inside the thread. To share values while both are running, use the @ref atomic "atomic"
 * library, which is made for that.
 *
 * Every function that takes a thread as its first parameter can also be called as a method,
 * e.g. `t:start()` and `t:wait()`.
 *
 * @code
 * local done = atomic.new("extract_done", false)
 *
 * local t = thread.new([[
 *     local args = thread.getargs()
 *     io.extract(args[1], args[2])               -- slow work
 *     atomic.find("extract_done"):set(true)
 * ]])
 * t:start("ux0:data/big.zip", "ux0:data/big")
 *
 * while not done:get() do
 *     draw.text(10, 10, "Extracting...", color.new(255, 255, 255))
 *     draw.swapbuffers()
 * end
 * if t:error() then os.message("Extracting failed: "..t:error()) end
 * @endcode
 *
 * ## What a thread can use
 * Threads get Lua's standard libraries, LuaJIT's `bit`, `ffi` and `jit`, and these libraries:
 * @ref io "io", @ref os "os", @ref network "network", @ref socket "socket", @ref json "json", @ref toml "toml",
 * @ref msgpack "msgpack", @ref utf8 "utf8",
 * @ref sqlite3 "sqlite3", @ref timer "timer", @ref color "color", @ref font "font", @ref controls "controls",
 * @ref clipboard "clipboard", @ref image "image" and @ref atomic "atomic", plus LifeLua's @ref string "string",
 * @ref table "table" and @ref math "math" extras.
 *
 * Drawing (@ref draw "draw", @ref imgui "imgui"), @ref audio "audio", @ref video "video"
 * and @ref camera "camera" are **not** available in threads: do those in your main code.
 * The same goes for drawing images: in a thread, only use the @ref image "image" functions that don't draw,
 * like imageꓸpixel(), imageꓸresize(), imageꓸinvert() and imageꓸsave().
 * @{
*/
/**
 * Creates a new thread. It doesn't run until you call threadꓸstart().
 * @param code The Lua code to run, as text. If `is_file` is `true`, the path of a .lua file instead.
 * @param is_file `true` if `code` is the path of a file *(optional, default: false)*
 * @param name Name of the thread, only useful for debugging *(optional, default: `"LifeLua Thread"`)*
 * @return The new thread
 * @par Example:
 * @code
 * local t1 = thread.new("print('hello from a thread')")
 * local t2 = thread.new("app0:worker.lua", true)
 * @endcode
*/
thread threadꓸnew(string code, boolean is_file, string name) {}
/**
 * Starts running a thread. Any values after the thread are passed to it; the thread gets them with threadꓸgetargs().
 *
 * Numbers, strings, booleans, images and light userdata can be passed. Tables, functions and `nil` are skipped,
 * and other LifeLua objects (like an audio or a color) raise an error.
 *
 * Method form: `t:start(...)`
 * @param thread The thread
 * @param ... Values to pass to the thread *(optional)*
 * @par Example:
 * @code
 * local shot = image.screen()
 * local t = thread.new([[
 *     local args = thread.getargs()
 *     args[1]:save(args[2]) -- saving takes a while, so do it in a thread
 * ]])
 * t:start(shot, "ux0:data/screenshot.png")
 * shot = nil -- it belongs to the thread now
 * @endcode
 * @warning An image is **moved** to the thread, not copied. Don't use it in your main code afterwards, or the app
 * can crash. It's freed when the thread ends. If you still need it, pass a copy made with imageꓸcopy().
 * Never pass the image from videoꓸoutput() or cameraꓸoutput().
*/
nil threadꓸstart(thread thread, any ...) {}
/**
 * Gets the values passed to threadꓸstart(). Only works **inside** a thread.
 * @return A list with the values, in the same order (empty if nothing was passed)
 * @par Example:
 * @code
 * local t = thread.new([[
 *     local args = thread.getargs()
 *     network.download(args[1], args[2])
 * ]])
 * t:start("https://example.com/file.zip", "ux0:data/file.zip")
 * @endcode
*/
table threadꓸgetargs() {}
/**
 * Checks if a thread is still running
 *
 * Method form: `t:running()`
 * @param thread The thread
 * @return `true` from threadꓸstart() until the thread's code has finished
*/
boolean threadꓸrunning(thread thread) {}
/**
 * Gets the error that stopped a thread, if any. Errors in a thread don't stop your main code, so check this
 * after the thread has finished.
 *
 * Method form: `t:error()`
 * @param thread The thread
 * @return The error message, or `nil` if the thread finished without errors (or hasn't finished yet)
*/
string threadꓸerror(thread thread) {}
/**
 * Waits until a thread has finished. The code calling this stops until then.
 *
 * Method form: `t:wait()`
 * @param thread The thread
*/
nil threadꓸwait(thread thread) {}
/**
 * Waits until a thread has finished, like threadꓸwait(), but lets system callbacks run while waiting
 *
 * Method form: `t:waitcb()`
 * @param thread The thread
*/
nil threadꓸwaitcb(thread thread) {}
/**
 * Frees a thread that has finished. Threads are also freed automatically when they're no longer used,
 * so you only need this to free one early.
 *
 * Method form: `t:delete()`
 * @param thread The thread
 * @warning Only delete a thread after it has finished (threadꓸrunning() returns `false`).
*/
nil threadꓸdelete(thread thread) {}
/** @} */
