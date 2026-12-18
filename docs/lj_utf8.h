/**
 * @defgroup utf8 utf8
 * @brief Working with text in any language (UTF-8)
 *
 * Text in LifeLua is UTF-8: letters outside of English (é, ñ, ü, 日本語, emoji, ...) take 2 to 4 bytes each.
 * Lua's `string` functions count bytes, so `("héllo"):len()` is 6 and `("héllo"):sub(1, 2)` cuts the "é" in half.
 * The `utf8` library has the same functions, but counting characters:
 * @code
 * local name = "Zoë"
 * print(#name, utf8.len(name))     -- 4   3
 * print(utf8.sub(name, 3, 3))      -- ë
 * print(utf8.upper("ärger"))       -- ÄRGER  (string.upper only changes a-z)
 * @endcode
 *
 * This is [luautf8 by starwing](https://github.com/starwing/luautf8), version 0.3.0, which also includes the
 * functions of Lua 5.3's `utf8` library. Its [README](https://github.com/starwing/luautf8#usage) has more details
 * and examples for every function.
 *
 * Positions `i` and `j` count characters in the functions that mirror `string` ones (like utf8ꓸsub()),
 * but count bytes where noted (like in utf8ꓸoffset() and utf8ꓸcodepoint()). Negative positions count from the end.
 * @{
*/
/** @name Like the string library, but counting characters
 * These work like the `string` functions of the same name in the
 * [Lua manual](https://www.lua.org/manual/5.4/manual.html#6.4), with positions and lengths in characters.
 * @{ */
/**
 * Gets the number of characters in a text
 * @param s The text
 * @param i Start position, in bytes *(optional, default: 1)*
 * @param j End position, in bytes *(optional, default: -1)*
 * @param lax `true` to not raise an error on invalid UTF-8 *(optional, default: false)*
 * @return The number of characters, or `nil` and the byte position of the first invalid byte
*/
number utf8ꓸlen(string s, number i, number j, boolean lax) {}
/**
 * Gets part of a text, by character positions
 * @param s The text
 * @param i First character *(can be negative)*
 * @param j Last character *(optional, default: -1, the end)*
 * @return The part of the text
*/
string utf8ꓸsub(string s, number i, number j) {}
/**
 * Converts a text to upper case, including accented and non-Latin letters
 * @param s The text, or a code point number
 * @return The text in upper case (or the converted code point)
*/
string utf8ꓸupper(string s) {}
/**
 * Converts a text to lower case, including accented and non-Latin letters
 * @param s The text, or a code point number
 * @return The text in lower case (or the converted code point)
*/
string utf8ꓸlower(string s) {}
/**
 * Reverses a text character by character (`string.reverse` would break multi-byte characters)
 * @param s The text
 * @param lax `true` to not raise an error on invalid UTF-8 *(optional, default: false)*
 * @return The reversed text
*/
string utf8ꓸreverse(string s, boolean lax) {}
/**
 * Gets the code points of characters, like `string.byte` but for Unicode characters
 * @param s The text
 * @param i First character *(optional, default: 1)*
 * @param j Last character *(optional, default: `i`)*
 * @return One code point (number) per character
*/
number utf8ꓸbyte(string s, number i, number j) {}
/**
 * Makes a text from code points
 * @param ... Code points (numbers)
 * @return The text
 * @par Example:
 * @code
 * print(utf8.char(72, 233, 0x1F600)) -- Hé😀
 * @endcode
*/
string utf8ꓸchar(number ...) {}
/**
 * Finds a pattern in a text. Works like `string.find`, but positions are in characters.
 * @param s The text
 * @param pattern The Lua pattern (character classes like `%a` also match non-English letters)
 * @param init Character position to start at *(optional, default: 1)*
 * @param plain `true` to search for the text as it is, not as a pattern *(optional, default: false)*
 * @return The start and end character positions and any captures, or `nil` if not found
*/
number utf8ꓸfind(string s, string pattern, number init, boolean plain) {}
/**
 * Like `string.match`, with character-aware patterns
 * @param s The text
 * @param pattern The Lua pattern
 * @param init Character position to start at *(optional, default: 1)*
 * @return The captures, or the whole match, or `nil`
*/
string utf8ꓸmatch(string s, string pattern, number init) {}
/**
 * Like `string.gmatch`, with character-aware patterns
 * @param s The text
 * @param pattern The Lua pattern
 * @return An iterator for a `for` loop
*/
function utf8ꓸgmatch(string s, string pattern) {}
/**
 * Like `string.gsub`, with character-aware patterns
 * @param s The text
 * @param pattern The Lua pattern
 * @param repl Replacement text, table or function
 * @param n Maximum number of replacements *(optional)*
 * @return The new text and the number of replacements
*/
string utf8ꓸgsub(string s, string pattern, any repl, number n) {}
/** @} */

/** @name Lua 5.3 compatible
 * The functions of Lua 5.3's `utf8` library, see the [Lua manual](https://www.lua.org/manual/5.4/manual.html#6.5)
 * @{ */
/**
 * Gets the byte position where a character starts
 * @param s The text
 * @param n The character number (negative counts from the end)
 * @param i Byte position to count from *(optional)*
 * @return The byte position
*/
number utf8ꓸoffset(string s, number n, number i) {}
/**
 * Gets the code points of the characters between two **byte** positions
 * @param s The text
 * @param i Start byte *(optional, default: 1)*
 * @param j End byte *(optional, default: `i`)*
 * @param lax `true` to not raise an error on invalid UTF-8 *(optional, default: false)*
 * @return One code point per character
*/
number utf8ꓸcodepoint(string s, number i, number j, boolean lax) {}
/**
 * Goes through the characters of a text in a `for` loop
 * @param s The text
 * @param lax `true` to skip invalid UTF-8 instead of raising an error *(optional, default: false)*
 * @return An iterator giving the byte position and code point of each character
 * @par Example:
 * @code
 * for pos, code in utf8.codes("Zoë") do print(pos, code) end -- 1 90, 2 111, 3 235
 * @endcode
*/
function utf8ꓸcodes(string s, boolean lax) {}
/**
 * A Lua pattern that matches exactly one UTF-8 character, e.g. for `string.gmatch(s, utf8.charpattern)`
*/
string utf8ꓸcharpattern;
/** @} */

/** @name Extra functions
 * @{ */
/**
 * Gets the display width of a text in columns: Chinese, Japanese and Korean characters and most emoji take 2,
 * most others 1. Useful for lining up text in a fixed-width font.
 * @param s The text, or a single code point
 * @param i Start byte *(optional, default: 1)*
 * @param j End byte *(optional, default: the end)*
 * @param ambiwidth Width of characters whose width is ambiguous, 1 or 2 *(optional, default: 1)*
 * @param default Width of characters that can't be shown *(optional, default: 0)*
 * @return The width
*/
number utf8ꓸwidth(any s, number i, number j, number ambiwidth, number default) {}
/**
 * Finds the character at a display width, the opposite of utf8ꓸwidth()
 * @param s The text
 * @param width The width to look for
 * @return The character index, the offset inside that character, and its width.
 * The other optional parameters are the same as utf8ꓸwidth().
*/
number utf8ꓸwidthindex(string s, number width) {}
/**
 * Finds where to cut a text so it fits in a display width
 * @param s The text
 * @param limit The width. Positive keeps the start of the text, negative keeps the end.
 * @return The byte position to cut at, and the width that's left.
 * The other optional parameters are the same as utf8ꓸwidth().
*/
number utf8ꓸwidthlimit(string s, number limit) {}
/**
 * Converts a text to title case
 * @param s The text, or a code point number
 * @return The converted text (or code point)
*/
string utf8ꓸtitle(string s) {}
/**
 * Converts a text to "folded" case, made for comparing texts while ignoring upper and lower case
 * @param s The text, or a code point number
 * @return The converted text (or code point)
*/
string utf8ꓸfold(string s) {}
/**
 * Compares two texts, ignoring upper and lower case
 * @param a The first text
 * @param b The second text
 * @return -1 if `a` comes first, 0 if they're equal, 1 if `b` comes first
*/
number utf8ꓸncasecmp(string a, string b) {}
/**
 * Turns escape codes into characters: `%123` or `%{123}` (a decimal code point), `%x7B` or `%x{7B}` (hexadecimal),
 * `%u123` and `%u{123}` (same as decimal), and `%` followed by any other character to escape it
 * @param s The text with escape codes
 * @return The text
*/
string utf8ꓸescape(string s) {}
/**
 * Inserts text before a character
 * @param s The text
 * @param n Insert before this character *(optional, default: at the end)*
 * @param sub The text to insert
 * @return The new text
*/
string utf8ꓸinsert(string s, number n, string sub) {}
/**
 * Removes characters
 * @param s The text
 * @param i First character to remove *(optional, default: the last character)*
 * @param j Last character to remove *(optional, default: the end)*
 * @return The new text
*/
string utf8ꓸremove(string s, number i, number j) {}
/**
 * Gets the byte position of a character
 * @param s The text
 * @param i Byte position to count from *(optional)*
 * @param n The character number
 * @return The byte position and the character's code point
*/
number utf8ꓸcharpos(string s, number i, number n) {}
/**
 * Gets the next character after a byte position. Can also be used directly in a `for` loop:
 * `for pos, code in utf8.next, text do ... end`
 * @param s The text
 * @param i Byte position *(optional)*
 * @param n How many characters to move *(optional, default: 1)*
 * @return The byte position and code point of that character
*/
number utf8ꓸnext(string s, number i, number n) {}
/**
 * Checks if a text is valid UTF-8
 * @param s The text
 * @return `true` if it's valid
*/
boolean utf8ꓸisvalid(string s) {}
/**
 * Finds the first invalid UTF-8 byte in a text
 * @param s The text
 * @param i Byte position to start at *(optional, default: 1)*
 * @return The byte position, or `nil` if the text is valid
*/
number utf8ꓸinvalidoffset(string s, number i) {}
/**
 * Replaces invalid UTF-8 in a text, e.g. text from a file or the network you can't trust
 * @param s The text
 * @param replacement What to put in place of invalid bytes *(optional, default: `"�"`)*
 * @return The cleaned text, and `true` if it was already valid
*/
string utf8ꓸclean(string s, string replacement) {}
/**
 * Checks if a text is in Unicode Normal Form C
 * @param s The text
 * @return `true` if it is
*/
boolean utf8ꓸisnfc(string s) {}
/**
 * Converts a text to Unicode Normal Form C, where accents are combined with their letters when possible.
 * Texts that look the same can be stored in different ways; normalize them before comparing.
 * @param s The text (must be valid UTF-8)
 * @return The normalized text, and `true` if it was already in that form
*/
string utf8ꓸnormalize_nfc(string s) {}
/**
 * Goes through the "grapheme clusters" of a text: what a person sees as one character, even if it's made of several
 * code points (e.g. an emoji with a skin tone, or a letter with a separate accent)
 * @param s The text
 * @param i Start byte *(optional, default: 1)*
 * @param j End byte *(optional, default: the end)*
 * @return An iterator giving the first and last byte of each cluster, ready for `string.sub`
 * @par Example:
 * @code
 * for from, to in utf8.grapheme_indices(text) do print(text:sub(from, to)) end
 * @endcode
*/
function utf8ꓸgrapheme_indices(string s, number i, number j) {}
/**
 * The library's version as text, e.g. `"0.3.0"`
*/
string utf8ꓸversion;
/** @} */
/** @} */
