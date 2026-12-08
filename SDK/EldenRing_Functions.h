#pragma once

#include <cstdint>
#include "EldenRing_Signatures.h"

/**
 * Name: Elden Ring
 * Source: Team Hexinton v8.0.5 (PC)
 * Native call-site research for offline, in-process use.
 * Argument types are inferred from observed register usage.
 * Unknown return types are intentionally not exposed as results.
 * Resolve and validate addresses against the target build before use.
*/

namespace HEXINTON
{
	namespace Functions
	{
		// Scanner returns a unique match, or zero on failure.
		using ScanFunction = uintptr_t (*)(const char* Pattern);

		struct FunctionAddress
		{
			const char* Pattern;
			int32_t Adjustment;

			uintptr_t Resolve(ScanFunction Scan) const
			{
				if (!Scan || !Pattern) return 0;
				const uintptr_t Match = Scan(Pattern);
				return Match ? Match + Adjustment : 0;
			}
		};

		// These are function entry candidates, not arbitrary patch sites.
		// CT ID: 1337102522
		static constexpr FunctionAddress AddGesture = { Signatures::Scans::GestureAddCall.Pattern, 0 };
		// CT ID: 1337214603
		static constexpr FunctionAddress ApplyEffect = { Signatures::Scans::ApplyEffectAOBFecth.Pattern, 0 };
		// CT ID: 1987707035
		static constexpr FunctionAddress AddSpEffect = { Signatures::Scans::SpeEffect_add_1.Pattern, 0 };
		// CT ID: 1987707038
		static constexpr FunctionAddress RemoveSpEffect = { Signatures::Scans::SpeEffect_Erase_1.Pattern, 0 };
		// CT ID: 1987706527
		static constexpr FunctionAddress PlayBehavior = { Signatures::Scans::PlayAnimCall_.Pattern, 0 };
		// CT ID: 1337261261 -- Lua explicitly subtracts 0xD.
		static constexpr FunctionAddress PlayAnimation = { "74 ?? 48 85 D2 74 ?? 48 8D 4C 24 50", -0xD };
		// CT ID: 1337252674
		static constexpr FunctionAddress SpawnBullet = { Signatures::Scans::BulletSpawnCall.Pattern, 0 };
		// CT ID: 1337199697
		static constexpr FunctionAddress DespawnVFX = { Signatures::Scans::vfxfunc.Pattern, 0 };
		// CT ID: 1337271259
		static constexpr FunctionAddress ActivateBonfire = { "88 4C ?? ?? 53 ?? 83 EC ?? C6 44 ?? ?? 63 C6 44 ?? ?? 01 80 F9 01", 0 };
		static constexpr FunctionAddress ReplaceTool = { "?? 0F B6 F1 ?? 8B D8 ?? 8B F9 81 E2 FF FF FF 0F 0F BA EA ?? 89 54 ?? ?? ?? 81 C1", -0x19 };
		// CT ID: 1337271279
		static constexpr FunctionAddress UpdateFlaskAllocation = { "?? 8B ?? ?? ?? ?? ?? ?? 8B C1 ?? 8B ?? ?? ?? 85 C9 74 ?? ?? 85 C0 74 ?? ?? 83 F8 01 75 ?? 0F B6", 0 };

		// Windows x64 ABI. These prototypes model only observed arguments.
		// ApplyEffect's fifth stack argument is raw bits 0x3F800000;
		// the callee's exact type and width remain unverified.
		using AddGesture_t = void (*)(int32_t GestureParamID);
		using ApplyEffect_t = void (*)(void* SpecialEffects, int32_t EffectID, void* Source, void* Target, uint32_t RawArgument);
		using AddSpEffect_t = void (*)(void* Character, int32_t EffectID, void* Source, uint8_t Flag);
		using RemoveSpEffect_t = void (*)(void* SpecialEffects, int32_t EffectID);
		using PlayBehavior_t = void (*)(void* BehaviorContext, const char16_t* Name);
		using PlayAnimation_t = uint32_t (*)(void* BehaviorContext, const char16_t* Name);
		using SpawnBullet_t = void (*)(void* BulletManager, uint32_t* Handle, void* Input, void* Output);
		using DespawnVFX_t = void (*)(void* VFXDebug, int32_t Mode, void* Input);
		using ActivateBonfire_t = void (*)(uint32_t Level);
		using ReplaceTool_t = void (*)(void* EquipGameData, int32_t CurrentID, int32_t ReplacementID, uint32_t Flag);
		using UpdateFlaskAllocation_t = void (*)(uint32_t FlaskType, uint32_t Quantity);

		// Observed PC pointer-chain offsets. No automatic dereferencing.
		namespace Context
		{
			static constexpr uintptr_t WorldChrMan_Player = 0x1E508;
			static constexpr uintptr_t Player_SpecialEffects = 0x178;
			static constexpr uintptr_t Player_CharacterModules = 0x190;
			static constexpr uintptr_t Modules_Behavior = 0x28;
			static constexpr uintptr_t Behavior_Context = 0x10;
			static constexpr uintptr_t Context_Animation = 0x30;
			static constexpr uintptr_t GameDataMan_PlayerData = 0x8;
			static constexpr uintptr_t PlayerData_EquipData = 0x2B0;
		}

		// CT ID: 1337271236, menu script version 2.02.
		// Build-specific RVAs, not signatures. No automatic fallback.
		namespace MenuRVA
		{
			static constexpr uintptr_t MemorizeSpells = 0x80F600 + 0x3D0;
			static constexpr uintptr_t SortChest = 0x8104C0 + 0x3D0;
			static constexpr uintptr_t LevelUp = 0x810160 + 0x3D0;
			static constexpr uintptr_t AshesOfWar = 0x80EEE0 + 0x3D0;
			static constexpr uintptr_t FlaskAllocation = 0x80E080 + 0x3D0;
			static constexpr uintptr_t WondrousPhysick = 0x80DE30 + 0x3D0;
			static constexpr uintptr_t GreatRunes = 0x80D940 + 0x3D0;
			static constexpr uintptr_t Rebirth = 0x810BC0 + 0x3D0;
			static constexpr uintptr_t CosmeticsRennala = 0x80DC00 + 0x3D0;
			static constexpr uintptr_t CosmeticsMirror = 0x80DCB0 + 0x3D0;
			static constexpr uintptr_t SpiritTuning = 0x80DAF0 + 0x3D0;
			static constexpr uintptr_t Blacksmith = 0x80EBB0 + 0x3D0;
			static constexpr uintptr_t SmithingTable = 0x80F4F0 + 0x3D0;
			static constexpr uintptr_t SellItem = 0x80EDD0 + 0x3D0;
			static constexpr uintptr_t PurchaseItem = 0x80E770;
			static constexpr uintptr_t PowerOfRemembrance = 0x810920;
			static constexpr uintptr_t DragonCommunion = 0x810A70;
			static constexpr uintptr_t AlterGarments = 0x810220;
			static constexpr uintptr_t AshDuplication = 0x80DF30;
			static constexpr uintptr_t PuppetShards = 0x810370;
			static constexpr uintptr_t Puppet = 0x80E660;
			static constexpr uintptr_t RemembranceDuplication = 0x80E550;
			static constexpr uintptr_t EquipmentOfChampions = 0x80E400;
		}
		// Lua passes an empty string in the first argument slot.
		// Its native meaning is unknown; keep these as RVA research only.
	}
}
