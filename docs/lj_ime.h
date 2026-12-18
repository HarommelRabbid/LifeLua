/**
 * @defgroup ime ime
 * @brief The system keyboard, without stopping your main loop
 *
 * osꓸkeyboard() shows the keyboard as a dialog and waits until the user is done. The `ime` library shows the same
 * keyboard while your main loop keeps running, so you can draw your own text box and react to every key press.
 *
 * Open the keyboard with imeꓸopen(), call imeꓸupdate() once per frame while it's open, read the text with
 * imeꓸtext() and close it with imeꓸclose() when the user presses Enter or Close:
 * @code
 * local white = color.new(255, 255, 255)
 * ime.open("Hello", SCE_IME_TYPE_DEFAULT)
 *
 * while ime.isopened() do
 *     ime.update()
 *     local event = ime.event()
 *     if event == SCE_IME_EVENT_PRESS_ENTER or event == SCE_IME_EVENT_PRESS_CLOSE then
 *         ime.close()
 *     end
 *
 *     draw.text(10, 10, "You typed: "..ime.text(), white)
 *     draw.swapbuffers()
 * end
 * @endcode
 *
 * The text is UTF-8, so any language the keyboard offers works.
 * @note Only one keyboard can be open at a time.
 * @{
*/
/**
 * Opens the keyboard. Does nothing if it's already open.
 * @param text Text the keyboard starts with *(optional, default: empty)*
 * @param type One of the keyboard type constants (see @ref os "os") *(optional, default: SCE_IME_TYPE_DEFAULT)*
 * @param option Keyboard option constants (see @ref os "os"), added together *(optional, default: none)*
 * @param enter_label One of the enter label constants (see @ref os "os") *(optional, default: SCE_IME_ENTER_LABEL_DEFAULT)*
 * @note Raises an error if the keyboard can't be opened.
*/
nil imeꓸopen(string text, SceUInt32 type, SceUInt32 option, SceUInt32 enter_label) {}
/**
 * Checks if the keyboard is open
 * @return `true` from imeꓸopen() until imeꓸclose()
*/
boolean imeꓸisopened() {}
/**
 * Lets the keyboard process input. Call it once per frame while the keyboard is open.
 * @return `true` if the update **failed** (e.g. the keyboard isn't open), `false` if it worked
*/
boolean imeꓸupdate() {}
/**
 * Gets the last thing that happened on the keyboard, e.g. that the text changed or Enter was pressed.
 * It keeps returning the same event until a new one happens.
 * @return One of the IME event constants (see below)
*/
SceUInt32 imeꓸevent() {}
/**
 * Gets the text typed so far, or replaces it
 * @param text New text *(optional)*
 * @return The current text if `text` is omitted, otherwise nothing
*/
string imeꓸtext(string text) {}
/**
 * Gets the position of the text cursor (caret), or moves it
 * @param x X of the caret on the screen *(only when moving it)*
 * @param y Y of the caret on the screen *(only when moving it)*
 * @param height Height of the caret *(only when moving it)*
 * @param index New position in the text *(only when moving it)*
 * @return The caret's position in the text (counted in bytes of the UTF-8 text) if no parameters are given,
 * otherwise nothing
*/
number imeꓸcaret(number x, number y, number height, number index) {}
/**
 * Gets the position and size of the keyboard on the screen, e.g. to move your text box above it
 * @return A table with the fields `x`, `y`, `width` and `height`
*/
table imeꓸdimensions() {}
/**
 * Closes the keyboard. Call it when you got an SCE_IME_EVENT_PRESS_ENTER or SCE_IME_EVENT_PRESS_CLOSE event,
 * or whenever you want to hide it.
*/
nil imeꓸclose() {}

/** @name IME events
 * Returned by imeꓸevent()
 * @{ */
SceUInt32 SCE_IME_EVENT_OPEN; ///< The keyboard was opened
SceUInt32 SCE_IME_EVENT_UPDATE_TEXT; ///< The text changed
SceUInt32 SCE_IME_EVENT_UPDATE_CARET; ///< The caret moved (e.g. with the arrow keys)
SceUInt32 SCE_IME_EVENT_CHANGE_SIZE; ///< The keyboard changed size (see imeꓸdimensions())
SceUInt32 SCE_IME_EVENT_PRESS_CLOSE; ///< The user pressed the keyboard's Close button
SceUInt32 SCE_IME_EVENT_PRESS_ENTER; ///< The user pressed Enter
/** @} */
/** @} */
