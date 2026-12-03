/*
    LifeLua WIP
    ImGui library
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <unistd.h>
#include <stdbool.h>
#include <zlib.h>

#include <vitasdk.h>
#include <taihen.h>
#include <vita2d.h>
#include <imgui_vita2d/imgui_vita.h>

#include "lj_lifeinit.h"

static int lua_iminit(lua_State *L) {
    ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	ImGui_ImplVita2D_Init();
    return 0;
}

static int lua_imshutdown(lua_State *L) {
    ImGui_ImplVita2D_Shutdown();
	ImGui::DestroyContext();
    return 0;
}

static int lua_renderinit(lua_State *L) {
	ImGui_ImplVita2D_NewFrame();
	return 0;
}

static int lua_renderterm(lua_State *L) {
	ImGui::Render();
	ImGui_ImplVita2D_RenderDrawData(ImGui::GetDrawData());
	return 0;
}

static int lua_usetouch(lua_State *L) {
    bool enable = lua_toboolean(L, 1);
    bool rearenable = lua_toboolean(L, 2);
    bool indirect = lua_toboolean(L, 3);
    ImGui_ImplVita2D_TouchUsage(enable);
    ImGui_ImplVita2D_UseRearTouch(rearenable);
    ImGui_ImplVita2D_UseIndirectFrontTouch(indirect);
    return 0;
}

static int lua_usegamepad(lua_State *L) {
    bool enable = lua_toboolean(L, 1);
    ImGui_ImplVita2D_GamepadUsage(enable);
    return 0;
}

static int lua_usecursor(lua_State *L) {
    bool enable = lua_toboolean(L, 1);
    ImGui_ImplVita2D_MouseStickUsage(enable);
    return 0;
}

static int lua_setcursor(lua_State *L) {
    ImGuiMouseCursor type = luaL_checkinteger(L, 1);
    ImGui::SetMouseCursor(type);
    return 0;
}

static int lua_drawcursor(lua_State *L) {
    bool enable = lua_toboolean(L, 1);
    ImGui::GetIO().MouseDrawCursor = enable;
    return 0;
}

static int lua_darktheme(lua_State *L) {
    ImGui::StyleColorsDark();
    return 0;
}

static int lua_lighttheme(lua_State *L) {
    ImGui::StyleColorsLight();
    return 0;
}

static int lua_classictheme(lua_State *L){
    ImGui::StyleColorsClassic();
    return 0;
}
/*
static int lua_userguide(lua_State *L){
    ImGui::ShowUserGuide();
    return 0;
}

static int lua_about(lua_State *L){
    ImGui::ShowAboutWindow();
    return 0;
}

static int lua_demo(lua_State *L){
    ImGui::ShowDemoWindow();
    return 0;
}
*/
static int lua_metrics(lua_State *L){
    ImGui::ShowMetricsWindow();
    return 0;
}
/*
static int lua_styleeditor(lua_State *L){
    ImGui::ShowStyleEditor();
    return 0;
}

static int lua_stylesel(lua_State *L){
    const char *label = luaL_checkstring(L, 1);
    ImGui::ShowStyleSelector(label);
    return 0;
}
*/
static int lua_ver(lua_State *L){
    lua_pushstring(L, ImGui::GetVersion());
    return 1;
}

static int lua_menubarbegin(lua_State *L) {
	lua_pushboolean(L, ImGui::BeginMainMenuBar());
	return 1;
}

static int lua_menubarend(lua_State *L) {
	ImGui::EndMainMenuBar();
	return 0;
}

static int lua_menubegin(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	bool enabled = true; if(!lua_isnone(L, 2)) enabled = lua_toboolean(L, 2);
	lua_pushboolean(L, ImGui::BeginMenu(label, enabled));
	return 1;
}

static int lua_menuitem(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	bool selected = false; if(!lua_isnone(L, 2)) selected = lua_toboolean(L, 2);
	bool enabled = true; if(!lua_isnone(L, 3)) enabled = lua_toboolean(L, 3);
	lua_pushboolean(L, ImGui::MenuItem(label, nullptr, selected, enabled));
	return 1;
}

static int lua_menuend(lua_State *L) {
	ImGui::EndMenu();
	return 0;
}

static int lua_sameline(lua_State *L) {
	ImGui::SameLine();
	return 0;
}

static int lua_separator(lua_State *L) {
	ImGui::Separator();
	return 0;
}

static int lua_text(lua_State *L) {
	const char *text = luaL_checkstring(L, 1);
    ImGui::TextUnformatted(text);
	return 0;
}

static int lua_disabledtext(lua_State *L) {
	const char *text = luaL_checkstring(L, 1);
	ImGui::TextDisabled(text);
	return 0;
}

static int lua_wrappedtext(lua_State *L) {
	const char *text = luaL_checkstring(L, 1);
	ImGui::TextWrapped(text);
	return 0;
}

static int lua_button(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	float sizex = luaL_optnumber(L, 2, 0);
	float sizey = luaL_optnumber(L, 3, 0);
	lua_pushboolean(L, ImGui::Button(label, ImVec2(sizex, sizey)));
	return 1;
}

static int lua_smallbutton(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	lua_pushboolean(L, ImGui::SmallButton(label));
	return 1;
}

static int lua_checkbox(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	bool status = lua_toboolean(L, 2);
	ImGui::Checkbox(label, &status);
	lua_pushboolean(L, status);
	return 1;
}

static int lua_radiobutton(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	bool status = lua_toboolean(L, 2);
	lua_pushboolean(L, ImGui::RadioButton(label, status));
	return 1;
}

static int lua_tooltip(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	if (ImGui::IsItemHovered()) ImGui::SetTooltip(label);
	return 0;
}

static int lua_cursorpos(lua_State *L) {
    if(lua_isnone(L, 1) || lua_isnone(L, 2)){
        lua_newtable(L);
	    lua_pushnumber(L, ImGui::GetCursorPosX()); lua_setfield(L, -2, "x");
        lua_pushnumber(L, ImGui::GetCursorPosY()); lua_setfield(L, -2, "y");
    }else{
	    float x = luaL_checknumber(L, 1);
	    float y = luaL_checknumber(L, 2);
	    ImGui::SetCursorPos(ImVec2(x, y));
        return 0;
    }
	return 1;
}

static int lua_textsize(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	ImVec2 size = ImGui::CalcTextSize(label);
    lua_newtable(L);
	lua_pushnumber(L, size.x); lua_setfield(L, -2, "x");
	lua_pushnumber(L, size.y); lua_setfield(L, -2, "y");
	return 1;
}

static int lua_windowbegin(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	ImGuiWindowFlags flags = luaL_optinteger(L, 2, ImGuiWindowFlags_None);
	ImGui::Begin(label, nullptr, flags);
	return 0;
}

static int lua_nextwindowpos(lua_State *L) {
	float x = luaL_checknumber(L, 1);
	float y = luaL_checknumber(L, 2);
	ImGuiCond flags = luaL_optinteger(L, 3, ImGuiCond_Always);
	ImGui::SetNextWindowPos(ImVec2(x, y), flags);
	return 0;
}

static int lua_nextwindowsize(lua_State *L) {
	float w = luaL_checknumber(L, 1);
	float h = luaL_checknumber(L, 2);
	ImGuiCond flags = luaL_optinteger(L, 3, ImGuiCond_Always);
	ImGui::SetNextWindowSize(ImVec2(w, h), flags);
	return 0;
}

static int lua_windowfocus(lua_State *L) {
    if(lua_isnone(L, 1)) ImGui::SetWindowFocus();
    else{
        const char *name = luaL_checkstring(L, 1);
        ImGui::SetWindowFocus(name);
    }
	return 0;
}

static int lua_windowend(lua_State *L) {
	ImGui::End();
	return 0;
}

static int lua_windowrounding(lua_State *L) {
    float val = luaL_optnumber(L, 1, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, val);
    return 0;
}

static int lua_combobox(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	int idx = luaL_checkinteger(L, 2);
	lua_rawgeti(L, 3, idx);
	if (ImGui::BeginCombo(label, lua_tostring(L, -1))) {
		size_t len = lua_objlen(L, 3);
		for (int i = 1; i <= len; i++) {
			bool is_selected = i == idx;
			lua_rawgeti(L, 3, i);
			if (ImGui::Selectable(lua_tostring(L, -1), is_selected))
				idx = i;
			if (is_selected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}
	lua_pushinteger(L, idx);
	return 1;
}

static int lua_listbox(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	int idx = luaL_checkinteger(L, 2);
	uint32_t len = lua_objlen(L, 3);
	ImGui::ListBoxHeader(label, len);
	for (int i = 1; i <= len; i++) {
		bool is_selected = i == idx;
		lua_rawgeti(L, 3, i);
		if (ImGui::Selectable(lua_tostring(L, -1), is_selected))
			idx = i;
		if (is_selected)
			ImGui::SetItemDefaultFocus();
	}
	ImGui::ListBoxFooter();
	lua_pushinteger(L, idx);
	return 1;
}

static int lua_buttontextalign(lua_State *L) {
    float x = luaL_optnumber(L, 1, 0);
    float y = luaL_optnumber(L, 2, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(x, y));
    return 0;
}

static int lua_progressbar(lua_State *L) {
	float percentage = luaL_optnumber(L, 1, 0);
	float w = luaL_optnumber(L, 2, 0);
    float h = luaL_optnumber(L, 3, 0);
	ImGui::ProgressBar(percentage / 100, ImVec2(w, h));
	return 0;
}

static int lua_itemwidth(lua_State *L) {
	float w = luaL_checknumber(L, 1);
	ImGui::PushItemWidth(w);
	return 0;
}

static int lua_itemwidthr(lua_State *L) {
	ImGui::PopItemWidth();
	return 0;
}

static int imgui_slider(lua_State *L){
    const char *label = luaL_checkstring(L, 1);
	float v_min = luaL_checknumber(L, 2);
	float v_max = luaL_checknumber(L, 3);

    float v = luaL_optnumber(L, 4, 0);
    ImGui::SliderFloat(label, &v, v_min, v_max);
    lua_pushnumber(L, v);
    return 1;
}

static int imgui_colorpicker(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	Color *color = lua_tocolor(L, 2);
	bool alpha = false;
	
	float clr[4];
	clr[0] = (float)(color->color & 0xFF) / 255.0f;
	clr[1] = (float)((color->color >> 8) & 0xFF) / 255.0f;
	clr[2] = (float)((color->color >> 16) & 0xFF) / 255.0f;
	clr[3] = (float)((color->color >> 24) & 0xFF) / 255.0f;
	if(lua_isnone(L, 3)) alpha = lua_toboolean(L, 3);
    ImGuiColorEditFlags flags = luaL_optint(L, 4, 0);
	
	if (alpha)
		ImGui::ColorPicker4(label, clr, flags);
	else
		ImGui::ColorPicker3(label, clr, flags);

    Color *res = (Color *)lua_newuserdata(L, sizeof(Color));
    res->color = (int)(clr[0] * 255.0f) | ((int)(clr[1] * 255.0f) << 8) | ((int)(clr[2] * 255.0f) << 16) | ((int)(clr[3] * 255.0f) << 24);
    luaL_getmetatable(L, "color");
    lua_setmetatable(L, -2);
	return 1;
}

static int imgui_coloredit(lua_State *L) {
	const char *label = luaL_checkstring(L, 1);
	Color *color = lua_tocolor(L, 2);
	bool alpha = false;
	
	float clr[4];
	clr[0] = (float)(color->color & 0xFF) / 255.0f;
	clr[1] = (float)((color->color >> 8) & 0xFF) / 255.0f;
	clr[2] = (float)((color->color >> 16) & 0xFF) / 255.0f;
	clr[3] = (float)((color->color >> 24) & 0xFF) / 255.0f;
	if(lua_isnone(L, 3)) alpha = lua_toboolean(L, 3);
    ImGuiColorEditFlags flags = luaL_optint(L, 4, 0);
	
	if (alpha)
		ImGui::ColorEdit4(label, clr, flags);
	else
		ImGui::ColorEdit3(label, clr, flags);

    Color *res = (Color *)lua_newuserdata(L, sizeof(Color));
    res->color = (int)(clr[0] * 255.0f) | ((int)(clr[1] * 255.0f) << 8) | ((int)(clr[2] * 255.0f) << 16) | ((int)(clr[3] * 255.0f) << 24);
    luaL_getmetatable(L, "color");
    lua_setmetatable(L, -2);
	return 1;
}

static int imgui_colorbutton(lua_State *L) {
	Color *color = lua_tocolor(L, 1);
	const char *desc = luaL_optstring(L, 2, "");
	bool alpha = false;
	
	ImVec4 clr;
	clr.x = (float)(color->color & 0xFF) / 255.0f;
	clr.y = (float)((color->color >> 8) & 0xFF) / 255.0f;
	clr.z = (float)((color->color >> 16) & 0xFF) / 255.0f;
	clr.w = (float)((color->color >> 24) & 0xFF) / 255.0f;
    ImGuiColorEditFlags flags = luaL_optint(L, 3, 0);

	if(lua_isnone(L, 4))
	    lua_pushboolean(L, ImGui::ColorButton(desc, clr, flags));
    else {
        ImVec2 size;
        size.x = luaL_checknumber(L, 4);
        size.y = luaL_checknumber(L, 5);
        lua_pushboolean(L, ImGui::ColorButton(desc, clr, flags, size));
    }
	return 1;
}

static const luaL_Reg imgui_lib[] = {
	{"init", lua_iminit},
    {"shutdown", lua_imshutdown},
    {"renderinit", lua_renderinit},
    {"renderterm", lua_renderterm},
    {"touch", lua_usetouch},
    {"gamepad", lua_usegamepad},
    {"cursor", lua_usecursor},
    {"drawcursor", lua_drawcursor},
    {"setcursor", lua_setcursor},
    {"cursorposition", lua_cursorpos},
    {"darktheme", lua_darktheme},
    {"lighttheme", lua_lighttheme},
    {"classictheme", lua_classictheme},
    {"menubarbegin", lua_menubarbegin},
    {"menubarend", lua_menubarend},
    {"menubegin", lua_menubegin},
    {"menuitem", lua_menuitem},
    {"menuend", lua_menuend},
    {"sameline", lua_sameline},
    {"separator", lua_separator},
    {"text", lua_text},
    {"disabledtext", lua_disabledtext},
    {"wrappedtext", lua_wrappedtext},
    {"textsize", lua_textsize},
    {"button", lua_button},
    {"smallbutton", lua_smallbutton},
    {"buttontextalign", lua_buttontextalign},
    {"checkbox", lua_checkbox},
    {"radiobutton", lua_radiobutton},
    {"tooltip", lua_tooltip},
    {"windowrounding", lua_windowrounding},
    {"windowbegin", lua_windowbegin},
    {"windowfocus", lua_windowfocus},
    {"nextwindowposition", lua_nextwindowpos},
    {"nextwindowsize", lua_nextwindowsize},
    {"windowend", lua_windowend},
    {"combobox", lua_combobox},
    {"listbox", lua_listbox},
    {"progressbar", lua_progressbar},
    {"slider", imgui_slider},
    {"itemwidth", lua_itemwidth},
    {"resetitemwidth", lua_itemwidthr},
    {"colorpicker", imgui_colorpicker},
    {"coloredit", imgui_coloredit},
    {"colorbutton", imgui_colorbutton},
    //{"userguide", lua_userguide},
    //{"about", lua_about},
    //{"demo", lua_demo},
    {"metrics", lua_metrics},
    //{"stylesel", lua_stylesel},
    //{"styleeditor", lua_styleeditor},
    {"version", lua_ver},
    {NULL, NULL}
};

LUALIB_API int luaL_openimgui(lua_State *L) {
	luaL_register(L, "imgui", imgui_lib);
    luaL_pushglobalint(L, ImGuiMouseCursor_None);
    luaL_pushglobalint(L, ImGuiMouseCursor_Hand);
    luaL_pushglobalint(L, ImGuiMouseCursor_NotAllowed);
    luaL_pushglobalint(L, ImGuiMouseCursor_Arrow);
    luaL_pushglobalint(L, ImGuiMouseCursor_TextInput);
    luaL_pushglobalint(L, ImGuiMouseCursor_COUNT);
    luaL_pushglobalint(L, ImGuiMouseCursor_ResizeAll);
    luaL_pushglobalint(L, ImGuiMouseCursor_ResizeEW);
    luaL_pushglobalint(L, ImGuiMouseCursor_ResizeNESW);
    luaL_pushglobalint(L, ImGuiMouseCursor_ResizeNS);
    luaL_pushglobalint(L, ImGuiMouseCursor_ResizeNWSE);
    luaL_pushglobalint(L, ImGuiCond_Once);
    luaL_pushglobalint(L, ImGuiCond_Always);
    luaL_pushglobalint(L, ImGuiCond_None);
    luaL_pushglobalint(L, ImGuiCond_Appearing);
    luaL_pushglobalint(L, ImGuiCond_FirstUseEver);
    luaL_pushglobalint(L, ImGuiWindowFlags_None);
    luaL_pushglobalint(L, ImGuiWindowFlags_Modal);
    luaL_pushglobalint(L, ImGuiWindowFlags_MenuBar);
    luaL_pushglobalint(L, ImGuiWindowFlags_HorizontalScrollbar);
    luaL_pushglobalint(L, ImGuiWindowFlags_Popup);
    luaL_pushglobalint(L, ImGuiWindowFlags_Tooltip);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoTitleBar);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoScrollbar);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoScrollWithMouse);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoCollapse);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoMove);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoMouseInputs);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoInputs);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoFocusOnAppearing);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoBringToFrontOnFocus);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoNav);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoSavedSettings);
    luaL_pushglobalint(L, ImGuiWindowFlags_UnsavedDocument);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoResize);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoBackground);
    luaL_pushglobalint(L, ImGuiWindowFlags_NoDecoration);
    luaL_pushglobalint(L, ImGuiWindowFlags_ChildWindow);
    luaL_pushglobalint(L, ImGuiWindowFlags_ChildMenu);
    luaL_pushglobalint(L, ImGuiWindowFlags_AlwaysUseWindowPadding);
    luaL_pushglobalint(L, ImGuiWindowFlags_AlwaysVerticalScrollbar);
    luaL_pushglobalint(L, ImGuiColorEditFlags_None);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoAlpha);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoPicker);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoOptions);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoSmallPreview);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoInputs);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoTooltip);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoLabel);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoSidePreview);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoDragDrop);
    luaL_pushglobalint(L, ImGuiColorEditFlags_NoBorder);
    luaL_pushglobalint(L, ImGuiColorEditFlags_AlphaBar);
    luaL_pushglobalint(L, ImGuiColorEditFlags_AlphaPreview);
    luaL_pushglobalint(L, ImGuiColorEditFlags_AlphaPreviewHalf);
    luaL_pushglobalint(L, ImGuiColorEditFlags_HDR);
    luaL_pushglobalint(L, ImGuiColorEditFlags_DisplayRGB);
    luaL_pushglobalint(L, ImGuiColorEditFlags_DisplayHSV);
    luaL_pushglobalint(L, ImGuiColorEditFlags_DisplayHex);
    luaL_pushglobalint(L, ImGuiColorEditFlags_Uint8);
    luaL_pushglobalint(L, ImGuiColorEditFlags_Float);
    luaL_pushglobalint(L, ImGuiColorEditFlags_PickerHueBar);
    luaL_pushglobalint(L, ImGuiColorEditFlags_PickerHueWheel);
    luaL_pushglobalint(L, ImGuiColorEditFlags_InputRGB);
    luaL_pushglobalint(L, ImGuiColorEditFlags_InputHSV);
    return 1;
}