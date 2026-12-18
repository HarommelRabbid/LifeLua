/**
 * @defgroup clipboard clipboard
 * @brief Manage the PS Vita's global clipboard
 * @{
*/
/**
 * Gets current clipboard content
 * @return Current clipboard text (UTF-8, so any language works)
*/
string clipboardꓸget() {}
/**
 * Sets the current clipboard content to the specified text.
 * @param text Text to set the clipboard to (UTF-8)
*/
nil clipboardꓸset(string text) {}
/** @} */