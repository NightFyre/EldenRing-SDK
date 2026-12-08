#pragma once

/**
* Name: Elden Ring
* Version: 01.17.00 (PPSA04609)
* Platform: PS5
* Engine: ~
* Partial native layouts; C++17, 64-bit little endian.
*/

#include <cstdint>
#include <cstddef>
#include <cmath>
namespace ER
{
	static_assert(sizeof(void*) == 8, "64-bit target required");
	
    namespace Offsets
	{
		inline constexpr std::uintptr_t IMAGE_BASE = 0x400000;
		inline constexpr std::uintptr_t GWorldCharMan = 0x453B488;
		inline constexpr std::uintptr_t GGameDataMan = 0x452EC50;
		inline constexpr std::uintptr_t GLocalPlayer = 0x43ACE40;
		inline constexpr std::uintptr_t VT_WorldCharMan = 0x3FEA840;
		inline constexpr std::uintptr_t VT_PlayerIns = 0x40136F8;
		inline constexpr std::uintptr_t VT_EnemyIns = 0x3FE8358;
		inline constexpr std::uintptr_t VT_CSCharData = 0x3FE43D8;
		inline constexpr std::uintptr_t VT_CSCharDataSecondary = 0x405F268;
		inline constexpr std::uintptr_t VT_CSCharPhysics = 0x3FE5A60;
		inline constexpr std::uintptr_t VT_CSPlayerGameData = 0x3FD0DB8;
		// GGameMan and GWorldCharManDbgFlgs unresolved.
	} // namespace Offsets

#pragma pack(push, 0x01)
	struct Vector3;
	struct ElementArray;
	struct LocalPlayer;
	struct ChrIns;
	struct PlayerInstance;
	struct EnemyIns;
	struct CharacterModules;
	struct CSCharData;
	struct CSCharResist;
	struct CSCharPhysics;
	struct CSDeathData;
	struct CSGameSettings;
	struct GameDataManager;
	struct EquipmentHandles;
	struct EquipmentIDs;
	struct CSPlayerGameData;
	struct WorldCharacterManager;

	struct Vector3
	{
		float								x;								//0x00000
		float								y;								//0x00004
		float								z;								//0x00008
	};	//Size: 0xC
	static_assert(sizeof(Vector3) == 0xC);
	static_assert(offsetof(Vector3, x) == 0x0);
	static_assert(offsetof(Vector3, y) == 0x4);
	static_assert(offsetof(Vector3, z) == 0x8);
	
    struct ElementArray
	{
		ChrIns**							_data;							//0x00000
		ChrIns**							_last;							//0x00008
	};	//Size: 0x10
	static_assert(sizeof(ElementArray) == 0x10);
	static_assert(offsetof(ElementArray, _data) == 0x0);
	static_assert(offsetof(ElementArray, _last) == 0x8);
	
    struct LocalPlayer
	{
		PlayerInstance*						pPlayer;						//0x00000
		uint32_t							dwflag;							//0x00008
	};	//Size: 0xC
	static_assert(sizeof(LocalPlayer) == 0xC);
	static_assert(offsetof(LocalPlayer, pPlayer) == 0x0);
	static_assert(offsetof(LocalPlayer, dwflag) == 0x8);

    struct ChrIns
	{
		void**								pVTable;						//0x00000
		uint32_t							HandleID;						//0x00008
		char								pad_000C[4];					//0x0000C
		LocalPlayer*						pLocalPlayer;					//0x00010; candidate / PC reference
		char								pad_0018[16];					//0x00018
		void*								pCharRes;						//0x00028; candidate / PC reference
		char								pad_0030[32];					//0x00030
		void*								pCharModelInstance;				//0x00050; candidate / PC reference
		void*								pPlayerCtrl;					//0x00058; candidate / PC reference
		char								pad_0060[8];					//0x00060
		uint32_t							CharacterType;					//0x00068
		uint8_t								TeamType;						//0x0006C; byte width strongly supported, not native-confirmed
		char								pad_006D[83];					//0x0006D
		void*								pTargetVelocityRecorder;		//0x000C0; candidate / PC reference
		char								pad_00C8[40];					//0x000C8
		PlayerInstance*						pPlayerInstance;				//0x000F0; candidate / PC reference
		char								pad_00F8[128];					//0x000F8
		void*								pSpecialEffects;				//0x00178; candidate / PC reference
		char								pad_0180[8];					//0x00180
		int32_t								CharacterID;					//0x00188
		char								pad_018C[4];					//0x0018C
		CharacterModules*					pCharModules;					//0x00190
	};	//Size: 0x198
	static_assert(sizeof(ChrIns) == 0x198);
	static_assert(offsetof(ChrIns, pVTable) == 0x0);
	static_assert(offsetof(ChrIns, HandleID) == 0x8);
	static_assert(offsetof(ChrIns, pLocalPlayer) == 0x10);
	static_assert(offsetof(ChrIns, pCharRes) == 0x28);
	static_assert(offsetof(ChrIns, pCharModelInstance) == 0x50);
	static_assert(offsetof(ChrIns, pPlayerCtrl) == 0x58);
	static_assert(offsetof(ChrIns, CharacterType) == 0x68);
	static_assert(offsetof(ChrIns, TeamType) == 0x6C);
	static_assert(offsetof(ChrIns, pTargetVelocityRecorder) == 0xC0);
	static_assert(offsetof(ChrIns, pPlayerInstance) == 0xF0);
	static_assert(offsetof(ChrIns, pSpecialEffects) == 0x178);
	static_assert(offsetof(ChrIns, CharacterID) == 0x188);
	static_assert(offsetof(ChrIns, pCharModules) == 0x190);

	struct PlayerInstance
	{
		void**								pVTable;						//0x00000
		uint32_t							HandleID;						//0x00008
		char								pad_000C[4];					//0x0000C
		LocalPlayer*						pLocalPlayer;					//0x00010; candidate / PC reference
		char								pad_0018[16];					//0x00018
		void*								pCharRes;						//0x00028; candidate / PC reference
		char								pad_0030[32];					//0x00030
		void*								pCharModelInstance;				//0x00050; candidate / PC reference
		void*								pPlayerCtrl;					//0x00058; candidate / PC reference
		char								pad_0060[8];					//0x00060
		uint32_t							CharacterType;					//0x00068
		uint8_t								TeamType;						//0x0006C; byte width strongly supported, not native-confirmed
		char								pad_006D[83];					//0x0006D
		void*								pTargetVelocityRecorder;		//0x000C0; candidate / PC reference
		char								pad_00C8[40];					//0x000C8
		PlayerInstance*						pPlayerInstance;				//0x000F0; candidate / PC reference
		char								pad_00F8[128];					//0x000F8
		void*								pSpecialEffects;				//0x00178; candidate / PC reference
		char								pad_0180[8];					//0x00180
		int32_t								CharacterID;					//0x00188
		char								pad_018C[4];					//0x0018C
		CharacterModules*					pCharModules;					//0x00190
		char								pad_0198[1064];					//0x00198
		CSPlayerGameData*					pPlayerGameData;				//0x005C0
	};	//Size: 0x5C8
	static_assert(sizeof(PlayerInstance) == 0x5C8);
	static_assert(offsetof(PlayerInstance, pVTable) == 0x0);
	static_assert(offsetof(PlayerInstance, HandleID) == 0x8);
	static_assert(offsetof(PlayerInstance, pLocalPlayer) == 0x10);
	static_assert(offsetof(PlayerInstance, pCharRes) == 0x28);
	static_assert(offsetof(PlayerInstance, pCharModelInstance) == 0x50);
	static_assert(offsetof(PlayerInstance, pPlayerCtrl) == 0x58);
	static_assert(offsetof(PlayerInstance, CharacterType) == 0x68);
	static_assert(offsetof(PlayerInstance, TeamType) == 0x6C);
	static_assert(offsetof(PlayerInstance, pTargetVelocityRecorder) == 0xC0);
	static_assert(offsetof(PlayerInstance, pPlayerInstance) == 0xF0);
	static_assert(offsetof(PlayerInstance, pSpecialEffects) == 0x178);
	static_assert(offsetof(PlayerInstance, CharacterID) == 0x188);
	static_assert(offsetof(PlayerInstance, pCharModules) == 0x190);
	static_assert(offsetof(PlayerInstance, pPlayerGameData) == 0x5C0);

	struct EnemyIns
	{
		void**								pVTable;						//0x00000
		uint32_t							HandleID;						//0x00008
		char								pad_000C[4];					//0x0000C
		LocalPlayer*						pLocalPlayer;					//0x00010; candidate / PC reference
		char								pad_0018[16];					//0x00018
		void*								pCharRes;						//0x00028; candidate / PC reference
		char								pad_0030[32];					//0x00030
		void*								pCharModelInstance;				//0x00050; candidate / PC reference
		void*								pPlayerCtrl;					//0x00058; candidate / PC reference
		char								pad_0060[8];					//0x00060
		uint32_t							CharacterType;					//0x00068
		uint8_t								TeamType;						//0x0006C; byte width strongly supported, not native-confirmed
		char								pad_006D[83];					//0x0006D
		void*								pTargetVelocityRecorder;		//0x000C0; candidate / PC reference
		char								pad_00C8[40];					//0x000C8
		PlayerInstance*						pPlayerInstance;				//0x000F0; candidate / PC reference
		char								pad_00F8[128];					//0x000F8
		void*								pSpecialEffects;				//0x00178; candidate / PC reference
		char								pad_0180[8];					//0x00180
		int32_t								CharacterID;					//0x00188
		char								pad_018C[4];					//0x0018C
		CharacterModules*					pCharModules;					//0x00190
	};	//Size: 0x198
	static_assert(sizeof(EnemyIns) == 0x198);
	static_assert(offsetof(EnemyIns, pVTable) == 0x0);
	static_assert(offsetof(EnemyIns, HandleID) == 0x8);
	static_assert(offsetof(EnemyIns, pLocalPlayer) == 0x10);
	static_assert(offsetof(EnemyIns, pCharRes) == 0x28);
	static_assert(offsetof(EnemyIns, pCharModelInstance) == 0x50);
	static_assert(offsetof(EnemyIns, pPlayerCtrl) == 0x58);
	static_assert(offsetof(EnemyIns, CharacterType) == 0x68);
	static_assert(offsetof(EnemyIns, TeamType) == 0x6C);
	static_assert(offsetof(EnemyIns, pTargetVelocityRecorder) == 0xC0);
	static_assert(offsetof(EnemyIns, pPlayerInstance) == 0xF0);
	static_assert(offsetof(EnemyIns, pSpecialEffects) == 0x178);
	static_assert(offsetof(EnemyIns, CharacterID) == 0x188);
	static_assert(offsetof(EnemyIns, pCharModules) == 0x190);

	struct CharacterModules
	{
		CSCharData*							pCharData;						//0x00000
		void*								pCharActionFlags;				//0x00008; candidate / PC reference
		void*								pCharBehavScripts;				//0x00010; candidate / PC reference
		void*								pCharTimeAct;					//0x00018; candidate / PC reference
		CSCharResist*						pCharResist;					//0x00020; candidate / PC reference
		void*								pCharBehavior;					//0x00028; candidate / PC reference
		void*								pCharBehaviorSync;				//0x00030; candidate / PC reference
		void*								pCharAI;						//0x00038; candidate / PC reference
		void*								pCharSuperArmor;				//0x00040; candidate / PC reference
		void*								pPlayerToughness;				//0x00048; candidate / PC reference
		void*								pCharTalk;						//0x00050; candidate / PC reference
		void*								pCharEvent;						//0x00058; candidate / PC reference
		void*								pPlayerMagic;					//0x00060; candidate / PC reference
		CSCharPhysics*						pCharPhysics;					//0x00068
		void*								pCharFall;						//0x00070; candidate / PC reference
		void*								pPlayerLadder;					//0x00078; candidate / PC reference
		void*								pCharActionRequest;				//0x00080; candidate / PC reference
		void*								pCharThrow;						//0x00088; candidate / PC reference
		void*								pCharHitStop;					//0x00090; candidate / PC reference
		void*								pPlayerDamage;					//0x00098; candidate / PC reference
	};	//Size: 0xA0
	static_assert(sizeof(CharacterModules) == 0xA0);
	static_assert(offsetof(CharacterModules, pCharData) == 0x0);
	static_assert(offsetof(CharacterModules, pCharActionFlags) == 0x8);
	static_assert(offsetof(CharacterModules, pCharBehavScripts) == 0x10);
	static_assert(offsetof(CharacterModules, pCharTimeAct) == 0x18);
	static_assert(offsetof(CharacterModules, pCharResist) == 0x20);
	static_assert(offsetof(CharacterModules, pCharBehavior) == 0x28);
	static_assert(offsetof(CharacterModules, pCharBehaviorSync) == 0x30);
	static_assert(offsetof(CharacterModules, pCharAI) == 0x38);
	static_assert(offsetof(CharacterModules, pCharSuperArmor) == 0x40);
	static_assert(offsetof(CharacterModules, pPlayerToughness) == 0x48);
	static_assert(offsetof(CharacterModules, pCharTalk) == 0x50);
	static_assert(offsetof(CharacterModules, pCharEvent) == 0x58);
	static_assert(offsetof(CharacterModules, pPlayerMagic) == 0x60);
	static_assert(offsetof(CharacterModules, pCharPhysics) == 0x68);
	static_assert(offsetof(CharacterModules, pCharFall) == 0x70);
	static_assert(offsetof(CharacterModules, pPlayerLadder) == 0x78);
	static_assert(offsetof(CharacterModules, pCharActionRequest) == 0x80);
	static_assert(offsetof(CharacterModules, pCharThrow) == 0x88);
	static_assert(offsetof(CharacterModules, pCharHitStop) == 0x90);
	static_assert(offsetof(CharacterModules, pPlayerDamage) == 0x98);

	struct CSCharData
	{
		void**								pVTable;						//0x00000
		ChrIns*								pOwner;							//0x00008
		void**								pSecondaryVTable;				//0x00010
		char								pad_0018[304];					//0x00018
		int32_t								CurrentHealth;					//0x00148
		int32_t								UnknownHealth;					//0x0014C
		int32_t								MaxHealth;						//0x00150; semantic distinction provisional
		int32_t								BaseMaxHealth;					//0x00154; semantic distinction provisional
		int32_t								CurrentMana;					//0x00158
		int32_t								MaxMana;						//0x0015C; semantic distinction provisional
		int32_t								BaseMaxMana;					//0x00160; semantic distinction provisional
		int32_t								CurrentStamina;					//0x00164
		int32_t								MaxStamina;						//0x00168; semantic distinction provisional
		int32_t								BaseMaxStamina;					//0x0016C; semantic distinction provisional
	};	//Size: 0x170
	static_assert(sizeof(CSCharData) == 0x170);
	static_assert(offsetof(CSCharData, pVTable) == 0x0);
	static_assert(offsetof(CSCharData, pOwner) == 0x8);
	static_assert(offsetof(CSCharData, pSecondaryVTable) == 0x10);
	static_assert(offsetof(CSCharData, CurrentHealth) == 0x148);
	static_assert(offsetof(CSCharData, UnknownHealth) == 0x14C);
	static_assert(offsetof(CSCharData, MaxHealth) == 0x150);
	static_assert(offsetof(CSCharData, BaseMaxHealth) == 0x154);
	static_assert(offsetof(CSCharData, CurrentMana) == 0x158);
	static_assert(offsetof(CSCharData, MaxMana) == 0x15C);
	static_assert(offsetof(CSCharData, BaseMaxMana) == 0x160);
	static_assert(offsetof(CSCharData, CurrentStamina) == 0x164);
	static_assert(offsetof(CSCharData, MaxStamina) == 0x168);
	static_assert(offsetof(CSCharData, BaseMaxStamina) == 0x16C);

	class CSCharResist
	{
		char                            	pad_0000[16];	//0x0000
		int32_t                         	Immunity_Poison;	//0x0010 - Immunity (Poison)
		int32_t                         	Immunity_Scarlet_Rot;	//0x0014 - Immunity (Scarlet Rot)
		int32_t                         	Robustness_Hemorrhage;	//0x0018 - Robustness (Hemorrhage)
		int32_t                         	Vitality_Deathblight;	//0x001C - Vitality (Deathblight)
		int32_t                         	Robustness_Frostbite;	//0x0020 - Robustness (Frostbite)
		int32_t                         	Focus_Sleep;	//0x0024 - Focus (Sleep)
		int32_t                         	Focus_Madness;	//0x0028 - Focus (Madness)
		int32_t                         	Max_Immunity_Poison;	//0x002C - Max Immunity (Poison)
		int32_t                         	Max_Immunity_Scarlet_Rot;	//0x0030 - Max Immunity (Scarlet Rot)
		int32_t                         	Max_Robustness_Hemorrhage;	//0x0034 - Max Robustness (Hemorrhage)
		int32_t                         	Max_Vitality_Deathblight;	//0x0038 - Max Vitality (Deathblight)
		int32_t                         	Max_Robustness_Frostbite;	//0x003C - Max Robustness (Frostbite)
		int32_t                         	Max_Focus_Sleep;	//0x0040 - Max Focus (Sleep)
		int32_t                         	Max_Focus_Madness;	//0x0044 - Max Focus (Madness)
	};	//Size: 0x0048
	static_assert(sizeof(CSCharResist) == 0x48);
	static_assert(offsetof(CSCharResist, Immunity_Poison) == 0x10);
	static_assert(offsetof(CSCharResist, Immunity_Scarlet_Rot) == 0x14);
	static_assert(offsetof(CSCharResist, Robustness_Hemorrhage) == 0x18);
	static_assert(offsetof(CSCharResist, Vitality_Deathblight) == 0x1C);
	static_assert(offsetof(CSCharResist, Robustness_Frostbite) == 0x20);
	static_assert(offsetof(CSCharResist, Focus_Sleep) == 0x24);
	static_assert(offsetof(CSCharResist, Focus_Madness) == 0x28);
	static_assert(offsetof(CSCharResist, Max_Immunity_Poison) == 0x2C);
	static_assert(offsetof(CSCharResist, Max_Immunity_Scarlet_Rot) == 0x30);
	static_assert(offsetof(CSCharResist, Max_Robustness_Hemorrhage) == 0x34);
	static_assert(offsetof(CSCharResist, Max_Vitality_Deathblight) == 0x38);
	static_assert(offsetof(CSCharResist, Max_Robustness_Frostbite) == 0x3C);
	static_assert(offsetof(CSCharResist, Max_Focus_Sleep) == 0x40);
	static_assert(offsetof(CSCharResist, Max_Focus_Madness) == 0x44);

	struct CSCharPhysics
	{
		void**								pVTable;						//0x00000
		ChrIns*								pOwner;							//0x00008
		ChrIns*								pOwner2;						//0x00010
		CSCharPhysics*						pSelf;							//0x00018
		CSCharData*							pCharData;						//0x00020
		void*								pHKCapsule;						//0x00028
		char								pad_0030[36];					//0x00030
		float								sinAzimuth;						//0x00054
		char								pad_0058[4];					//0x00058
		float								cosAzimuth;						//0x0005C
		char								pad_0060[16];					//0x00060
		Vector3								RelativePosition;				//0x00070
		char								pad_007C[343];					//0x0007C
		uint8_t								bNoGravity;						//0x001D3; candidate / PC reference
	};	//Size: 0x1D4
	static_assert(sizeof(CSCharPhysics) == 0x1D4);
	static_assert(offsetof(CSCharPhysics, pVTable) == 0x0);
	static_assert(offsetof(CSCharPhysics, pOwner) == 0x8);
	static_assert(offsetof(CSCharPhysics, pOwner2) == 0x10);
	static_assert(offsetof(CSCharPhysics, pSelf) == 0x18);
	static_assert(offsetof(CSCharPhysics, pCharData) == 0x20);
	static_assert(offsetof(CSCharPhysics, pHKCapsule) == 0x28);
	static_assert(offsetof(CSCharPhysics, sinAzimuth) == 0x54);
	static_assert(offsetof(CSCharPhysics, cosAzimuth) == 0x5C);
	static_assert(offsetof(CSCharPhysics, RelativePosition) == 0x70);
	static_assert(offsetof(CSCharPhysics, bNoGravity) == 0x1D3);

	struct GameDataManager
	{
		void*								Unknown0000;					//0x00000
		CSPlayerGameData*					pCSPlayerGameData;				//0x00008
		char                            	pad_0010[56];					//0x00010
		CSDeathData*              			pDeathData;						//0x00048
		char                            	pad_0050[8];					//0x00050
		CSGameSettings*           			pGameSettings;					//0x00058
		char                            	pad_0060[52];					//0x00060
		int32_t                         	DeathCount;					    //0x00094 - Death Count
		char                            	pad_0098[8];					//0x00098
		uint32_t							PlayTime_ms;					//0x000A0
		char								pad_00A4[124];					//0x000A4
		int32_t								NGplus;							//0x00120; candidate / PC reference
	};	//Size: 0x124
	static_assert(sizeof(GameDataManager) == 0x124);
	static_assert(offsetof(GameDataManager, Unknown0000) == 0x0);
	static_assert(offsetof(GameDataManager, pCSPlayerGameData) == 0x8);
	static_assert(offsetof(GameDataManager, pDeathData) == 0x48);
	static_assert(offsetof(GameDataManager, pGameSettings) == 0x58);
	static_assert(offsetof(GameDataManager, DeathCount) == 0x94);
	static_assert(offsetof(GameDataManager, PlayTime_ms) == 0xA0);
	static_assert(offsetof(GameDataManager, NGplus) == 0x120);

	struct EquipmentHandles
	{
		uint32_t							PrimaryLeftWep;					//0x00000; candidate / PC reference
		uint32_t							PrimaryRightWep;				//0x00004; candidate / PC reference
		uint32_t							SecondaryLeftWep;				//0x00008; candidate / PC reference
		uint32_t							SecondaryRightWep;				//0x0000C; candidate / PC reference
		uint32_t							TertiaryLeftWep;				//0x00010; candidate / PC reference
		uint32_t							TertiaryRightWep;				//0x00014; candidate / PC reference
		uint32_t							PrimaryArrow;					//0x00018; candidate / PC reference
		uint32_t							PrimaryBolt;					//0x0001C; candidate / PC reference
		uint32_t							SecondaryArrow;					//0x00020; candidate / PC reference
		uint32_t							SecondaryBolt;					//0x00024; candidate / PC reference
		uint32_t							TertiaryArrow;					//0x00028; candidate / PC reference
		uint32_t							TertiaryBolt;					//0x0002C; candidate / PC reference
		uint32_t							Helmet;							//0x00030
		uint32_t							Armor;							//0x00034
		uint32_t							Gauntlet;						//0x00038
		uint32_t							Leggings;						//0x0003C
		uint32_t							Hair;							//0x00040; candidate / PC reference
		uint32_t							Accessory_1;					//0x00044; candidate / PC reference
		uint32_t							Accessory_2;					//0x00048; candidate / PC reference
		uint32_t							Accessory_3;					//0x0004C; candidate / PC reference
		uint32_t							Accessory_4;					//0x00050; candidate / PC reference
		uint32_t							Accessory_5;					//0x00054; candidate / PC reference
	};	//Size: 0x58
	static_assert(sizeof(EquipmentHandles) == 0x58);
	static_assert(offsetof(EquipmentHandles, PrimaryLeftWep) == 0x0);
	static_assert(offsetof(EquipmentHandles, PrimaryRightWep) == 0x4);
	static_assert(offsetof(EquipmentHandles, SecondaryLeftWep) == 0x8);
	static_assert(offsetof(EquipmentHandles, SecondaryRightWep) == 0xC);
	static_assert(offsetof(EquipmentHandles, TertiaryLeftWep) == 0x10);
	static_assert(offsetof(EquipmentHandles, TertiaryRightWep) == 0x14);
	static_assert(offsetof(EquipmentHandles, PrimaryArrow) == 0x18);
	static_assert(offsetof(EquipmentHandles, PrimaryBolt) == 0x1C);
	static_assert(offsetof(EquipmentHandles, SecondaryArrow) == 0x20);
	static_assert(offsetof(EquipmentHandles, SecondaryBolt) == 0x24);
	static_assert(offsetof(EquipmentHandles, TertiaryArrow) == 0x28);
	static_assert(offsetof(EquipmentHandles, TertiaryBolt) == 0x2C);
	static_assert(offsetof(EquipmentHandles, Helmet) == 0x30);
	static_assert(offsetof(EquipmentHandles, Armor) == 0x34);
	static_assert(offsetof(EquipmentHandles, Gauntlet) == 0x38);
	static_assert(offsetof(EquipmentHandles, Leggings) == 0x3C);
	static_assert(offsetof(EquipmentHandles, Hair) == 0x40);
	static_assert(offsetof(EquipmentHandles, Accessory_1) == 0x44);
	static_assert(offsetof(EquipmentHandles, Accessory_2) == 0x48);
	static_assert(offsetof(EquipmentHandles, Accessory_3) == 0x4C);
	static_assert(offsetof(EquipmentHandles, Accessory_4) == 0x50);
	static_assert(offsetof(EquipmentHandles, Accessory_5) == 0x54);

	struct EquipmentIDs
	{
		int32_t								PrimaryLeftWep;					//0x00000; candidate / PC reference
		int32_t								PrimaryRightWep;				//0x00004; candidate / PC reference
		int32_t								SecondaryLeftWep;				//0x00008; candidate / PC reference
		int32_t								SecondaryRightWep;				//0x0000C; candidate / PC reference
		int32_t								TertiaryLeftWep;				//0x00010; candidate / PC reference
		int32_t								TertiaryRightWep;				//0x00014; candidate / PC reference
		int32_t								PrimaryArrow;					//0x00018; candidate / PC reference
		int32_t								PrimaryBolt;					//0x0001C; candidate / PC reference
		int32_t								SecondaryArrow;					//0x00020; candidate / PC reference
		int32_t								SecondaryBolt;					//0x00024; candidate / PC reference
		int32_t								TertiaryArrow;					//0x00028; candidate / PC reference
		int32_t								TertiaryBolt;					//0x0002C; candidate / PC reference
		int32_t								Helmet;							//0x00030
		int32_t								Armor;							//0x00034
		int32_t								Gauntlet;						//0x00038
		int32_t								Leggings;						//0x0003C
		int32_t								Hair;							//0x00040; candidate / PC reference
		int32_t								Accessory_1;					//0x00044; candidate / PC reference
		int32_t								Accessory_2;					//0x00048; candidate / PC reference
		int32_t								Accessory_3;					//0x0004C; candidate / PC reference
		int32_t								Accessory_4;					//0x00050; candidate / PC reference
		int32_t								Accessory_5;					//0x00054; candidate / PC reference
	};	//Size: 0x58
	static_assert(sizeof(EquipmentIDs) == 0x58);
	static_assert(offsetof(EquipmentIDs, PrimaryLeftWep) == 0x0);
	static_assert(offsetof(EquipmentIDs, PrimaryRightWep) == 0x4);
	static_assert(offsetof(EquipmentIDs, SecondaryLeftWep) == 0x8);
	static_assert(offsetof(EquipmentIDs, SecondaryRightWep) == 0xC);
	static_assert(offsetof(EquipmentIDs, TertiaryLeftWep) == 0x10);
	static_assert(offsetof(EquipmentIDs, TertiaryRightWep) == 0x14);
	static_assert(offsetof(EquipmentIDs, PrimaryArrow) == 0x18);
	static_assert(offsetof(EquipmentIDs, PrimaryBolt) == 0x1C);
	static_assert(offsetof(EquipmentIDs, SecondaryArrow) == 0x20);
	static_assert(offsetof(EquipmentIDs, SecondaryBolt) == 0x24);
	static_assert(offsetof(EquipmentIDs, TertiaryArrow) == 0x28);
	static_assert(offsetof(EquipmentIDs, TertiaryBolt) == 0x2C);
	static_assert(offsetof(EquipmentIDs, Helmet) == 0x30);
	static_assert(offsetof(EquipmentIDs, Armor) == 0x34);
	static_assert(offsetof(EquipmentIDs, Gauntlet) == 0x38);
	static_assert(offsetof(EquipmentIDs, Leggings) == 0x3C);
	static_assert(offsetof(EquipmentIDs, Hair) == 0x40);
	static_assert(offsetof(EquipmentIDs, Accessory_1) == 0x44);
	static_assert(offsetof(EquipmentIDs, Accessory_2) == 0x48);
	static_assert(offsetof(EquipmentIDs, Accessory_3) == 0x4C);
	static_assert(offsetof(EquipmentIDs, Accessory_4) == 0x50);
	static_assert(offsetof(EquipmentIDs, Accessory_5) == 0x54);

	struct CSPlayerGameData
	{
		void**								pVTable;						//0x00000
		char								pad_0008[8];					//0x00008
		int32_t								CurrentHealth;					//0x00010
		int32_t								MaxHealth;						//0x00014; semantic distinction provisional
		int32_t								BaseMaxHealth;					//0x00018; semantic distinction provisional
		int32_t								CurrentMana;					//0x0001C
		int32_t								MaxMana;						//0x00020; semantic distinction provisional
		int32_t								BaseMaxMana;					//0x00024; semantic distinction provisional
		char								pad_0028[4];					//0x00028
		int32_t								CurrentStamina;					//0x0002C
		int32_t								MaxStamina;						//0x00030; semantic distinction provisional
		int32_t								BaseMaxStamina;					//0x00034; semantic distinction provisional
		char								pad_0038[4];					//0x00038
		int32_t								Vigor;							//0x0003C
		int32_t								Mind;							//0x00040
		int32_t								Endurance;						//0x00044
		int32_t								Strength;						//0x00048
		int32_t								Dexterity;						//0x0004C
		int32_t								Intelligence;					//0x00050
		int32_t								Faith;							//0x00054
		int32_t								Arcane;							//0x00058
		char								pad_005C[12];					//0x0005C
		int32_t								Level;							//0x00068
		int32_t								Runes;							//0x0006C
		int32_t								TotalRunes;						//0x00070
		char								pad_0074[716];					//0x00074
		EquipmentHandles					EquipHandles;					//0x00340
		EquipmentIDs						EquipIDs;						//0x00398
	};	//Size: 0x3F0
	static_assert(sizeof(CSPlayerGameData) == 0x3F0);
	static_assert(offsetof(CSPlayerGameData, pVTable) == 0x0);
	static_assert(offsetof(CSPlayerGameData, CurrentHealth) == 0x10);
	static_assert(offsetof(CSPlayerGameData, MaxHealth) == 0x14);
	static_assert(offsetof(CSPlayerGameData, BaseMaxHealth) == 0x18);
	static_assert(offsetof(CSPlayerGameData, CurrentMana) == 0x1C);
	static_assert(offsetof(CSPlayerGameData, MaxMana) == 0x20);
	static_assert(offsetof(CSPlayerGameData, BaseMaxMana) == 0x24);
	static_assert(offsetof(CSPlayerGameData, CurrentStamina) == 0x2C);
	static_assert(offsetof(CSPlayerGameData, MaxStamina) == 0x30);
	static_assert(offsetof(CSPlayerGameData, BaseMaxStamina) == 0x34);
	static_assert(offsetof(CSPlayerGameData, Vigor) == 0x3C);
	static_assert(offsetof(CSPlayerGameData, Mind) == 0x40);
	static_assert(offsetof(CSPlayerGameData, Endurance) == 0x44);
	static_assert(offsetof(CSPlayerGameData, Strength) == 0x48);
	static_assert(offsetof(CSPlayerGameData, Dexterity) == 0x4C);
	static_assert(offsetof(CSPlayerGameData, Intelligence) == 0x50);
	static_assert(offsetof(CSPlayerGameData, Faith) == 0x54);
	static_assert(offsetof(CSPlayerGameData, Arcane) == 0x58);
	static_assert(offsetof(CSPlayerGameData, Level) == 0x68);
	static_assert(offsetof(CSPlayerGameData, Runes) == 0x6C);
	static_assert(offsetof(CSPlayerGameData, TotalRunes) == 0x70);
	static_assert(offsetof(CSPlayerGameData, EquipHandles) == 0x340);
	static_assert(offsetof(CSPlayerGameData, EquipIDs) == 0x398);

	struct WorldCharacterManager
	{
		void**								pVTable;						//0x00000
		char								pad_00008[74016];				//0x00008
		LocalPlayer*						pLocalPlayer;					//0x12128
		char								pad_12130[54880];				//0x12130
		PlayerInstance*						pPlayer;						//0x1F790
		char								pad_1F798[3472];				//0x1F798
		ElementArray						EntArray;						//0x20528
		char								pad_20538[648];					//0x20538
	};	//Size: 0x207C0
	static_assert(sizeof(WorldCharacterManager) == 0x207C0);
	static_assert(offsetof(WorldCharacterManager, pVTable) == 0x0);
	static_assert(offsetof(WorldCharacterManager, pLocalPlayer) == 0x12128);
	static_assert(offsetof(WorldCharacterManager, pPlayer) == 0x1F790);
	static_assert(offsetof(WorldCharacterManager, EntArray) == 0x20528);
	
	class CSGameSettings
	{
		uint8_t                         	Camera_Speed;	//0x0000 - Camera Speed
		uint8_t                         	Controller_Vibration;	//0x0001 - Controller Vibration
		uint8_t                         	Brightness;	//0x0002 - Brightness
		uint8_t                         	Sound_Type;	//0x0003 - Sound Type
		uint8_t                         	BGM_Volume;	//0x0004 - BGM Volume
		uint8_t                         	SE_Volume;	//0x0005 - SE Volume
		uint8_t                         	Voice_Volume;	//0x0006 - Voice Volume
		uint8_t                         	Display_Blood;	//0x0007 - Display Blood
		uint8_t                         	Subtitles;	//0x0008 - Subtitles
		uint8_t                         	HUD;	//0x0009 - HUD
		uint8_t                         	Camera_X_Axis;	//0x000A - Camera X-Axis
		uint8_t                         	Camera_Y_Axis;	//0x000B - Camera Y-Axis
		uint8_t                         	Toggle_Auto_Lock_On;	//0x000C - Toggle Auto Lock-On
		uint8_t                         	Camera_Auto_Wall_Recovery;	//0x000D - Camera Auto Wall Recovery
		char                            	pad_000E[2];	//0x000E
		uint8_t                         	Reset_Camera_Y_Axis;	//0x0010 - Reset Camera Y-Axis
		uint8_t                         	Cinematic_Effects;	//0x0011 - Cinematic Effects
		char                            	pad_0012[1];	//0x0012
		uint8_t                         	Cross_Region_Play;	//0x0013 - Cross-Region Play
		uint8_t                         	Voice_Chat;	//0x0014 - Voice Chat
		uint8_t                         	Display_Player_Names;	//0x0015 - Display Player Names
		uint8_t                         	Manual_Attack_Aiming;	//0x0016 - Manual Attack Aiming
		uint8_t                         	Auto_Target;	//0x0017 - Auto-Target
		uint8_t                         	Launch_Setting;	//0x0018 - Launch Setting
		uint8_t                         	Send_Summon_Sign;	//0x0019 - Send Summon Sign
		char                            	pad_001A[6];	//0x001A
		uint8_t                         	Master_Volume;	//0x0020 - Master Volume
		char                            	pad_0021[13];	//0x0021
		uint8_t                         	Show_Tutorials;	//0x002E - Show Tutorials
		uint8_t                         	Camera_Auto_Rotation;	//0x002F - Camera Auto Rotation
	};	//Size: 0x0030
	static_assert(sizeof(CSGameSettings) == 0x30, "CSGameSettings size mismatch");
	static_assert(offsetof(CSGameSettings, Camera_Speed) == 0x0);
	static_assert(offsetof(CSGameSettings, Controller_Vibration) == 0x1);
	static_assert(offsetof(CSGameSettings, Brightness) == 0x2);
	static_assert(offsetof(CSGameSettings, Sound_Type) == 0x3);
	static_assert(offsetof(CSGameSettings, BGM_Volume) == 0x4);
	static_assert(offsetof(CSGameSettings, SE_Volume) == 0x5);
	static_assert(offsetof(CSGameSettings, Voice_Volume) == 0x6);
	static_assert(offsetof(CSGameSettings, Display_Blood) == 0x7);
	static_assert(offsetof(CSGameSettings, Subtitles) == 0x8);
	static_assert(offsetof(CSGameSettings, HUD) == 0x9);
	static_assert(offsetof(CSGameSettings, Camera_X_Axis) == 0xA);
	static_assert(offsetof(CSGameSettings, Camera_Y_Axis) == 0xB);
	static_assert(offsetof(CSGameSettings, Toggle_Auto_Lock_On) == 0xC);
	static_assert(offsetof(CSGameSettings, Camera_Auto_Wall_Recovery) == 0xD);
	static_assert(offsetof(CSGameSettings, Reset_Camera_Y_Axis) == 0x10);
	static_assert(offsetof(CSGameSettings, Cinematic_Effects) == 0x11);
	static_assert(offsetof(CSGameSettings, Cross_Region_Play) == 0x13);
	static_assert(offsetof(CSGameSettings, Voice_Chat) == 0x14);
	static_assert(offsetof(CSGameSettings, Display_Player_Names) == 0x15);
	static_assert(offsetof(CSGameSettings, Manual_Attack_Aiming) == 0x16);
	static_assert(offsetof(CSGameSettings, Auto_Target) == 0x17);
	static_assert(offsetof(CSGameSettings, Launch_Setting) == 0x18);
	static_assert(offsetof(CSGameSettings, Send_Summon_Sign) == 0x19);
	static_assert(offsetof(CSGameSettings, Master_Volume) == 0x20);
	static_assert(offsetof(CSGameSettings, Show_Tutorials) == 0x2E);
	static_assert(offsetof(CSGameSettings, Camera_Auto_Rotation) == 0x2F);

	class CSDeathData
	{
		float                           	X;	//0x0000 - X
		float                           	Y;	//0x0004 - Y
		float                           	Z;	//0x0008 - Z
		char                            	pad_000C[40];	//0x000C
		int32_t                         	Souls;	//0x0034 - Souls
		int32_t                         	Map;	//0x0038 - Map
		char                            	pad_003C[36];	//0x003C
		int32_t                         	HeroPoint;	//0x0060 - HeroPoint
	};	//Size: 0x0064
	static_assert(sizeof(CSDeathData) == 0x64, "CSDeathData size mismatch");
	static_assert(offsetof(CSDeathData, X) == 0x0);
	static_assert(offsetof(CSDeathData, Y) == 0x4);
	static_assert(offsetof(CSDeathData, Z) == 0x8);
	static_assert(offsetof(CSDeathData, Souls) == 0x34);
	static_assert(offsetof(CSDeathData, Map) == 0x38);
	static_assert(offsetof(CSDeathData, HeroPoint) == 0x60);

#pragma pack(pop)

	// Native in-process access only. Call with actual mapped image base.
	// Pointers must remain live; no synchronization with game streaming is provided.
	inline WorldCharacterManager* GetWorldCharMan(std::uintptr_t base)
	{
		return *reinterpret_cast<WorldCharacterManager**>(base + Offsets::GWorldCharMan);
	}

	inline GameDataManager* GetGameDataMan(std::uintptr_t base)
	{
		return *reinterpret_cast<GameDataManager**>(base + Offsets::GGameDataMan);
	}

	inline PlayerInstance* GetLocalPlayer(std::uintptr_t base)
	{
		auto p = GetWorldCharMan(base);
		return p ? p->pPlayer : nullptr;
	}

	inline CSPlayerGameData* GetPlayerGameData(std::uintptr_t base)
	{
		auto p = GetGameDataMan(base);
		return p ? p->pCSPlayerGameData : nullptr;
	}

	inline std::size_t GetEntityCount(const WorldCharacterManager* p) {
		if (!p) return 0;
		auto a = reinterpret_cast<std::uintptr_t>(p->EntArray._data);
		auto b = reinterpret_cast<std::uintptr_t>(p->EntArray._last);
		return a && b >= a && (b-a)%8 == 0 && b-a <= 4096*8 ? (b-a)/8 : 0;
	}
	inline ChrIns* GetEntity(const WorldCharacterManager* p, std::size_t i)
	{
		return i < GetEntityCount(p) ? p->EntArray._data[i] : nullptr;
	}

	inline CharacterModules* GetCharModules(const ChrIns* p)
	{
		return p ? p->pCharModules : nullptr;
	}

	inline CSCharData* GetCharData(const ChrIns* p)
	{
		auto m = GetCharModules(p);
		return m ? m->pCharData : nullptr;
	}

	inline CSCharPhysics* GetCharPhysics(const ChrIns* p)
	{
		auto m = GetCharModules(p);
		return m ? m->pCharPhysics : nullptr;
	}

	// Flat layout mirrors, not proven native C++ inheritance.
	inline const ChrIns* AsChrIns(const PlayerInstance* p)
	{
		return reinterpret_cast<const ChrIns*>(p);
	}

	inline bool GetHealth(const ChrIns* p, int32_t& value)
	{
		auto d = GetCharData(p);
		if (!d) return false;
		value = d->CurrentHealth;
		return true;
	}

	inline bool GetMaxHealth(const ChrIns* p, int32_t& value)
	{
		auto d = GetCharData(p);
		if (!d) return false;
		value = d->MaxHealth;
		return true;
	}

	inline bool GetMana(const ChrIns* p, int32_t& value)
	{
		auto d = GetCharData(p);
		if (!d) return false;
		value = d->CurrentMana;
		return true;
	}

	inline bool GetMaxMana(const ChrIns* p, int32_t& value)
	{
		auto d = GetCharData(p);
		if (!d) return false;
		value = d->MaxMana;
		return true;
	}

	inline bool GetStamina(const ChrIns* p, int32_t& value)
	{
		auto d = GetCharData(p);
		if (!d) return false;
		value = d->CurrentStamina;
		return true;
	}

	inline bool GetMaxStamina(const ChrIns* p, int32_t& value)
	{
		auto d = GetCharData(p);
		if (!d) return false;
		value = d->MaxStamina;
		return true;
	}

	inline bool GetRelativePosition(const ChrIns* p, Vector3& value)
	{
		auto d = GetCharPhysics(p);
		if (!d) return false;
		value = d->RelativePosition;
		return true;
	}

	inline bool GetYaw(const ChrIns* p, float& radians)
	{
		auto d = GetCharPhysics(p);
		if (!d) return false;
		radians = std::atan2(d->sinAzimuth, d->cosAzimuth);
		return true;
	}

} // namespace ER
