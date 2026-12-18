/**
 * @defgroup msgpack msgpack
 * @brief Encoding and decoding MessagePack (compact binary data)
 *
 * [MessagePack](https://msgpack.org) stores the same kinds of data as JSON (numbers, text, lists, tables), but in a
 * compact binary form: smaller files and faster to read and write. It's a good choice for save files,
 * or for sending data over a @ref socket "socket" to a program on a PC.
 * @code
 * local data = msgpack.encode({ name = "alice", level = 12, items = {"sword", "shield"} })
 * local file = io.open("ux0:data/myapp/save.bin", "wb")
 * file:write(data)
 * file:close()
 *
 * -- later:
 * local file = io.open("ux0:data/myapp/save.bin", "rb")
 * local save = msgpack.decode(file:read("*a"))
 * file:close()
 * print(save.name, save.level, save.items[1]) -- alice   12   sword
 * @endcode
 *
 * This is [lua-mp by starwing](https://github.com/starwing/lua-mp); its README explains the more advanced features
 * (meta types and handler functions) in detail.
 *
 * ## How values are converted
 * | Lua | MessagePack | Decoded back as |
 * |-----|-------------|-----------------|
 * | `nil` | nil | `nil` |
 * | boolean | true / false | boolean |
 * | number | integer or float | number |
 * | string | string | string |
 * | table with keys 1, 2, 3, ... | array | table |
 * | other tables | map | table |
 *
 * MessagePack "bin" (binary data) is also decoded as a string, and "ext" (extension) values as a table with the
 * fields `type` and `value`.
 * @{
*/
/**
 * Encodes values as MessagePack
 * @param ... The values to encode. Several values are encoded one after the other.
 * @return The encoded data (binary)
 * @note A function among the values is called as a handler function (see lua-mp's README) and must return what to
 * encode. Values that can't be encoded, like userdata (images, colors, ...), raise an error.
*/
string msgpackꓸencode(any ...) {}
/**
 * Decodes MessagePack data
 * @param data The encoded data
 * @param i Byte position to start at *(optional, default: 1)*
 * @param j Byte position to stop at *(optional, default: the end)*
 * @param ext_handler A function called as `ext_handler(type, value)` for each "ext" value; whatever it returns is
 * used instead of the default `{type = ..., value = ...}` table *(optional)*
 * @return The decoded value. If there's more data after it, also the position where the next value starts.
 * @par Example:
 * @code
 * -- decode several values written one after the other
 * local pos, values = 1, {}
 * while pos do
 *     values[#values + 1], pos = msgpack.decode(data, pos)
 * end
 * @endcode
*/
any msgpackꓸdecode(string data, number i, number j, function ext_handler) {}
/**
 * Marks tables so they're always encoded as arrays, e.g. an empty table that should be `[]` and not `{}`
 * @param ... The tables
 * @return The same tables
*/
table msgpackꓸarray(table ...) {}
/**
 * Marks tables so they're always encoded as maps, even if their keys are 1, 2, 3, ...
 * @param ... The tables
 * @return The same tables
*/
table msgpackꓸmap(table ...) {}
/**
 * Marks values to be encoded as a specific MessagePack type
 * @param type The type: `"null"`, `"True"`, `"False"`, `"int"`, `"uint"`, `"float"`, `"double"`, `"string"`,
 * `"binary"`, `"value"`, `"array"`, `"map"`, `"extension"` or `"handler"`
 * @param ... The values. Values that aren't tables are wrapped in a table `{value = ...}`.
 * @return The marked values
 * @par Example:
 * @code
 * local data = msgpack.encode({ id = msgpack.meta("uint", 42), blob = msgpack.meta("binary", raw) })
 * @endcode
*/
any msgpackꓸmeta(string type, any ...) {}
/**
 * Makes an encoding function that calls a handler for values it can't encode on its own
 * @param handler A function that gets the value and returns a MessagePack type name and the value to encode,
 * like the handler functions described in lua-mp's README *(optional; without it you get msgpackꓸencode())*
 * @return An encoding function that works like msgpackꓸencode()
*/
function msgpackꓸnewencoder(function handler) {}
/**
 * Converts binary data to hexadecimal text, e.g. to look at encoded data
 * @param data The data
 * @return The hexadecimal text
*/
string msgpackꓸtohex(string data) {}
/**
 * Converts hexadecimal text back to binary data. Spaces and other non-hex characters are ignored.
 * @param text The hexadecimal text
 * @return The data
*/
string msgpackꓸfromhex(string text) {}
/**
 * A special value that's encoded as MessagePack nil. Unlike Lua's `nil`, it can be stored in tables,
 * e.g. to keep a "hole" in an array. It's decoded back as a plain `nil`.
*/
any msgpackꓸnull;
/** @} */
