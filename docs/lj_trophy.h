/**
 * @defgroup trophy trophy
 * @brief Trophies for your app
 *
 * Your app can have its own trophy set and unlock trophies like a game, shown in the system's Trophies app.
 *
 * ## What you need
 * * The **NoTrpDrm** plugin installed on the PS Vita. It lets the system load trophy sets that aren't signed by Sony.
 * * Your app packaged as its own .VPK (trophies can't be added to the LifeLua app itself).
 * * An unencrypted trophy set file, `TROPHY.TRP`, made with a trophy set builder tool. It holds the trophies'
 *   names, descriptions, grades and icons (320 × 176 for the set's icon, 240 × 240 for each trophy).
 * * A **communication ID** for your trophy set: 4 capital letters and 5 digits, e.g. `LIFE00001`. Other forms are
 *   refused by the system. Give your app a title ID of the same form too: title IDs like `LIFELUAJT` failed in testing.
 *
 * Put the trophy set in your app at `sce_sys/trophy/<communication ID>_00/TROPHY.TRP`,
 * e.g. `sce_sys/trophy/LIFE00001_00/TROPHY.TRP`. The communication ID inside the file must match the folder name.
 *
 * ## Using it
 * Call trophyꓸinit() once when your app starts. The first time, the system installs your trophy set, which shows
 * a short dialog. Then unlock trophies with trophyꓸunlock():
 * @code
 * trophy.init("LIFE00001")
 *
 * -- later, when the player does something:
 * if not trophy.isunlocked(3) then
 *     trophy.unlock(3)
 * end
 * @endcode
 *
 * Trophy IDs are numbered from 0, in the order of your trophy set. The platinum trophy, if there is one, is
 * unlocked by the system on its own once all the other trophies are.
 *
 * To draw something behind the setup dialog, define a global function called `LifeLuaTrophySetupDialog()`.
 * It's called once per frame while the dialog is open. Only draw in it: don't call drawꓸswapbuffers().
 *
 * @note Trophies can't be locked again once they're unlocked: the system has no way to do that.
 * @{
*/
/**
 * Sets up trophies for your app. Call it once, before any other trophy function.
 * Does nothing if it was already called.
 * @param comm_id Your trophy set's communication ID, 9 characters, e.g. `"LIFE00001"` (without the `_00`)
 * @param show_processing `true` to show a "processing" message while the trophy set is installed
 * *(optional, default: false)*
*/
nil trophyꓸinit(string comm_id, boolean show_processing) {}
/**
 * Unlocks a trophy. Unlocking happens in the background, so this returns right away; the system shows the
 * "trophy unlocked" notification a moment later. Unlocking a trophy that's already unlocked does nothing.
 * @param id The trophy's ID
 * @return `true` if the platinum trophy has been earned. Because unlocking happens in the background,
 * this can lag behind by one call.
*/
boolean trophyꓸunlock(number id) {}
/**
 * Checks if a trophy is unlocked
 * @param id The trophy's ID
 * @return `true` if it's unlocked
*/
boolean trophyꓸisunlocked(number id) {}
/**
 * Gets the number of trophies in your trophy set
 * @return The number of trophies, including the platinum one
*/
number trophyꓸcount() {}
/**
 * Gets information about your trophy set, or about one trophy
 * @param id A trophy's ID *(optional)*
 * @return Without `id`, a table about the whole set:
 * * **string** `title`, `description`: The set's name and description
 * * **number** `trophies`: Number of trophies
 * * **number** `platinum`, `gold`, `silver`, `bronze`: Number of trophies of each grade
 * * **number** `groups`: Number of trophy groups
 * * **table** `unlocked`: How many are unlocked: the fields `trophies`, `platinum`, `gold`, `silver`, `bronze`,
 *   and `percentage` (0-100)
 *
 * With `id`, a table about that trophy:
 * * **string** `name`, `description`
 * * **number** `grade`: One of the trophy grade constants
 * * **number** `groupid`: The trophy group it belongs to
 * * **boolean** `hidden`: `true` if it's a hidden trophy
 * * **boolean** `unlocked`: `true` if it's unlocked
 * @par Example:
 * @code
 * local set = trophy.info()
 * draw.text(10, 10, set.title..": "..set.unlocked.percentage.."% complete", color.new(255, 255, 255))
 * @endcode
*/
table trophyꓸinfo(number id) {}
/**
 * Shuts down the trophy system. You don't need to call it before your app closes.
*/
nil trophyꓸterm() {}

/** @name Trophy grades
 * The `grade` field of trophyꓸinfo()
 * @{ */
SceNpTrophyGrade SCE_NP_TROPHY_GRADE_UNKNOWN; ///< Unknown grade
SceNpTrophyGrade SCE_NP_TROPHY_GRADE_PLATINUM; ///< Platinum
SceNpTrophyGrade SCE_NP_TROPHY_GRADE_GOLD; ///< Gold
SceNpTrophyGrade SCE_NP_TROPHY_GRADE_SILVER; ///< Silver
SceNpTrophyGrade SCE_NP_TROPHY_GRADE_BRONZE; ///< Bronze
/** @} */
/** @} */
