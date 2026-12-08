#pragma once

#include <cstdint>

/**
 * Name: Elden Ring
 * Source: Team Hexinton v8.0.5 (PC)
 * Literal AOB patterns extracted from CheatEntry assembler scripts.
 * Scan matches are not necessarily function entries or patch addresses.
 * Relative resolution: match + signed int32 at match + Offset + Additional.
 * Wildcards: ? per nibble; ?? per byte.
*/

namespace HEXINTON
{
	namespace Signatures
	{
		struct Signature
		{
			const char* Pattern;
			int32_t Offset;
			int32_t Additional;
			bool Relative;
		};

		namespace Globals
		{
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldChrMan = { "48 8B 05 ?? ?? ?? ?? 48 85 C0 74 0F 48 39 88", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature GameDataMan = { "48 8B 05 ?? ?? ?? ?? 48 85 C0 74 05 48 8B 40 58 C3 C3", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature NetManImp = { "48 8B 05 ?? ?? ?? ?? 80 78 ?? 00 ?? ?? 48 8D 9F ?? ?? ?? ?? 48 8B 03", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature CSRegulationManagerImp = { "48 8B 0D ?? ?? ?? ?? 48 85 C9 74 0B 4C 8B C0 48 8B D7", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature PARAM = { "48 8B 0D ?? ?? ?? ?? 48 85 C9 0F 84 ?? ?? ?? ?? 45 33 C0 BA 8E 00 00 00", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature EventFlagMan = { "48 8B 3D ?? ?? ?? ?? 48 85 FF ?? ?? 32 C0 E9", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature FieldArea = { "48 8B 0D ?? ?? ?? ?? 48 ?? ?? ?? 44 0F B6 61 ?? E8 ?? ?? ?? ?? 48 63 87 ?? ?? ?? ?? 48 ?? ?? ?? 48 85 C0", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature MapItemMan = { "48 8B 0D ?? ?? ?? ?? C7 44 24 50 FF FF FF FF C7 45 A0 FF FF FF FF 48 85 C9 75 2E", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature CSFlipper = { "48 8B 0D ?? ?? ?? ?? 80 BB D7 00 00 00 00 0F 84 CE 00 00 00 48 85 C9 75 2E", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature GameMan = { "48 8B 05 ?? ?? ?? ?? 80 B8 ?? ?? ?? ?? 0D 0F 94 C0 C3", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature CSLuaEventManager = { "48 8B 05 ?? ?? ?? ?? 48 85 C0 74 ?? 41 BE 01 00 00 00 44 89 75", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature hudngaddr = { "8B 7B 64 48 85 C9", -4, 0, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature DamageCtrl = { "48 8B 05 ?? ?? ?? ?? 49 8B D9 49 8B F8 48 8B F2 48 85 C0 75 2E", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature MapLight = { "48 8B FA 0F 28 05 ?? ?? ?? ?? 48 8B D9 66 0F 7F 45 C7", 6, 10, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature CHR_DBG_FLAGS = { "80 3D ?? ?? ?? ?? 00 0F 85 ?? ?? ?? ?? 32 C0 48", 2, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature CHR_DBG = { "48 8B 05 ?? ?? ?? ?? 41 83 FF 02 ?? ?? 48 85 C0", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature EmkSystem = { "48 8B 05 ?? ?? ?? ?? 4C 8B 74 24 ?? 48 8B 7C 24 ?? 48 8B 74 24 ?? 48", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature MsbPointMan = { "48 8B 0D ?? ?? ?? ?? 41 B0 01 BA 23 00 00 00 E8 ?? ?? ?? ?? 84 C0", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldMapMan = { "48 8B 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 0F B6 5D 90 84 C0 41 0F 44 DD", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldHitMan = { "48 8B 05 ?? ?? ?? ?? 48 8D 4C 24 ?? 48 89 4C 24 ?? 0F 10 44 24 70", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldNaviMeshManager = { "48 8B 0D ?? ?? ?? ?? 0F B6 84 24 ?? ?? ?? ?? 4C 8D 8C 24 ?? ?? ?? ?? F3 0F 10 05", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldGeomMan = { "4C 39 3D ?? ?? ?? ?? 0F 84 ?? ?? ?? ?? 4C 89 60 ?? 41 83 CC FF 4C 89 70 ?? 0F 29 ?? ?? 44 0F 29 ?? ?? F3", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldTalkMan = { "48 8B 05 ?? ?? ?? ?? F3 0F 10 88 ?? ?? ?? ?? 0F 57 C0 48 8B 47", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldWaypointMan = { "48 8B 35 ?? ?? ?? ?? 49 8B 06 48 8B FE 48 8B D8", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldObjActMan = { "48 8B 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 8B 5F ?? 48 89 5F ?? 48 8B 6C 24 ??", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldSfxMan = { "48 8B 05 ?? ?? ?? ?? 48 8D 4D 98 48 89 4C 24 60", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldSoundMan = { "48 8B 05 ?? ?? ?? ?? 48 8D 4D 30 48 89 4C 24 38 0F 10", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldAiMan = { "48 8B 0D ?? ?? ?? ?? 4C 8D 44 24 38 B2 07 E8 ?? ?? ?? ?? C7", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldAreaWeather = { "48 8B 15 ?? ?? ?? ?? 32 C0 48 85 D2 ?? ?? 8B 82", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature WorldAreaTime = { "48 8B 05 ?? ?? ?? ?? 48 85 C0 ?? ?? C6 40 ?? 01 48 8B 05", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature ChrSpawnCmpAddr = { "80 3D ?? ?? ?? ?? 00 0F 28 F0 74 ?? 0F 57 C9", 2, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature Bullet_Man = { "48 8B 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 8D 44 24 ?? 48 89 44 24 ?? 48 89 7C 24 ?? C7 44 24 ?? ?? ?? ?? ?? 48", 3, 7, true };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature CsDlc = { "48 83 3D ?? ?? ?? ?? 00 75 27 48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 4C 8B C8 4C 8D 05 ?? ?? ?? ?? BA B4 00 00 00 48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? C6 40 42 01 BA 01 00 00 00 41 B8 F4 01 00 00 48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? EB 02", 3, 8, true };
		}

		namespace Scans
		{
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature InventoryAccessor = { "44 8B 61 1C 41 8B FC C1 EF 07 40 80 E7 01 41 C1 EC 08 41 80 E4 01 48 8B 0D", 0, 0, false };
			// [ Enable ] | CT ID: 1337092247
			static constexpr Signature AddItemFunc = { "40 55 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 70 FF FF FF 48 81 EC 90 01 00 00 48 C7 45 C8 FE FF FF FF 48 89 9C 24 D8 01 00 00 48 8B 05", 0, 0, false };
			// Add Runes | CT ID: 1337192510
			static constexpr Signature AddSoul_Call = { "44 8B 49 6C 45 33 DB", 0, 0, false };
			// Rune Multiplier  | CT ID: 1337309228
			static constexpr Signature rune_multiplier = { "F3 0F 59 C1 F3 0F 2C F8 48 8B 8B", 0, 0, false };
			// Selected Weapon | CT ID: 26311
			static constexpr Signature getWeapon = { "0F B7 ?? ?? ?? ?? ?? E9 ?? ?? ?? ?? 4D ?? ?? 48 8D ?? ?? 48 8B ?? E8 ?? ?? ?? ?? 4C", 0, 0, false };
			// Selected Armor | CT ID: 1337193223
			static constexpr Signature armor = { "F3 0F 10 50 ?? EB ?? 0F 57 D2", 0, 0, false };
			// Selected Item | CT ID: 1337209946
			static constexpr Signature getSelectedItem = { "78 ?? 8B D0 48 8B CB 48 83 C4 20 5B", 0, 0, false };
			// Make Everything Discardable 4 | CT ID: 1987705399
			static constexpr Signature INJECT = { "?? ?? 50 49 C0 EA 03", 0, 0, false };
			// Inventory Editor | CT ID: 83062
			static constexpr Signature InventoryAccessor_2 = { "8B C3 2B C1 48 8D 0C ?? 48 8B 47 ?? 48 8D 0C ?? E8 ?? ?? ?? ?? 85 C0 0F 45 DE 48 8B 7C 24 ?? 8B C3 48 8B 5C 24 ?? 48 83 C4 20 5E C3", 0, 0, false };
			// AddInventoryEquip | CT ID: 1337102248
			static constexpr Signature Item_AddCall_ = { "40 55 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 48 C7 45 C8 ?? ?? ?? ?? 48 89 9C 24 ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4 48 89 85 ?? ?? ?? ?? 44 89 4C 24 ?? 4D 8B F8", 0, 0, false };
			// Uncap Stats | CT ID: 1337309152
			static constexpr Signature tupo99 = { "BA 63 00 00 00 8B 83 88 02 00 00 8B CA 3B C2 44 8B DA 8B F2 8B EA 0F 4C C8 8B FA", 0, 0, false };
			// Perform Gestures | CT ID: 77344
			static constexpr Signature PlayGesture = { "40 57 48 83 EC 20 48 8B 05 ?? ?? ?? ?? 48 8B F9 48 85 C0 75 2E 48 8D 0D", 0, 0, false };
			// Add_Gesture | CT ID: 1337102522
			static constexpr Signature GestureAddCall = { "40 55 56 57 48 83 EC 70 48 C7 44 24 50 FE FF FF FF 48 89 9C 24", 0, 0, false };
			// CSWindow Singleton Resolver | CT ID: 1987707064
			static constexpr Signature CSWindowFinder = { "8D 50 08 B9 28 27 00 00 E8 ?? ?? ?? ?? 48 89 44 24 60 48 85 C0 74 0E 48 8D 55 A0 48 8B C8 E8 ?? ?? ?? ?? EB 03 48 8B C6 48 89 05 ?? ?? ?? ??", 0, 0, false };
			// Activate All Summoning Pools  | CT ID: 1337291933
			static constexpr Signature EventFlag_C1 = { "48 89 5C 24 08 48 89 74 24 18 57 48 83 EC 30 48 8B DA 41 0F B6 F8 8B 12 48 8B F1 85 D2 0F 84 ?? ?? ?? ??", 0, 0, false };
			// Show All Graces | CT ID: 1337272085
			static constexpr Signature Finder = { "0F B6 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 44 8B E0", 0, 0, false };
			// Complete Varre Questline | CT ID: 201
			static constexpr Signature bmjrq = { "44 84 04 01 41 0F 95 C1", 0, 0, false };
			// Show All Buildings on Map | CT ID: 190
			static constexpr Signature lsxsjz = { "84 C0 75 05 40 32 F6 EB 04 41 0F B6 F6 41 84 DE", 0, 0, false };
			// Free Crafting and Weapon Upgrading | CT ID: 1337257034
			static constexpr Signature craftitem = { "0F 4F F8 48 83 C3", 0, 0, false };
			// Free Crafting and Weapon Upgrading | CT ID: 1337257034
			static constexpr Signature smith_rune_cost = { "83 38 ?? 4C 0F 4F C0", 0, 0, false };
			// Free Crafting and Weapon Upgrading | CT ID: 1337257034
			static constexpr Signature no_smith_cost = { "8B 7B 0C 48 8B C8", 0, 0, false };
			// Free Crafting and Weapon Upgrading | CT ID: 1337257034
			static constexpr Signature free_craft_mat = { "0F B7 50 ?? 66 3B CA 77", 0, 0, false };
			// Merchants Sells Everything For 1 Rune | CT ID: 1337257033
			static constexpr Signature runecost = { "8B 4E ?? 45 33 C0 41 8B 41", 0, 0, false };
			// Cracked Pots/Ritual Pots Hack (experimental-Back up save) | CT ID: 1337257035
			static constexpr Signature cracked_pots = { "01 83 ?? ?? ?? ?? EB ?? E8", 0, 0, false };
			// Cracked Pots/Ritual Pots Hack (experimental-Back up save) | CT ID: 1337257035
			static constexpr Signature cracked_pot_two = { "8B 84 81 88 00 00 00 C3", 0, 0, false };
			// Cracked Pots/Ritual Pots Hack (experimental-Back up save) | CT ID: 1337257035
			static constexpr Signature crack_pot_three = { "2B D8 44 8B C3 BA", 0, 0, false };
			// Drop Rate/Discovery Multiplier (Can Change Default in Script) v1 | CT ID: 1337092200
			static constexpr Signature Treasuredroprate = { "41 0F 28 F8 48 85 D2", 0, 0, false };
			// Materials Gained Multiplier (Must have at least one, Then will Multiply others when picked up) | CT ID: 1337257036
			static constexpr Signature gained_mat = { "41 8D 40 ?? 89 87", 0, 0, false };
			// No Runes Loss on Death | CT ID: 1337092232
			static constexpr Signature loserunes = { "48 8B D3 E8 ?? ?? ?? ?? 48 8B 5C 24 20 32 C0 48 83 C4 28 C3", 0, 0, false };
			// Ignore Weapon Stat Requirements | CT ID: 1337257018
			static constexpr Signature requirements = { "44 0F B6 80 ?? ?? ?? ?? 8B D3 E8 ?? ?? ?? ?? E9 ?? ?? ?? ?? 81 FB ?? ?? ?? ?? 75 ?? 4D 8B C7 48 8D 55 ?? 48 8B CF E8 ?? ?? ?? ?? 48 8B 45 ?? 49 8B CE 48 85 C0 0F 84 ?? ?? ?? ?? 44 0F B6 80 ?? ?? ?? ?? 8B D3 E8 ?? ?? ?? ?? E9 ?? ?? ?? ?? 81 FB ?? ?? ?? ?? 75 ?? 4D 8B C7 48 8D 55 ?? 48 8B CF E8 ?? ?? ?? ?? 48 8B 45 ?? 49 8B CE 48 85 C0 0F 84 ?? ?? ?? ?? 44 0F B6 80 ?? ?? ?? ?? 8B D3 E8 ?? ?? ?? ?? E9 ?? ?? ?? ?? 81 FB ?? ?? ?? ?? 75 ?? 4D 8B C7 48 8D 55 ?? 48 8B CF E8 ?? ?? ?? ?? 48 8B 45 ?? 49 8B CE 48 85 C0 0F 84 ?? ?? ?? ?? 44 0F B6 80 ?? ?? ?? ?? 8B D3 E8 ?? ?? ?? ?? E9 ?? ?? ?? ?? 81 FB ?? ?? ?? ?? 75 ?? 4D 8B C7 48 8D 55 ?? 48 8B CF E8 ?? ?? ?? ?? 48 8B 45 ?? 49 8B CE", 0, 0, false };
			// No Spell Requirements + All spells take only 1 Slot | CT ID: 1337257019
			static constexpr Signature spell_req = { "44 0F B6 68 ?? 45 0F B6 C5 BA ?? ?? ?? ?? E9 ?? ?? ?? ?? 81 FB ?? ?? ?? ?? 75 ?? 48 8D 4C 24", 0, 0, false };
			// Map In Combat | CT ID: 1987705391
			static constexpr Signature MapInCombat1 = { "E8 ?? ?? ?? ?? 84 C0 75 ?? 38 83 CC 00 00 00", 0, 0, false };
			// Map In Combat | CT ID: 1987705391
			static constexpr Signature MapInCombat2 = { "74 2E C7 45 50 58 02 00 00 C7 45 54 02 00 00 00 C7 45 58 01 00 00 00", 0, 0, false };
			// Set flask level | CT ID: 1337271259
			static constexpr Signature ActivateBonfire = { "88 4C ?? ?? 53 ?? 83 EC ?? C6 44 ?? ?? 63 C6 44 ?? ?? 01 80 F9 01", 0, 0, false };
			// Set flask level | CT ID: 1337271259
			static constexpr Signature ReplaceTool = { "?? 0F B6 F1 ?? 8B D8 ?? 8B F9 81 E2 FF FF FF 0F 0F BA EA ?? 89 54 ?? ?? ?? 81 C1", 0, 0, false };
			// Add charge to flask | CT ID: 1337271279
			static constexpr Signature estusAllocationUpdateAddr = { "?? 8B ?? ?? ?? ?? ?? ?? 8B C1 ?? 8B ?? ?? ?? 85 C9 74 ?? ?? 85 C0 74 ?? ?? 83 F8 01 75 ?? 0F B6", 0, 0, false };
			// NoHitbox+ReflectAttack | CT ID: 1337251122
			static constexpr Signature WorldChrManFinder = { "48 8B FA 0F 11 41 70 48 8B 05", 0, 0, false };
			// NoHitbox+ReflectAttack | CT ID: 1337251122
			static constexpr Signature OnAttack = { "45 0F B6 CE 4C 8B C3 48 8B D6 48 8B CF E8", 0, 0, false };
			// Unlimited Wondrous Physick | CT ID: 1337257013
			static constexpr Signature buffsj = { "F3 0F 11 43 ?? 48 8D 4B ?? E8 ?? ?? ?? ?? 80 63", 0, 0, false };
			// No Weight | CT ID: 1337095357
			static constexpr Signature weighttwo = { "FF C3 83 FB ?? 7C ?? 4C 8D 5C 24", 0, 0, false };
			// ApplyEffect | CT ID: 1337214603
			static constexpr Signature ApplyEffectAOBFecth = { "48 89 6C 24 10 48 89 74 24 18 57 41 56 41 57 48 83 EC 60 0F B6 84 24 B0 00 00 00 49 8B F1 88 44 24 20 4D 8B F0 8B EA 4C 8B F9 E8 ?? ?? ?? ?? 84 C0 0F 84 ?? ?? ?? ?? 48 83 CF FF 48 89 9C 24 80 00 00 00 48 8B DF", 0, 0, false };
			// Easy Parry (Makes it easier to Parry) | CT ID: 1337257009
			static constexpr Signature tanfanpanding = { "4C 89 61 ?? C1 E0 ?? 09 81 ?? ?? ?? ?? 0F 10 05", 0, 0, false };
			// Easy Parry (Makes it easier to Parry) | CT ID: 1337257009
			static constexpr Signature tanfan = { "49 8B 8E ?? ?? ?? ?? 48 8B 41 ?? F6 40", 0, 0, false };
			// Global Parry | CT ID: 1337251121
			static constexpr Signature finder = { "0F B6 1D ?? ?? ?? ?? 48 8B 86 90 01 00 00 48 8B 48 08 48 8B 41 40 48 C1 E8 24 A8 01 74 09", 0, 0, false };
			// AutoParry | CT ID: 1337258089
			static constexpr Signature autoParry = { "48 8B 86 90 01 00 00 48 8B 48 08 48", 0, 0, false };
			// Super Poise | CT ID: 1337256999
			static constexpr Signature massive_poise = { "F3 0F 10 40 ?? EB ?? 0F 57 C0 F3 0F 58 F0", 0, 0, false };
			// Infinite Player / Horse Jumps | CT ID: 1337192918
			static constexpr Signature horse_jump = { "88 87 ?? ?? ?? ?? 48 8B 83 ?? ?? ?? ?? 48 8B 48 ?? 80 B9", 0, 0, false };
			// Infinite Player / Horse Jumps | CT ID: 1337192918
			static constexpr Signature inf_horse_two = { "88 87 ?? ?? ?? ?? 48 8B 83 ?? ?? ?? ?? 48 8B 48 ?? E8 ?? ?? ?? ?? 88 87", 0, 0, false };
			// Infinite Player / Horse Jumps | CT ID: 1337192918
			static constexpr Signature InfJump = { "83 EC ?? 80 B9 D1 01 00 00 00 74 ?? 48", 0, 0, false };
			// Ride Anywhere | CT ID: 398
			static constexpr Signature qm1 = { "80 79 36 00 0F 95 C0 48 83 C4 28 C3", 0, 0, false };
			// 骑马2 | CT ID: 400
			static constexpr Signature qm2 = { "48 8B 40 68 80 78 36 00", 0, 0, false };
			// Summon Spirit Ashes Anywhere  | CT ID: 1337314482
			static constexpr Signature zyzh2 = { "48 8B 47 ?? F3 0F 10 90 ?? ?? ?? ?? 0F 2F D0", 0, 0, false };
			// 扩大召唤范围 | CT ID: 1337314483
			static constexpr Signature syzh1 = { "48 8B 45 98 48 85 C0 0F 84 ?? ?? ?? ?? 8B 40 20", 0, 0, false };
			// Resistance Multipliers | CT ID: 1337309222
			static constexpr Signature resistandmore = { "66 0F 6E 89 ?? ?? ?? ?? 66 0F 6E 81 ?? ?? ?? ?? 0F 5B C9 0F 5B C0 F3 0F 5E C8 0F 2F D1", 0, 0, false };
			// PlayAnimation | CT ID: 1337261261
			static constexpr Signature aob = { "74 ?? 48 85 D2 74 ?? 48 8D 4C 24 50", 0, 0, false };
			// Bullet Spawn | CT ID: 1337252674
			static constexpr Signature BulletSpawnCall = { "40 53 55 56 57 48 81 EC 98 07 00 00 48 C7 44 24 ?? ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4", 0, 0, false };
			// FOV Changer (Check this First) | CT ID: 1987707202
			static constexpr Signature FOV_AoB = { "80 BB 88 04 00 00 00 44 0F 28 E0 F3 44 0F 10 05 ?? ?? ?? ?? 45", 0, 0, false };
			// Unlock Refresh Rate (Check this First) | CT ID: 1987707204
			static constexpr Signature FrameLock_AoB = { "C7 ?? ?? ?? 88 88 3C EB", 0, 0, false };
			// Unlock Refresh Rate (Check this First) | CT ID: 1987707204
			static constexpr Signature HertzLock_AoB = { "EB ?? C7 ?? ?? 3C 00 00 00 C7 ?? ?? 01 00 00 00", 0, 0, false };
			// Set Time/Daylight | CT ID: 1337192908
			static constexpr Signature daylight = { "F3 0F 2C D0 85 D2 7E", 0, 0, false };
			// Pause Game | CT ID: 1337257998
			static constexpr Signature pausegame = { "80 BB 28 01 00 00 00 0F 84", 0, 0, false };
			// Hide From Enemies | CT ID: 1337256996
			static constexpr Signature invisone = { "74 ?? 44 88 B9 ?? ?? ?? ?? E9", 0, 0, false };
			// More Backstab Chances | CT ID: 1337209366
			static constexpr Signature BackStabVictimTest = { "84 C0 0F 84 ?? ?? ?? ?? 4C 8B C5 49 8B D7 49 8B CC", 0, 0, false };
			// Quicker Backstab | CT ID: 1337209367
			static constexpr Signature BackstabWaitTest = { "84 C0 74 3F 44 38 6D 18 74 39 48 8B CE", 0, 0, false };
			// Hide Cloth | CT ID: 1337199144
			static constexpr Signature REMOVECLOTH = { "F3 41 0F 10 08 0F C6", 0, 0, false };
			// Mark iFrames (Parry/Roll) | CT ID: 1337314497
			static constexpr Signature PhantomGetter = { "4C 8B C0 48 8D 57 68 45 33 C9 48 8D 4C 24 50 E8", 0, 0, false };
			// VFX DEBUG by Pavuk | CT ID: 1337199684
			static constexpr Signature Finder_2 = { "B3 01 EB 02 33 DB", 0, 0, false };
			// VFX DEBUG by Pavuk | CT ID: 1337199684
			static constexpr Signature vfxfunc = { "85 D2 74 0A 83 FA 01 75 0A E9", 0, 0, false };
			// VfxDebugConstructor | CT ID: 1337199699
			static constexpr Signature VfxDebugConstructor = { "D9 FF 4C 8B DC 57 48 81 EC 90 00 00 00", 0, 0, false };
			// GroupMask/Hitbox by Pavuk | CT ID: 1337195924
			static constexpr Signature Finder_3 = { "F3 0F 7F 4D D0 80 3D ?? ?? ?? ?? 00 74 1F BA 05", 0, 0, false };
			// GroupMask/Hitbox by Pavuk | CT ID: 1337195924
			static constexpr Signature Finder_4 = { "0F 29 74 24 40 0F 1F", 0, 0, false };
			// ret | CT ID: 1337195930
			static constexpr Signature dhitboxhook = { "40 48 89 5C 48 89 5C 24 10", 0, 0, false };
			// DisplayBossHPBar by Pavuk | CT ID: 1337256955
			static constexpr Signature DisplayFunc = { "25 EC 48 89 5C 24 08", 0, 0, false };
			// DisplayBossHPBar by Pavuk | CT ID: 1337256955
			static constexpr Signature DisplayDisableFunc = { "A7 40 53 48 83 EC 20 8B D9", 0, 0, false };
			// CharaInitSwap | CT ID: 1337192859
			static constexpr Signature CharInitFunc = { "48 8B C4 57 48 83 EC 70 48 C7 40 ?? FE FF FF FF 48 89 58 ?? 48 89 68 ?? 48 89 70 ?? 8B F2 48 8B E9", 0, 0, false };
			// [ Fast Travel and Warp ] | CT ID: 1337304715
			static constexpr Signature LuaWarp_01_AOB = { "C3 ?? ?? ?? ?? ?? ?? 57 48 83 EC ?? 48 8B FA 44", 0, 0, false };
			// [ Teleport, Coords, NoClip/FreeCam ] | CT ID: 1337199163
			static constexpr Signature camaddr = { "0F 29 37 80 BB 15 03 00 00 00", 0, 0, false };
			// [ Teleport, Coords, NoClip/FreeCam ] | CT ID: 1337199163
			static constexpr Signature CamRotation = { "0F 29 A6 50 01 00 00 41 0F 28", 0, 0, false };
			// NPC Coords | CT ID: 1337309250
			static constexpr Signature NpcCoordinates_AoB = { "0F 10 ?? ?? 44 0F ?? ?? 0F 57 ?? 66 ?? ?? ?? 41 0F", 0, 0, false };
			// Player Coordinates CMP | CT ID: 1337309251
			static constexpr Signature PlayerCoordinates_AoB = { "0F 58 ?? ?? ?? ?? ?? 0F 29 ?? ?? E8 ?? ?? ?? ?? 0F 28 ?? 0F 29", 0, 0, false };
			// Coordinates | CT ID: 1337309155
			static constexpr Signature Coordinates_AoB = { "48 8B 00 E9 ?? ?? ?? ?? 0F 10 41 70 48 8B C2 0F 29 02 C3", 0, 0, false };
			// No Camera Bound | CT ID: 5537
			static constexpr Signature SetCameraBound = { "F3 44 0F 11 9B 58 02 00 00 F3 44 0F 59 EE", 0, 0, false };
			// NoClip/Freecam | CT ID: 1337199191
			static constexpr Signature aobGetFollowCam = { "F3 0F 10 93 60 01 00 00 F3 0F 10 9B", 0, 0, false };
			// NoClip/Freecam | CT ID: 1337199191
			static constexpr Signature aobWriteVec = { "0F 11 43 70 C7 43 7C 00 00 80 3F", 0, 0, false };
			// No Fall Camera | CT ID: 22021401
			static constexpr Signature CameraStateCheck = { "0F 87 ?? ?? ?? ?? 41 8B 8C 85 ?? ?? ?? ?? 49 03 CD FF E1 48 8B 4F 60 4D 8B CE 4C 8B C6 41 0F 28 C9 E8", 0, 0, false };
			// Attack Logger | CT ID: 601335
			static constexpr Signature AttackAccessor = { "66 0F 6E C1 0F 5B C0 F3 0F 11 46 20 48 85 C0 74 06", 0, 0, false };
			// Effect Logger | CT ID: 8888
			static constexpr Signature EffectIconAccessor = { "48 8B 0B 48 85 C9 74 04 8B 09 EB 03 83 C9 FF 89 4C 24 38 48 8D 54 24 38 48 8B C8", 0, 0, false };
			// Bullet Logger | CT ID: 601069
			static constexpr Signature CreateBulletFunc = { "F3 0F 11 B3 14 0B 00 00 F3 0F 11 B3 18 0B 00 00 0F 28 74 24 40 48 83 C4 50 5B C3", 0, 0, false };
			// Flags Logger | CT ID: 9565
			static constexpr Signature FlagsBase = { "44 89 7C 24 28 4C 8B 25", 0, 0, false };
			// Targeted Enemy | CT ID: 601372
			static constexpr Signature addr = { "48 89 44 24 50 48 8B D9 C7 44 24 24 00 00 00 00 48 8B 0D", 0, 0, false };
			// Targeted Enemy | CT ID: 601372
			static constexpr Signature LockOnTarget_accessor = { "48 8B 48 08 49 89 8D B0 06 00 00 49 8B CE E8", 0, 0, false };
			// Play Behavior Name | CT ID: 1987706527
			static constexpr Signature PlayAnimCall_ = { "40 53 48 83 EC ?? 48 83 39 00 48 8B D9 ?? ?? 48 85 D2", 0, 0, false };
			// Special Effect [add] | CT ID: 1987707035
			static constexpr Signature SpeEffect_add_1 = { "48 8B C4 48 89 58 08 48 89 70 10 57 48 81 EC ?? ?? ?? ?? 0F 28 05 ?? ?? ?? ?? 48 8B F1 0F 28 0D ?? ?? ?? ?? 48 8D 48 88", 0, 0, false };
			// Special Effect [erase] | CT ID: 1987707038
			static constexpr Signature SpeEffect_Erase_1 = { "48 83 EC 28 8B C2 48 8B 51 08 48 85 D2 ?? ?? 90", 0, 0, false };
			// NPC Manager (Double-click to select NPCs) | CT ID: 5539
			static constexpr Signature addr_2 = { "0F 10 00 0F 11 44 24 70 0F 10 48 10 0F 11 4D 80 48 83 3D", 0, 0, false };
			// itemgib func | CT ID: 16
			static constexpr Signature itemgibfunc = { "44 8B CB 4C 8D 44 24 30 48 8D 54 24 50", 0, 0, false };
			// itemgibrcx | CT ID: 15
			static constexpr Signature itemgibrcx = { "83 78 0C 06 74 16", 0, 0, false };
			// coordtest | CT ID: 1337092191
			static constexpr Signature tests = { "0F 58 9F 80 00 00 00", 0, 0, false };
			// Peek Support | CT ID: 22021410
			static constexpr Signature CamFollow = { "48 33 C4 48 89 45 E0 49 8B F1 49 8B F8 48 8B D9 48 8D 55 80 49 8B C8 E8", 0, 0, false };
			// String Dumper | CT ID: 601336
			static constexpr Signature StringTableBaseAOB = { "48 8B ?? ?? ?? ?? 03 44 0F B6 30 48 85 FF 75", 0, 0, false };
			// String Dumper | CT ID: 601336
			static constexpr Signature SearchStringTable = { "3B 51 10 73 29 44 3B 41 14 73 23 48 8B 41 08 8B D2 48 8B 0C D0 48 85 C9 74 14 41 8B C0 48 8B 0C C1 48 85 C9", 0, 0, false };
			// HighlightedItemFunc | CT ID: 5
			static constexpr Signature highlighteditem = { "48 8B C8 E8 FA 48 F0 FF", 0, 0, false };
			// ItemQuantity | CT ID: 3
			static constexpr Signature itemquantiity = { "8B 41 08 C3 48 89 02", 0, 0, false };
			// Face Logger | CT ID: 1337095320
			static constexpr Signature FaceEditor = { "0F B6 83 AC 00 00 00 88 87 AC 00 00 00 0F B6 83 AD 00 00 00 88 87 AD 00 00 00 0F B6 83 AE 00 00 00 88 87 AE 00 00 00 0F", 0, 0, false };
			// Face Logger | CT ID: 1337095320
			static constexpr Signature FaceAccessor = { "48 89 85 98 00 00 00 48 8B DA 48 89 54 24 38 4C 8B F9 48 8D 71 10 48 83 3E 00", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicIntReq = { "0F B6 47 22 EB 02 8B C6 0F B6 C0", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicIntReq1 = { "44 0F B6 68 22 45 0F B6 C5 BA F8 01 00 00", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicFaiReq = { "0F B6 47 23 EB 02 8B C6 0F B6 C0", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicFaiReq1 = { "44 0F B6 68 23 45 0F B6 C5 BA F9 01 00 00", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicArcReq = { "0F B6 47 0E EB 02 8B C6 0F B6 C0", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicArcReq1 = { "44 0F B6 68 0E 45 0F B6 C5 BA FA 01 00 00", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicSlotReq = { "74 06 0F B6 40 21 EB 02", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicSlotReq1 = { "74 04 0F B6 70 21 8B D7", 0, 0, false };
			// Magic No Requirements | CT ID: 601366
			static constexpr Signature GetMagicSlotReq2 = { "74 06 0F B6 49 21 03 F1", 0, 0, false };
			// Hit Collision Display ("Green Screen") | CT ID: 1337278739
			static constexpr Signature Finder_5 = { "80 3D ?? ?? ?? ?? 00 ?? ?? BA 05 00 00 00 48", 0, 0, false };
			// Hit Collision Display ("Green Screen") | CT ID: 1337278739
			static constexpr Signature idkwhatitisAOB = { "C6 83 78 0D 00 00 FF", 0, 0, false };
		}
	}
}
