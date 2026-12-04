#ifndef DND_RESEARCH_IN
#define DND_RESEARCH_IN

#include "DnD_SpecialAmmo.h"
#include "DnD_CommonResearch.h"

str GetResearchLabel(int res_id) {
	return StrParam(s:"RES_LABEL", d:res_id);
}

str GetResearchDescription(int res_id) {
	return StrParam(s:"RES_DESC", d:res_id);
}

enum {
	RESF_NODROP = 1,
	RESF_HASREQUIREMENT = 2, //This is only here as a visual guide atm
	RESF_UNLOCKSOTHER = 4
};

enum {
	RES_REQID_BIO1,
	RES_REQID_BIO2,
	RES_REQID_EXO1,
	RES_REQID_EXO2,
	//RES_REQID_IMP1,
	//RES_REQID_IMP2
};
#define LAST_RES_REQID RES_REQID_EXO2

typedef struct {
	int res_flags;
	int res_req_id;
} res_req_info_T;

res_req_info_T ResearchFlags[MAX_RESEARCHES] = { 
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
    { 0, -1 },
   
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },
	{ 0, -1 },
    
    { 0, -1 },
    { 0, -1 },
    
	{ 0, -1 },
    
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },
    
	// slot 1
	{ 0, -1 },
	{ 0, -1 },
	
	// slot 2
    { 0, -1 },
	{ 0, -1 },
	
	// slot 3
    { 0, -1 },
    { 0, -1 },
	{ RESF_NODROP | RESF_HASREQUIREMENT, -1},
	{ 0, -1 },
	
	// slot 3 ssg
    { 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	
	// slot 4
    { 0, -1 },
    { 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	
	// slot 5
    { 0, -1 },
    { 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	
	// slot 6
    { 0, -1 },
    { 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	
	// slot 7
    { 0, -1 },
	{ 0, -1 },
    
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },
    { 0, -1 },

	// destr gen
	{ 0, -1 },

	{ RESF_NODROP | RESF_HASREQUIREMENT | RESF_UNLOCKSOTHER, RES_REQID_BIO1 },
	{ RESF_NODROP | RESF_UNLOCKSOTHER, RES_REQID_BIO2 },
	{ RESF_NODROP, -1 },
	{ RESF_NODROP | RESF_HASREQUIREMENT | RESF_UNLOCKSOTHER, RES_REQID_EXO1 },
	{ RESF_NODROP | RESF_UNLOCKSOTHER, RES_REQID_EXO2 },
	{ RESF_NODROP, -1 },
	/*{ RESF_NODROP | RESF_HASREQUIREMENT | RESF_UNLOCKSOTHER, RES_REQID_IMP1 },
	{ RESF_NODROP | RESF_UNLOCKSOTHER, RES_REQID_IMP2 },
	{ RESF_NODROP, -1},*/
	
	{ 0, -1 },

	// second gem socket
	{ 0, -1 },

	// gemcrafting
	{ 0, -1 },
};

#define MAX_RES_REQID (LAST_RES_REQID + 1)
#define MAX_RES_DEPENDENCIES 1 //all researches have at most 1 depencency. -- can have more in the future
typedef struct {
	int unlocks;
	int dependencies[MAX_RES_DEPENDENCIES];
} res_dependency_T;

res_dependency_T ResearchDependencies[MAX_RES_REQID] = {
	{RES_BIO2,			{RES_BIO1}},
	{RES_BIO3,			{RES_BIO2}},
	{RES_EXO2,			{RES_EXO1}},
	{RES_EXO3,			{RES_EXO2}},
	//{RES_IMP2,			{RES_IMP1}},
	//{RES_IMP3,			{RES_IMP2}},
};

enum {
	RES_TRACKER_WHEEL,
	RES_TRACKER_BIO1,
	RES_TRACKER_EXO1,
	//RES_TRACKER_IMP1
};

#define MAX_RESEARCH_TRACKERS (RES_TRACKER_EXO1 + 1)
str ResearchTrackers[MAX_RESEARCH_TRACKERS] = {
	"Research_Slot3Upgrade3_Tracker",
	"Research_Body_Hp_1_Tracker",
	"Research_Body_Ar_1_Tracker"
	//"Research_Body_Im_1_Tracker"
};

// 1 if a droppable research is still unknown to some living player, else 0; m1..m3 are their unknown bits per set.
int IsResearchMissing(int res_id, int m1, int m2, int m3) {
	if(ResearchFlags[res_id].res_flags & RESF_NODROP)
		return 0;
	int bit = res_id % DND_RESEARCH_BITMOD;
	switch(res_id / DND_RESEARCH_BITMOD) {
		case 0:
		return (m1 >> bit) & 1;
		case 1:
		return (m2 >> bit) & 1;
	}
	return (m3 >> bit) & 1;
}

// Percent (16.16) of a discovery roll that lands on res_id for the activator: its investment, else an even share of what it lacks.
int GetResearchDiscoveryChance(int pnum, int res_id) {
	if(ResearchInvestments[pnum][res_id])
		return GetResearchDropRate(pnum, res_id) * 1.0;
	int m1 = ~GetResearchKnownBits(0), m2 = ~GetResearchKnownBits(1), m3 = 0, n = 0;
	if(RESEARCH_BITSETS > 2)
		m3 = ~GetResearchKnownBits(2);
	for(int i = 0; i < MAX_RESEARCHES; ++i)
		n += IsResearchMissing(i, m1, m2, m3);
	if(!n)
		return 0;
	return 100.0 / n;
}

// Picks only among researches a living player has not found, and gives it to every one of them who lacks it.
void SpawnResearch(int pnum, bool noRepeat = false) {
	int i, tid, m1 = 0, m2 = 0, m3 = 0;
	for(i = 0; i < MAXPLAYERS; ++i) {
		tid = i + P_TIDSTART;
		if(PlayerInGame(i) && IsActorAlive(tid)) {
			m1 |= ~GetActorResearchKnownBits(tid, 0);
			m2 |= ~GetActorResearchKnownBits(tid, 1);
			if(RESEARCH_BITSETS > 2)
				m3 |= ~GetActorResearchKnownBits(tid, 2);
		}
	}

	// invested researches first: each owns a per-mille window of one roll
	int temp = -1;
	int weight_acc = random(1, 1000);
	int invest_acc = 0;
	int drop_rate = 0;
	for(i = 0; i < MAX_RESEARCHES; ++i) {
		if(ResearchInvestments[pnum][i] && IsResearchMissing(i, m1, m2, m3)) {
			drop_rate = GetResearchDropRate(pnum, i) * 10;
			invest_acc += drop_rate;
			if(weight_acc <= invest_acc) {
				temp = i;
				ResearchInvestments[pnum][i] = 0;
				ACS_NamedExecuteWithResult("DnD Menu Investment Sync", pnum, i, 0);
				break;
			}
			weight_acc += drop_rate;
		}
	}

	if(temp == -1) {
		int count = 0;
		for(i = 0; i < MAX_RESEARCHES; ++i)
			count += IsResearchMissing(i, m1, m2, m3);
		if(!count)
			return;
		count = random(1, count);
		for(i = 0; count; ++i)
			count -= IsResearchMissing(i, m1, m2, m3);
		temp = i - 1;
	}

	// GiveResearch writes to the activator, so each receiver is made the activator in turn
	int prev = ActivatorTID();
	for(i = 0; i < MAXPLAYERS; ++i) {
		tid = i + P_TIDSTART;
		if(PlayerInGame(i) && IsActorAlive(tid) && !CheckActorResearchStatus(tid, temp) && SetActivator(tid))
			GiveResearch(temp, true);
	}
	if(prev)
		SetActivator(prev);
}

// This place handles researches that depend on others being researched
void HandleDependentResearch(int res_id) {
	// bio research 2-3 needs previous ones
	if(ResearchFlags[res_id].res_flags & RESF_UNLOCKSOTHER) {
		bool req = true;
		int reqid = ResearchFlags[res_id].res_req_id;
		for(int i = 0; i < MAX_RES_DEPENDENCIES && ResearchDependencies[reqid].unlocks != -1; ++i)
			// Check if all the dependencies are done
			if(CheckResearchStatus(ResearchDependencies[reqid].dependencies[i]) != -1 && //-1 = no dependency - will be needed if max deps is > 1 and 1 research doesn't need that many deps
			   CheckResearchStatus(ResearchDependencies[reqid].dependencies[i]) != RES_DONE) {
				req = false;
				break;
			}
		// if all conditions are satisfied
		if(req)
			GiveResearch(ResearchDependencies[reqid].unlocks, true);
	}
}

void CompleteResearch(int res_id) {
	// Remember: Actor inventory max value is 32 bits (signed, and min is 0).
	if(res_id > DND_RESEARCH_MAXBITS2)
		SetInventory("Research_Done_3", SetBit(CheckInventory("Research_Done_3"), res_id % 31));
	else if(res_id > DND_RESEARCH_MAXBITS1)
		SetInventory("Research_Done_2", SetBit(CheckInventory("Research_Done_2"), res_id % 31));
	else
		SetInventory("Research_Done_1", SetBit(CheckInventory("Research_Done_1"), res_id));
	
	HandleDependentResearch(res_id);
	
	if(res_id == RES_DOUBLESPECIALCAP)
		SetSpecialAmmoCapacities(PlayerNumber());

	// Granted ONCE, here, rather than pulled the way most researches are. Perk points are a
	// spendable pool held as inventory, not a derived number, so there is nothing to re-read --
	// and this is the one place that runs exactly once per character. A character load restores
	// the Research_Done bitfields directly instead of replaying this, and PerkPoint is saved
	// alongside them, so the grant persists without ever landing twice.
	if(res_id == RES_KNOWLEDGE)
		GivePerkPoints(PlayerNumber(), DND_RESEARCH_KNOWLEDGE_POINTS);
}

void GiveAndDoAllResearch() {
	for(int i = 0; i < MAX_RESEARCHES; ++i) {
		GiveResearch(i, false);
		CompleteResearch(i);
	}
	SetSpecialAmmoCapacities(PlayerNumber());
}

// Special ammo: its research doubles it and Strength adds its share; the gear ammo capacity mod does not reach it.
void SetSpecialAmmoCapacities(int pnum) {
	int factor = (CheckResearchStatus(RES_DOUBLESPECIALCAP) == RES_DONE ? 200 : 100) * (100 + GetStrengthAmmoCapPct(pnum)) / 100;
	for(int i = 0; i < MAX_SPECIAL_AMMOS - 1; ++i)
		SetAmmoCapacity(GetSpecialAmmoStr(i, AMMOINFO_NAME), SpecialAmmoInfo[i].initial_capacity * factor / 100);
}

#endif
