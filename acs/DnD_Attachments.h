#ifndef DND_ATTACHMENT_IN
#define DND_ATTACHMENT_IN

typedef struct {
	int val;
} attachment_data_T;

// max 32, using an int as a bitfield
attachment_data_T module& GetMonsterAttachmentsUsed(int m_id) {
	static attachment_data_T MonsterAttachmentUsed[DND_MAX_ATTACHMENT_SLOTS];
	return MonsterAttachmentUsed[m_id];
}

// A monster's attachment slot is its monster id, a pet's comes after every monster's; -1 for anything else.
int GetAttachmentSlot(int tid) {
	if(tid >= DND_MONSTERTID_BEGIN && tid < DND_LASTMONSTER_TID)
		return tid - DND_MONSTERTID_BEGIN;
	if(tid >= DND_PETTID_BEGIN && tid < DND_PETTID_END)
		return DND_MAX_MONSTERS + tid - DND_PETTID_BEGIN;
	return -1;
}

enum {
	DND_ELITEFX_REFLECT = 1,
	DND_ELITEFX_CRIPPLEAURA,
	DND_ELITEFX_VIOLENTAURA,
	DND_ELITEFX_TEMPORALBUBBLE,
	DND_ELITEFX_ENSHROUD,

	DND_ELITEFX_WARDAURA,

	DND_SPECIALFX_ASMODEUSCIRCLE,

	DND_ATTACHMENT_PETICON,
	DND_ATTACHMENT_STUNICON,
	DND_ATTACHMENT_FLAMMABILITY,
	DND_ATTACHMENT_SNARE,
	DND_ATTACHMENT_FROSTBITE,
	DND_ATTACHMENT_CONDUCTIVITY,
	DND_ATTACHMENT_VULNERABILITY,
	DND_ATTACHMENT_DESPAIR,
	DND_ATTACHMENT_NOX,
	DND_ATTACHMENT_TEMPORALCHAINS,
	DND_ATTACHMENT_MARKPREY,
	DND_ATTACHMENT_ENFEEBLE,
	DND_ATTACHMENT_PAINAMP,
	DND_ATTACHMENT_SILENCE,
	DND_ATTACHMENT_REMOVERESIST,
	DND_ATTACHMENT_BREAKIMMUNITY,
	DND_ATTACHMENT_LIFETAP,
	DND_ATTACHMENT_DELIRIUM,
	DND_ATTACHMENT_SUBJUGATE,
	DND_ATTACHMENT_PENETRATE,
	DND_ATTACHMENT_CONVICTION,
	DND_ATTACHMENT_CONVICTIONRING,
};

// The curse row's markers past the first ones, in the enum's order.
str GetCurseMarkerClass(int which) {
	switch(which) {
		case DND_ATTACHMENT_SILENCE:		return "SilenceFXMarker";
	}
	return "";
}

#define DND_ATTACHMENT_FACERATE 2         // tics between a front mark's turns toward the viewer

// Mirror the position states in Flammability.dec: positions to a half slot, and the middle one.
#define DND_CURSEROW_SUB 4
#define DND_CURSEROW_MID 28

// Client side, from a curse marker joining or leaving: its monster's curse markers in a row, slot order, centred.
// Each gets the position it slides to; n markers sit n - 1 half slots either side of the middle.
Script "DnD Curse Row" (void) CLIENTSIDE {
	int slot = GetAttachmentSlot(GetActorProperty(0, APROP_TARGETTID));
	if(slot < 0) {
		SetResultValue(0);
		Terminate;
	}

	int base = DND_MONSTER_ATTACHMENT_TID_BEGIN + slot * DND_MAX_MONSTER_ATTACHMENTS, i, n = 0, k = 0;
	for(i = 0; i < DND_MAX_MONSTER_ATTACHMENTS; ++i)
		if(GetUserVariable(base + i, "user_cursemark"))
			++n;
	for(i = 0; i < DND_MAX_MONSTER_ATTACHMENTS; ++i)
		if(GetUserVariable(base + i, "user_cursemark"))
			SetUserVariable(base + i, "user_target", DND_CURSEROW_MID + (2 * k++ - (n - 1)) * DND_CURSEROW_SUB);
	SetResultValue(0);
}

// Attachment res of tid sized to sc, when it is cls (a failed spawn leaves another one in that slot).
void SizeAttachment(int tid, int res, str cls, int sc) {
	int mark = DND_MONSTER_ATTACHMENT_TID_BEGIN + GetAttachmentSlot(tid) * DND_MAX_MONSTER_ATTACHMENTS + res;
	if(CheckActorClass(mark, cls)) {
		SetActorProperty(mark, APROP_SCALEX, sc);
		SetActorProperty(mark, APROP_SCALEY, sc);
	}
}

// Client side: attachment res of tid kept turned toward this client's player, so its DECORATE (A_Warp with
// WARPF_USECALLERANGLE) puts it on the viewer's side of the monster whichever way either faces.
void FaceAttachmentToViewer(int tid, int res, str cls) {
	int mark = DND_MONSTER_ATTACHMENT_TID_BEGIN + GetAttachmentSlot(tid) * DND_MAX_MONSTER_ATTACHMENTS + res;
	if(CheckActorClass(mark, cls))
		ACS_NamedExecuteAlways("DnD Attachment Face Viewer", 0, mark, tid);
}

// Client side, while the mark lives: its angle from the monster to this client's player, every other tic.
Script "DnD Attachment Face Viewer" (int mark, int tid) CLIENTSIDE {
	str cls = GetActorClass(mark);
	while(ClassifyActor(mark) != ACTOR_NONE && !StrCmp(GetActorClass(mark), cls) && ClassifyActor(tid) != ACTOR_NONE) {
		if(SetActivatorToPlayer(ConsolePlayerNumber()))
			SetActorAngle(mark, VectorAngle(GetActorX(0) - GetActorX(tid), GetActorY(0) - GetActorY(tid)));
		Delay(const:DND_ATTACHMENT_FACERATE);
	}
	SetResultValue(0);
}

Script "DND Spawn Attachment" (int tid, int which) CLIENTSIDE {
	// non-zero hopefully
	int res = 0;
	if(tid) {
		//Delay(const:1);

		int i;
		int zoff = GetActorProperty(tid, APROP_HEIGHT) >> 1;
		int xoff = GetActorProperty(tid, APROP_RADIUS);
		if(xoff > 32.0)
			xoff -= 4.0;

		switch(which) {
			case DND_ELITEFX_REFLECT:
				for(i = 0; i < 3; ++i)
					CreateMonsterAttachment(tid, "EliteReflectingShield", xoff, 0, zoff, i * 1.0 / 3);
			break;
			case DND_ELITEFX_CRIPPLEAURA:
				res = CreateMonsterAttachment(tid, "CrippleAuraFX");
			break;
			case DND_ELITEFX_VIOLENTAURA:
				res = CreateMonsterAttachment(tid, "ViolentAuraFX");
			break;
			case DND_ELITEFX_TEMPORALBUBBLE:
				res = CreateMonsterAttachment(tid, "TemporalBubbleFX", 0, 0, zoff);
			break;
			case DND_ELITEFX_ENSHROUD:
				for(i = 0; i < 7; ++i)
					CreateMonsterAttachment(tid, "EnshroudFX", xoff, 0, zoff);
			break;
			
			case DND_ELITEFX_WARDAURA:
				res = CreateMonsterAttachment(tid, "WardAuraFX");
			break;

			case DND_SPECIALFX_ASMODEUSCIRCLE:
				res = CreateMonsterAttachment(tid, "AsmodeusAuraFX");
			break;

			case DND_ATTACHMENT_PETICON:
				zoff <<= 1;
                zoff += 10.0;
				res = CreateMonsterAttachment(tid, "DnD_PetIcon", xoff, 0, zoff);
			break;
			case DND_ATTACHMENT_STUNICON:
				zoff <<= 1;
                zoff += 12.0;
				res = CreateMonsterAttachment(tid, "StunFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_FLAMMABILITY:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, "FlammabilityFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_FROSTBITE:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, "FrostbiteFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_CONDUCTIVITY:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, "ConductivityFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_VULNERABILITY:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, "VulnerabilityFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_DESPAIR:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, "DespairFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_NOX:
				// face height, just ahead of its front
				res = CreateMonsterAttachment(tid, "NoxFXMarker", GetActorProperty(tid, APROP_RADIUS) + 2.0, 0, zoff + zoff / 2);
				FaceAttachmentToViewer(tid, res, "NoxFXMarker");
			break;
			case DND_ATTACHMENT_DELIRIUM: {
				// its plume (160 tall at scale 1) sized to rise from the legs, a tenth up, through the chest to 95% of its height
				int sc = Clamp_Between(FixedMul(zoff * 2, 0.85) / 160, 0.25, 1.0);
				res = CreateMonsterAttachment(tid, "DeliriumFXMarker", GetActorProperty(tid, APROP_RADIUS) + 2.0, 0, zoff / 5);
				SizeAttachment(tid, res, "DeliriumFXMarker", sc);
				FaceAttachmentToViewer(tid, res, "DeliriumFXMarker");
			}
			break;
			case DND_ATTACHMENT_LIFETAP: {
				// sized to its width (a zombie takes 0.88), its drops riding at about head height, a little ahead
				int ls = Clamp_Between(GetActorProperty(tid, APROP_RADIUS) * 22 / 500, 0.25, 2.0);
				res = CreateMonsterAttachment(tid, "LifeTapFXMarker", GetActorProperty(tid, APROP_RADIUS) / 2, 0,
					Max(0, zoff * 6 / 5 - FixedMul(74.0, ls)));
				SizeAttachment(tid, res, "LifeTapFXMarker", ls);
				FaceAttachmentToViewer(tid, res, "LifeTapFXMarker");
			}
			break;
			case DND_ATTACHMENT_SUBJUGATE: {
				// sized to its height, its embers (39 up the sprite at scale 1) at 0.75 of it (about the drawn chest), 2 toward the viewer
				int ss = Clamp_Between(FixedMul(zoff * 2, 0.013), 0.4, 2.5);
				res = CreateMonsterAttachment(tid, "SubjugateFXMarker", 2.0, 0, Max(0, FixedMul(zoff * 2, 0.75) - FixedMul(39.0, ss)));
				SizeAttachment(tid, res, "SubjugateFXMarker", ss);
				FaceAttachmentToViewer(tid, res, "SubjugateFXMarker");
			}
			break;
			case DND_ATTACHMENT_REMOVERESIST:
			case DND_ATTACHMENT_PENETRATE: {
				// a swirl round the feet as wide as the monster (its art ~75 across at scale 1), 2 ahead, sunk a little in the floor
				int fs = Clamp_Between(GetActorProperty(tid, APROP_RADIUS) * 26 / 750, 0.3, 2.0);
				str feet = which == DND_ATTACHMENT_REMOVERESIST ? "RemoveResistFXMarker" : "PenetrateFXMarker";
				res = CreateMonsterAttachment(tid, feet, 2.0, 0, FixedMul(6.0, fs));
				SizeAttachment(tid, res, feet, fs);
				FaceAttachmentToViewer(tid, res, feet);
			}
			break;
			case DND_ATTACHMENT_CONVICTION: {
				// the brand over its head, sized to its width (a zombie takes 0.34)
				int cs = Clamp_Between(GetActorProperty(tid, APROP_RADIUS) * 17 / 1000, 0.3, 0.9);
				res = CreateMonsterAttachment(tid, "Spell_Conviction_Brand", 0, 0, zoff * 2 + FixedMul(40.0, cs));
				SizeAttachment(tid, res, "Spell_Conviction_Brand", cs);
			}
			break;
			case DND_ATTACHMENT_CONVICTIONRING: {
				// round its feet: the ring's rim (0.88 of flat.md3's 15.625) 13 past its radius
				int rs = FixedDiv(GetActorProperty(tid, APROP_RADIUS) + 13.0, 13.75);
				res = CreateMonsterAttachment(tid, "Spell_Conviction_Ring");
				SizeAttachment(tid, res, "Spell_Conviction_Ring", rs);
			}
			break;
			case DND_ATTACHMENT_TEMPORALCHAINS:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, "TemporalChainsFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_MARKPREY:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, "MarkPreyFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_ENFEEBLE:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, "EnfeebleFXMarker", 0, 0, zoff);
			break;
			case DND_ATTACHMENT_BREAKIMMUNITY: {
				// sized to its height, its sparks (103 up the sprite at scale 1, drawn 1.2 tall) near the chest, 2 ahead
				int bs = Clamp_Between(FixedMul(zoff * 2, 0.0062), 0.2, 2.0);
				res = CreateMonsterAttachment(tid, "BreakImmunityFXMarker", 2.0, 0, Max(0, FixedMul(zoff * 2, 0.6) - FixedMul(103.0, bs)));
				SizeAttachment(tid, res, "BreakImmunityFXMarker", bs);
				FaceAttachmentToViewer(tid, res, "BreakImmunityFXMarker");
			}
			break;
			case DND_ATTACHMENT_PAINAMP: {
				// sized to its height, its sparks (100 up the sprite at scale 1, drawn 1.2 tall) at 0.65 of it, 2 ahead
				int ps = Clamp_Between(FixedMul(zoff * 2, 0.0065), 0.2, 2.0);
				res = CreateMonsterAttachment(tid, "PainAmpFXMarker", 2.0, 0, Max(0, FixedMul(zoff * 2, 0.65) - FixedMul(100.0, ps)));
				SizeAttachment(tid, res, "PainAmpFXMarker", ps);
				FaceAttachmentToViewer(tid, res, "PainAmpFXMarker");
			}
			break;
			case DND_ATTACHMENT_SILENCE:
				zoff <<= 1;
				zoff += 4.0;
				res = CreateMonsterAttachment(tid, GetCurseMarkerClass(which), 0, 0, zoff);
			break;
			// Around the feet: this one is a shackle, not an overhead icon. The actor warps itself to
			// a fixed 16 up every tic, so this only decides where it first appears.
			case DND_ATTACHMENT_SNARE:
				res = CreateMonsterAttachment(tid, "SearingBondAttachmentFX", 0, 0, 16.0);
			break;

			// normal elite sparkles
			default:
				// spawn 3 with 120 degree increments on them
				for(i = 0; i < 3; ++i)
					CreateMonsterAttachment(tid, "EliteSpecialFX", xoff, 0, zoff, i * 1.0 / 3);
			break;
		}
	}
	SetResultValue(res);
}

// No reset lives here on purpose.
//
// There used to be a per monster one, dispatched from "DnD Monster Scale". That was a
// Zandronum trap: this bitfield is written by CLIENTSIDE scripts, so it lives in the CLIENT's
// copy of these statics, while Monster Scale runs on the SERVER. The reset it dispatched
// arrived AFTER the attachment spawns queued earlier in the same run and cleared a field that
// already held live entries. DisposeAttachments finds actors only through these bits, so
// every sparkle and reflect shield stayed welded to the corpse forever.
//
// Nothing replaces it. MonsterAttachmentUsed is a plain static, not one of the "global N:"
// arrays that survive a map change, so the engine zeroes it on every map load already.
// Within a map, DisposeAttachments shifts a slot down to 0 as it walks, so a monster that
// dies leaves its slot clean for the next m_id to reuse.

// Takes the monster's or pet's tid; anything else gets no attachment.
int CreateMonsterAttachment(int tid, str actor_name, int xoff = 0, int yoff = 0, int zoff = 0, int angle = 0) {
	// base tid skip
	int sfx_id = 0;
	int m_id = GetAttachmentSlot(tid);
	if(m_id < 0)
		return 0;
	auto attachment_data = GetMonsterAttachmentsUsed(m_id);
	int temp = attachment_data.val;
	while(temp & 1) {
		temp >>= 1;
		++sfx_id;
	}

	// don't go over the bit limit
	if(sfx_id > 31)
		return 0;

	attachment_data.val |= 1 << sfx_id;

	//printbold(s:"give attachment to id ", d:sfx_id, s:" val: ", d:attachment_data.val);

	// offset to tid
	temp = sfx_id + DND_MONSTER_ATTACHMENT_TID_BEGIN + m_id * DND_MAX_MONSTER_ATTACHMENTS;
	SpawnForced(actor_name, GetActorX(tid) + xoff, GetActorY(tid) + yoff, GetActorZ(tid) + zoff, temp, angle);

	// setup the attachment
	SetActivator(temp);
	SetPointer(AAPTR_TARGET, tid);
	SetActorProperty(temp, APROP_TARGETTID, tid);

	// radius and other things
	SetActorProperty(temp, APROP_MASS, zoff >> 16);
	SetActorProperty(temp, APROP_SCORE, xoff >> 16);

	SetActivator(tid);

	return sfx_id;
}

void RemoveAttachment(int m_id, int sfx_id, bool wantStateChange = true) {
	if(m_id < 0)
		return;
	auto attachment_data = GetMonsterAttachmentsUsed(m_id);
	int temp = attachment_data.val;
	int id_count = 0;
	int base = DND_MONSTER_ATTACHMENT_TID_BEGIN + m_id * DND_MAX_MONSTER_ATTACHMENTS;

	while(temp) {
		if((temp & 1) && id_count == sfx_id) {
			if(wantStateChange)
				SetActorState(sfx_id + base, "Disappear");
			attachment_data.val &= ~(1 << sfx_id);
			break;
		}
		++id_count;
		temp >>= 1;
	}
}

Script "DnD Remove Monster Attachment" (int tid, int sfx_id) CLIENTSIDE {
	RemoveAttachment(GetAttachmentSlot(tid), sfx_id);
	SetResultValue(0);
}

// The tid of attachment i on monster m.
int MonsterAttachmentTID(int m, int i) {
	return DND_MONSTER_ATTACHMENT_TID_BEGIN + GetAttachmentSlot(m) * DND_MAX_MONSTER_ATTACHMENTS + i;
}

// This side's attachment of class cls on monster m, or -1: found by class, so no side needs another's ids.
int FindMonsterAttachment(int m, str cls) {
	int slot = GetAttachmentSlot(m), i;
	if(slot < 0)
		return -1;
	int used = GetMonsterAttachmentsUsed(slot).val;
	for(i = 0; i < DND_MAX_MONSTER_ATTACHMENTS; ++i)
		if((used & (1 << i)) && CheckActorClass(MonsterAttachmentTID(m, i), cls))
			return i;
	return -1;
}

Script "DnD Remove Blind FX Count" (void) CLIENTSIDE {
	SetActivatorToTarget(0);
	
	int this = ActivatorTID();
	RemoveAttachment(GetAttachmentSlot(this), CheckInventory("DnD_BlindFXToRemove") - 1, false);
	SetInventory("DnD_BlindFXToRemove", 0);
	SetResultValue(0);
}

// A pet's attachment leaving on its own hands back its bit, read from its tid, and drops the tid for the next one.
// Pet slots only: a monster's death walks its bits in DisposeAttachments, and a release mid-walk would shift them.
Script "DnD Release Attachment CS" (void) CLIENTSIDE {
	int t = ActivatorTID() - DND_MONSTER_ATTACHMENT_TID_BEGIN;
	if(t >= DND_MAX_MONSTERS * DND_MAX_MONSTER_ATTACHMENTS && t < DND_MAX_ATTACHMENT_SLOTS * DND_MAX_MONSTER_ATTACHMENTS) {
		RemoveAttachment(t / DND_MAX_MONSTER_ATTACHMENTS, t % DND_MAX_MONSTER_ATTACHMENTS, false);
		Thing_ChangeTID(0, 0);
	}
	SetResultValue(0);
}

// ---- player attachments -------------------------------------------------------------------------
//
// Deliberately NOT the monster system above. That one hands out tids from a band and tracks them in
// a bitfield, which works because a monster tid means the same thing on both sides. A PLAYER tid is
// assigned server side only, so a client cannot resolve one and nothing clientside could aim a warp
// at it.
//
// So a player attachment is carried as INVENTORY instead. Inventory crosses the network on its own,
// the marker is spawned by the player's OWN decorate on every machine that has it, and the effect
// tears itself down when the marker goes. No tid band, no bitfield, nothing per side to keep in step.
enum {
	DND_PLAYERFX_ANGERAURA,
	DND_PLAYERFX_HEATSHIELD,
	DND_PLAYERFX_BOILINGBLOOD,
	DND_PLAYERFX_IMMOLATION,
	DND_PLAYERFX_ALLYLOCK,
	DND_PLAYERFX_RIGHTEOUSFIRE,
	DND_PLAYERFX_HATREDAURA,
	DND_PLAYERFX_SHIVERINGARMOR,
	DND_PLAYERFX_WRATHAURA,
	DND_PLAYERFX_AGONYAURA,
	DND_PLAYERFX_VAMPIRISMAURA,
	DND_PLAYERFX_HOLYPRAYERSAURA,
	DND_PLAYERFX_EMPOWERINGFAITHAURA,
	DND_PLAYERFX_HASTEAURA,
	DND_PLAYERFX_PURITYAURA,
	DND_PLAYERFX_ARCANERYAURA,
	DND_PLAYERFX_MIGHTAURA,
	DND_PLAYERFX_BLESSEDAIMAURA,
	DND_PLAYERFX_IRONMAIDENAURA,
	DND_PLAYERFX_CONVICTIONAURA,
	DND_PLAYERFX_INVIGORATE,
	DND_PLAYERFX_ENCHANTWEAPON,
	DND_PLAYERFX_ENERGARMOR,
	DND_PLAYERFX_RIGHTEOUSCAUSE,
	DND_PLAYERFX_ASCENSION,
	DND_PLAYERFX_ETHEREAL,
	DND_PLAYERFX_DISINTEGRATE,
	DND_PLAYERFX_DISINTEGRATERAY,
	DND_PLAYERFX_BARRAGE,
	DND_PLAYERFX_COUNT
};

// How far out to either side a paired attachment sits, past a player's own 16 unit radius.
#define DND_PLAYERFX_SIDEDIST 24.0

// The item whose presence IS the attachment. The FX watches it and stops when it goes.
str GetPlayerAttachmentMarker(int which) {
	switch(which) {
		case DND_PLAYERFX_ANGERAURA: return "DnD_AngerAuraActive";
		// Owned by the spell, not by this system: the rank stamp already marks exactly when the
		// shield is up, and on the WEARER rather than the caster.
		case DND_PLAYERFX_HEATSHIELD: return "DnD_HeatShieldRank";
		case DND_PLAYERFX_BOILINGBLOOD: return "DnD_BoilingBloodActive";
		case DND_PLAYERFX_IMMOLATION: return "DnD_ImmolationActive";
		case DND_PLAYERFX_ALLYLOCK: return "DnD_AllyLockActive";
		case DND_PLAYERFX_RIGHTEOUSFIRE: return "DnD_RighteousFireActive";
		case DND_PLAYERFX_HATREDAURA: return "DnD_HatredAuraActive";
		case DND_PLAYERFX_SHIVERINGARMOR: return "DnD_ShiveringArmorChance";
		case DND_PLAYERFX_WRATHAURA: return "DnD_WrathAuraActive";
		case DND_PLAYERFX_AGONYAURA: return "DnD_AgonyAuraActive";
		case DND_PLAYERFX_VAMPIRISMAURA: return "DnD_VampirismAuraActive";
		case DND_PLAYERFX_HOLYPRAYERSAURA: return "DnD_HolyPrayersAuraActive";
		case DND_PLAYERFX_EMPOWERINGFAITHAURA: return "DnD_EmpoweringFaithAuraActive";
		case DND_PLAYERFX_HASTEAURA: return "DnD_HasteAuraActive";
		case DND_PLAYERFX_PURITYAURA: return "DnD_PurityAuraActive";
		case DND_PLAYERFX_ARCANERYAURA: return "DnD_ArcaneryAuraActive";
		case DND_PLAYERFX_MIGHTAURA: return "DnD_MightAuraActive";
		case DND_PLAYERFX_BLESSEDAIMAURA: return "DnD_BlessedAimAuraActive";
		case DND_PLAYERFX_IRONMAIDENAURA: return "DnD_IronMaidenAuraActive";
		case DND_PLAYERFX_CONVICTIONAURA: return "DnD_ConvictionAuraActive";
		case DND_PLAYERFX_INVIGORATE: return "DnD_InvigorateActive";
		case DND_PLAYERFX_ENCHANTWEAPON: return "DnD_EnchantWeaponActive";
		case DND_PLAYERFX_ENERGARMOR: return "DnD_EnergArmorActive";
		case DND_PLAYERFX_RIGHTEOUSCAUSE: return "DnD_RighteousCauseActive";
		case DND_PLAYERFX_ASCENSION: return "DnD_AscensionActive";
		case DND_PLAYERFX_ETHEREAL: return "DnD_EtherealActive";
		case DND_PLAYERFX_DISINTEGRATE: return "DnD_DisintegrateActive";
		case DND_PLAYERFX_DISINTEGRATERAY: return "DnD_DisintegrateRayActive";
		case DND_PLAYERFX_BARRAGE: return "DnD_BarrageActive";
	}
	return "";
}

// The token that spawns it. A DnD_Activator, so giving it runs its Pickup state and nothing lingers.
str GetPlayerAttachmentSpawner(int which) {
	switch(which) {
		case DND_PLAYERFX_ANGERAURA: return "Spell_AngerAura_FXSpawner";
		case DND_PLAYERFX_HEATSHIELD: return "Spell_HeatShield_FXSpawner";
		case DND_PLAYERFX_BOILINGBLOOD: return "Spell_BoilingBlood_FXSpawner";
		case DND_PLAYERFX_IMMOLATION: return "Spell_Immolation_FXSpawner";
		case DND_PLAYERFX_ALLYLOCK: return "Spell_AllyLock_FXSpawner";
		case DND_PLAYERFX_RIGHTEOUSFIRE: return "Spell_RighteousFire_FXSpawner";
		case DND_PLAYERFX_HATREDAURA: return "Spell_HatredAura_FXSpawner";
		case DND_PLAYERFX_SHIVERINGARMOR: return "Spell_ShiveringArmor_FXSpawner";
		case DND_PLAYERFX_WRATHAURA: return "Spell_WrathAura_FXSpawner";
		case DND_PLAYERFX_AGONYAURA: return "Spell_AgonyAura_FXSpawner";
		case DND_PLAYERFX_VAMPIRISMAURA: return "Spell_VampirismAura_FXSpawner";
		case DND_PLAYERFX_HOLYPRAYERSAURA: return "Spell_HolyPrayersAura_FXSpawner";
		case DND_PLAYERFX_EMPOWERINGFAITHAURA: return "Spell_EmpoweringFaithAura_FXSpawner";
		case DND_PLAYERFX_HASTEAURA: return "Spell_HasteAura_FXSpawner";
		case DND_PLAYERFX_PURITYAURA: return "Spell_PurityAura_FXSpawner";
		case DND_PLAYERFX_ARCANERYAURA: return "Spell_ArcaneryAura_FXSpawner";
		case DND_PLAYERFX_MIGHTAURA: return "Spell_MightAura_FXSpawner";
		case DND_PLAYERFX_BLESSEDAIMAURA: return "Spell_BlessedAimAura_FXSpawner";
		case DND_PLAYERFX_IRONMAIDENAURA: return "Spell_IronMaidenAura_FXSpawner";
		case DND_PLAYERFX_CONVICTIONAURA: return "Spell_ConvictionAura_FXSpawner";
		case DND_PLAYERFX_INVIGORATE: return "Spell_Invigorate_FXSpawner";
		case DND_PLAYERFX_ENCHANTWEAPON: return "Spell_EnchantWeapon_FXSpawner";
		case DND_PLAYERFX_ENERGARMOR: return "Spell_EnergArmor_FXSpawner";
		case DND_PLAYERFX_RIGHTEOUSCAUSE: return "Spell_RighteousCause_FXSpawner";
		case DND_PLAYERFX_ASCENSION: return "Spell_Ascension_FXSpawner";
		case DND_PLAYERFX_ETHEREAL: return "Spell_Ethereal_FXSpawner";
		case DND_PLAYERFX_DISINTEGRATE: return "Spell_Disintegrate_FXSpawner";
		case DND_PLAYERFX_DISINTEGRATERAY: return "Spell_DisintegrateRay_FXSpawner";
		case DND_PLAYERFX_BARRAGE: return "Spell_ArcaneBarrage_FXSpawner";
	}
	return "";
}

str GetPlayerAttachmentFX(int which) {
	switch(which) {
		case DND_PLAYERFX_ANGERAURA: return "Spell_AngerAuraFX";
		case DND_PLAYERFX_HEATSHIELD: return "Spell_HeatShieldFX";
		case DND_PLAYERFX_BOILINGBLOOD: return "Spell_BoilingBloodFX";
		case DND_PLAYERFX_IMMOLATION: return "Spell_ImmolationFX";
		case DND_PLAYERFX_ALLYLOCK: return "Spell_AllyLockFX";
		case DND_PLAYERFX_RIGHTEOUSFIRE: return "Spell_RighteousFireFX";
		case DND_PLAYERFX_HATREDAURA: return "Spell_HatredAuraFX";
		case DND_PLAYERFX_SHIVERINGARMOR: return "Spell_ShiveringArmorFX";
		case DND_PLAYERFX_WRATHAURA: return "Spell_WrathAuraFX";
		case DND_PLAYERFX_AGONYAURA: return "Spell_AgonyAuraFX";
		case DND_PLAYERFX_VAMPIRISMAURA: return "Spell_VampirismAuraFX";
		case DND_PLAYERFX_HOLYPRAYERSAURA: return "Spell_HolyPrayersAuraFX";
		case DND_PLAYERFX_EMPOWERINGFAITHAURA: return "Spell_EmpoweringFaithAuraFX";
		case DND_PLAYERFX_HASTEAURA: return "Spell_HasteAuraFX";
		case DND_PLAYERFX_PURITYAURA: return "Spell_PurityAuraFX";
		case DND_PLAYERFX_ARCANERYAURA: return "Spell_ArcaneryAuraFX";
		case DND_PLAYERFX_MIGHTAURA: return "Spell_MightAuraFX";
		case DND_PLAYERFX_BLESSEDAIMAURA: return "Spell_BlessedAimAuraFX";
		case DND_PLAYERFX_IRONMAIDENAURA: return "Spell_IronMaidenAuraFX";
		case DND_PLAYERFX_CONVICTIONAURA: return "Spell_ConvictionAuraFX";
		case DND_PLAYERFX_INVIGORATE: return "Spell_InvigorateFX";
		case DND_PLAYERFX_ENCHANTWEAPON: return "Spell_EnchantWeaponFX";
		case DND_PLAYERFX_ENERGARMOR: return "Spell_EnergArmorFX";
		case DND_PLAYERFX_RIGHTEOUSCAUSE: return "Spell_RighteousCauseFX";
		case DND_PLAYERFX_ASCENSION: return "Spell_AscensionFX";
		case DND_PLAYERFX_ETHEREAL: return "Spell_EtherealFX";
		case DND_PLAYERFX_DISINTEGRATE: return "Spell_DisintegrateFX";
		case DND_PLAYERFX_DISINTEGRATERAY: return "Spell_DisintegrateRayFX";
		case DND_PLAYERFX_BARRAGE: return "Spell_ArcaneBarrageFX";
	}
	return "";
}

// How many copies, and whether they sit to either side. One is the default -- an aura is a single
// thing under the player; Heat Shield is a pair, one on each flank.
int GetPlayerAttachmentSides(int which) {
	switch(which) {
		case DND_PLAYERFX_HEATSHIELD: return 2;
		case DND_PLAYERFX_SHIVERINGARMOR: return 2;
	}
	return 1;
}

// Aura rings draw a fixed 144 units whatever their reach; only the buffs follow the scaled radius.
bool IsFixedSizeAttachment(int which) {
	return which == DND_PLAYERFX_ANGERAURA || which == DND_PLAYERFX_HATREDAURA || which == DND_PLAYERFX_WRATHAURA ||
		which == DND_PLAYERFX_AGONYAURA || which == DND_PLAYERFX_VAMPIRISMAURA ||
		(which >= DND_PLAYERFX_HOLYPRAYERSAURA && which <= DND_PLAYERFX_CONVICTIONAURA) || which == DND_PLAYERFX_INVIGORATE ||
		which == DND_PLAYERFX_ENCHANTWEAPON || which == DND_PLAYERFX_ENERGARMOR ||
		which == DND_PLAYERFX_RIGHTEOUSCAUSE || which == DND_PLAYERFX_ASCENSION ||
		which == DND_PLAYERFX_ETHEREAL || which == DND_PLAYERFX_DISINTEGRATE || which == DND_PLAYERFX_DISINTEGRATERAY || which == DND_PLAYERFX_BARRAGE;
}

// Polled by the aura rings: dnd_hideauras hides them on this machine alone.
Script "DnD Auras Hidden" (void) CLIENTSIDE {
	SetResultValue(GetCVar("dnd_hideauras"));
}

// Called BY the token's Pickup state, so the activator is the player wearing it. Built exactly like
// "DnD Wanderer Return Circle", which is the one player attached aura in the mod known to work:
// spawn onto a scratch tid, point it at the owner, release the tid.
//
// It must be reached with ACS_NamedExecuteWithResult. That call runs inline and keeps the actor as
// activator; ACS_NamedExecuteAlways starts a detached script and the activator is lost, which is
// exactly how this fails -- ActivatorTID() comes back 0 and the aura is pointed at nothing.
Script "DnD Spawn Player Aura" (int which) CLIENTSIDE {
	int tid = ActivatorTID();
	str fx = GetPlayerAttachmentFX(which);
	if(!tid || fx == "") {
		SetResultValue(0);
		Terminate;
	}

	// Offsets ride APROP_MASS and APROP_SCORE rather than user vars, the same way the monster
	// attachments carry theirs -- DECORATE reads them straight out of A_Warp.
	int zoff = GetActorProperty(tid, APROP_HEIGHT) >> 1;
	int pnum = PlayerNumber();
	int sides = GetPlayerAttachmentSides(which);
	int i, side, f = 1.0;

	// Grown by the caster's area modifiers, off whatever scale the actor declares in DECORATE, so the
	// art keeps its own size and this only multiplies it. Passing 1.0 as the radius makes
	// ScalePlayerAoERadius hand back the factor itself rather than a distance.
	if(pnum >= 0 && !IsFixedSizeAttachment(which)) {
		f = ScalePlayerAoERadius(pnum, 1.0, DND_AOESRC_NONWEAPON);

		// And by how far the spell's own radius has outgrown the base the art was drawn for.
		// Through a named script because this file expands before the spell headers.
		f = FixedMul(f, ACS_NamedExecuteWithResult("DnD Aura Radius Factor", which));
	}

	for(i = 0; i < sides; ++i) {
		if(!SpawnForced(fx, GetActorX(tid), GetActorY(tid), GetActorZ(tid), DND_PLAYERAURA_TID, 0))
			continue;

		SetActivator(DND_PLAYERAURA_TID);
		SetPointer(AAPTR_TARGET, tid);
		SetActorProperty(DND_PLAYERAURA_TID, APROP_TARGETTID, tid);

		// A single attachment sits centred; a pair is pushed out to either flank.
		side = 0;
		if(sides > 1)
			side = i ? -DND_PLAYERFX_SIDEDIST : DND_PLAYERFX_SIDEDIST;

		SetActorProperty(DND_PLAYERAURA_TID, APROP_MASS, zoff >> 16);
		SetActorProperty(DND_PLAYERAURA_TID, APROP_SCORE, side >> 16);

		if(f != 1.0) {
			SetActorProperty(DND_PLAYERAURA_TID, APROP_SCALEX,
				FixedMul(GetActorProperty(DND_PLAYERAURA_TID, APROP_SCALEX), f));
			SetActorProperty(DND_PLAYERAURA_TID, APROP_SCALEY,
				FixedMul(GetActorProperty(DND_PLAYERAURA_TID, APROP_SCALEY), f));
		}

		// Released straight away -- the next copy takes the same scratch tid.
		Thing_ChangeTID(0, 0);
		SetActivator(tid);
	}

	SetResultValue(0);
}

// For an attachment whose marker belongs to the spell rather than to this system. Nothing here
// writes the marker -- the caller has already decided the effect is up, and the FX watches it.
void RaisePlayerAttachment(int pnum, int which) {
	GiveActorInventory(pnum + P_TIDSTART, GetPlayerAttachmentSpawner(which), 1);
}

// Idempotent both ways, so it can be called every tick from whatever already knows the state.
void SetPlayerAttachment(int pnum, int which, bool on) {
	int ptid = pnum + P_TIDSTART;
	str marker = GetPlayerAttachmentMarker(which);
	if(marker == "")
		return;

	if(!on) {
		TakeActorInventory(ptid, marker, 1);
		return;
	}

	// Already up. Re-issuing the token would stack a second effect on one marker.
	if(CheckActorInventory(ptid, marker))
		return;

	GiveActorInventory(ptid, marker, 1);
	GiveActorInventory(ptid, GetPlayerAttachmentSpawner(which), 1);
}

// A marker is inventory, so it outlives the map or body its effect died with, and "already up" would then block a new
// one: drop the markers this system owns. Heat Shield's and Shivering Armor's are their spells' own state.
void ClearPlayerAttachmentMarkers(int pnum) {
	for(int i = 0; i < DND_PLAYERFX_COUNT; ++i)
		if(i != DND_PLAYERFX_HEATSHIELD && i != DND_PLAYERFX_SHIVERINGARMOR)
			SetPlayerAttachment(pnum, i, false);
}

// When a monster is killed this is called to do cleanup
void DisposeAttachments(int m_id) {
	if(m_id < 0)
		return;
	auto attachment_data = GetMonsterAttachmentsUsed(m_id);
	// if theres any attachment
	//Log(s:" attachment used? ", d:attachment_data.val, s: " ", d:m_id);
	if(attachment_data.val) {
		int count = 0;
		int base = DND_MONSTER_ATTACHMENT_TID_BEGIN + m_id * DND_MAX_MONSTER_ATTACHMENTS;
		while(attachment_data.val) {
			if(attachment_data.val & 1)
				SetActorState(count + base, "Disappear");

			attachment_data.val >>= 1;
			++count;
		}
	}
}

#endif