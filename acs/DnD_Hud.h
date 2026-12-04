#ifndef DND_HUD_IN
#define DND_HUD_IN

#include "DnD_HudDefs.h"
#include "DnD_MonsterDefs.h"

#define MAX_CYBORG_VISOR_FRAMES 39

/*int GetUIScale(int hud_scale, int width, int height) {
	int scale = 1;
	int htemp, wtemp;
	if(hud_scale > 0)
		scale = hud_scale;
	else {
		// default scale to 640x400
		htemp = height / 400;
		wtemp = width / 640;
		scale = max(1, min(height, width));
	}
	
	htemp = height / 200;
	wtemp = width / 320;
	
	return max(1, min(scale, max(htemp, wtemp)));
}

void CalculateHudScale(int width, int height, bool isForcedScale) {
	int hud_scale = GetCVar("hud_scale");
	Log(s:"hud cvar: ", d:hud_scale);
	if(hud_scale < 0 || isForcedScale) {
		HudScale.x = 1.0;
		HudScale.y = 1.0;
		return;
	}
		
	int scale = GetUIScale(hud_scale, width, height);
	scale = max(1.0, 320.0 * scale / height);
		
	HudScale.x = scale;
	HudScale.y = FixedMul(scale, GetCVar("hud_aspectscale") ? 1.2 : 1.0);
}*/

#define HUD_DII_MULT 14
#define HUD_DII_FIELD_MULT 10
#define MAXINVENTORYBLOCKS_HORIZ 5 // from top to bottom, 5 heights
#define MAXINVENTORYBLOCKS_VERT 9 // from left to right, 9 vertical slices
#define MAX_INVENTORY_BOXES (MAXINVENTORYBLOCKS_HORIZ * MAXINVENTORYBLOCKS_VERT)

/*
0 	1	2	3	4	5	6	7	8
9	10	11	12	13	14	15	16	17
18	19	20	21	22	23	24	25	26
27	28	29	30	31	32	33	34	35
36	37	38	39	40	41	42	43	44
*/

#define MAX_CRAFTING_ITEMBOXES 16
#define CRAFTING_IMAGE_COUNT 4
#define MATERIALBOX_OFFSET (MAX_CRAFTING_ITEMBOXES * CRAFTING_IMAGE_COUNT - 7)

#define MAX_CRAFTING_MATERIALBOXES 12

void CleanInventoryInfo(int id_begin = RPGMENUINVENTORYID) {
	DeleteTextRange(id_begin - HUD_DII_MULT * MAX_INVENTORY_BOXES - 20 + ITEMID_SKIP, id_begin - HUD_DII_MULT * MAX_INVENTORY_BOXES);
}

// cleans up stuff in crafting material panel -- minus_bg is for preserving the background!
void CleanMaterialInfo(bool minus_bg) {
	// -2 for the two arrows in the material page
	DeleteTextRange(RPGMENUID - MATERIALBOX_OFFSET - 3 * MAX_CRAFTING_MATERIALBOXES - 2, RPGMENUID - minus_bg);
}

void CleanTradeInfo() {
	DeleteTextRange(RPGMENUINVENTORYID - 12 * MAX_INVENTORY_BOXES - 12, RPGMENUINVENTORYID);
}

void CleanCraftingInfo() {
	DeleteTextRange(RPGMENUID - MATERIALBOX_OFFSET - 3 * MAX_CRAFTING_MATERIALBOXES - 2, RPGMENUID);
}

void ClearMenuDisplay() {
	DeleteText(RPGMENUBACKGROUNDID);
	DeleteText(RPGMENULARRID);
	DeleteText(RPGMENURETARRID);
	DeleteText(RPGMENURARRID);
	DeleteText(RPGMENUHELPID);
	DeleteText(RPGMENUNAMEID);
	DeleteText(RPGMENUHELPCORNERID);
	DeleteText(RPGMENUHELPCORNERIDMAIN);
	DeleteText(RPGMENUPAGEID);
	DeleteText(RPGMENUPAGEID - 1);
	DeleteText(RPGMENUHIGHLIGHTID);
	DeleteTextRange(RPGMENULISTID - 1, RPGMENULISTID);

	// the bars draw outside every sweep below this, so they have to be named to go away
	DeleteTextRange(RPGMENUSCROLLGRIPID, RPGMENUSCROLLTRACKID + DND_SCROLLBAR_IDSTRIDE * (DND_SCROLLBAR_COUNT - 1));
	for(int b = 0; b < DND_SCROLLBAR_COUNT; ++b) {
		scrollbar_T module& bar = GetScrollBar(b);
		bar.listened = false;
		bar.grabbed = false;
		bar.drawn = false;
	}

	DeleteTextRange(RPGMENUCURSORID, RPGMENUINVENTORYID);
	DeleteTextRange(RPGMENUINFOID, RPGMENUWEAPONPANELID);
	DeleteTextRange(MCH_ID_CRAFT_FIRST, MCH_ID_CRAFT_LAST);
	DeleteTextRange(RPGMENUITEMIDEND, RPGMENUITEMSUBID);

	DeleteTextRange(RPGMENUITEMID - 6 - MAXPLAYERS, RPGMENUITEMID);

	// login screen for hardcore
	DeleteText(DND_HARDCORE_SCREENID);
	CleanInventoryInfo();
	CleanInventoryInfo(RPGMENUCLICKEDID);
	CleanMaterialInfo(false);
	ResetCursorDragConfirm();
}

void ResetCursorDragData() {
	PlayerCursorData.itemDragged = -1;
	PlayerCursorData.itemDragInfo.topboxid = -1;
	PlayerCursorData.itemDragInfo.source = -1;
	PlayerCursorData.itemDragInfo.click_box = -1;
}

// Only for closing the menu. Do NOT call this from ResetCursorDragData -- that runs every frame
// nothing is selected, and clearing the server's word there would drop us back to deriving the
// cursor exactly during the window this is meant to cover.
void ResetCursorDragConfirm() {
	PlayerCursorData.itemDragInfo.confirmed.valid = false;
	PlayerCursorData.itemDragInfo.confirmed.image = 0;
	PlayerCursorData.itemDragInfo.confirmed.size_x = 0;
	PlayerCursorData.itemDragInfo.confirmed.size_y = 0;
	PlayerCursorData.itemDragInfo.confirmed.topboxid = -1;
	PlayerCursorData.itemDragInfo.confirmed.source = -1;
	PlayerCursorData.itemDragInfo.confirmed.offset = -1;
}

void ResetCursorHoverProc() {
	PlayerCursorData.itemHovered = -1;
	PlayerCursorData.itemHoveredType = 0;
	PlayerCursorData.itemHoveredSource = 0;
	PlayerCursorData.itemHoveredDim.x = 0;
	PlayerCursorData.itemHoveredDim.y = 0;
	PlayerCursorData.itemHoveredOffset = 0;
	PlayerCursorData.owner_pnum = -1;
	PlayerCursorData.hoverNeedsReset = false;
}

void ResetCursorHoverData() {
	// cleanup anything that is potentially shown by cursor hovering here
	//Log(s:"reset cursor");
	CleanInventoryInfo();
	if(GetItemCompare().state) {
		GetItemCompare().state = 0;
		DeleteTextRange(RPGMENUINVENTORYID - HUD_DII_FIELD_MULT * MAX_INVENTORY_BOXES - 18 + ITEMID_SKIP, RPGMENUINVENTORYID - HUD_DII_FIELD_MULT * MAX_INVENTORY_BOXES);
	}
	ResetCursorHoverProc();
}

void ResetCursorClickProc() {
	PlayerCursorData.itemClicked = -1;
	PlayerCursorData.itemClickedPos.x = -1;
	PlayerCursorData.itemClickedPos.y = -1;
	PlayerCursorData.clickNeedsReset = false;
}

void UpdateCursorHoverData(int itemid, int source, int itemtype, int owner_p, int offset, int dimx = 0, int dimy = 0) {
	if(PlayerCursorData.itemHovered != itemid) {
		CleanInventoryInfo();

		// The crafting views draw an orb or token tooltip ONCE and then set LimitedCraftDraw to stop
		// redrawing it. That assumes the item under the cursor only changes when the cursor moves,
		// which is false: those views resolve a box to the Nth craftable item every frame, so a sort
		// repacks the grid under a stationary cursor and the box comes to mean a different item.
		// Nothing else lifts the suppression, so the previous item's text stayed on screen over the
		// new item's icon. Lifted here, where the change is already being detected.
		TakeInventory("LimitedCraftDraw", 1);
	}
	
	PlayerCursorData.itemHovered = itemid;
	PlayerCursorData.itemHoveredSource = source;
	PlayerCursorData.itemHoveredType = itemtype;
	PlayerCursorData.itemHoveredDim.x = dimx;
	PlayerCursorData.itemHoveredDim.y = dimy;
	PlayerCursorData.itemHoveredOffset = offset;
	PlayerCursorData.owner_pnum = owner_p;
}

#include "DnD_Popup.h"

#define MONSTER_BARID (MONSTER_TRAITID + MAX_MONSTER_TRAITS_SHOWN + 1)

// topleft corner 1:1 bottom right 0:0
// Everything the game puts in front of the player that the HUD must not draw over or through: the
// RPG menu, and the end of level scoreboard. Both are read off the LOCAL player's own inventory, so
// this is clientside only -- which is where every caller of it lives.
//
// Nothing has to restore the HUD afterwards. The draw loop re-tests this every tic, so the bar comes
// back the moment the state clears, including on the next map.
bool IsHudBlocked() {
	return CheckInventory("ShowingMenu") || CheckInventory("DnD_IntermissionState");
}

#define HUDMAX_X 480
#define HUDMAX_Y 320
#define HUDMAX_XF 480.0
#define HUDMAX_YF 320.0

#define HUDTEXTMAX_X 720
#define HUDTEXTMAX_Y 480

#define HUD_ITEMBAK_X 212
#define HUD_ITEMBAK_XF 212.0
#define HUD_ITEMBAK_WIDTH 300//(4 * HUD_ITEMBAK_X / 3 + 16)

// stash hud
#define HUDMAX_X_STASH (HUDMAX_X * 3 / 2)
#define HUDMAX_Y_STASH (HUDMAX_Y * 3 / 2)
#define HUDMAX_XF_STASH (HUDMAX_XF * 3 / 2)
#define HUDMAX_YF_STASH (HUDMAX_YF * 3 / 2)

#define MMASK (-1.0)

#define MOUSE_INPUT_X 1
#define MOUSE_INPUT_Y 2

#define HUDMAX_X_PROMPT (HUDMAX_X * 2)
#define HUDMAX_Y_PROMPT (HUDMAX_Y * 2)

enum {
	DND_MENUINPUT_LCLICK = 1,
	DND_MENUINPUT_RCLICK,
	DND_MENUINPUT_PREVBUTTON,
	DND_MENUINPUT_NEXTBUTTON,
	DND_MENUINPUT_USEBUTTON,

	// Jump held while clicking. These carry the gesture, not its meaning -- a pin on the perk trees,
	// a refund on the stat page -- so the page decides. Deliberately NOT one of the two the click
	// helpers below answer to: they reach the server like any other input and a page that does not
	// want them ignores them, which is what stops a pin from also spending a perk point.
	DND_MENUINPUT_JUMPCLICK,
	DND_MENUINPUT_JUMPRCLICK,

	// a held stack dragged over grid boxes: the boxes ride as a mask, see HandleStackSpread
	DND_MENUINPUT_SPREAD,
	// same kind stacks swept over join the held one, see HandleStackCollect
	DND_MENUINPUT_COLLECT,
	// an exact amount of an inventory stack offered in a trade, see HandleTradeAmount
	DND_MENUINPUT_TRADEAMOUNT
};

// What holding jump does to a click on the current page. The right button is only taken for REFUND:
// on the perk trees it is already the refund itself.
enum {
	DND_JUMPMOD_NONE,
	DND_JUMPMOD_PIN,
	DND_JUMPMOD_REFUND,
	DND_JUMPMOD_PINREFUND	// the spell trees: jump + click pins, jump + right click refunds a rank
};

#define DND_MENU_INPUTDELAYTICS 4

// How long the client waits between sending inputs. The server accepts at most one per
// DND_MENU_INPUTDELAYTICS and silently discards the rest, so pacing our sends to the same interval
// means they arrive spaced the same way and every one is accepted. The extra tic is jitter margin:
// landing exactly on the boundary is a coin flip. Deliberately not ack driven -- DND_ACK is a
// 4 tic pulse, not a counter, so it cannot be told apart from the previous input's ack, and any
// timing rule that tried would break at whichever end of the latency range it was not tuned for.
#define DND_MENU_SENDINTERVAL (DND_MENU_INPUTDELAYTICS + 1)
#define DND_MENUINPUT 0
#define DND_MENUINPUT_DELAY 1
#define DND_MENUINPUT_PAYLOAD 2
#define DND_MENUINPUT_PLAYERCRAFTCLICK 3
#define DND_MENUINPUT_LRPOS 4
int MenuInputData[MAXPLAYERS][5];

typedef struct rect {
	int topleft_x;
	int topleft_y;
	int botright_x;
	int botright_y;
} rect_T;

// marks a payload as coming from a view the server vouches for, packed alongside the source
#define DND_DRAGSYNC_VALID 0x8000

// What the SERVER says we are holding, as opposed to what we worked out ourselves. Item data
// reaches us as a long stream of per-field syncs, so mid-stream our own arrays can still resolve
// the selected box to an item the server has already moved -- drawing from them put an item on the
// cursor that was not really there, and clicking then dropped nothing. Only "DnD Drag Payload Sync"
// writes these, so ResetCursorDragData deliberately leaves them alone: they are the server's state,
// not ours to clear.
typedef struct idragconfirm {
	bool valid;					// server vouches for the current view; 0 means fall back to deriving
	int image;					// image id, and 0 is a REAL one (IIMG_SC_1) -- never test this for "holding"
	int size_x;					// "holding something" is this: 0 only in the empty-hand payload
	int size_y;
	int topboxid;
	int source;
	int offset;					// which of the view's stacked grids the selection lives in
} idragconfirm_T;

typedef struct idragdata {
	int size_x;
	int size_y;
	int topboxid;
	int source;
	int click_box;				// the box that we had clicked initially
	idragconfirm_T confirmed;
} idragdata_T;

typedef struct cursor {
	int posx;
	int posy;
	int owner_pnum;				// player number of the owner of the item being hovered on -- This doesnt necessarily have to be us! It can be another player (trade case)
	
	int itemHovered;			// spot of the item in player's inventory, or weapon's id
	int itemHoveredType;		// is this an orb, etc. or a weapon
	int itemHoveredSource;		// for inventory stuff, player inventory, stash etc.
	int itemHoveredOffset;		// offset for boxid
	vec2 itemHoveredDim;		// dim for draving things
	bool hoverNeedsReset;		// need reset on hover data
	
	int itemDragged;			// this holds the image id, not the item id (We dont need it)
	bool itemDraggedStashSize;	// draw resized to fit stash view
	idragdata_T itemDragInfo;	// x,y used for dimensions of item, z is used for topbox so its not drawn until itemDragged is -1
	
	// just like hover but for items user had clicked previously
	int itemClicked;
	int itemClickedType;		// is this an orb, etc. or a weapon
	int itemClickedSource;		// for inventory stuff, player inventory, stash etc.
	vec2 itemClickedPos;
	bool clickNeedsReset;
} cursor_T;
cursor_T PlayerCursorData;

// Two limits, not one. MAX_MENU_BOXES sizes the STATIC bp[][] layout table in DnD_MenuFuncs.h,
// which is one row per menu page and so pays for any increase ~150 times over. MAX_PANE_BOXES sizes
// the RUNTIME pane, which is a single struct -- a page that builds its boxes with AddBoxToPane*
// rather than loading a bp row is bounded only by this one, and pays 4 ints per extra box.
//
// The perk tree is the reason they had to split: its largest archetype is 35 perks plus navigation,
// and it lays itself out from the perk table rather than from a fixed rect list.
#define MAX_MENU_BOXES 20
#define MAX_PANE_BOXES 128				// the gem page's full grid: the back arrow and 40 spells of a cell and 2 sockets
struct menu_pane_T {
	rect_T MenuRectangles[MAX_PANE_BOXES];
	int cursize;
};

menu_pane_T module& GetPane() {
	static menu_pane_T pane;
	pane.cursize = 0;
	return pane;
}

void ResetPane(menu_pane_T module& p) {
	p.cursize = 0;
}

void AddBoxToPane_Points(menu_pane_T module& p, int tx, int ty, int bx, int by) {
	if(p.cursize < MAX_PANE_BOXES) {
		p.MenuRectangles[p.cursize].topleft_x = tx;
		p.MenuRectangles[p.cursize].topleft_y = ty;
		p.MenuRectangles[p.cursize].botright_x = bx;
		p.MenuRectangles[p.cursize].botright_y = by;
		p.cursize++;
	}
	else
		Log(s:"Menu box limit exceeded.");
}

// since we use top left corner as 1:1, directions are changed
bool point_in_box(rect_T module& box, int mx, int my, int yoffset) {
	return (mx <= box.topleft_x && mx >= box.botright_x && my <= box.topleft_y - yoffset && my >= box.botright_y - yoffset);
}

bool point_in_points(int ux, int uy, int lx, int ly, int mx, int my, int yoffset) {
	return (mx <= ux && mx >= lx && my <= uy - yoffset && my >= ly - yoffset);
}

int GetTriggeredBoxOnPane(menu_pane_T module& p, int mx, int my, int xlim = 348.0, int ylim = 282.0) {
	if(mx >= xlim || my >= ylim)
		return MAINBOX_NONE;
	for(int i = 0; i < p.cursize; ++i) {
		if(point_in_box(p.MenuRectangles[i], mx, my, 0))
			return i + 1;
	}
	return MAINBOX_NONE;
}

bool HasPlayerClicked(int pnum) {
	return MenuInputData[pnum][DND_MENUINPUT] == DND_MENUINPUT_LCLICK || MenuInputData[pnum][DND_MENUINPUT] == DND_MENUINPUT_RCLICK;
}

bool HasLeftClicked(int pnum) {
	return MenuInputData[pnum][DND_MENUINPUT] == DND_MENUINPUT_LCLICK;
}

bool HasRightClicked(int pnum) {
	return MenuInputData[pnum][DND_MENUINPUT] == DND_MENUINPUT_RCLICK;
}

bool HasJumpClicked(int pnum) {
	return MenuInputData[pnum][DND_MENUINPUT] == DND_MENUINPUT_JUMPCLICK;
}

bool HasJumpRightClicked(int pnum) {
	return MenuInputData[pnum][DND_MENUINPUT] == DND_MENUINPUT_JUMPRCLICK;
}

bool HasPressedLeft(int pnum) {
	return MenuInputData[pnum][DND_MENUINPUT] == DND_MENUINPUT_PREVBUTTON;
}

bool HasPressedRight(int pnum) {
	return MenuInputData[pnum][DND_MENUINPUT] == DND_MENUINPUT_NEXTBUTTON;
}

void ClearPlayerInput(int pnum, bool cleanLR) {
	MenuInputData[pnum][DND_MENUINPUT] = 0;
	if(cleanLR)
		MenuInputData[pnum][DND_MENUINPUT_LRPOS] = 0;
}

void ClearMenuLeftovers(int pnum) {
	SetPlayerProperty(0, 0, PROP_TOTALLYFROZEN);
	TakeInventory("P_Frozen", 1);
	TakeInventory("DnD_StatListOpen", 1);
	SetInventory("ShowingMenu", 0);
	SetInventory("MenuOption", 5);
	SetInventory("DnD_PlayerItemIndex", 0);
	SetInventory("DnD_PlayerPrevItemIndex", 0);
	SetInventory("DnD_PopupId", 0);
	SetInventory("DnD_SelectedCharmBox", 0);
	SetInventory("DnD_ItemSelectTemp", 0);
	SetInventory("DnD_SelectedInventoryBox", 0);
	SetInventory("DnD_UsedTwoItemRequirementMaterial", 0);
	SetInventory("DnD_Crafting_MaterialPage", 0);
	SetInventory("DnD_Crafting_ItemPage", 0);
	SetInventory("DnD_Trade_Confirmed", 0);
	SetInventory("DnD_TradeSpaceFit", 0);
	TakeInventory("DnD_InventoryView", 1);
	TakeInventory("DnD_StashView", 1);
	TakeInventory("InTradeView", 1);
	TakeInventory("DnD_ShowPopup", 1);
	TakeInventory("DnD_ShowSellPopup", 1);
	TakeInventory("DnD_SellConfirm", 1);
	SetInventory("DnD_Inventory_Filter", 0);
	ClearPlayerInput(pnum, true);
}

// xmin exists because posx is a FAR EDGE coordinate: 0 is the RIGHT edge of the screen, not the
// left. Clamping it at 0 is what stops the cursor reaching anything drawn past x 480, and a page
// whose art runs wider than the hud space needs to allow exactly that. Every caller that does not
// ask keeps the old wall.
int GetCursorPos(int input, int mt, int hudx = HUDMAX_X, int hudy = HUDMAX_Y, int xmin = 0) {
	int res = 0, speed, ds;
	int dim;
	switch(mt) {
		case MOUSE_INPUT_X:
			dim = getcvar("vid_defwidth");
			res = PlayerCursorData.posx;
			speed = FixedDiv(1.0, FixedMul(GetCVar("m_yaw"), GetCVar("mouse_sensitivity")));
			speed = (speed * 2 * dim) / (dim * 100);
			ds = MenuZoomScale(input * speed);
			res = Clamp_Between(res + ds, xmin, hudx << 16);
		break;
		case MOUSE_INPUT_Y:
			dim = getcvar("vid_defheight");
			res = PlayerCursorData.posy;
			speed = FixedDiv(1.0, FixedMul(GetCVar("m_pitch"), GetCVar("mouse_sensitivity")));
			speed = (speed * 2 * dim) / (dim / 2 * 100);
			if (GetCVar("invertmouse"))
				speed *= -1;
			ds = MenuZoomScale(input * speed);
			res = Clamp_Between(res + ds, 0, hudy << 16);
		break;
	}
	return res;
}

void DrawCursor(int hudx = HUDMAX_XF, int hudy = HUDMAX_YF) {
	static int cursor_anim = 0;
	if(cursor_anim < 8)
		SetFont("DND_CUR5");
	else
		SetFont(StrParam(s:"DND_CUR", d:cursor_anim / 4 - 1));
	cursor_anim = (cursor_anim + 1) % 24;
	
#ifdef WANTCURSORPOS
	printbold(f:PlayerCursorData.posx, s: " ", f:PlayerCursorData.posy/*, s: " hud: ", f:hudx, s: " ", f:hudy*/);
#endif

	HudMessage(s:"A"; HUDMSG_PLAIN, RPGMENUCURSORID, -1, MenuX(hudx - (PlayerCursorData.posx & MMASK) + 0.1), MenuY(hudy - (PlayerCursorData.posy & MMASK) + 0.1), 0.2, 0.0);
}

// Menu zoom: narrower than 16:9 the menu draws smaller and centred. base is the engine's base width, 0 = no zoom.
// ox/oy are the current canvas's offsets (fixed), set by MenuHudSize; layout and hit boxes stay in design space.
typedef struct {
	int base, ox, oy;
} menu_zoom_T;

menu_zoom_T module& GetMenuZoom() {
	static menu_zoom_T z;
	return z;
}

// Picks the zoom for this screen while the menu is open, none otherwise; true when it changed.
bool UpdateMenuZoom(bool open) {
	menu_zoom_T module& z = GetMenuZoom();
	int b = 0;
	if(open) {
		int r = GetEngineScreenRatio(GetScreenWidth(), GetScreenHeight());
		// the engine draws 21:9 virtual canvases as 16:10
		b = GetRatioBaseWidth(r == 6 ? 2 : r);
		if(b >= 1280)
			b = 0;
	}
	if(b == z.base)
		return false;
	z.base = b;
	z.ox = 0;
	z.oy = 0;
	return true;
}

// SetHudSize(w, h, 1) for the menu: grows the canvas by the zoom and centres the design space in it.
void MenuHudSize(int w, int h) {
	menu_zoom_T module& z = GetMenuZoom();
	if(z.base) {
		int cw = w * 1280 / z.base, ch = h * 1280 / z.base;
		z.ox = ((cw - w) / 2) << 16;
		z.oy = ((ch - h) / 2) << 16;
		w = cw;
		h = ch;
	}
	else {
		z.ox = 0;
		z.oy = 0;
	}
	SetHudSize(w, h, 1);
}

// Shifts by whole units, keeping the alignment digit when a negative coordinate crosses zero.
int MenuShift(int v, int o) {
	if(v < 0 && v + o > 0)
		return v + o + 2 * (-v & 0xFFFF);
	return v + o;
}

// A design space distance grown by the zoom, so the cursor crosses the same screen distance as on 16:9.
int MenuZoomScale(int v) {
	if(GetMenuZoom().base)
		return FixedMul(v, (1280 << 16) / GetMenuZoom().base);
	return v;
}

// A computed negative coordinate is floor plus alignment digit (-64 + .4); the engine reads the digit off the magnitude (-64.4).
int MenuNegAlign(int v) {
	if(v < 0)
		return (v & MMASK) - (v & 0xFFFF);
	return v;
}

int MenuX(int x) {
	return MenuShift(MenuNegAlign(x), GetMenuZoom().ox);
}

int MenuY(int y) {
	return MenuShift(MenuNegAlign(y), GetMenuZoom().oy);
}

void MenuClipRect(int x, int y, int w, int h, int wrap = 0) {
	if(w && h) {
		x += GetMenuZoom().ox >> 16;
		y += GetMenuZoom().oy >> 16;
	}
	SetHudClipRect(x, y, w, h, wrap);
}

// A HUDMAX coordinate on the 1440x1080 menu canvas (x times 3, y times 27/8), for a card's 1:1 stack count
int CardNumX(int v) {
	return (((v >> 16) * 3) << 16) + (v & 0xFFFF);
}

int CardNumY(int v) {
	return (((v >> 16) * 27 / 8) << 16) + (v & 0xFFFF);
}

// A command's keys in keycol, the engine's " or " between them in textcol (the colour of the words around it).
str BindKeysText(str cmd, str keycol, str textcol) {
	str keys = StrParam(k:cmd), res = keycol;
	int i, start = 0, len = StrLen(keys);
	for(i = 0; i + 4 <= len; ++i) {
		if(GetChar(keys, i) == ' ' && GetChar(keys, i + 1) == 'o' && GetChar(keys, i + 2) == 'r' && GetChar(keys, i + 3) == ' ') {
			res = StrParam(s:res, s:StrMid(keys, start, i - start), s:textcol, s:" or ", s:keycol);
			start = i + 4;
			i += 3;
		}
	}
	return StrParam(s:res, s:StrMid(keys, start, len - start));
}

// GetHudLeft for menu canvases: a zoomed menu shows the 16:9 width whatever the screen.
int GetMenuHudLeft(int width) {
	if(GetMenuZoom().base)
		return -(FixedDiv(width << 16, 5.9) >> 16);
	return GetHudLeft(width);
}

void ListenMouseInput() {
	int bpress = GetPlayerInput(-1, INPUT_BUTTONS);
	int obpress = GetPlayerInput(-1, INPUT_OLDBUTTONS);
	
	if(!CheckInventory("DnD_ClickTicker")) {
		if(IsButtonPressed(bpress, obpress, BT_ATTACK)) {
			GiveInventory("DnD_ClickTicker", 1);
			SetInventory("MenuInput", DND_MENUINPUT_LCLICK);
		}
		else if(IsButtonPressed(bpress, obpress, BT_ALTATTACK)) {
			GiveInventory("DnD_ClickTicker", 1);
			SetInventory("MenuInput", DND_MENUINPUT_RCLICK);
		}
		else if(IsButtonPressed(bpress ,obpress, BT_USE)) {
			GiveInventory("DnD_ClickTicker", 1);
			SetInventory("MenuInput", DND_MENUINPUT_USEBUTTON);
		}
	}
}

int GetAspectRatio(void) {
	int width = GetScreenWidth();
	int height = GetScreenHeight();
	int nowidescreen = getcvar("vid_nowidescreen");
	int tft = getcvar("vid_tft");
	int aspect = getcvar("vid_aspect");
	switch(aspect) {
		case 1:	return ASPECT_16_9;
		case 2:	return ASPECT_16_10;
		case 3:	return ASPECT_4_3;
		case 4:	return ASPECT_5_4;
	}
	if(nowidescreen) {
		if(!tft)
			return ASPECT_4_3;
		if(fixedmul(height<<16, fixeddiv(5.0, 4.0)) == width<<16)
			return ASPECT_5_4;
		else
			return ASPECT_4_3;
	}
	if(abs((abs(fixedmul(height<<16, fixeddiv(16.0, 9.0)))>>16) - width) < 10) {
		return ASPECT_16_9;
	}
	if(abs((abs(fixedmul(height<<16, fixeddiv(16.0, 10.0)))>>16) - width) < 60) {
		if((width == 320 && height == 200) || (width == 640 && height == 400))
			return ASPECT_4_3;
		return ASPECT_16_10;
	}
	if(fixedmul(height<<16, fixeddiv(5.0, 4.0))>>16 == width && tft) {
		return ASPECT_5_4;
	}
	return ASPECT_4_3;
}

// returns the edge locations of hud left and right
int GetHudRight(int width) {
    if(ScreenResOffsets[SCREEN_ASPECT_RATIO] == ASPECT_16_10)
        return width + (FixedDiv(width << 16, 10.0) >> 16);
    if(ScreenResOffsets[SCREEN_ASPECT_RATIO] == ASPECT_16_9)
        return width + (FixedDiv(width << 16, 5.9) >> 16);
    return width;
}

int GetHudLeft(int width) {
    return width - GetHudRight(width);
}

void SetupScreenOffsets() {
	ScreenResOffsets[SCREEN_ASPECT_RATIO] = GetAspectRatio();
	if (ScreenResOffsets[SCREEN_ASPECT_RATIO] == ASPECT_5_4) {
		ScreenResOffsets[0] = 0.0;
		ScreenResOffsets[1] = 0.0;
		ScreenResOffsets[2] = 0.0;
		ScreenResOffsets[3] = 0.0;
	}
	else if (ScreenResOffsets[SCREEN_ASPECT_RATIO] == ASPECT_4_3) {
		ScreenResOffsets[0] = 0.0;
		ScreenResOffsets[1] = 0.0;
		ScreenResOffsets[2] = 80.0;
		ScreenResOffsets[3] = 120.0;
	}
	else if (ScreenResOffsets[SCREEN_ASPECT_RATIO] == ASPECT_16_9) {
		ScreenResOffsets[0] = 108.0;
		ScreenResOffsets[1] = 110.0;
		ScreenResOffsets[2] = 0.0;
		ScreenResOffsets[3] = 0.0;
	}
	else if (GetAspectRatio() == ASPECT_16_10) {
		ScreenResOffsets[0] = 54.0;
		ScreenResOffsets[1] = 66.0;
		ScreenResOffsets[2] = 30.0;
		ScreenResOffsets[3] = 45.0;
	}
}

// Meant to be used entirely clientside only, for scrolling up and down (used when server doesnt need to know about this)
//
// step_px is how many pixels one scroll position moves this page's content -- the multiplier the
// page already applies to ScrollPos.x when it draws -- and view_px is the height of the clip it
// draws inside. Together they say how much content exists, which is what sizes the thumb. Leave
// them out and the bar still works, it just draws a fixed size thumb that only reports position.
// Bar 0's position lives in ScrollPos.x and not in the bar, because every page that scrolls reads
// ScrollPos.x directly when it draws and writes it directly when it resets. Moving it into the bar
// would have meant rewriting all of them for the sake of one page that wanted a second bar; the
// bars past the first carry their own.
int GetScrollBarPos(int id) {
	if(id)
		return GetScrollBar(id).pos;
	return ScrollPos.x;
}

void SetScrollBarPos(int id, int val) {
	if(id)
		GetScrollBar(id).pos = val;
	else
		ScrollPos.x = val;
}

// take_keys is for pages with more than one bar: only one region can own the up and down keys at a
// time, and only the page knows which -- from where the cursor is, not from where the tracks are.
// A page with one bar leaves it alone and that bar takes the keys, as every page always has.
bool ListenScroll(int condx_min, int condx_max, int step_px = 0, int view_px = 0,
	int id = 0, int track_y = DND_SCROLLBAR_Y, int track_h = DND_SCROLLBAR_H, bool take_keys = true,
	int track_x = DND_SCROLLBAR_X) {
	bool redraw = false;
	int bpress = GetPlayerInput(-1, INPUT_BUTTONS);
	int pos = GetScrollBarPos(id);

	// Every page states how far it scrolls right here and nowhere else, so this is the only place
	// the bar can learn its range from. Recording it costs a handful of stores on a path that
	// already runs every tic, and saves duplicating the per page extents in a second table that
	// would then have to be kept in step with this one by hand.
	scrollbar_T module& bar = GetScrollBar(id);
	bar.range.x = condx_min;
	bar.range.y = condx_max;
	bar.content.x = step_px;
	bar.content.y = view_px;
	bar.track_x = track_x;
	bar.track_y = track_y;
	bar.track_h = track_h;
	bar.listened = true;

	// up is 1, down is 2
	// opposite buttons because view should go up
	// Still reports its range above, so the bar is drawn and remains draggable -- it is only the
	// keyboard that is handed to one region at a time.
	if(!take_keys)
		return false;

	if(IsButtonHeld(bpress, BT_FORWARD)) {
		if(pos < condx_max) {
			SetScrollBarPos(id, pos + 1);
			redraw = true;
		}
		SetInventory("MenuUD", 1);
	}
	if(IsButtonHeld(bpress, BT_BACK)) {
		if(pos > condx_min) {
			SetScrollBarPos(id, pos - 1);
			redraw = true;
		}
		SetInventory("MenuUD", 2);
	}
	return redraw;
}

// A page that never called ListenScroll has no scroll to show, and one whose range collapsed to a
// single position has nothing left to move -- a bar for either would be a control that does
// nothing. The item views draw their own grids over the page, so the bar stands down for those
// too rather than floating on top of a view it does not drive.
bool CanShowScrollBar(scrollbar_T module& bar) {
	return
		bar.listened &&
		bar.range.y > bar.range.x &&
		!CheckInventory("DnD_InventoryView") &&
		!CheckInventory("InTradeView") &&
		!CheckInventory("DnD_StashView");
}

// The thumb takes the same share of the track that the visible window takes of the whole page, so
// its length is a readout of how much is left rather than decoration.
int GetScrollThumbHeight(scrollbar_T module& bar) {
	// a page that did not declare its content gets a fixed thumb -- better an honest constant
	// than a proportion guessed from a range whose pixel scale is unknown
	if(bar.content.x <= 0 || bar.content.y <= 0)
		return DND_SCROLLBAR_THUMBDEFAULT;

	return Clamp_Between(
		bar.track_h * bar.content.y / (bar.content.y + (bar.range.y - bar.range.x) * bar.content.x),
		DND_SCROLLBAR_THUMBMIN,
		DND_SCROLLBAR_THUMBMAX(bar.track_h)
	);
}

// How far the thumb can move. THUMBMAX keeps this away from zero, which the drag divides by.
int GetScrollTravel(scrollbar_T module& bar) {
	return bar.track_h - GetScrollThumbHeight(bar);
}

// Where the thumb's top edge sits, in pixels down from the top of the track.
int GetScrollThumbOffset(scrollbar_T module& bar, int id) {
	// Top of the content is range.y and puts the thumb at the top of the track, so the distance
	// travelled is measured from there. Clamped because the position carries over from the page
	// before for the one tic between a page change and that page's first ListenScroll, and a stale
	// position outside the new range would put the thumb off the end of the track.
	int travel = GetScrollTravel(bar);
	return Clamp_Between(travel * (bar.range.y - GetScrollBarPos(id)) / (bar.range.y - bar.range.x), 0, travel);
}

// Against the bar's own track. Two bars share the column, so only their y tells them apart.
bool IsCursorOnScrollTrack(scrollbar_T module& bar) {
	// Off bar.track_x, not the global: a page that moved its bar has to be grabbable where the bar
	// IS. Cursor x is a far edge coordinate, hence HUDMAX_X minus the column.
	return point_in_points(
		(HUDMAX_X - bar.track_x + DND_SCROLLBAR_GRABPAD) << 16,
		DND_SCROLLBAR_CURSOR_YMAX(bar.track_y),
		(HUDMAX_X - bar.track_x - DND_SCROLLBAR_W - DND_SCROLLBAR_GRABPAD) << 16,
		DND_SCROLLBAR_CURSOR_YMIN(bar.track_y, bar.track_h),
		PlayerCursorData.posx, PlayerCursorData.posy, 0
	);
}

bool IsAnyScrollBarGrabbed() {
	for(int i = 0; i < DND_SCROLLBAR_COUNT; ++i)
		if(GetScrollBar(i).grabbed)
			return true;
	return MchSbarGrabbed();
}

// Dragging the bar with the mouse. Returns whether anything the eye can see changed, so the caller
// folds it into its redraw the same way it folds in ListenScroll.
//
// This also owns bar.grabbed, which the menu loop reads to keep its own click handling out of the
// way for the duration -- without that, every drag would additionally count as clicking on
// whatever box the cursor happened to pass over on the way down.
bool HandleScrollBarDrag() {
	bool any = false;
	for(int i = 0; i < DND_SCROLLBAR_COUNT; ++i)
		any |= HandleScrollBarDragOne(i);
	return any;
}

bool HandleScrollBarDragOne(int id) {
	scrollbar_T module& bar = GetScrollBar(id);
	int bpress = GetPlayerInput(-1, INPUT_BUTTONS);
	bool shown = CanShowScrollBar(bar);
	bool lit = shown && (bar.grabbed || IsCursorOnScrollTrack(bar));

	// Whether the bar is there at all and whether it is lit are the only two things it draws
	// differently, so a change in either is exactly when a redraw is owed. It matters that this
	// asks rather than assumes: pages come and go on box changes that do not always request a
	// redraw -- the weapon pages only scroll while a weapon with a long description is hovered --
	// and a bar left drawn over a page that stopped scrolling would sit there responding to
	// nothing.
	bool redraw = shown != bar.drawn || lit != bar.lit;
	bar.drawn = shown;
	bar.lit = lit;

	if(!shown || CheckInventory("DnD_SellConfirm") || !IsButtonHeld(bpress, BT_ATTACK)) {
		bar.grabbed = false;
		return redraw;
	}

	if(!bar.grabbed) {
		// Only a press that lands on the bar starts a drag. Testing the press rather than the
		// hold matters: a button already down from a click elsewhere must not latch onto the bar
		// the moment the cursor wanders across it mid-click. lit stands in for the hit test here
		// because nothing is grabbed yet, so it can only have come from the cursor being over it.
		if(!IsButtonPressed(bpress, GetPlayerInput(-1, INPUT_OLDBUTTONS), BT_ATTACK) || !lit)
			return redraw;

		bar.grabbed = true;
		bar.grab_y = PlayerCursorData.posy;
		bar.grab_pos = GetScrollBarPos(id);
		LocalAmbientSound("RPG/MenuMove", 127);
		return true;
	}

	// The cursor's y runs upward against the screen's, so this subtraction comes out positive
	// when the mouse is dragged down -- which is the direction the view has to travel toward
	// range.x. Measured from the grab point rather than from the last frame so the thumb tracks
	// the cursor exactly instead of drifting away from it as rounding accumulates.
	int npos = Clamp_Between(
		bar.grab_pos - (((bar.grab_y - PlayerCursorData.posy) >> 16) * (bar.range.y - bar.range.x)) / GetScrollTravel(bar),
		bar.range.x,
		bar.range.y
	);

	if(npos == GetScrollBarPos(id))
		return redraw;

	SetScrollBarPos(id, npos);
	return true;
}

// Expects the HUDMAX_X x HUDMAX_Y hud size the menu draws its text in.
void DrawScrollBar() {
	for(int i = 0; i < DND_SCROLLBAR_COUNT; ++i)
		DrawScrollBarOne(i);
}

// Split out from DrawScrollBarOne so a page can render the SAME bar into its own id block and
// its own column. The spell tree needs that: its backdrop sits in front of the shared bar's
// ids, so a copy at low ids is the only way its pocket can show one at all.
void DrawScrollBarBody(int id, int bx, int gripid, int capid, int thumbid, int trackid) {
	scrollbar_T module& bar = GetScrollBar(id);

	if(!CanShowScrollBar(bar)) {
		DeleteTextRange(gripid, trackid);
		return;
	}

	// Clipped to the bar's own track, because the art is one fixed height and a bar shorter than it
	// would otherwise run past its own end.
	SetFont("SCRLTRAK");
	MenuClipRect(bx, bar.track_y, DND_SCROLLBAR_W, bar.track_h, DND_SCROLLBAR_W);
	HudMessage(s:"A"; HUDMSG_PLAIN, trackid, -1, MenuX((bx << 16) + 0.1), MenuY((bar.track_y << 16) + 0.1), 0.0, 0.0);

	int th = GetScrollThumbHeight(bar);
	int ty = bar.track_y + GetScrollThumbOffset(bar, id);
	// dimmed until it is worth reaching for, so a page you are only reading does not have a bright
	// orange bar competing with the text. Reads the state the redraw decision was made from rather
	// than recomputing the hit test, so the two cannot disagree.
	int alpha = bar.lit ? 1.0 : 0.7;

	// The handle is three passes over one graphic rather than one pass, because its height comes
	// from clipping and a clipped strip can only keep detail at the end it is anchored by. Each
	// pass clips to the band it wants and offsets the art so that band lands there: the body from
	// its top edge, the shadow onto the last row, the notches onto the middle. They overlap on the
	// body, which is uniform, so the passes agree wherever they meet.
	SetFont("SCRLTHMB");

	MenuClipRect(bx, ty, DND_SCROLLBAR_W, th, DND_SCROLLBAR_W);
	HudMessage(
		s:"A"; HUDMSG_PLAIN | HUDMSG_ALPHA, thumbid, -1,
		MenuX((bx << 16) + 0.1), MenuY(((ty - DND_SCROLLBAR_THUMBBODY) << 16) + 0.1), 0.0, alpha
	);

	MenuClipRect(bx, ty + th - 1, DND_SCROLLBAR_W, 1, DND_SCROLLBAR_W);
	HudMessage(
		s:"A"; HUDMSG_PLAIN | HUDMSG_ALPHA, capid, -1,
		MenuX((bx << 16) + 0.1), MenuY(((ty + th - 1 - DND_SCROLLBAR_THUMBCAP) << 16) + 0.1), 0.0, alpha
	);

	if(th >= DND_SCROLLBAR_THUMBGRIPMIN) {
		int gy = ty + (th - DND_SCROLLBAR_THUMBGRIPH) / 2;
		MenuClipRect(bx, gy, DND_SCROLLBAR_W, DND_SCROLLBAR_THUMBGRIPH, DND_SCROLLBAR_W);
		HudMessage(
			s:"A"; HUDMSG_PLAIN | HUDMSG_ALPHA, gripid, -1,
			MenuX((bx << 16) + 0.1), MenuY(((gy - DND_SCROLLBAR_THUMBGRIP) << 16) + 0.1), 0.0, alpha
		);
	}
	else
		DeleteText(gripid);

	MenuClipRect(0, 0, 0, 0, 0);
}

// The shared bar, in its own column and id block.
void DrawScrollBarOne(int id) {
	DrawScrollBarBody(id, GetScrollBar(id).track_x,
		RPGMENUSCROLLGRIPID + DND_SCROLLBAR_IDSTRIDE * id,
		RPGMENUSCROLLCAPID + DND_SCROLLBAR_IDSTRIDE * id,
		RPGMENUSCROLLTHUMBID + DND_SCROLLBAR_IDSTRIDE * id,
		RPGMENUSCROLLTRACKID + DND_SCROLLBAR_IDSTRIDE * id);
}

// we need this because the player name returned from acs functions currently includes color codes which may affect text length for trims
// holds amounts of newlines << 16
int GetRawLength(str name) {
	int len = Strlen(name);
	int real_len = 0;
	int color_count = 0;
	bool in_ccode = false;
	bool in_bracketed_color = false;
	
	for(int i = 0; i < len; ++i) {
		int c = GetChar(name, i);
		
		// 28 is FS (File Seperator)
		if(c == 28)
			in_ccode = true;
		else if(in_ccode) {
			++color_count;
			if(c == '[')
				in_bracketed_color = true;
			else if((!in_bracketed_color && color_count == 1) || (in_bracketed_color && c == ']')) {
				// enter here if we counted the color character in zandro (\c + u into \cu example) or in newtextcolors bracket style (\c[M3] for example)
				in_ccode = false;
				in_bracketed_color = false;
				color_count = 0;
			}
		}
		else if(c != 10)
			++real_len;
		else
			real_len += 1 << 16;
	}
	return real_len;
}

// this applies only to NSMOLFONT right now! If more fonts are needed, add their char widths here
// Widths are the DNSMR### patch widths out of Font.wad -- that is exactly what the engine uses.
// The font only has 33-95, so lowercase folds to uppercase and shares its width.
int GetCharWidth(int c) {
	switch(c) {
		// no DNSMR032 exists, so the engine derives space as (width('N') + 1) / 2
		case ' ':
		return 5;

		case '.':
		case ',':
		case ':':
		case ';':
		case '!':
		case '\'':
		return 4;

		case '[':
		case ']':
		case '(':
		case ')':
		case '1':
		case 'i':
		case 'I':
		return 6;

		case '^':
		case '#':
		return 10;

		case '-':
		case '<':
		case '=':
		case '>':
		case '+':
		case '"':
		case '_':
		return 7;

		case '?':
		case 'T':
		case 't':
		case 'y':
		case 'Y':
		return 8;
	}

	// most characters have width 9 for the NSMOLFONT
	return 9;
}

// GENERATED card widths: the item card fonts (dnd_cardfont) and their advance widths, which the line count wraps by
#define DND_CARDFONTS 5
str GetCardFontName(int f) {
	switch(f) {
		case 1:
		return "MENUCRDJ";
		case 2:
		return "MENUCRDB";
		case 3:
		return "MENUCRDT";
		case 4:
		return "MENUCRDE";
	}
	return "MENUCARD";
}

int CardCharWidth(int c) {
	switch(GetCardPrefs()[DND_CARDPREF_FONT]) {
		case 1:
		switch(c) {
			case '`':
			return 4;
			case '!':
			case '\'':
			case ',':
			case '.':
			case ':':
			case ';':
			case 'I':
			case 'i':
			case 'l':
			return 6;
			case ' ':
			case 'j':
			return 7;
			case '(':
			case ')':
			case '1':
			return 8;
			case '[':
			case ']':
			return 9;
			case '"':
			case 'f':
			case '|':
			return 10;
			case '*':
			case '/':
			case 'F':
			case 'L':
			case '\\':
			case 'k':
			case 'r':
			case 't':
			return 11;
			case '-':
			case '0':
			case '4':
			case '5':
			case '7':
			case '?':
			case 'E':
			case 'J':
			case 'K':
			case 'T':
			case 'z':
			case '{':
			case '}':
			return 12;
			case '+':
			case 'N':
			case 'S':
			case 'Y':
			case '^':
			return 14;
			case '$':
			case '~':
			return 16;
			case '#':
			case '%':
			case '&':
			case 'M':
			case 'W':
			case 'm':
			case 'w':
			return 19;
			case '@':
			return 20;
		}
		return 13;
		case 2:
		switch(c) {
			case '\'':
			return 3;
			case '|':
			return 4;
			case ' ':
			case '`':
			return 5;
			case ',':
			case 'I':
			case 'i':
			case 'l':
			return 6;
			case '"':
			case ')':
			case '.':
			case ';':
			return 7;
			case '!':
			case '(':
			case '1':
			case ':':
			case 'j':
			return 8;
			case '[':
			case ']':
			case 'f':
			case 'r':
			case 't':
			return 9;
			case '*':
			case '-':
			case '/':
			case '\\':
			return 10;
			case '^':
			case 'y':
			case 'z':
			return 11;
			case '+':
			case '7':
			case '<':
			case '=':
			case '>':
			case '?':
			case '_':
			case 'a':
			case 'k':
			case 's':
			case 'v':
			case 'x':
			case '~':
			return 12;
			case '$':
			case '0':
			case '4':
			case 'E':
			case 'F':
			case 'J':
			case 'L':
			case 'P':
			case 'Q':
			case 'S':
			case 'T':
			case 'V':
			case 'Y':
			case '{':
			case '}':
			return 14;
			case 'A':
			case 'B':
			case 'C':
			case 'D':
			case 'G':
			case 'H':
			case 'K':
			case 'O':
			case 'R':
			case 'U':
			case 'X':
			return 15;
			case '#':
			case '&':
			case 'N':
			return 16;
			case 'M':
			return 17;
			case 'w':
			return 18;
			case '%':
			case '@':
			case 'm':
			return 20;
			case 'W':
			return 21;
		}
		return 13;
		case 3:
		switch(c) {
			case ' ':
			case '\'':
			case ',':
			case '.':
			case ':':
			case 'i':
			return 6;
			case '!':
			case '(':
			case ')':
			case ';':
			case 'I':
			case '`':
			case 'j':
			case 'l':
			case '|':
			return 7;
			case 'J':
			return 8;
			case '[':
			case ']':
			return 9;
			case 'f':
			case 'r':
			case 't':
			return 10;
			case '"':
			case '*':
			case '-':
			case '/':
			case '?':
			case 'c':
			case 'z':
			return 11;
			case 'L':
			case '\\':
			case 's':
			case 'v':
			case 'x':
			case 'y':
			return 12;
			case '$':
			case '+':
			case 'F':
			case 'Z':
			case 'a':
			case 'd':
			case 'e':
			case 'g':
			case 'k':
			case 'o':
			case 'q':
			return 13;
			case '#':
			case '%':
			case '<':
			case '=':
			case 'A':
			case 'B':
			case 'G':
			case 'K':
			case 'P':
			case 'R':
			case 'T':
			case 'V':
			case '_':
			return 15;
			case 'D':
			case 'O':
			case 'Q':
			return 16;
			case 'H':
			case 'N':
			case 'U':
			return 17;
			case '&':
			return 18;
			case 'w':
			return 19;
			case 'M':
			case 'm':
			return 21;
			case 'W':
			return 23;
			case '@':
			return 25;
		}
		return 14;
		case 4:
		switch(c) {
			case ' ':
			case '\'':
			case '.':
			return 5;
			case ',':
			case ':':
			case ';':
			case 'I':
			case 'i':
			case 'j':
			case '|':
			return 6;
			case '!':
			case '[':
			case ']':
			case '`':
			case 'l':
			return 7;
			case '(':
			case ')':
			case 'J':
			return 8;
			case '"':
			case 'f':
			case 't':
			return 9;
			case '1':
			case '^':
			case '_':
			case 'r':
			return 10;
			case '*':
			case '-':
			case 'c':
			return 11;
			case '+':
			case '/':
			case '7':
			case '<':
			case '?':
			case 'L':
			case '\\':
			case 'e':
			case 'k':
			case 's':
			case 'v':
			case 'x':
			case 'y':
			case 'z':
			case '~':
			return 12;
			case '$':
			case '2':
			case '3':
			case '5':
			case '6':
			case '9':
			case '>':
			case 'C':
			case 'E':
			case 'F':
			case 'S':
			case 'Z':
			case 'a':
			case 'd':
			case 'g':
			case 'o':
			case 'q':
			return 13;
			case '8':
			case 'D':
			case 'H':
			case 'O':
			case 'Q':
			case 'R':
			return 15;
			case '#':
			case 'N':
			case 'U':
			return 16;
			case '&':
			case '@':
			return 17;
			case 'w':
			return 19;
			case 'M':
			case 'm':
			return 20;
			case '%':
			return 21;
			case 'W':
			return 22;
		}
		return 14;
	}
	switch(c) {
		case ':':
		case ';':
		return 4;
		case '\'':
		case ',':
		case '.':
		case 'i':
		return 5;
		case ' ':
		case '!':
		case 'I':
		case '`':
		case 'l':
		case '|':
		return 6;
		case 'j':
		return 7;
		case '"':
		case '(':
		case ')':
		case '*':
		case '1':
		case '[':
		case ']':
		return 8;
		case '-':
		return 9;
		case '_':
		case 'f':
		case 'r':
		case 't':
		return 10;
		case '/':
		case '\\':
		case 'v':
		case 'z':
		return 11;
		case '+':
		case '7':
		case '=':
		case '?':
		case 'c':
		case 'e':
		case 's':
		case 'x':
		return 12;
		case '$':
		case '2':
		case '3':
		case '5':
		case '6':
		case '>':
		case 'F':
		case 'L':
		case 'Z':
		case 'a':
		case 'd':
		case 'g':
		case 'k':
		case 'o':
		case 'q':
		case 'u':
		case 'y':
		case '~':
		return 13;
		case '&':
		case 'B':
		case 'K':
		case 'P':
		case 'V':
		case '^':
		return 15;
		case '#':
		case 'D':
		case 'H':
		case 'N':
		case 'O':
		case 'Q':
		case 'R':
		case 'U':
		case 'w':
		return 16;
		case '%':
		case '@':
		case 'M':
		return 19;
		case 'W':
		case 'm':
		return 20;
	}
	return 14;
}
// GENERATED END

// The item card font and style this machine draws with (dnd_cardfont, dnd_cardstyle), cached: the line count reads
// the font once per character
int[] module& GetCardPrefs() {
	static int f[2];
	return f;
}

void RefreshCardPrefs() {
	GetCardPrefs()[DND_CARDPREF_FONT] = Clamp_Between(GetCVar("dnd_cardfont"), 0, DND_CARDFONTS - 1);
	GetCardPrefs()[DND_CARDPREF_STYLE] = Clamp_Between(GetCVar("dnd_cardstyle"), 0, DND_CARDSTYLES - 1);
}

// The menu theme this machine draws with (dnd_menutheme): [0] the current one, [1] the one the menu last drew
int[] module& GetMenuThemeState() {
	static int t[2];
	return t;
}

// Reads dnd_menutheme; true when it differs from what the menu last drew, so the caller redraws everything.
bool RefreshMenuTheme() {
	int[] module& t = GetMenuThemeState();
	t[0] = Clamp_Between(GetCVar("dnd_menutheme"), 0, DND_MENUTHEMES - 1);
	if(t[0] == t[1])
		return false;
	t[1] = t[0];
	return true;
}

// The theme as a screen opens: read it and count it as drawn, so only a change made while open redraws.
void SyncMenuTheme() {
	int[] module& t = GetMenuThemeState();
	t[0] = Clamp_Between(GetCVar("dnd_menutheme"), 0, DND_MENUTHEMES - 1);
	t[1] = t[0];
}

// a theme's art prefix in place of the Steel art's MC: 1 Terminal
str GetMenuThemePrefix(int t) {
	switch(t) {
		case 1:
		return "MT";
		case 2:
		return "MH";
		case 3:
		return "MK";
		case 4:
		return "MV";
		case 5:
		return "MQ";
	}
	return "MC";
}

// Menu art in the current theme: MC... becomes the theme's own copy; card art (MCIT) and everything else as given.
str ThemeArt(str pic) {
	int t = GetMenuThemeState()[0];
	if(!t || GetChar(pic, 0) != 'M' || GetChar(pic, 1) != 'C' || (GetChar(pic, 2) == 'I' && GetChar(pic, 3) == 'T'))
		return pic;
	return StrParam(s:GetMenuThemePrefix(t), s:StrRight(pic, StrLen(pic) - 2));
}

// A menu font role (MENUHEAD, MENUTAB, MENUSUB, MENUBODY, MENUBDYS, MENUNUM) in the current theme: THM<theme><role>.
// Card fonts and anything else as given.
str ThemeFont(str font) {
	int t = GetMenuThemeState()[0];
	if(!t || StrLen(font) < 7 || StrLeft(font, 4) != "MENU" || GetChar(font, 4) == 'C')
		return font;
	return StrParam(s:"THM", d:t, s:StrRight(font, StrLen(font) - 4));
}

// The HUD theme this machine draws (dnd_hudtheme, or for Match the menu theme): 0 Steel, 1-5 as the menu themes.
int HudThemeInUse() {
	int t = GetCVar("dnd_hudtheme");
	if(t < 0 || t >= DND_MENUTHEMES)
		t = GetCVar("dnd_menutheme");
	return Clamp_Between(t, 0, DND_MENUTHEMES - 1);
}

// A spell HUD image in the HUD theme: a theme's copy is H, the theme's letter, then the name past its first two.
str HudArt(str pic) {
	int t = HudThemeInUse();
	if(!t)
		return pic;
	return StrParam(s:"H", s:StrMid("THKVQ", t - 1, 1), s:StrRight(pic, StrLen(pic) - 2));
}

// a card style's art suffix: none for style 0, then 1-9, A
// the card style drawn: the picked one, or for "Match menu theme" the current theme's
int CardStyleInUse() {
	int s = GetCardPrefs()[DND_CARDPREF_STYLE];
	if(s != DND_CARDSTYLE_MATCH)
		return s;
	int t = Clamp_Between(GetCVar("dnd_menutheme"), 0, DND_MENUTHEMES - 1);
	return t ? DND_CARDSTYLE_THEME0 + t : 0;
}

str GetCardStyleSuffix(int s) {
	if(!s)
		return "";
	if(s < 10)
		return StrParam(d:s);
	return StrParam(c:'A' + s - 10);
}

// this is the refined version of the above function where it counts how many new lines we'd need given a big string that can potentially have many line breaks
// card: measured in MENUCARD's widths (maxWidth in its doubled space) rather than NSMOLFNT's
int CountNewLinesInText(str text, int maxWidth, bool card = false) {
    int len = StrLen(text);
    int i;

    int lineCount = 1;
    int currentWidth = 0;

    int wordWidth = 0;
    int spaceWidth = card ? CardCharWidth(' ') : GetCharWidth(' ');

	int color_count = 0;
	bool in_ccode = false;
	bool in_bracketed_color = false;

    for(i = 0; i < len; i++) {
        int c = GetChar(text, i);

		if(c == 28) {
			in_ccode = true;
			continue;
		}
		else if(in_ccode) {
			++color_count;
			if(c == '[') {
				in_bracketed_color = true;
			}
			else if((!in_bracketed_color && color_count == 1) || (in_bracketed_color && c == ']')) {
				// enter here if we counted the color character in zandro (\c + u into \cu example) or in newtextcolors bracket style (\c[M3] for example)
				in_ccode = false;
				in_bracketed_color = false;
				color_count = 0;
			}
			continue;
		}

        // hard line break
        if(c == '\n') {
            // Commit the pending word first, and count the SPACE in front of it exactly as the
            // space branch below does. A word only ever ends up pending because a space started it,
            // so dropping that width let a line up to spaceWidth over the limit count as fitting --
            // one line short, every time, for the last word before a newline. On the item panel that
            // is one implicit line per row, so the separator was drawn on top of the text it follows.
            if (wordWidth > 0) {
                if (!currentWidth)
                    currentWidth = wordWidth;
                else if (currentWidth + spaceWidth + wordWidth > maxWidth) {
                    lineCount++;
                    currentWidth = wordWidth;
                }
                else
                    currentWidth += spaceWidth + wordWidth;

                wordWidth = 0;
            }

            // explicit newline
            lineCount++;
            currentWidth = 0;
            continue;
        }

        // space = commit word
        if(c == ' ') {
            if(wordWidth > 0) {
                // word fits?
                if(!currentWidth)
                    currentWidth = wordWidth;
                else if(currentWidth + spaceWidth + wordWidth > maxWidth) {
                    // Move whole word to next line
                    lineCount++;
                    currentWidth = wordWidth;
                }
                else
                    currentWidth += spaceWidth + wordWidth;

                wordWidth = 0;
            }

            continue;
        }

        // Accumulate word width
        wordWidth += card ? CardCharWidth(c) : GetCharWidth(c);
    }

    // Final word at end of string
    if(wordWidth > 0 && currentWidth && currentWidth + spaceWidth + wordWidth > maxWidth)
        lineCount++;

    return lineCount;
}

// assumes 999, 999, 999 is total max amount to be shown
str GetIntegerCommaView(int x) {
	if(x > MILLION_MINUS_ONE) {
		return StrParam(d:x / 1000000, s:", ", d:(x / 100000) % 10, d:(x / 10000) % 10, d:(x / 1000) % 10, s:", ", d:(x / 100) % 10, d:(x / 10) % 10, d:x % 10);
	}
	else if(x > THOUSAND_MINUS_ONE)
		return StrParam(d:x / 1000, s:", ", d:(x / 100) % 10, d:(x / 10) % 10, d:x % 10);
	return StrParam(d:x);
}

void HandleCurseOverlays(int mon_tid) {
	if(CheckActorInventory(mon_tid, "OccultWeaknessStack")) {
		SetFont("HPZRAV");
		HudMessage(
			s:"a"; HUDMSG_FADEOUT | HUDMSG_ALPHA | HUDMSG_ADDBLEND, MONSTER_BARFILL_OVERLAY1, CR_GREEN, 265.1, 28.0, 
			MONSTERINFO_HOLDTIME, MONSTERINFO_HOLDTIME, 
			0.375 + FixedMul(0.375, sin(1.0 * (Timer() % TICRATE) / TICRATE))
		);
	}

	if(CheckActorInventory(mon_tid, "VaajWeakness")) {
		SetFont("HPBARFX2");
		HudMessage(
			s:"a"; HUDMSG_FADEOUT | HUDMSG_ALPHA | HUDMSG_ADDBLEND, MONSTER_BARFILL_OVERLAY2, CR_GREEN, 265.1, 28.0, 
			MONSTERINFO_HOLDTIME, MONSTERINFO_HOLDTIME, 
			0.45 + FixedMul(0.45, sin(0.5 + 1.0 * (Timer() % TICRATE) / TICRATE))
		);
	}
}

void DrawInventoryInfo(int pnum) {
	int mx, my, pass, over, stack = 0, cand = 0, eq_x = 0, cmp_y = 0;
	bool held = false;
	item_compare_T module& c = GetItemCompare();

	int itype = GetItemSyncValue(pnum, DND_SYNC_ITEMTYPE, PlayerCursorData.itemHovered, -1, PlayerCursorData.itemHoveredSource);
	int isubt = -1;
	
	if(itype != DND_ITEM_NULL) {
		DeleteTextRange(RPGMENUINVENTORYID - HUD_DII_MULT * MAX_INVENTORY_BOXES - 18 + ITEMID_SKIP, RPGMENUINVENTORYID - HUD_DII_MULT * MAX_INVENTORY_BOXES);

		isubt = GetItemSyncValue(pnum, DND_SYNC_ITEMSUBTYPE, PlayerCursorData.itemHovered, -1, PlayerCursorData.itemHoveredSource);

		// an item that fits a filled slot compares while the walk key is held; forward / back pick among several
		if(PlayerCursorData.itemHoveredSource != DND_SYNC_ITEMSOURCE_ITEMSUSED && !IsStackedItem(itype))
			cand = CollectCompareSlots(pnum, itype, isubt);
		int bpress = GetPlayerInput(-1, INPUT_BUTTONS), bold = GetPlayerInput(-1, INPUT_OLDBUTTONS);
		held = cand && IsButtonHeld(bpress, BT_SPEED);
		if(held && cand > 1) {
			if(IsButtonPressed(bpress, bold, BT_FORWARD))
				c.pick += cand - 1;
			else if(IsButtonPressed(bpress, bold, BT_BACK))
				++c.pick;
		}
		c.pick = cand ? c.pick % cand : 0;
		over = 1 + held + 2 * cand + 32 * c.pick + 512 * (cand ? c.slots[c.pick] + 1 : 0);
		if(over != c.state) {
			c.state = over;
			GetItemVSyncData(DND_SYNCINDEX_ITEM).isDirty = true;
			if(!held)
				DeleteTextRange(RPGMENUINVENTORYID - HUD_DII_FIELD_MULT * MAX_INVENTORY_BOXES - 18 + ITEMID_SKIP, RPGMENUINVENTORYID - HUD_DII_FIELD_MULT * MAX_INVENTORY_BOXES);
		}

		mx = HUDMAX_XF - (PlayerCursorData.posx & MMASK) + 16.1;
		my = HUDMAX_YF - (PlayerCursorData.posy & MMASK) + 16.1;

		// to force them to appear in window
		if(PlayerCursorData.itemHoveredDim.x == HUDMAX_X) {
			if(mx > INVENTORYINFO_NORMALVIEW_WRAPX)
				mx = INVENTORYINFO_NORMALVIEW_WRAPX + 0.1;
			if(my > INVENTORYINFO_NORMALVIEW_WRAPY)
				my = INVENTORYINFO_NORMALVIEW_WRAPY + 0.1;
		}
		else {
			// tradeview
			if(mx > INVENTORYINFO_TRADEVIEW_WRAPX)
				mx = INVENTORYINFO_TRADEVIEW_WRAPX + 0.1;
			if(my > INVENTORYINFO_TRADEVIEW_WRAPY)
				my = INVENTORYINFO_TRADEVIEW_WRAPY + 0.1;
		}
		
		int bg_x = mx;
		int bg_y = my;

		// the equipped card goes beside the hovered one, away from the cursor: on its right, else both left of the cursor
		if(held) {
			int edge = GetMenuHudLeft(HUDMAX_X), hx = bg_x >> 16;
			if(hx + 2 * HUD_ITEMBAK_X + 4 <= HUDMAX_X - edge)
				eq_x = ((hx + HUD_ITEMBAK_X + 4) << 16) + 0.1;
			else {
				hx = Max(((HUDMAX_XF - (PlayerCursorData.posx & MMASK)) >> 16) - 16 - HUD_ITEMBAK_X, edge + HUD_ITEMBAK_X + 4);
				bg_x = (hx << 16) + 0.1;
				eq_x = ((hx - HUD_ITEMBAK_X - 4) << 16) + 0.1;
			}
			if(bg_y < 14.0)
				bg_y = 14.1;
		}
		cmp_y = bg_y;
		c.against = held ? c.slots[c.pick] + 1 : 0;
		c.hint = cand && !held;

		MenuHudSize(HUDMAX_X, HUDMAX_Y);
		int attr_count = GetItemSyncValue(pnum, DND_SYNC_ITEMSATTRIBCOUNT, PlayerCursorData.itemHovered, -1, PlayerCursorData.itemHoveredSource);

		// A tall panel hovered low would run off the screen: the first pass measures it, and a second, lifted by
		// the overflow, overwrites it on the same ids before anything is shown.
		for(pass = 0; pass < 2; ++pass) {
			MenuHudSize(HUDMAX_X * 3 / 2, HUDMAX_Y * 3 / 2);

			int prev_x = 3 * bg_x / 2;
			int prev_y = 3 * bg_y / 2;

			mx = GetIntegerBits(3 * (bg_x + HUD_ITEMBAK_XF / 2) / 2) + 0.4;
			my = GetIntegerBits(3 * bg_y / 2 + ITEMINFO_TEXTTOP) + 0.1;

			MenuClipRect(ITEMINFO_CLIPX + (prev_x >> 16), 15 + (prev_y >> 16), HUD_ITEMBAK_WIDTH, ITEMINFO_CLIPHEIGHT, HUD_ITEMBAK_WIDTH);
			over = DrawInventoryText(
				PlayerCursorData.itemHovered,
				PlayerCursorData.itemHoveredSource,
				pnum, mx, my, itype, isubt, RPGMENUINVENTORYID, HUD_DII_MULT,
				HUDMAX_X, HUDMAX_Y,
				bg_x, bg_y,
				attr_count
			);
			MenuClipRect(0, 0, 0, 0, 0);

			over = (bg_y >> 16) + ItemInfoPanelHeight(over) - HUDMAX_Y;
			if(over <= 0)
				break;
			bg_y -= over << 16;
		}
		c.against = 0;
		c.hint = false;
		if(held)
			DrawCompareCard(pnum, c.slots[c.pick], eq_x, cmp_y, c.pick, cand);

		MenuHudSize(HUDMAX_X, HUDMAX_Y);
		stack = GetItemSyncValue(pnum, DND_SYNC_ITEMSTACK, PlayerCursorData.itemHovered, -1, PlayerCursorData.itemHoveredSource);
		if(stack) {
			// in HUDMAX space, drawn 1:1 on the menu canvas
			int sx = GetIntegerBits(bg_x + HUD_ITEMBAK_XF - 9.0) + 0.2, sy = bg_y + 15.0;
			MenuHudSize(HUDMAX_X * 3, HUDMAX_Y * 27 / 8);
			SetFont("MENUNUM");
			HudMessage(d:stack; HUDMSG_PLAIN, RPGMENUINVENTORYID - HUD_DII_MULT * MAX_INVENTORY_BOXES - 5 - ITEMINFOBG_MAXMIDS, CR_GREEN,
				MenuX(CardNumX(sx)), MenuY(CardNumY(sy)), 0);
		}
		MenuHudSize(PlayerCursorData.itemHoveredDim.x, PlayerCursorData.itemHoveredDim.y);
	}

	// if we have some sort of orb hovered, highlight attributes in case they can be related
	if(CheckInventory("DnD_SelectedCharmBox") && !held) {
		DrawInventoryInfo_Field(pnum, CheckInventory("DnD_SelectedCharmBox") - 1, DND_SYNC_ITEMSOURCE_ITEMSUSED, 0, true);
	}
}

#define MONBAR_FILL_BIT(id) (1 << ((id) - MONSTER_BARFILLID))
#define MONBAR_FILLS_ALL 0x1F

// What the monster bar has on screen: fill ids (MONSTER_BARFILLID..OVERLAY4), the tip and trait lines, plus the trait list.
typedef struct {
	int fills;
	bool tip;
	int lines;
	bool pet;
	int bits[MONSTER_TRAIT_WORDS];
	int count;
	int ids[MAX_MONSTER_TRAITS_SHOWN];
} monster_bar_drawn_T;

monster_bar_drawn_T module& GetMonsterBarDrawn() {
	static monster_bar_drawn_T s;
	return s;
}

// Other draws into the bar's ids; the next monster bar deletes what it does not redraw.
void MarkMonsterBarForeign(int lines) {
	GetMonsterBarDrawn().fills = MONBAR_FILLS_ALL;
	GetMonsterBarDrawn().lines = Max(GetMonsterBarDrawn().lines, lines);
}

// The shown trait ids, rebuilt only when the monster's trait words changed.
void UpdateMonsterBarTraits(int m_id, bool pet) {
	monster_bar_drawn_T module& d = GetMonsterBarDrawn();
	bool same = d.pet == pet;
	int i, w;
	for(i = 0; i < MONSTER_TRAIT_WORDS; ++i) {
		if(pet)
			w = PetMonsterProperties[m_id].trait_bits[i];
		else
			w = MonsterProperties[m_id].trait_bits[i];
		if(d.bits[i] != w) {
			d.bits[i] = w;
			same = false;
		}
	}
	if(same)
		return;

	d.pet = pet;
	d.count = 0;
	for(i = 0; i < MAX_MONSTER_TRAITS_SHOWN; ++i) {
		if(d.bits[i >> 5] & (1 << (i & 31))) {
			d.ids[d.count] = i;
			++d.count;
		}
	}
}

// hp bar of monsters
void DrawMonsterHPBar(int mon_tid, int mmaxhp, int monhp, int monlevel, int monid, int m_id, int fortify_amt) {
	str barGraphic = "";
	str fortGraphic = "";
	str tip = "HPEDGEG";
	int i, j, fills = 0, tipw = 0;
	monster_bar_drawn_T module& drawn = GetMonsterBarDrawn();

	SetFont ("MONFONT");
	SetHudSize(800, 600, 0);

	// do the hp drawing in-place to save usage of strparam spam
	HudMessage(l:"DND_STAT18_SHORT", s:": ", i:monlevel, s:"  ", s:GetIntegerCommaView(monhp), s:" / ", s:GetIntegerCommaView(mmaxhp); HUDMSG_FADEOUT, MONSTER_TEXTID, CR_WHITE, 400.4, 27.0, MONSTERINFO_HOLDTIME);
	
	bool is_unique = 0;
	bool mon_isPet = IsPet(mon_tid);
	int mon_flags = CheckInventory("TargetFlags");
	
	// draw the name of the monster
	SetHudSize(900, 600, 0);
	if(!mon_isPet) {
		is_unique = IsUniqueMonster(monid);
		str prefix = "";
		if(mon_flags & DND_MONFLAG_ISELITE)
			prefix = StrParam(s:"\cf", l:"DND_ELITE", s:" ");
		else if(mon_flags & DND_MONFLAG_ISMAGIC)
			prefix = StrParam(s:"\c[W3]", l:"DND_MAGIC", s:" ");
		
		if(HasMonsterTrait(m_id, DND_LEGENDARY))
			HudMessage(s:prefix, s:GetActorProperty(mon_tid, APROP_NAMETAG); HUDMSG_FADEOUT, MONSTER_NAMEID, CR_RED, 454.4, 10.0, MONSTERINFO_HOLDTIME);
		else if(is_unique)
			HudMessage(s:prefix, s:GetActorProperty(mon_tid, APROP_NAMETAG); HUDMSG_FADEOUT, MONSTER_NAMEID, CR_RED, 454.4, 10.0, MONSTERINFO_HOLDTIME);
		else if(IsMonsterIdBoss(monid))
			HudMessage(s:prefix, s:GetActorProperty(mon_tid, APROP_NAMETAG); HUDMSG_FADEOUT, MONSTER_NAMEID, CR_ORANGE, 454.4, 10.0, MONSTERINFO_HOLDTIME);
		else
			HudMessage(s:prefix, s:GetActorProperty(mon_tid, APROP_NAMETAG); HUDMSG_FADEOUT, MONSTER_NAMEID, CR_WHITE, 454.4, 10.0, MONSTERINFO_HOLDTIME);
	}
	else
		HudMessage(s:prefix, s:GetActorProperty(mon_tid, APROP_NAMETAG); HUDMSG_FADEOUT, MONSTER_NAMEID, CR_WHITE, 454.4, 10.0, MONSTERINFO_HOLDTIME);
	
	// Draw the main bar graphic and background
	// made this way to reduce variable dependancy and if statement use
	SetHudSize(720, 600, 0);
	if(CheckInventory("TargetHealthBarColor")) {
		tip = "HPEDGER";
		if(!is_unique)
			SetFont("MNRHPBAR");
		else
			SetFont("MNUHPBAR");
		HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARID, CR_UNTRANSLATED, 360.4, 27.0, MONSTERINFO_HOLDTIME);
		
		if(monhp) {
			// overheal, which some monsters have (Warmaster for example), comes back as a full
			// bar rather than as a width past the end of one
			i = GetBarFill(monhp, mmaxhp, DND_MONSTERBAR_WIDTH);

			if(fortify_amt) {
				j = GetBarFill(fortify_amt, mmaxhp, DND_MONSTERBAR_WIDTH);

				SetHudClipRect(265, 17, j, 18, j);
				SetFont("FILLFORT");
				HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARFILLID, CR_GREEN, 265.1, 28.0, MONSTERINFO_HOLDTIME);
				fills |= MONBAR_FILL_BIT(MONSTER_BARFILLID);

				if(i > 0) {
					SetHudClipRect(265, 17, i, 18, i);
					SetFont("FILLCRIT");
					HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARFILLOVERLAY, CR_GREEN, 265.1, 28.0, MONSTERINFO_HOLDTIME);
					fills |= MONBAR_FILL_BIT(MONSTER_BARFILLOVERLAY);

					HandleCurseOverlays(mon_tid);
				}

				// the fortify fill draws in front, so the red only ends in view past it
				if(i > j)
					tipw = i;
				SetHudClipRect(0, 0, 0, 0, 0);
			}
			else if(i > 0) {
				SetHudClipRect(265, 17, i, 18, i);
				SetFont("FILLCRIT");
				HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARFILLID, CR_GREEN, 265.1, 28.0, MONSTERINFO_HOLDTIME);
				fills |= MONBAR_FILL_BIT(MONSTER_BARFILLID);

				HandleCurseOverlays(mon_tid);

				SetHudClipRect(0, 0, 0, 0, 0);
				tipw = i;
			}
		}
	}
	else {
		SetFont("MNGHPBAR");
		HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARID, CR_UNTRANSLATED, 360.4, 28.0, MONSTERINFO_HOLDTIME);

		i = GetBarFill(monhp, mmaxhp, DND_MONSTERBAR_WIDTH);

		if(i > 0) {
			SetHudClipRect(265, 17, i, 18, i);
			SetFont("FILLNORM");
			HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARFILLID, CR_GREEN, 265.1, 28.0, MONSTERINFO_HOLDTIME);
			fills |= MONBAR_FILL_BIT(MONSTER_BARFILLID);
			SetHudClipRect(0, 0, 0, 0, 0);
			tipw = i;
		}
	}

	// The tip bulges a few pixels past the fill.
	if(tipw > 0) {
		SetHudClipRect(264, 17, DND_MONSTERBAR_WIDTH + 2, 18);
		SetFont(tip);
		HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARTIPID, CR_UNTRANSLATED, ((265 + tipw - DND_MONSTERBAR_TIPW / 2) << 16) + 0.1, 28.0, MONSTERINFO_HOLDTIME);
		SetHudClipRect(0, 0, 0, 0, 0);
		drawn.tip = true;
	}
	else if(drawn.tip) {
		DeleteText(MONSTER_BARTIPID);
		drawn.tip = false;
	}

	// fill pieces on screen that this draw did not redraw
	for(i = MONSTER_BARFILLID; i <= MONSTER_BARFILLOVERLAY4; ++i)
		if(drawn.fills & ~fills & MONBAR_FILL_BIT(i))
			DeleteText(i);
	drawn.fills = fills;

	SetHudSize(800, 600, 0);
	SetFont(GetMonsterTypeIcon(GetMonsterType(monid, mon_tid)));	
	HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_TYPEICONID, CR_UNTRANSLATED, 250.0, 27.0, MONSTERINFO_HOLDTIME);
	HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_TYPEICONID_RIGHT, CR_UNTRANSLATED, 561.0, 27.0, MONSTERINFO_HOLDTIME);

	// show monster traits; legendary and marked monsters show only that one line
	j = 0;
	UpdateMonsterBarTraits(m_id, mon_isPet);
	SetFont ("MONFONT");
	if(!mon_isPet && HasMonsterTrait(m_id, DND_LEGENDARY)) {
		HudMessage(s:"\c[D1]", l:"DND_EMOD_LEGENDARY_LONG"; HUDMSG_FADEOUT, MONSTER_TRAITID, CR_WHITE, 404.4, 44.0, MONSTERINFO_HOLDTIME);
		j = 1;
	}
	else if(!mon_isPet && HasMonsterTrait(m_id, DND_MARKOFCHAOS)) {
		HudMessage(s:"\c[D1]", l:"DND_EMOD_MARKOFCHAOS_NOCOL"; HUDMSG_FADEOUT, MONSTER_TRAITID, CR_WHITE, 404.4, 44.0, MONSTERINFO_HOLDTIME);
		j = 1;
	}
	else if(!mon_isPet && HasMonsterTrait(m_id, DND_MARKOFASMODEUS)) {
		HudMessage(s:"\c[D1]", l:"DND_EMOD_MARKOFASMODEUS_NOCOL"; HUDMSG_FADEOUT, MONSTER_TRAITID, CR_WHITE, 404.4, 44.0, MONSTERINFO_HOLDTIME);
		j = 1;
	}
	else if(!mon_isPet || (PetMonsterProperties[m_id].flags & DND_MONFLAG_HASTRAITS)) {
		for(j = 0; j < drawn.count; ++j)
			HudMessage(l:GetMonsterTraitLabel(drawn.ids[j]); HUDMSG_FADEOUT, MONSTER_TRAITID + j, CR_WHITE, 404.4, 44.0 + 8.0 * j, MONSTERINFO_HOLDTIME);
	}

	// trait lines on screen past this draw's
	for(i = j; i < drawn.lines; ++i)
		DeleteText(MONSTER_TRAITID + i);
	drawn.lines = j;
}

void DrawBigBossHPBar(int mon_tid, int mmaxhp, int monhp, int monlevel, int monid, int m_id, int fortify_amt) {
	str barGraphic = "";
	str fortGraphic = "";
	
	SetHudSize(800, 600, 0);
	SetFont(GetMonsterTypeIcon(GetMonsterType(monid, mon_tid)));	
	HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_TYPEICONID, CR_UNTRANSLATED, 340.4, 24.0, MONSTERINFO_HOLDTIME);
	HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_TYPEICONID_RIGHT, CR_UNTRANSLATED, 453.4, 24.0, MONSTERINFO_HOLDTIME);
	
	// inner text
	SetFont ("MONFONT");
	HudMessage(l:"DND_STAT18_SHORT", s:": ", i:monlevel, s:"  ", s:GetIntegerCommaView(monhp), s:" / ", s:GetIntegerCommaView(mmaxhp); HUDMSG_FADEOUT, MONSTER_TEXTID, CR_WHITE, 400.4, 64.1, MONSTERINFO_HOLDTIME);
	
	HudMessage(s:GetActorProperty(mon_tid, APROP_NAMETAG); HUDMSG_FADEOUT, MONSTER_NAMEID, CR_RED, 400.4, 45.1, MONSTERINFO_HOLDTIME);
	
	SetFont("MNBHPBAR");
	HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARID, CR_UNTRANSLATED, 400.4, 0.1, MONSTERINFO_HOLDTIME);
	
	// overheal, which some monsters have (Warmaster for example), comes back as a full bar rather
	// than as a width past the end of one
	int hdisp = GetBarFill(monhp, MonsterProperties[m_id].maxhp, DND_BOSSBAR_WIDTH);

	if(monhp) {
		if(fortify_amt) {
			int fortify_disp = GetBarFill(fortify_amt, MonsterProperties[m_id].maxhp, DND_BOSSBAR_WIDTH);


			SetFont("FILLARBR");
			SetHudClipRect(174, 60, fortify_disp, 18, fortify_disp);
			HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARFILLOVERLAY, CR_GREEN, 174.1, 61.1, MONSTERINFO_HOLDTIME);
			
			SetHudClipRect(174, 60, hdisp, 18, hdisp);
			if(hdisp > 0) {
				SetFont("FILLHPBR");
				HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARFILLOVERLAY4, CR_GREEN, 174.1, 61.1, MONSTERINFO_HOLDTIME);
				
				SetFont("HPBARFX");
				HudMessage(s:"a"; HUDMSG_FADEOUT | HUDMSG_ALPHA | HUDMSG_ADDBLEND, MONSTER_BARFILLOVERLAY3, CR_GREEN, 174.1, 61.1, MONSTERINFO_HOLDTIME, MONSTERINFO_HOLDTIME, 0.5);
			}
			SetHudClipRect(0, 0, 0, 0, 0);
		}
		else {
			SetFont("FILLHPBR");
			SetHudClipRect(174, 60, hdisp, 18, hdisp);
			HudMessage(s:"a"; HUDMSG_FADEOUT, MONSTER_BARFILLOVERLAY2, CR_GREEN, 174.1, 61.1, MONSTERINFO_HOLDTIME);
			
			SetFont("HPBARFX");
			HudMessage(s:"a"; HUDMSG_FADEOUT | HUDMSG_ALPHA | HUDMSG_ADDBLEND, MONSTER_BARFILLOVERLAY, CR_GREEN, 174.1, 61.1, MONSTERINFO_HOLDTIME, MONSTERINFO_HOLDTIME, 0.5);
			
			SetHudClipRect(0, 0, 0, 0, 0);
		}
	}
	
	DeleteTextRange(MONSTER_TRAITID, MONSTER_TRAITID + 12);

	// legendary monsters show no traits at all
	SetFont ("MONFONT");
	HudMessage(s:"\c[D1]", l:"DND_EMOD_DUNGEONBOSS"; HUDMSG_FADEOUT, MONSTER_TRAITID, CR_WHITE, 400.4, 84.1, MONSTERINFO_HOLDTIME);
	MarkMonsterBarForeign(1);
}

// Vaultstride. One icon per charge the item rolled: lit for a charge in the bank, dark for a spent
// one, and the next one back fills from the bottom as its cooldown runs.
//
// Done in ACS rather than SBARINFO because the number of slots is a ROLLED item value. SBARINFO
// would need a fixed drawbar line per slot and has no way to ask how many the player actually has.
void DrawDashCharges(int pnum) {
	// Drawn for anyone who HAS a dash, not only for the boots: the perk dash is a cooldown worth
	// watching in its own right. That is one slot on its own, and the base plus the rolled extras
	// once the boots turn it into charges.
	if(!PlayerModData[pnum].vals[PSTAT_DASH_UNLOCK])
		return;

	int extra = PlayerModData[pnum].vals[PSTAT_EX_DASH_CHARGES];
	int cap = 1 + extra;
	if(cap > DND_DASHHUD_MAXSLOTS)
		cap = DND_DASHHUD_MAXSLOTS;

	int ptid = pnum + P_TIDSTART;

	int cd = CheckActorInventory(ptid, "DnD_PerkDashCooldown");

	// Availability is read from whichever resource this build actually spends. With the boots that
	// is the spent counter -- which counts UP from zero, so a player who has never dashed shows a
	// full row rather than an empty one. Without them the dash is the plain cooldown, so the single
	// slot is simply lit or not.
	int have;
	if(extra > 0) {
		have = cap - CheckActorInventory(ptid, "DnD_DashSpent");
		if(have < 0)
			have = 0;
	}
	else
		have = cd ? 0 : 1;

	// How far through the current recharge we are. The full length is recomputed the same way the
	// dash sets it, so a cooldown reduction shortens the bar instead of making it fill early.
	int full = GetPerkDashCooldown(pnum);

	int filled = DND_DASHHUD_H;
	if(cd > 0)
		filled = DND_DASHHUD_H * (full - cd) / full;
	if(filled < 0)
		filled = 0;

	SetHudSize(HUDMAX_X, HUDMAX_Y, 0);
	SetFont(DND_DASHHUD_ICON);

	for(int i = 0; i < cap; ++i) {
		int x = DND_DASHHUD_X + i * DND_DASHHUD_STEP;

		// The dim plate is always drawn, so a spent slot still reads as a slot rather than as
		// nothing at all -- the count of icons is what tells you the item's roll.
		HudMessage(s:"a"; HUDMSG_PLAIN | HUDMSG_ALPHA, DND_DASHHUD_ID + i, CR_UNTRANSLATED,
			(x << 16) + 0.1, (DND_DASHHUD_Y << 16) + 0.1, DND_DASHHUD_HOLD, DND_DASHHUD_DIMALPHA);

		int reveal = 0;
		if(i < have)
			reveal = DND_DASHHUD_H;             // banked
		else if(i == have && cd > 0)
			reveal = filled;                    // the one currently coming back

		if(reveal > 0) {
			// Revealed from the BOTTOM, so the icon looks like it is filling rather than sliding.
			SetHudClipRect(x, DND_DASHHUD_Y + DND_DASHHUD_H - reveal, DND_DASHHUD_W, reveal, DND_DASHHUD_W);
			HudMessage(s:"a"; HUDMSG_PLAIN | HUDMSG_ALPHA, DND_DASHHUD_ID + DND_DASHHUD_MAXSLOTS + i, CR_UNTRANSLATED,
				(x << 16) + 0.1, (DND_DASHHUD_Y << 16) + 0.1, DND_DASHHUD_HOLD, 1.0);
			SetHudClipRect(0, 0, 0, 0, 0);
		}
	}
}

// Only the console player's own charges are drawn, and only while the item is on -- the messages
// carry a hold time longer than the refresh, so dropping out of the loop clears them by expiry
// rather than needing a teardown pass.
Script "DnD Boss HP FX Overlay" (int tid) CLIENTSIDE {
	int m_id = tid - DND_MONSTERTID_BEGIN;
	int counter = 0, alpha;
	int hdisp, fdisp;
	int draw_id = MONSTER_BARFILLID;
	while(DungeonBossData[BOSSDATA_TID]) {
		// get health percentage of boss and map it to a range of 0-450 from 0-100 instead
		hdisp = 450 * GetHealthPercentage(DungeonBossData[BOSSDATA_HP], MonsterProperties[m_id].maxhp) / 100;
		/*if(hdisp > 100)
			hdisp = 100;
		hdisp = 450 * hdisp / 100;*/
		
		fdisp = 450 * GetHealthPercentage(DungeonBossData[BOSSDATA_FORT], MonsterProperties[m_id].maxhp) / 100;
		
		alpha = Clamp_Between(DungeonBossData[BOSSDATA_DMGTAKEN] * 0.008, 0.0, 1.0);
		
		if(DungeonBossData[BOSSDATA_DMGTRIGGER]) {
			counter = 25;
			DungeonBossData[BOSSDATA_DMGTRIGGER] = 0;
		}
		
		if(!CheckInventory("TargetTID") || CheckInventory("TargetTID") == DungeonBossData[BOSSDATA_TID]) {
			SetHudSize(800, 600, 0);
			SetHudClipRect(174, 60, hdisp, 18, hdisp);
			SetFont("HPBARFXP");
				
			if(fdisp)
				draw_id = MONSTER_BARFILLOVERLAY2;
			else
				draw_id = MONSTER_BARFILLID;
			
			HudMessage(s:"a"; HUDMSG_FADEOUT | HUDMSG_ALPHA | HUDMSG_ADDBLEND, draw_id, CR_GREEN, 174.1, 61.1, MONSTERINFO_HOLDTIME, MONSTERINFO_HOLDTIME, alpha);
			SetHudClipRect(0, 0, 0, 0, 0);
			MarkMonsterBarForeign(0);
		}
		
		Delay(const:1);
		
		if(counter) {
			--counter;
			DungeonBossData[BOSSDATA_DMGTAKEN] = (DungeonBossData[BOSSDATA_DMGTAKEN] * SmoothStop3(counter * 1.0 / 25)) >> 16;
		}
	}
	SetResultValue(0);
}

// ran when the boss awakes and a player dies (so that the above script doesn't stop functioning on their death when the boss is still active)
bool BossBarDrawnForPlayer[MAXPLAYERS];
Script "DnD Unique Boss Bar Draw SpecOnly" (int tid, int diedNoLives) CLIENTSIDE {
	int cpn = ConsolePlayerNumber();
	if(!PlayerIsSpectator(cpn) && !diedNoLives)
		Terminate;
	
	if(!BossBarDrawnForPlayer[cpn])
		ACS_NamedExecuteWithResult("DnD Boss HP FX Overlay", tid);
		
	BossBarDrawnForPlayer[cpn] = true;

	while(DungeonBossData[BOSSDATA_TID]) {
		int m_id = DungeonBossData[BOSSDATA_TID] - DND_MONSTERTID_BEGIN;
		DrawBigBossHPBar(
			DungeonBossData[BOSSDATA_TID],
			MonsterProperties[m_id].maxhp,
			DungeonBossData[BOSSDATA_HP],
			MonsterProperties[m_id].level,
			MonsterProperties[m_id].id,
			m_id,
			DungeonBossData[BOSSDATA_FORT]
		);
		Delay(const:2);
	}
	
	BossBarDrawnForPlayer[cpn] = false;
}

Script "DnD Phasing Anim" (int ptid) CLIENTSIDE {
	int pnum = ptid - P_TIDSTART;
	if(ConsolePlayerNumber() != pnum)
		Terminate;

	SetActivator(ptid);

    LocalAmbientSound("Buff/Phasing", 127);
    
    int width = (800 * FixedDiv(1.0, ScreenResOffsets[SCREEN_ASPECT_RATIO])) >> 16;
	int height = (450 * FixedDiv(1.0, ASPECT_4_3)) >> 16;

    SetHudSize(width, height, 1);

	width = (width << 15) + 0.4;
	height <<= 15;
    height = GetIntegerBits(height);

	int i = 0;
	while(IsAlive() && CheckInventory("DnD_HasPhasing")) {
        int a = abs(sin(1.0 * (i % 52) / 52));
		a = Clamp_Between(a, 0.1, 0.75);
		SetFont("PHASING");
	    HudMessage (s:"A"; HUDMSG_FADEINOUT | HUDMSG_ALPHA, HUD_GRAPHIC_ID_2, CR_UNTRANSLATED, width, height, 0.1, 0, 0.1, a);
        Delay(const:1);
		++i;
    }
}

// SBARINFO picks its theme by DnD_HudTheme's amount, so each machine keeps its own on every player body, spied ones too.
Script "DnD Hud Theme Token" OPEN CLIENTSIDE {
	while(1) {
		int t = HudThemeInUse();
		for(int i = 0; i < MAXPLAYERS; ++i)
			if(PlayerInGame(i) && CheckActorInventory(P_TIDSTART + i, "DnD_HudTheme") != t)
				SetActorInventory(P_TIDSTART + i, "DnD_HudTheme", t);
		Delay(const:1);
	}
}

#include "DnD_HudAnims.h"

#endif
