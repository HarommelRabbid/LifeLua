/**
 * @defgroup debugfont debugfont
 * @brief A small pixel font for debug text
 *
 * The same 8x8 font that the debug screen of many PSP and PS Vita homebrew apps uses. It's built into LifeLua, so you don't
 * need a font file. It's good for things like an FPS counter or showing the values of variables.
 *
 * Call debugfontꓸinit() once, then debugfontꓸdraw() every frame:
 * @code
 * local green = color.new(0, 255, 0)
 * local frames = 0
 * debugfont.init()
 *
 * while true do
 *     frames = frames + 1
 *     debugfont.draw(10, 10, "Frames: "..frames, green, 2)
 *     draw.swapbuffers()
 * end
 * @endcode
 *
 * Every character is 8x8 pixels, so a line of text is `#text * 8 * scale` pixels wide.
 * @note Only basic characters (ASCII) work as usual. The font isn't UTF-8, so for text like "é" or "日本" use drawꓸtext().
 * @{
*/
/**
 * Prepares the font. Call it once, before debugfontꓸdraw().
 * @note Raises an error if the font is already initialized.
*/
nil debugfontꓸinit() {}
/**
 * Draws text with the debug font
 * @param x X of the text's top left corner
 * @param y Y of the text's top left corner
 * @param text The text. `\n` starts a new line.
 * @param color Color of the text
 * @param scale How many times bigger the text is. Whole numbers like 2 or 3 look the sharpest. *(optional, default: 1)*
 * @par Example:
 * @code
 * debugfont.draw(10, 10, "x: "..x.."\ny: "..y, color.new(255, 255, 255), 2)
 * @endcode
 * @note Raises an error if the font isn't initialized.
*/
nil debugfontꓸdraw(number x, number y, string text, color color, number scale) {}
/**
 * Frees the font. You can call debugfontꓸinit() again afterwards. LifeLua also does this by itself when your app closes.
 * @note Don't call it between debugfontꓸdraw() and drawꓸswapbuffers(), because the frame still needs the font.
 * @note Raises an error if the font isn't initialized.
*/
nil debugfontꓸterm() {}
/** @} */
