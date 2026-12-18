/**
 * @defgroup string string
 * @brief Extra string functions (extends Lua's string library)
 *
 * These are added to Lua's standard `string` library, so like the other string functions,
 * they can be called as methods on any string:
 * @code
 * local file = "  Picture.png  "
 * print(file:trim():endswith(".png"))   -- true
 * @endcode
 *
 * Most of them come from [lua-string by stein197](https://github.com/stein197/lua-string).
 *
 * Strings also get two operators:
 * * `str[i]` gets the character at position `i`; negative positions count from the end. Out of range gives `nil`.
 * * `str * n` repeats a string `n` times, like `str:rep(n)`.
 * @code
 * local s = "Hello"
 * print(s[1], s[-1])   -- H   o
 * print("ab" * 3)      -- ababab
 * @endcode
 *
 * These functions work on bytes, so they're meant for plain ASCII text. For text in other languages,
 * use the @ref utf8 "utf8" library.
 * @{
*/
/**
 * Checks if a string starts with another string (upper and lower case count as different)
 *
 * Method form: `str:startswith(prefix)`
 * @param str The string to check
 * @param prefix The start to look for
 * @return `true` if `str` starts with `prefix`
*/
boolean stringꓸstartswith(string str, string prefix) {}
/**
 * Checks if a string ends with another string (upper and lower case count as different)
 *
 * Method form: `str:endswith(suffix)`
 * @param str The string to check
 * @param suffix The end to look for
 * @return `true` if `str` ends with `suffix`
 * @par Example:
 * @code
 * if file:lower():endswith(".png") then ... end -- ignore upper/lower case
 * @endcode
*/
boolean stringꓸendswith(string str, string suffix) {}
/**
 * Splits a string into a list of parts
 *
 * Method form: `str:split(sep, pattern)`
 * @param str The string to split
 * @param sep The separator. The whole separator text is matched, and empty parts are kept.
 * An empty separator splits the string into single characters.
 * @param pattern `true` to treat `sep` as a Lua pattern *(optional, default: false)*
 * @return A list of the parts
 * @par Example:
 * @code
 * local parts = ("ux0:data/myapp/save.txt"):split("/")
 * -- parts = {"ux0:data", "myapp", "save.txt"}
 * local cells = ("a,,b"):split(",")
 * -- cells = {"a", "", "b"}
 * local words = ("one  two three"):split("%s+", true)
 * -- words = {"one", "two", "three"}
 * @endcode
*/
table stringꓸsplit(string str, string sep, boolean pattern) {}
/**
 * Removes characters (by default spaces, tabs and line breaks) from both ends of a string
 *
 * Method form: `str:trim(chars)`
 * @param str The string
 * @param chars The characters to remove, written like the inside of a Lua pattern set `[...]`
 * *(optional, default: `"%s"`, whitespace)*
 * @return The trimmed string
 * @par Example:
 * @code
 * print(("  hello  "):trim())     -- "hello"
 * print(("--title--"):trim("-"))  -- "title"
 * @endcode
*/
string stringꓸtrim(string str, string chars) {}
/**
 * Removes characters from the start of a string. Works like stringꓸtrim().
 *
 * Method form: `str:trimstart(chars)`
 * @param str The string
 * @param chars The characters to remove *(optional, default: `"%s"`, whitespace)*
 * @return The trimmed string, and the number of characters removed
*/
string stringꓸtrimstart(string str, string chars) {}
/**
 * Removes characters from the end of a string. Works like stringꓸtrim().
 *
 * Method form: `str:trimend(chars)`
 * @param str The string
 * @param chars The characters to remove *(optional, default: `"%s"`, whitespace)*
 * @return The trimmed string, and the number of characters removed
*/
string stringꓸtrimend(string str, string chars) {}
/**
 * Adds characters at the start of a string until it's a certain length
 *
 * Method form: `str:padstart(length, padding)`
 * @param str The string
 * @param length The length to reach
 * @param padding The text to pad with *(optional, default: `" "`)*
 * @return The padded string, or the string itself if it's already long enough
 * @par Example:
 * @code
 * print(("7"):padstart(3, "0"))     -- "007"
 * print(tostring(score):padstart(6)) -- right-aligns a number in 6 characters
 * @endcode
*/
string stringꓸpadstart(string str, number length, string padding) {}
/**
 * Adds characters at the end of a string until it's a certain length
 *
 * Method form: `str:padend(length, padding)`
 * @param str The string
 * @param length The length to reach
 * @param padding The text to pad with *(optional, default: `" "`)*
 * @return The padded string, or the string itself if it's already long enough
*/
string stringꓸpadend(string str, number length, string padding) {}
/**
 * Makes sure a string starts with a prefix. If the string already starts with the end of the prefix,
 * only the missing part is added.
 *
 * Method form: `str:ensurestart(prefix)`
 * @param str The string
 * @param prefix The prefix
 * @return The string, starting with `prefix`
 * @par Example:
 * @code
 * print(("data/file"):ensurestart("ux0:"))  -- "ux0:data/file"
 * print(("/path"):ensurestart("./"))        -- "./path" (the "/" was already there)
 * @endcode
*/
string stringꓸensurestart(string str, string prefix) {}
/**
 * Makes sure a string ends with a suffix. If the string already ends with the start of the suffix,
 * only the missing part is added.
 *
 * Method form: `str:ensureend(suffix)`
 * @param str The string
 * @param suffix The suffix
 * @return The string, ending with `suffix`
 * @par Example:
 * @code
 * local folder = ("ux0:data/myapp"):ensureend("/")  -- "ux0:data/myapp/"
 * @endcode
*/
string stringꓸensureend(string str, string suffix) {}
/**
 * Adds an escape character before certain characters (by default, a backslash before double quotes,
 * single quotes and backslashes)
 *
 * Method form: `str:esc(escape_char, chars)`
 * @param str The string
 * @param escape_char The escape character *(optional, default: a backslash)*
 * @param chars A list of the characters to escape *(optional, default: double quote, single quote and backslash)*
 * @return The escaped string
*/
string stringꓸesc(string str, string escape_char, table chars) {}
/**
 * Removes escape characters, the opposite of stringꓸesc()
 *
 * Method form: `str:unesc(escape_char)`
 * @param str The string
 * @param escape_char The escape character *(optional, default: a backslash)*
 * @return The unescaped string
*/
string stringꓸunesc(string str, string escape_char) {}
/**
 * Escapes the characters that have a special meaning in Lua patterns (`( ) . % + - * ? [ ] ^ $`),
 * so the string can be searched for as it is with `string.find()`, `string.gsub()`, etc.
 *
 * Method form: `str:escpattern()`
 * @param str The string
 * @return The escaped string
 * @par Example:
 * @code
 * local name = "file(1).txt"
 * text = text:gsub(name:escpattern(), "file.txt")
 * @endcode
*/
string stringꓸescpattern(string str) {}
/**
 * Removes the `%` escapes added by stringꓸescpattern()
 *
 * Method form: `str:unescpattern()`
 * @param str The string
 * @return The unescaped string
*/
string stringꓸunescpattern(string str) {}
/**
 * Same as stringꓸescpattern(). Kept for compatibility, use stringꓸescpattern() instead.
 * @deprecated
*/
string stringꓸescregex(string str) {}
/**
 * Same as stringꓸunescpattern(). Kept for compatibility, use stringꓸunescpattern() instead.
 * @deprecated
*/
string stringꓸunescregex(string str) {}
/**
 * Goes through a string one character (byte) at a time, for use in a `for` loop
 *
 * Method form: `str:iter()`
 * @param str The string
 * @return An iterator
 * @par Example:
 * @code
 * for ch in ("abc"):iter() do print(ch) end
 * @endcode
*/
function stringꓸiter(string str) {}
/**
 * Shortens a string to a maximum length, optionally ending it with a suffix like `"..."`
 *
 * Method form: `str:truncate(length, suffix)`
 * @param str The string
 * @param length The maximum length (the suffix counts towards it)
 * @param suffix Text to put at the end if the string was shortened *(optional)*
 * @return The shortened string
 * @par Example:
 * @code
 * print(("A very long title"):truncate(10, "...")) -- "A very ..."
 * @endcode
*/
string stringꓸtruncate(string str, number length, string suffix) {}
/**
 * Checks if a string is empty
 *
 * Method form: `str:isempty()`
 * @param str The string
 * @return `true` if its length is 0
*/
boolean stringꓸisempty(string str) {}
/**
 * Checks if a string is empty or only contains whitespace (spaces, tabs, line breaks)
 *
 * Method form: `str:isblank()`
 * @param str The string
 * @return `true` if it's blank
*/
boolean stringꓸisblank(string str) {}
/**
 * Turns text like `"yes"` or `"off"` into a boolean, ignoring upper and lower case.
 * `"1"`, `"true"`, `"on"`, `"yes"` and `"y"` give `true`; `"0"`, `"false"`, `"off"`, `"no"` and `"n"` give `false`.
 *
 * Method form: `str:tobool()`
 * @param str The string
 * @return `true`, `false`, or `nil` if the text isn't one of those
*/
boolean stringꓸtobool(string str) {}
/**
 * Splits a string into a list of its characters (bytes)
 *
 * Method form: `str:totable()`
 * @param str The string
 * @return A list with one character per item
*/
table stringꓸtotable(string str) {}
/** @} */
