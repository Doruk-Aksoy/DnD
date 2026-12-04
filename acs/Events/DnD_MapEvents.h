#ifndef DND_MAPEVENTS_IN
#define DND_MAPEVENTS_IN

#ifdef ISDEBUGBUILD
    #define DND_MERCHANT_SPAWNCHANCE 1.0
#else
    #define DND_MERCHANT_SPAWNCHANCE 0.30 // 30% chance to spawn per map
#endif

enum {
    DND_MAPEVENT_MERCHANTID,
    DND_MAPEVENT_ACIDRAINID,
    DND_MAPEVENT_NOINFIGHTING,
    DND_MAPEVENT_NOPAIN,
    DND_MAPEVENT_NORIP,
    DND_MAPEVENT_EXTRAFAST,
    DND_MAPEVENT_GHOST,
    DND_MAPEVENT_CULLINGMONSTERS,
    DND_MAPEVENT_EXTRASPEED,

    // unique monster chances
    DND_MAPEVENT_UZOMBIEMAN,
    DND_MAPEVENT_USHOTGUNGUY,
    DND_MAPEVENT_UCHAINGUNGUY,
    DND_MAPEVENT_UDEMON,
    DND_MAPEVENT_USPECTRE,
    DND_MAPEVENT_UIMP,
    DND_MAPEVENT_UCACODEMON,
    DND_MAPEVENT_UPAINELEMENTAL,
    DND_MAPEVENT_ULOSTSOUL,
    DND_MAPEVENT_UREVENANT,
    DND_MAPEVENT_UHELLKNIGHT,
    DND_MAPEVENT_UBARON,
    DND_MAPEVENT_UFATSO,
    DND_MAPEVENT_UARACHNOTRON,
    DND_MAPEVENT_UARCHVILE,
    DND_MAPEVENT_USPIDERMASTERMIND,
    DND_MAPEVENT_UCYBERDEMON,

    DND_MAXMAPEVENTS
};
#define DND_MAPEVENT_FIRSTUNIQUEMONSTER DND_MAPEVENT_UZOMBIEMAN

void CheckUniqueMonsterChance(int event_id) {
    if(random(0, 1.0) <= GetCVar("dnd_uniquemonster_spawnchance"))
        AcceptMapEvent(event_id);
}

void AcceptMapEvent(int e) {
    MapData[DND_MAPDATA_MAPEVENTS1] |= (1 << e);
}

bool CheckMapEvent(int e) {
	return MapData[DND_MAPDATA_MAPEVENTS1] & (1 << e);
}

void ClearMapEvent(int e) {
    MapData[DND_MAPDATA_MAPEVENTS1] &= ~(1 << e);
}

void ResetMapEvents() {
    // A map reset skips UNLOADING, so the flag can still say the last round's events are rolled.
    SetupUndo(SETUP_STATE1, SETUP_MAPEVENTS);
    MapData[DND_MAPDATA_MAPEVENTS1] = 0;

    for(int i = 0; i < DND_MAXMAPEVENTS; ++i)
        TempArray[TARR_MAPEVENTS][i] = 0;
}

void RollMapEvents() {
#ifdef ISDEBUGBUILD
    if(1) {
#else
    if(random(0, 1.0) <= DND_MERCHANT_SPAWNCHANCE * (100 + HasDungeonUpside(DUN_UPSIDE_MERCHANTCHANCE)) / 100) {
#endif
        MapData[DND_MAPDATA_MAPEVENTS1] |= (1 << DND_MAPEVENT_MERCHANTID);
    }
}

#endif