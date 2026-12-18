/**
 * @defgroup atomic atomic
 * @brief Numbers and booleans shared safely between threads
 *
 * Every @ref thread "thread" runs in its own Lua state, so normal variables can't be shared between threads.
 * An atomic is a single integer or boolean that **every thread can see and change**, with no risk of two threads
 * changing it at the same moment and breaking it.
 *
 * Each atomic has a name. Create it once with atomicꓸnew(), then get the same atomic from any thread
 * with atomicꓸfind():
 * @code
 * local progress = atomic.new("progress", 0)
 *
 * local t = thread.new([[
 *     local progress = atomic.find("progress")
 *     for i = 1, 100 do
 *         -- ... do one step of the work ...
 *         progress:add(1)
 *     end
 * ]])
 * t:start()
 *
 * while t:running() do
 *     draw.text(10, 10, "Progress: "..progress:get().."%", color.new(255, 255, 255))
 *     draw.swapbuffers()
 * end
 * @endcode
 *
 * Every function that takes an atomic as its first parameter can also be called as a method, e.g. `a:get()`.
 *
 * Atomics hold **32-bit integers** (from -2147483648 to 2147483647); decimals are cut off.
 * The math and bit functions do nothing on boolean atomics.
 * @{
*/
/**
 * Creates a new named atomic
 * @param name A name to find it with from other threads (up to 63 characters)
 * @param value Its starting value: a number for an integer atomic, or `true`/`false` for a boolean atomic
 * @return The new atomic
 * @note Raises an error if an atomic with this name already exists.
*/
atomic atomicꓸnew(string name, any value) {}
/**
 * Gets an atomic created with atomicꓸnew(), e.g. from inside a thread
 * @param name The atomic's name
 * @return The atomic, or `nil` if no atomic has that name. Create it with atomicꓸnew() **before** starting the
 * thread that looks for it, so the thread always finds it.
*/
atomic atomicꓸfind(string name) {}
/**
 * Gets the current value
 *
 * Method form: `a:get()`
 * @param atomic The atomic
 * @return The value (a number or a boolean)
*/
any atomicꓸget(atomic atomic) {}
/**
 * Sets a new value
 *
 * Method form: `a:set(value)`
 * @param atomic The atomic
 * @param value The new value
 * @return The value it had **before**
*/
any atomicꓸset(atomic atomic, any value) {}
/**
 * Adds a number
 *
 * Method form: `a:add(n)`
 * @param atomic An integer atomic
 * @param n The number to add (`true` counts as 1, `false` as 0)
 * @return The value it had **before** adding
*/
number atomicꓸadd(atomic atomic, number n) {}
/**
 * Subtracts a number
 *
 * Method form: `a:sub(n)`
 * @param atomic An integer atomic
 * @param n The number to subtract
 * @return The value it had **before** subtracting
*/
number atomicꓸsub(atomic atomic, number n) {}
/**
 * Multiplies by a number
 *
 * Method form: `a:mul(n)`
 * @param atomic An integer atomic
 * @param n The number to multiply by
 * @return The **new** value
 * @note Raises an error if the result doesn't fit in 32 bits (the value isn't changed then).
*/
number atomicꓸmul(atomic atomic, number n) {}
/**
 * Divides by a number (integer division, the decimals are cut off)
 *
 * Method form: `a:div(n)`
 * @param atomic An integer atomic
 * @param n The number to divide by
 * @return The **new** value
 * @note Raises an error if `n` is 0.
*/
number atomicꓸdiv(atomic atomic, number n) {}
/**
 * Bitwise AND with a number (keeps only the bits that are set in both)
 *
 * Method form: `a:band(n)`
 * @param atomic An integer atomic
 * @param n The bit mask
 * @return The value it had **before**
*/
number atomicꓸband(atomic atomic, number n) {}
/**
 * Bitwise OR with a number (sets the bits that are set in `n`)
 *
 * Method form: `a:bor(n)`
 * @param atomic An integer atomic
 * @param n The bits to set
 * @return The value it had **before**
*/
number atomicꓸbor(atomic atomic, number n) {}
/**
 * Bitwise XOR with a number (flips the bits that are set in `n`)
 *
 * Method form: `a:bxor(n)`
 * @param atomic An integer atomic
 * @param n The bits to flip
 * @return The value it had **before**
*/
number atomicꓸbxor(atomic atomic, number n) {}
/**
 * Clears the bits that are set in a number
 *
 * Method form: `a:bclear(n)`
 * @param atomic An integer atomic
 * @param n The bits to clear
 * @return The value it had **before**
*/
number atomicꓸbclear(atomic atomic, number n) {}
/**
 * Compare-and-swap: sets a new value only if the current value is what you expect.
 * Useful when several threads must not both act on the same value (e.g. only one thread should take a job).
 *
 * Method form: `a:cas(expected, new)`
 * @param atomic The atomic
 * @param expected The value you expect it to have
 * @param new The value to set if it has the expected value
 * @return The value it had **before**. If that's equal to `expected`, the swap happened.
 * @par Example:
 * @code
 * local lock = atomic.find("lock")
 * if lock:cas(0, 1) == 0 then
 *     -- this thread got the lock
 *     lock:set(0) -- release it when done
 * end
 * @endcode
*/
any atomicꓸcas(atomic atomic, any expected, any new) {}
/**
 * Lets go of this handle to the atomic. The atomic itself (and other threads' handles) keep working.
 * Handles are also released automatically when they're no longer used.
 *
 * Method form: `a:release()`
 * @param atomic The atomic
*/
nil atomicꓸrelease(atomic atomic) {}
/**
 * Removes a named atomic, so atomicꓸfind() can't find it anymore and the name can be used again.
 * Handles that already exist keep working until they're released.
 * @param name The atomic's name
 * @return `true` if an atomic with that name existed
*/
boolean atomicꓸremove(string name) {}
/** @} */
