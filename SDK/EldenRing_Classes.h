#pragma once

/**
 * Name: Elden Ring
 * Version: ~
 * Engine: ~
*/

#pragma pack(push, 0x01)
namespace HEXINTON
{

	// req structs
	namespace
	{
		//	GXBS::GXViewVolume
		struct GXViewVolume
		{
			char pad_0000[16]; //0x0000
			Matrix4x4 view; //0x0010
			Matrix4x4 inverseView; //0x0050
			Matrix4x4 projection; //0x0090
			Matrix4x4 viewProjection; //0x00D0
			int32_t width; //0x0110
			int32_t height; //0x0114
		}; //Size: 0x0118

		struct RenderCamerDesc
		{
			Matrix4x4 CameraToWorld; //0x0000
			char pad_0040[16]; //0x0040
			float VerticalFOVRadians; //0x0050
			float NearClip; //0x0054
			float FarClip; //0x0058
			int32_t width; //0x005C
			int32_t height; //0x0060
			char pad_0064[8]; //0x0064
			float AspectOverride; //0x006C
		}; //Size: 0x0070
	}

	// Template class for obtaining globals
	class CGlobals
	{
	public:
		static class GameManager**				GGameMan;
		static class GameDataManager**			GGameDataMan;
		static class WorldCharacterManager**	GWorldCharMan;
		static class WorldCharManDebugFlags**	GWorldCharManDbgFlgs;
		static class CameraMan**				GCameraMan;
		static class RenderMan**				GRenderMan;
	};

	//	AOB : 48 8B 05 ??	?? ?? ?? 80 B8 ?? ?? ?? ?? 0D 0F94 C0 C3	// broken
	class GameManager
	{
	private:	
		char                            		pad_0000[2720];			//0x0000
		float                           		X;						//0x0AA0 - X
		float                           		Y;						//0x0AA4 - Y
		float                           		Z;						//0x0AA8 - Z
		char                            		pad_0AAC[20];			//0x0AAC
		char									N0000458E;				//0x0AC0
		char									pad_0AC1[111];			//0x0AC1
		int										LastGrace;				//0x0B30
		char									pad_0B34[8];			//0x0B34
		int										TargetGrace;			//0x0B3C
	
	public:
	};

	//	AOB : 48 8B 05 ?? ?? ?? ?? 48 85 C0 74 05 48 8B 40 58 C3 C3
	class GameDataManager
	{
	private:	
		char									pad_0000[8];			//0x0000
		class  CSPlayerGameData*				pCSPlayerGameData;		//0x0008
		char                            		pad_0010[56];			//0x0010
		class CSDeathData*              		pDeathData;				//0x0048
		char                            		pad_0050[8];			//0x0050
		class CSGameSettings*           		pGameSettings;			//0x0058
		char                            		pad_0060[52];			//0x0060
		int32_t                         		Death_Count;			//0x0094 - Death Count
		char                            		pad_0098[8];			//0x0098
		int										PlayTime_ms;			//0x00A0
		char									pad_00A4[124];			//0x00A4
		int										NGplus;					//0x0120
		char									pad_0124[92];			//0x0124
	
	public:
	};
	
	//	AOB : 48 8B 05 ?? ?? ?? ?? 48 85 C0 74 0F 48 39 88
	class WorldCharacterManager
	{
	private:	
		char									pad_0008[69360];		//0x0008
		class LocalPlayer*						pLocalPlayer;			//0x10EF8
		char                            		pad_10F00[30084];		//0x10F00
		int32_t                         		Field_1_All_Character_Respawn;	//0x18484 - 1: All Character Respawn
		char                            		pad_18488[16];			//0x18488
		class CSBuddyData*              		pBuddyData;				//0x18498
		char                            		pad_184A0[23824];		//0x184A0
		class CSWorldEntityInfo*        		pEntityInfo;			//0x1E1B0
		char                            		pad_1E1B8[1168];		//0x1E1B8
		class CSCharacterSpawnData*     		pSpawnData;				//0x1E648
		char                            		pad_1E650[2912];		//0x1E650
		ElementArray<class PlayerInstance*>		pEntArray;				//0x1F1B0
	
	private:
		virtual void						vf_Function0();

	public:
		class LocalPlayer*					GetLocalPlayer();
		class PlayerInstance*				GetLocalPlayerInstance();
		class CharacterModules*				GetLocalPlayerCharModules();
		class CSCharData*					GetLocalPlayerCharData();
		class CSCharPhysics*				GetLocalPlayerCharPhysics();
		ElementArray<class PlayerInstance*>	GetEntityArray();
		DebugArray<class PlayerInstance*>	dbg_GetEntityArray();
	};	//Size: 0x10F00

	//	AOB : 48 8B 05 ?? ?? ?? ?? 48 85 C0 74 0F 48 39 88
	class WorldCharManDbg
	{
	private:
		char									pad_0000[8];			//0x0000
		//	class CSWorldChrManDbgImp*				pCSWorldChrManDbgImp;	//0x0008

	public:
	};	//Size: 0x0010
	
	//	AOB : 80 3D ?? ?? ?? ?? 00 0F 85 ?? ?? ?? ?? 32 C0 48 - points to first flag in WorldCharManDebugFlags ( -0x8 = WorldCharManDebug )
	class WorldCharManDebugFlags
	{
	private:
		bool									PlayerNoDead;			//0x0000
		bool									HorseNoDead;			//0x0001
		bool									PlayerExterminate;		//0x0002
		bool									AllNoGoodsConsume;		//0x0003
		bool									AllNoStaminaConsume;	//0x0004
		bool									AllNoFPConsume;			//0x0005
		bool									AllNoArrowsConsume;		//0x0006
		bool									AllNoMagicConsume;		//0x0007
		bool									PlayerHide;				//0x0008
		bool									PlayerSilence;			//0x0009
		bool									AllNoDead;				//0x000A
		bool									AllNoDamage;			//0x000B
		bool									AllNoHit;				//0x000C
		bool									AllNoAttack;			//0x000D
		bool									AllNoMove;				//0x000E
		bool									AllNoUpdateAi;			//0x000F
		bool									AllNoWeaponProtDurabilityDamage;	//0x0010
		bool									AllNoAshofWarConsume;				//0x0011
		bool									AllNoGoodsConsume2;					//0x0012
		char									pad_0013[21];	//0x0013
		class CSWorldChrManDbgImp*				pCSWorldChrManDbgImp;	//0x0028
		class WorldChrManDbg*					pWorldCharManDbg;		//0x0030

	public:

	};	//Size: 0x0038

	//	CSCameraManImp
	//	48 8B 0D ?? ?? ?? ?? 48 85 C9 74 ?? E8 ?? ?? ?? ?? 0F 28 48 ?? 0F 29 0D
	class CameraMan
	{
	private:
		char pad_0000[8]; //0x0000
		class CSPersCamera* pPersCamera; //0x0008

	public:

	}; //Size: 0x0010

	//	CSRenderManImp
	//	48 8B 1D ?? ?? ?? ?? E9 ?? ?? ?? ?? 48 83 EC ?? F3 0F 10 05
	class RenderMan
	{
	private:
		char pad_0000[16]; //0x0000
		class CSStageRend* pStageRender; //0x0010

	public:

	}; //Size: 0x0018

	class CSPersCamera
	{
	private:
		char pad_0000[16]; //0x0000
		Matrix4x4 CameraToWorld; //0x0010
		float VerticalFOVRadians; //0x0050
		float AspectRatio; //0x0054
		float NearClip; //0x0058
		float FarClip; //0x005C

	public:

	}; //Size: 0x0060

	class CSStageRend
	{
	private:
		char pad_0000[24]; //0x0000
		RenderCamerDesc* pRenderCamDesc; //0x0018
		char pad_0020[8]; //0x0020
		class CSPersCamera* pPersCamera; //0x0028
		char pad_0030[48]; //0x0030
		GXViewVolume ViewVolume; //0x0060

	public:

	}; //Size: 0x0178

	class CSPlayerGameData
	{
	private:
		char                            		pad_0000[8];			//0x0000
		int32_t                         		PlayerNo;				//0x0008 - PlayerNo
		char                            		pad_000C[4];			//0x000C
		int										Health;					//0x0010
		int										MaxHealth;				//0x0014
		int										BaseMaxHealth;			//0x0018
		int										Mana;					//0x001C
		int										MaxMana;				//0x0020
		int										BaseMaxMana;			//0x0024
		char									pad_0028[4];			//0x0028
		int										Stamina;				//0x002C
		int										MaxStamina;				//0x0030
		int										BaseMaxStamina;			//0x0034
		char									pad_0038[4];			//0x0038
		int										Vigor;					//0x003C
		int										Mind;					//0x0040
		int										Endurance;				//0x0044
		int										Strength;				//0x0048
		int										Dexterity;				//0x004C
		int										Intelligence;			//0x0050
		int										Faith;					//0x0054
		int										Arcane;					//0x0058
		int										Humanity;				//0x005C
		char                            		pad_0060[4];			//0x0060
		int32_t                         		Humanity_0064;			//0x0064 - Humanity
		int										Level;					//0x0068
		int										Souls;					//0x006C
		int										TotalSouls;				//0x0070
		char									pad_0074[4];			//0x0074
		int										Immunity;				//0x0078
		int										Immunity_;				//0x007C
		int										Robustness;				//0x0080
		int										Vitality;				//0x0084
		int										Robustness_;			//0x0088
		int										Focus;					//0x008C
		int										Focus_;					//0x0090
		char									pad_0094[8];			//0x0094
		wchar_t									N00004846[19];			//0x009C
		uint8_t                         		Voice_Type;				//0x00C2 - Voice Type
		uint8_t                         		Gift;					//0x00C3 - Gift
		char                            		pad_00C4[27];			//0x00C4
		bool									FurcallingFinger;		//0x00DF
		char									pad_00E0[2];			//0x00E0
		int										WeaponLevel;			//0x00E2
		char                            		pad_00E6[14];			//0x00E6
		int32_t                         		soloBreakInPoint;		//0x00F4 - soloBreakInPoint
		char                            		pad_00F8[4];			//0x00F8
		uint8_t                         		Scadutree_Blessing_Level_DLC;	//0x00FC - Scadutree Blessing Level -- DLC
		uint8_t                         		Revered_Spirit_Ash_Level_DLC;	//0x00FD - Revered Spirit Ash Level -- DLC
		char                            		pad_00FE[1];			//0x00FE
		char									GreatRune;				//0x00FF
		char									pad_0100[1];			//0x0100
		char									MaxEstusHP;				//0x0101
		char									MaxEstusMP;				//0x0102
		char									pad_0103[133];			//0x0103
		char									SwordArtPoint_Strength;		//0x0188
		char									SwordArtPoint_Dexterity;	//0x0189
		char									SwordArtPoint_Int;		//0x018A
		char									SwordArtPoint_Faith;	//0x018B
		char									pad_018C[252];			//0x018C
		int										Vigor_cor;				//0x0288
		int										Mind_cor;				//0x028C
		int										Endurance_cor;			//0x0290
		int32_t                         		Dexterity_For_Correction;	//0x0294 - Dexterity [For Correction]
		int										Strength_cor;			//0x0298
		int										Dexterity_cor;			//0x029C
		int										Intelligence_cor;		//0x02A0
		int										Faith_cor;				//0x02A4
		int										Arcane_cor;				//0x02A8
		char									pad_02AC[124];			//0x02AC
		char									ArmStyle;				//0x0328
		char									pad_0329[3];			//0x0329
		int										CurrentWepSlotOffset_Left;			//0x032C
		int										CurrentWepSlotOffset_Right;			//0x0330
		int										CurrentWepSlotOffset_LeftArrow;		//0x0334
		int										CurrentWepSlotOffset_RightArrow;	//0x0338
		int										CurrentWepSlotOffset_LeftBolt;		//0x033C
		int										CurrentWepSlotOffset_RightBolt;		//0x0340
		int32_t                         		Unknown_0344;			//0x0344
		int32_t                         		Unknown_0348;			//0x0348
		int32_t                         		Unknown_034C;			//0x034C
		int32_t                         		Unknown_0350;			//0x0350
		int32_t                         		Unknown_0354;			//0x0354
		int32_t                         		Unknown_0358;			//0x0358
		int32_t                         		Unknown_035C;			//0x035C
		int32_t                         		Unknown_0360;			//0x0360
		int32_t                         		Unknown_0364;			//0x0364
		int32_t                         		Unknown_0368;			//0x0368
		int32_t                         		Unknown_036C;			//0x036C
		int32_t                         		Unknown_0370;			//0x0370
		int32_t                         		Unknown_0374;			//0x0374
		int32_t                         		Unknown_0378;			//0x0378
		int32_t                         		Unknown_037C;			//0x037C
		int32_t                         		Unknown_0380;			//0x0380
		int32_t                         		Unknown_0384;			//0x0384
		int32_t                         		Accessory_1_0388;		//0x0388 - Accessory 1
		int32_t                         		Accessory_2_038C;		//0x038C - Accessory 2
		int32_t                         		Accessory_3_0390;		//0x0390 - Accessory 3
		int32_t                         		Accessory_4_0394;		//0x0394 - Accessory 4
		int32_t                         		Accessory_5_0398;		//0x0398 - Accessory 5
		int										PrimaryLeftWep;			//0x039C
		int										PrimaryRightWep;		//0x03A0
		int										SecondaryLeftWep;		//0x03A4
		int										SecondaryRightWep;		//0x03A8
		int										TertiaryLeftWep;		//0x03AC
		int										TertiaryRightWep;		//0x03B0
		int										PrimaryArrow;			//0x03B4
		int										PrimaryBolt;			//0x03B8
		int										SecondaryArrow;			//0x03BC
		int										SecondaryBolt;			//0x03C0
		int										TertiaryArrow;			//0x03C4
		int										TertiaryBolt;			//0x03C8
		int										Helmet;					//0x03CC
		int										Armor;					//0x03D0
		int										Gauntlet;				//0x03D4
		int										Leggings;				//0x03D8
		int										Hair;					//0x03DC
		int										Accessory_1;			//0x03E0
		int										Accessory_2;			//0x03E4
		int										Accessory_3;			//0x03E8
		int										Accessory_4;			//0x03EC
		int										Accessory_5;			//0x03F0
		char                            	pad_03F4[224];	//0x03F4
		int32_t                         	Max_Cracked_Pots;	//0x04D4 - Max Cracked Pots
		char                            	pad_04D8[4];	//0x04D8
		int32_t                         	Max_Ritual_Pots;	//0x04DC - Max Ritual Pots
		char                            	pad_04E0[56];	//0x04E0
		class CSMemorySlots*            	pMemorySlots;	//0x0518
		char                            	pad_0520[168];	//0x0520
		class CSPouchSlots*             	pPouchSlots;	//0x05C8
		char                            	pad_05D0[388];	//0x05D0
		int32_t                         	Face_Model_Id;	//0x0754 - Face_Model_Id
		int32_t                         	Hair_Model_Id;	//0x0758 - Hair_Model_Id
		int32_t                         	Eye_Model_Id;	//0x075C - Eye_Model_Id
		int32_t                         	Eyebrow_Model_Id;	//0x0760 - Eyebrow_Model_Id
		int32_t                         	Beard_Model_Id;	//0x0764 - Beard_Model_Id
		int32_t                         	Accessories_Model_Id;	//0x0768 - Accessories_Model_Id
		int32_t                         	Decal_Model_Id;	//0x076C - Decal_Model_Id
		int32_t                         	Eyelash_Model_Id;	//0x0770 - Eyelash_Model_Id
		uint8_t                         	Apparent_Age;	//0x0774 - Apparent Age
		uint8_t                         	Facial_Aesthetic;	//0x0775 - Facial Aesthetic
		uint8_t                         	Form_Emphasis;	//0x0776 - Form Emphasis
		uint8_t                         	Unk_Numen_128;	//0x0777 - Unk (Numen = 128)
		uint8_t                         	Brow_Ridge_Height;	//0x0778 - Brow Ridge Height
		uint8_t                         	Inner_Brow_Ridge;	//0x0779 - Inner Brow Ridge
		uint8_t                         	Outer_Brow_Ridge;	//0x077A - Outer Brow Ridge
		uint8_t                         	Cheekbone_Height;	//0x077B - Cheekbone Height
		uint8_t                         	Cheekbone_Depth;	//0x077C - Cheekbone Depth
		uint8_t                         	Cheekbone_Width;	//0x077D - Cheekbone Width
		uint8_t                         	Cheekbone_Protrusion;	//0x077E - Cheekbone Protrusion
		uint8_t                         	Cheeks;	//0x077F - Cheeks
		uint8_t                         	Chin_Tip_Position;	//0x0780 - Chin Tip Position
		uint8_t                         	Chin_Length;	//0x0781 - Chin Length
		uint8_t                         	Chin_Protrusion;	//0x0782 - Chin Protrusion
		uint8_t                         	Chin_Depth;	//0x0783 - Chin Depth
		uint8_t                         	Chin_Size;	//0x0784 - Chin Size
		uint8_t                         	Chin_Height;	//0x0785 - Chin Height
		uint8_t                         	Chin_Width;	//0x0786 - Chin Width
		uint8_t                         	Eye_Position;	//0x0787 - Eye Position
		uint8_t                         	Eye_Size;	//0x0788 - Eye Size
		uint8_t                         	EyeSlant;	//0x0789 - EyeSlant
		uint8_t                         	Eye_Spacing;	//0x078A - Eye Spacing
		uint8_t                         	Nose_Size;	//0x078B - Nose Size
		uint8_t                         	Nose_Forehead_Ratio;	//0x078C - Nose/Forehead Ratio
		uint8_t                         	Unknown_078D;	//0x078D
		uint8_t                         	Face_Protrusion;	//0x078E - Face Protrusion
		uint8_t                         	Vertical_Face_Ratio;	//0x078F - Vertical Face Ratio
		uint8_t                         	Facial_Feature_Slant;	//0x0790 - Facial Feature Slant
		uint8_t                         	Horizontal_Face_Ratio;	//0x0791 - Horizontal Face Ratio
		uint8_t                         	Unknown_0792;	//0x0792
		uint8_t                         	Forehead_Depth;	//0x0793 - Forehead Depth
		uint8_t                         	Forehead_Protrusion;	//0x0794 - Forehead Protrusion
		uint8_t                         	Unknown_0795;	//0x0795
		uint8_t                         	Jaw_Protrusion;	//0x0796 - Jaw Protrusion
		uint8_t                         	Jaw_With;	//0x0797 - Jaw With
		uint8_t                         	Lower_Jaw;	//0x0798 - Lower Jaw
		uint8_t                         	Jaw_Contour;	//0x0799 - Jaw Contour
		uint8_t                         	Lip_Shape;	//0x079A - Lip Shape
		uint8_t                         	Lip_Size;	//0x079B - Lip Size
		uint8_t                         	Lip_Fullness;	//0x079C - Lip Fullness
		uint8_t                         	Mouth_Expression;	//0x079D - Mouth Expression
		uint8_t                         	Lip_Protrusion;	//0x079E - Lip Protrusion
		uint8_t                         	Lip_Thickness;	//0x079F - Lip Thickness
		uint8_t                         	Mouth_Protrusion;	//0x07A0 - Mouth Protrusion
		uint8_t                         	Mouth_Slant;	//0x07A1 - Mouth Slant
		uint8_t                         	Mouth_Occlusion;	//0x07A2 - Mouth Occlusion
		uint8_t                         	Mouth_Position;	//0x07A3 - Mouth Position
		uint8_t                         	Mouth_Width;	//0x07A4 - Mouth Width
		uint8_t                         	Mouth_Chin_Distance;	//0x07A5 - Mouth-Chin Distance
		uint8_t                         	Nose_Ridge_Depth;	//0x07A6 - Nose Ridge Depth
		uint8_t                         	Nose_Ridge_Length;	//0x07A7 - Nose Ridge Length
		uint8_t                         	Nose_Position;	//0x07A8 - Nose Position
		uint8_t                         	Nose_Tip_Height;	//0x07A9 - Nose Tip Height
		uint8_t                         	Nostril_Slant;	//0x07AA - Nostril Slant
		uint8_t                         	Nostril_Size;	//0x07AB - Nostril Size
		uint8_t                         	Nostril_Width;	//0x07AC - Nostril Width
		uint8_t                         	Nose_Protrusion;	//0x07AD - Nose Protrusion
		uint8_t                         	Nose_Bridge_Height;	//0x07AE - Nose Bridge Height
		uint8_t                         	Nose_Bridge_Protrusion_1;	//0x07AF - Nose Bridge Protrusion 1
		uint8_t                         	Nose_Bridge_Protrusion_2;	//0x07B0 - Nose Bridge Protrusion 2
		uint8_t                         	Nose_Bridge_Width;	//0x07B1 - Nose Bridge Width
		uint8_t                         	Nose_Height;	//0x07B2 - Nose Height
		uint8_t                         	Nose_Slant;	//0x07B3 - Nose Slant
		uint8_t                         	Unknown_07B4;	//0x07B4
		uint8_t                         	Unknown_07B5;	//0x07B5
		uint8_t                         	Unknown_07B6;	//0x07B6
		uint8_t                         	Unknown_07B7;	//0x07B7
		uint8_t                         	Unknown_07B8;	//0x07B8
		uint8_t                         	Unknown_07B9;	//0x07B9
		uint8_t                         	Unknown_07BA;	//0x07BA
		uint8_t                         	Unknown_07BB;	//0x07BB
		uint8_t                         	Unknown_07BC;	//0x07BC
		uint8_t                         	Unknown_07BD;	//0x07BD
		uint8_t                         	Unknown_07BE;	//0x07BE
		uint8_t                         	Unknown_07BF;	//0x07BF
		uint8_t                         	Unknown_07C0;	//0x07C0
		uint8_t                         	Unknown_07C1;	//0x07C1
		uint8_t                         	Unknown_07C2;	//0x07C2
		uint8_t                         	Unknown_07C3;	//0x07C3
		uint8_t                         	Unknown_07C4;	//0x07C4
		uint8_t                         	Unknown_07C5;	//0x07C5
		uint8_t                         	Unknown_07C6;	//0x07C6
		uint8_t                         	Unknown_07C7;	//0x07C7
		uint8_t                         	Unknown_07C8;	//0x07C8
		uint8_t                         	Unknown_07C9;	//0x07C9
		uint8_t                         	Unknown_07CA;	//0x07CA
		uint8_t                         	Unknown_07CB;	//0x07CB
		uint8_t                         	Unknown_07CC;	//0x07CC
		uint8_t                         	Unknown_07CD;	//0x07CD
		uint8_t                         	Unknown_07CE;	//0x07CE
		uint8_t                         	Unknown_07CF;	//0x07CF
		uint8_t                         	Unknown_07D0;	//0x07D0
		uint8_t                         	Unknown_07D1;	//0x07D1
		uint8_t                         	Unknown_07D2;	//0x07D2
		uint8_t                         	Unknown_07D3;	//0x07D3
		uint8_t                         	Unknown_07D4;	//0x07D4
		uint8_t                         	Unknown_07D5;	//0x07D5
		uint8_t                         	Unknown_07D6;	//0x07D6
		uint8_t                         	Unknown_07D7;	//0x07D7
		uint8_t                         	Unknown_07D8;	//0x07D8
		uint8_t                         	Unknown_07D9;	//0x07D9
		uint8_t                         	Unknown_07DA;	//0x07DA
		uint8_t                         	Unknown_07DB;	//0x07DB
		uint8_t                         	Unknown_07DC;	//0x07DC
		uint8_t                         	Unknown_07DD;	//0x07DD
		uint8_t                         	Unknown_07DE;	//0x07DE
		uint8_t                         	Unknown_07DF;	//0x07DF
		uint8_t                         	Unknown_07E0;	//0x07E0
		uint8_t                         	Unknown_07E1;	//0x07E1
		uint8_t                         	Unknown_07E2;	//0x07E2
		uint8_t                         	Unknown_07E3;	//0x07E3
		uint8_t                         	Unknown_07E4;	//0x07E4
		uint8_t                         	Unknown_07E5;	//0x07E5
		uint8_t                         	Unknown_07E6;	//0x07E6
		uint8_t                         	Unknown_07E7;	//0x07E7
		uint8_t                         	Unknown_07E8;	//0x07E8
		uint8_t                         	Unknown_07E9;	//0x07E9
		uint8_t                         	Unknown_07EA;	//0x07EA
		uint8_t                         	Unknown_07EB;	//0x07EB
		uint8_t                         	Unknown_07EC;	//0x07EC
		uint8_t                         	Unknown_07ED;	//0x07ED
		uint8_t                         	Unknown_07EE;	//0x07EE
		uint8_t                         	Unknown_07EF;	//0x07EF
		uint8_t                         	Unknown_07F0;	//0x07F0
		uint8_t                         	Unknown_07F1;	//0x07F1
		uint8_t                         	Unknown_07F2;	//0x07F2
		uint8_t                         	Unknown_07F3;	//0x07F3
		uint8_t                         	Body_Scale_Head;	//0x07F4 - Body_Scale_Head
		uint8_t                         	Body_Scale_Breast;	//0x07F5 - Body_Scale_Breast
		uint8_t                         	Body_Scale_Abdomen;	//0x07F6 - Body_Scale_Abdomen
		uint8_t                         	Body_Scale_Arm_Right;	//0x07F7 - Body_Scale_Arm_Right
		uint8_t                         	Body_Scale_Leg_Right;	//0x07F8 - Body_Scale_Leg_Right
		uint8_t                         	Body_Scale_Arm_Left;	//0x07F9 - Body_Scale_Arm_Left
		uint8_t                         	Body_Scale_Leg_Left;	//0x07FA - Body_Scale_Leg_Left
		uint8_t                         	Skin_Color_r;	//0x07FB - Skin_Color_r
		uint8_t                         	Skin_Color_g;	//0x07FC - Skin_Color_g
		uint8_t                         	Skin_Color_b;	//0x07FD - Skin_Color_b
		uint8_t                         	Skin_Color_a;	//0x07FE - Skin_Color_a
		uint8_t                         	Skin_Pores;	//0x07FF - Skin_Pores
		uint8_t                         	Beard_Stubble;	//0x0800 - Beard_Stubble
		uint8_t                         	Skin_Dark_Circle;	//0x0801 - Skin_Dark_Circle
		uint8_t                         	Skin_Dark_Circle_Color_r;	//0x0802 - Skin_Dark_Circle_Color_r
		uint8_t                         	Skin_Dark_Circle_Color_g;	//0x0803 - Skin_Dark_Circle_Color_g
		uint8_t                         	Skin_Dark_Circle_Color_b;	//0x0804 - Skin_Dark_Circle_Color_b
		uint8_t                         	Cheeks_0805;	//0x0805 - Cheeks
		uint8_t                         	Cheeks_Color_r;	//0x0806 - Cheeks_Color_r
		uint8_t                         	Cheeks_Color_g;	//0x0807 - Cheeks_Color_g
		uint8_t                         	Cheeks_Color_b;	//0x0808 - Cheeks_Color_b
		uint8_t                         	Eyeliner;	//0x0809 - Eyeliner
		uint8_t                         	Eyeliner_Color_r;	//0x080A - Eyeliner_Color_r
		uint8_t                         	Eyeliner_Color_g;	//0x080B - Eyeliner_Color_g
		uint8_t                         	Eyeliner_Color_b;	//0x080C - Eyeliner_Color_b
		uint8_t                         	Eyeshadow_Lower;	//0x080D - Eyeshadow_Lower
		uint8_t                         	Eyeshadow_Lower_Color_r;	//0x080E - Eyeshadow_Lower_Color_r
		uint8_t                         	Eyeshadow_Lower_Color_g;	//0x080F - Eyeshadow_Lower_Color_g
		uint8_t                         	Eyeshadow_Lower_Color_b;	//0x0810 - Eyeshadow_Lower_Color_b
		uint8_t                         	Eyeshadow_Upper;	//0x0811 - Eyeshadow_Upper
		uint8_t                         	Eyeshadow_Upper_Color_r;	//0x0812 - Eyeshadow_Upper_Color_r
		uint8_t                         	Eyeshadow_Upper_Color_g;	//0x0813 - Eyeshadow_Upper_Color_g
		uint8_t                         	Eyeshadow_Upper_Color_b;	//0x0814 - Eyeshadow_Upper_Color_b
		uint8_t                         	Lipstick;	//0x0815 - Lipstick
		uint8_t                         	Lipstick_Color_r;	//0x0816 - Lipstick_Color_r
		uint8_t                         	Lipstick_Color_g;	//0x0817 - Lipstick_Color_g
		uint8_t                         	Lipstick_Color_b;	//0x0818 - Lipstick_Color_b
		uint8_t                         	Decal_Position_x;	//0x0819 - Decal_Position_x
		uint8_t                         	Decal_Position_y;	//0x081A - Decal_Position_y
		uint8_t                         	Decal_Angle;	//0x081B - Decal_Angle
		uint8_t                         	Decal_Scale;	//0x081C - Decal_Scale
		uint8_t                         	Decal_Color_r;	//0x081D - Decal_Color_r
		uint8_t                         	Decal_Color_g;	//0x081E - Decal_Color_g
		uint8_t                         	Decal_Color_b;	//0x081F - Decal_Color_b
		uint8_t                         	Unknown_0820;	//0x0820
		uint8_t                         	Decal_Flip;	//0x0821 - Decal_Flip
		uint8_t                         	Body_Hair;	//0x0822 - Body_Hair
		uint8_t                         	Body_Hair_Color_r;	//0x0823 - Body_Hair_Color_r
		uint8_t                         	Body_Hair_Color_g;	//0x0824 - Body_Hair_Color_g
		uint8_t                         	Body_Hair_Color_b;	//0x0825 - Body_Hair_Color_b
		uint8_t                         	Eye_Right_Color_r;	//0x0826 - Eye_Right_Color_r
		uint8_t                         	Eye_Right_Color_g;	//0x0827 - Eye_Right_Color_g
		uint8_t                         	Eye_Right_Color_b;	//0x0828 - Eye_Right_Color_b
		uint8_t                         	Eye_Right_Iris_Size;	//0x0829 - Eye_Right_Iris_Size
		uint8_t                         	Eye_Right_Clouding;	//0x082A - Eye_Right_Clouding
		uint8_t                         	Eye_Right_Clouding_r;	//0x082B - Eye_Right_Clouding_r
		uint8_t                         	Eye_Right_Clouding_g;	//0x082C - Eye_Right_Clouding_g
		uint8_t                         	Eye_Right_Clouding_b;	//0x082D - Eye_Right_Clouding_b
		uint8_t                         	Eye_Right_Sclera_r;	//0x082E - Eye_Right_Sclera_r
		uint8_t                         	Eye_Right_Sclera_g;	//0x082F - Eye_Right_Sclera_g
		uint8_t                         	Eye_Right_Sclera_b;	//0x0830 - Eye_Right_Sclera_b
		uint8_t                         	Eye_Right_Position;	//0x0831 - Eye_Right_Position
		uint8_t                         	Eye_Left_Color_r;	//0x0832 - Eye_Left_Color_r
		uint8_t                         	Eye_Left_Color_g;	//0x0833 - Eye_Left_Color_g
		uint8_t                         	Eye_Left_Color_b;	//0x0834 - Eye_Left_Color_b
		uint8_t                         	Eye_Left_Iris_Size;	//0x0835 - Eye_Left_Iris_Size
		uint8_t                         	Eye_Left_Clouding;	//0x0836 - Eye_Left_Clouding
		uint8_t                         	Eye_Left_Clouding_r;	//0x0837 - Eye_Left_Clouding_r
		uint8_t                         	Eye_Left_Clouding_g;	//0x0838 - Eye_Left_Clouding_g
		uint8_t                         	Eye_Left_Clouding_b;	//0x0839 - Eye_Left_Clouding_b
		uint8_t                         	Eye_Left_Sclera_r;	//0x083A - Eye_Left_Sclera_r
		uint8_t                         	Eye_Left_Sclera_g;	//0x083B - Eye_Left_Sclera_g
		uint8_t                         	Eye_Left_Sclera_b;	//0x083C - Eye_Left_Sclera_b
		uint8_t                         	Eye_Left_Position;	//0x083D - Eye_Left_Position
		uint8_t                         	Hair_Color_r;	//0x083E - Hair_Color_r
		uint8_t                         	Hair_Color_g;	//0x083F - Hair_Color_g
		uint8_t                         	Hair_Color_b;	//0x0840 - Hair_Color_b
		uint8_t                         	Hair_Color_a;	//0x0841 - Hair_Color_a
		uint8_t                         	Hair_Color_Root_Darkness;	//0x0842 - Hair_Color_Root_Darkness
		uint8_t                         	Hair_Color_White;	//0x0843 - Hair_Color_White
		uint8_t                         	Beard_Color_r;	//0x0844 - Beard_Color_r
		uint8_t                         	Beard_Color_g;	//0x0845 - Beard_Color_g
		uint8_t                         	Beard_Color_b;	//0x0846 - Beard_Color_b
		uint8_t                         	Beard_Color_a;	//0x0847 - Beard_Color_a
		uint8_t                         	Beard_Color_Root_Darkness;	//0x0848 - Beard_Color_Root_Darkness
		uint8_t                         	Beard_Color_White;	//0x0849 - Beard_Color_White
		uint8_t                         	Eyebrow_Color_r;	//0x084A - Eyebrow_Color_r
		uint8_t                         	Eyebrow_Color_g;	//0x084B - Eyebrow_Color_g
		uint8_t                         	Eyebrow_Color_b;	//0x084C - Eyebrow_Color_b
		uint8_t                         	Eyebrow_Color_a;	//0x084D - Eyebrow_Color_a
		uint8_t                         	Eyebrow_Color_Root_Darkness;	//0x084E - Eyebrow_Color_Root_Darkness
		uint8_t                         	Eyebrow_Color_White;	//0x084F - Eyebrow_Color_White
		uint8_t                         	Eyelash_Color_r;	//0x0850 - Eyelash_Color_r
		uint8_t                         	Eyelash_Color_g;	//0x0851 - Eyelash_Color_g
		uint8_t                         	Eyelash_Color_b;	//0x0852 - Eyelash_Color_b
		uint8_t                         	Accessories_Color_r;	//0x0853 - Accessories_Color_r
		uint8_t                         	Accessories_Color_g;	//0x0854 - Accessories_Color_g
		uint8_t                         	Accessories_Color_b;	//0x0855 - Accessories_Color_b
		uint8_t                         	Frenzied_Flame;	//0x0856 - Frenzied Flame
		uint8_t                         	Unknown_0857;	//0x0857
		uint8_t                         	Unknown_0858;	//0x0858
		uint8_t                         	Unknown_0859;	//0x0859
		uint8_t                         	Unknown_085A;	//0x085A
		uint8_t                         	Unknown_085B;	//0x085B
		uint8_t                         	Unknown_085C;	//0x085C
		uint8_t                         	Unknown_085D;	//0x085D
		uint8_t                         	Unknown_085E;	//0x085E
		uint8_t                         	Unknown_085F;	//0x085F
		char                            	pad_0860[16];	//0x0860
		float                           	Head;	//0x0870 - Head
		float                           	Chest;	//0x0874 - Chest
		float                           	Waist;	//0x0878 - Waist
		float                           	Left_arm;	//0x087C - Left arm
		float                           	Left_leg;	//0x0880 - Left leg
		float                           	Right_arm;	//0x0884 - Right arm
		float                           	Right_leg;	//0x0888 - Right leg
		char                            	pad_088C[76];	//0x088C
		class CSGestures*               	pGestures;	//0x08D8
		char                            	pad_08E0[52];	//0x08E0
		int32_t                         	Channel_Id;	//0x0914 - Channel Id

	public:
	};	//Size: 0x0918

	class LocalPlayer
	{
	private:
		class PlayerInstance*				pPlayer;					//0x0000
		int32_t								dwflag;						//0x0008

	public:
		PlayerInstance*						GetPlayerInstance();
	};	//Size: 0x000C

	class PlayerInstance
	{
	private:
		int32_t								HandleID;					//0x0008
		char								pad_000C[4];				//0x000C
		class LocalPlayer*					pLocalPlayer;				//0x0010
		char								pad_0018[16];				//0x0018
		class CharRes*						pCharRes;					//0x0028
		char								pad_0030[32];				//0x0030
		class CSCharModelIns*				pCharModelInstance;			//0x0050
		class CSPlayerCtrl*					pPlayerCtrl;				//0x0058
		char								pad_0060[8];				//0x0060
		int32_t								CharacterType;				//0x0068
		int32_t								TeamType;					//0x006C
		char								pad_0070[80];				//0x0070
		class CSTargetVelocityRecorder*		pTargetVelocityRecorder;	//0x00C0
		char								pad_00C8[40];				//0x00C8
		class PlayerInstance*				pPlayerInstance;			//0x00F0
		char								pad_00F8[128];				//0x00F8
		class CSSpecialEffect*				pSpecialEffects;			//0x0178
		char								pad_0180[8];				//0x0180
		int32_t								CharacterID;				//0x0188
		char								pad_018C[4];				//0x018C
		class CharacterModules*				pCharModules;				//0x0190
		char                            	pad_0198[44];	//0x0198
		uint8_t                         	AnotherNoGravityFlag;	//0x01C4 - AnotherNoGravityFlag
		uint8_t                         	Kill_Character;	//0x01C5 - Kill Character
		char                            	pad_01C6[2];	//0x01C6
		uint8_t                         	Disable_Chr_Sound;	//0x01C8 - Disable Chr Sound
		uint8_t                         	WaterInteraction_EnableAll;	//0x01C9 - WaterInteraction.EnableAll
		uint8_t                         	NoUpdate;	//0x01CA - NoUpdate
		char                            	pad_01CB[854];	//0x01CB
		uint8_t                         	ToggleDraw;	//0x0521 - ToggleDraw
		char                            	pad_0522[78];	//0x0522
		class CSPlayerGameData*         	pPlayerGameData;	//0x0570
		char                            	pad_0578[276];	//0x0578
		uint8_t                         	Horse;	//0x068C - Horse
		char                            	pad_068D[35];	//0x068D
		float                           	X;	//0x06B0 - X
		float                           	Y;	//0x06B4 - Y
		float                           	Z;	//0x06B8 - Z
		float                           	Player_Rad;	//0x06BC - Player Rad
		int32_t                         	MapID;	//0x06C0 - MapID
		float                           	X_06C4;	//0x06C4 - X
		float                           	Y_06C8;	//0x06C8 - Y
		float                           	Z_06CC;	//0x06CC - Z
		float                           	Player_Rad_06D0;	//0x06D0 - Player Rad
		int32_t                         	MapID_06D4;	//0x06D4 - MapID


	private:
		virtual void						vf_Function0();

	public:
		CharacterModules*					GetCharacterModules();
		int32_t								GetCharType();
		int32_t								GetTeam();
		void								SetCharType(const int32_t newType);
		void								SetTeam(const int32_t newTeam);
		bool								GetHP(int32_t& outHealth);
		bool								GetPos(Vector3& outPos);
		float								GetDistance(const Vector3 Other);
		void								SetHP(const int32_t value);
		void								SetPos(const Vector3 In);
	};	//Size: 0x06D8

	class CharacterModules
	{
	private:
		class CSCharData*					pCharData;					//0x0000
		class CSCharActionFlags*			pCharActionFlags;			//0x0008
		class CSCharBehaviorScripts*		pCharBehavScripts;			//0x0010
		class CSCharTimeAct*				pCharTimeAct;				//0x0018
		class CSCharResist*					pCharResist;				//0x0020
		class CSCharBehavior*				pCharBehavior;				//0x0028
		class CSCharBehaviorSync*			pCharBehaviorSync;			//0x0030
		class CSCharAi*						pCharAI;					//0x0038
		class CSPlayerSuperArmor*			pCharSuperArmor;			//0x0040
		class CSPlayerToughness*			pPlayerToughness;			//0x0048
		class CSCharTalk*					pCharTalk;					//0x0050
		class CSCharEvent*					pCharEvent;					//0x0058
		class CSPlayerMagic*				pPlayerMagic;				//0x0060
		class CSCharPhysics*				pCharPhysics;				//0x0068
		class CSCharFall*					pCharFall;					//0x0070
		class CSPlayerLadder*				PlayerLadder;				//0x0078
		class CSCharActionRequest*			pCharActionRequest;			//0x0080
		class CSCharThrow*					pCharThrow;					//0x0088
		class CSCharHitStop*				pCharHitStop;				//0x0090
		class CSPlayerDamage*				pPlayerDamage;				//0x0098
		char                            	pad_00A0[72];	//0x00A0
		class CSCharRide*               	pCharRide;	//0x00E8

	public:
		CSCharData*							GetCharData();
		CSCharPhysics*						GetCharPhysics();
		CSPlayerDamage*						GetPlayerDamage();
	};	//Size: 0x00F0
	
	class CSCharData
	{
	private:
		char								pad_0008[304];				//0x0008
		int32_t								CurrentHealth;				//0x0138
		int32_t								N000035E3;					//0x013C
		int32_t								MaxHealth;					//0x0140
		int32_t								BaseMaxHealth;				//0x0144
		int32_t								CurrentMana;				//0x0148
		int32_t								MaxMana;					//0x014C
		int32_t								BaseMaxMana;				//0x0150
		int32_t								CurrentStamina;				//0x0154
		int32_t								MaxStamina;					//0x0158
		int32_t								BaseMaxStamina;				//0x015C
		char                            	pad_0160[59];	//0x0160
		uint8_t                         	NoDead;	//0x019B - NoDead

	private:
		virtual void Function0();

	public:
		int32_t								GetHealth();
		int32_t								GetMaxHealth();
		void								SetHealth(const int32_t& value);
		int32_t								GetMana();
		int32_t								GetMaxMana();
		void								SetMana(const int32_t& value);
		int32_t								GetStamina();
		int32_t								GetMaxStamina();
		void								SetStamina(const int32_t& value);
	};	//Size: 0x019C

	class CSCharPhysics
	{
	private:
		class PlayerInstance*				pPlayerInstance;			//0x0008
		class PlayerInstance*				pPlayerInstance2;			//0x0010
		class CSCharPhysics*				pCharPhysics;				//0x0018
		class CSCharData*					pCharData;					//0x0020
		class hknpCapsuleShape*				pHKCapsule;					//0x0028
		char								pad_0030[36];				//0x0030
		float								sinAzimuth;					//0x0054
		char								pad_0058[4];				//0x0058
		float								cosAzimuth;					//0x005C
		char								pad_0060[16];				//0x0060
		Vector3								RelativePosition;			//0x0070
		char                            	pad_007C[44];	//0x007C
		class CSPhysicsTransform*       	pPhysicsTransform;	//0x00A8
		char                            	pad_00B0[291];	//0x00B0
		bool								bNoGravity;					//0x01D3

	private:
		virtual void						vf_Function0();

	public:
		Vector3								GetLocalPosition();
		void								SetLocalPosition(Vector3 newPosition);
		void								ToggleGravity();
	};	//Size: 0x01D4

	class CSWorldChrManDbgImp
	{
	private:
		char								pad_0000[102];				//0x0000
		bool								AllDrawHit;					//0x0066
		bool								HeadHitBoxDraw;				//0x0067
		char								pad_0068[48];				//0x0068
		bool								HitStop;					//0x0098
		char								pad_0099[3];				//0x0099
		float								HitStopTime_sec;			//0x009C
		float								HitStopTime2_sec;			//0x00A0
		char								pad_00A4[4];				//0x00A4
		class CSPadManipulator*				pCSPadMan;					//0x00A8
		class CSPlayerSessionHolder*		pCSPlayerSession;			//0x00B0
		char								pad_00B8[10];				//0x00B8
		bool								NewKnockbackMode;			//0x00C2
		char								pad_00C3[61];				//0x00C3
		bool								HeadDraw;					//0x0100
		char								pad_0101[143];				//0x0101
		class CSChrCam*						pChrCamera;					//0x0190

	public:
	};	//Size: 0x0198

	class WorldChrManDbg
	{
	private:
		char								pad_0008[16];				//0x0008
		class DLKRDLSystemHeapImpl*			pDLKRDLSystemHeapImpl;		//0x0018
		char								pad_0020[24];				//0x0020
		char*								czClassName;				//0x0038
		wchar_t*							czClassNameW;				//0x0040
		char								pad_0048[8];				//0x0048
		unsigned __int64					dwFlag;						//0x0050

	private:
		virtual void Function0();

	public:
	};	//Size: 0x0058

	class DLKRDLSystemHeapImpl
	{
	private:
		virtual void Function0();

	public:
	};	//Size: 0x0008

	class CSPadManipulator
	{
	private:
		virtual void Function0();

	public:
	};	//Size: 0x0008

	class CSPlayerSessionHolder
	{
	private:
		virtual void Function0();

	public:
	};	//Size: 0x0008

	class CSChrCam
	{
	private:
		virtual void Function0();

	public:
	};	//Size: 0x0008

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSCharResist
	{
	private:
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

	public:
	};	//Size: 0x0048

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSCharBehavior
	{
	private:
		char                            	pad_0000[6088];	//0x0000
		float                           	PlayAnimSpeed;	//0x17C8 - PlayAnimSpeed

	public:
	};	//Size: 0x17CC

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSPlayerSuperArmor
	{
	private:
		char                            	pad_0000[16];	//0x0000
		float                           	SADurability;	//0x0010 - SADurability  /
		float                           	SADurability_0014;	//0x0014 - SADurability
		char                            	pad_0018[4];	//0x0018
		float                           	recoverTime;	//0x001C - recoverTime
		uint8_t                         	break;	//0x0020 - break

	public:
	};	//Size: 0x0021

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSPlayerToughness
	{
	private:
		char                            	pad_0000[16];	//0x0000
		float                           	ToughnessDurability;	//0x0010 - ToughnessDurability /
		float                           	ToughnessDurability_0014;	//0x0014 - ToughnessDurability /
		float                           	ToughnessDurability_0018;	//0x0018 - ToughnessDurability
		char                            	pad_001C[4];	//0x001C
		float                           	recoverTime;	//0x0020 - recoverTime

	public:
	};	//Size: 0x0024

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSCharEvent
	{
	private:
		char                            	pad_0000[24];	//0x0000
		int32_t                         	Idle_Animation;	//0x0018 - Idle Animation

	public:
	};	//Size: 0x001C

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSCharActionRequest
	{
	private:
		char                            	pad_0000[144];	//0x0000
		int32_t                         	Current_Animation;	//0x0090 - Current Animation

	public:
	};	//Size: 0x0094

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSPlayerDamage
	{
	private:
		char                            	pad_0000[68];	//0x0000
		float                           	DamageRate;	//0x0044 - DamageRate

	public:
	};	//Size: 0x0048

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSCharRide
	{
	private:
		char                            	pad_0000[112];	//0x0000
		float                           	Horse_X;	//0x0070 - Horse_X
		float                           	Horse_Y;	//0x0074 - Horse_Y
		float                           	Horse_Z;	//0x0078 - Horse_Z
		char                            	pad_007C[196];	//0x007C
		class CSRideData*               	pRideData;	//0x0140

	public:
	};	//Size: 0x0148

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSCharTimeAct
	{
	private:
		char                            	pad_0000[64];	//0x0000
		int32_t                         	Current_animation;	//0x0040 - Current animation

	public:
	};	//Size: 0x0044

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSGameSettings
	{
	private:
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

	public:
	};	//Size: 0x0030

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSDeathData
	{
	private:
		float                           	X;	//0x0000 - X
		float                           	Y;	//0x0004 - Y
		float                           	Z;	//0x0008 - Z
		char                            	pad_000C[40];	//0x000C
		int32_t                         	Souls;	//0x0034 - Souls
		int32_t                         	Map;	//0x0038 - Map
		char                            	pad_003C[36];	//0x003C
		int32_t                         	HeroPoint;	//0x0060 - HeroPoint

	public:
	};	//Size: 0x0064

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSPlayerCtrl
	{
	private:
		char                            	pad_0000[232];	//0x0000
		uint8_t                         	SetEnableAI;	//0x00E8 - SetEnableAI
		char                            	pad_00E9[7];	//0x00E9
		uint8_t                         	Disable_Map_Collision;	//0x00F0 - Disable Map Collision
		char                            	pad_00F1[483];	//0x00F1
		float                           	Model_width_X;	//0x02D4 - Model width X
		float                           	Model_height;	//0x02D8 - Model height 
		float                           	Model_height_Z;	//0x02DC - Model height Z

	public:
	};	//Size: 0x02E0

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSSpecialEffect
	{
	private:
		char                            	pad_0000[8];	//0x0000
		class CSSpecialEffectEntry*     	pFirstEffect;	//0x0008

	public:
	};	//Size: 0x0010

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSSpecialEffectEntry
	{
	private:
		char                            	pad_0000[8];	//0x0000
		int32_t                         	SpEffectID;	//0x0008
		char                            	pad_000C[36];	//0x000C
		class CSSpecialEffectEntry*     	pNextEffect;	//0x0030

	public:
	};	//Size: 0x0038

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSMemorySlots
	{
	private:
		char                            	pad_0000[16];	//0x0000
		int32_t                         	Memory_Slot_1;	//0x0010 - Memory Slot 1
		char                            	pad_0014[4];	//0x0014
		int32_t                         	Memory_Slot_2;	//0x0018 - Memory Slot 2
		char                            	pad_001C[4];	//0x001C
		int32_t                         	Memory_Slot_3;	//0x0020 - Memory Slot 3
		char                            	pad_0024[4];	//0x0024
		int32_t                         	Memory_Slot_4;	//0x0028 - Memory Slot 4
		char                            	pad_002C[4];	//0x002C
		int32_t                         	Memory_Slot_5;	//0x0030 - Memory Slot 5
		char                            	pad_0034[4];	//0x0034
		int32_t                         	Memory_Slot_6;	//0x0038 - Memory Slot 6
		char                            	pad_003C[4];	//0x003C
		int32_t                         	Memory_Slot_7;	//0x0040 - Memory Slot 7
		char                            	pad_0044[4];	//0x0044
		int32_t                         	Memory_Slot_8;	//0x0048 - Memory Slot 8
		char                            	pad_004C[4];	//0x004C
		int32_t                         	Memory_Slot_9;	//0x0050 - Memory Slot 9
		char                            	pad_0054[4];	//0x0054
		int32_t                         	Memory_Slot_10;	//0x0058 - Memory Slot 10
		char                            	pad_005C[4];	//0x005C
		int32_t                         	Memory_Slot_11;	//0x0060 - Memory Slot 11
		char                            	pad_0064[4];	//0x0064
		int32_t                         	Memory_Slot_12;	//0x0068 - Memory Slot 12
		char                            	pad_006C[4];	//0x006C
		int32_t                         	Memory_Slot_13;	//0x0070 - Memory Slot 13
		char                            	pad_0074[4];	//0x0074
		int32_t                         	Memory_Slot_14;	//0x0078 - Memory Slot 14

	public:
	};	//Size: 0x007C

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSGestures
	{
	private:
		char                            	pad_0000[8];	//0x0000
		int32_t                         	Bow;	//0x0008 - Bow
		int32_t                         	Polite_Bow;	//0x000C - Polite Bow
		int32_t                         	My_Thanks;	//0x0010 - My Thanks
		int32_t                         	Curtsy;	//0x0014 - Curtsy
		int32_t                         	Reverential_Bow;	//0x0018 - Reverential Bow
		int32_t                         	My_Lord;	//0x001C - My Lord
		int32_t                         	Warm_Welcome;	//0x0020 - Warm Welcome
		int32_t                         	Wave;	//0x0024 - Wave
		int32_t                         	Casual_Greeting;	//0x0028 - Casual Greeting
		int32_t                         	Strength;	//0x002C - Strength!
		int32_t                         	As_You_Wish;	//0x0030 - As You Wish
		int32_t                         	Point_Forwards;	//0x0034 - Point Forwards
		int32_t                         	Point_Upwards;	//0x0038 - Point Upwards
		int32_t                         	Point_Downwards;	//0x003C - Point Downwards
		int32_t                         	Beckon;	//0x0040 - Beckon
		int32_t                         	Wait;	//0x0044 - Wait
		int32_t                         	Calm_Down;	//0x0048 - Calm Down!
		int32_t                         	Nod_In_Thought;	//0x004C - Nod In Thought
		int32_t                         	Extreme_Repentance;	//0x0050 - Extreme Repentance
		int32_t                         	Grovel_For_Mercy;	//0x0054 - Grovel For Mercy
		int32_t                         	Rallying_Cry;	//0x0058 - Rallying Cry
		int32_t                         	Heartening_Cry;	//0x005C - Heartening Cry
		int32_t                         	By_My_Sword;	//0x0060 - By My Sword
		int32_t                         	Hoslow_s_Oath;	//0x0064 - Hoslow's Oath
		int32_t                         	Fire_Spur_Me;	//0x0068 - Fire Spur Me
		int32_t                         	The_Carian_Oath;	//0x006C - The Carian Oath
		int32_t                         	Bravo;	//0x0070 - Bravo
		int32_t                         	Jump_for_Joy;	//0x0074 - Jump for Joy
		int32_t                         	Triumphant_Delight;	//0x0078 - Triumphant Delight
		int32_t                         	Fancy_Spin;	//0x007C - Fancy Spin
		int32_t                         	Finger_Snap;	//0x0080 - Finger Snap
		int32_t                         	Dejection;	//0x0084 - Dejection
		int32_t                         	Patches_Crouch;	//0x0088 - Patches' Crouch
		int32_t                         	Crossed_Legs;	//0x008C - Crossed Legs
		int32_t                         	Rest;	//0x0090 - Rest
		int32_t                         	Sitting_Sideways;	//0x0094 - Sitting Sideways
		int32_t                         	Dozing_Cross_Legged;	//0x0098 - Dozing Cross-Legged
		int32_t                         	Spread_Out;	//0x009C - Spread Out
		int32_t                         	Fetal_Position;	//0x00A0 - Fetal Position
		int32_t                         	Balled_Up;	//0x00A4 - Balled Up
		int32_t                         	What_Do_You_Want;	//0x00A8 - What Do You Want?
		int32_t                         	Prayer;	//0x00AC - Prayer
		int32_t                         	Desperate_Prayer;	//0x00B0 - Desperate Prayer
		int32_t                         	Rapture;	//0x00B4 - Rapture
		int32_t                         	Erudition;	//0x00B8 - Erudition
		int32_t                         	Outer_Order;	//0x00BC - Outer Order
		int32_t                         	Inner_Order;	//0x00C0 - Inner Order
		int32_t                         	Golden_Order_Totality;	//0x00C4 - Golden Order Totality
		int32_t                         	The_Ring_Pre_order;	//0x00C8 - The Ring (Pre-order)
		int32_t                         	The_Ring;	//0x00CC - The Ring
		int32_t                         	GoodsName;	//0x00D0 - ?GoodsName?
		int32_t                         	May_the_Best_Win;	//0x00D4 - May the Best Win
		int32_t                         	The_Two_Fingers;	//0x00D8 - The Two Fingers
		int32_t                         	Ring_of_Miquella_Pre_order;	//0x00DC - Ring of Miquella (Pre-order)
		int32_t                         	Let_Us_Go_Together;	//0x00E0 - Let Us Go Together
		int32_t                         	O_Mother;	//0x00E4 - O Mother
		int32_t                         	Ring_of_Miquella;	//0x00E8 - Ring of Miquella
		int32_t                         	Unused_Gesture;	//0x00EC - Unused Gesture
		int32_t                         	Unused_Gesture_00F0;	//0x00F0 - Unused Gesture
		int32_t                         	Unused_Gesture_00F4;	//0x00F4 - Unused Gesture
		int32_t                         	Unused_Gesture_00F8;	//0x00F8 - Unused Gesture
		int32_t                         	Unused_Gesture_00FC;	//0x00FC - Unused Gesture
		int32_t                         	Unused_Gesture_0100;	//0x0100 - Unused Gesture
		int32_t                         	Unused_Gesture_0104;	//0x0104 - Unused Gesture

	public:
	};	//Size: 0x0108

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSPouchSlots
	{
	private:
		char                            	pad_0000[8];	//0x0000
		uint8_t                         	Slot_1;	//0x0008 - Slot 1
		char                            	pad_0009[3];	//0x0009
		uint8_t                         	Slot_2;	//0x000C - Slot 2
		char                            	pad_000D[3];	//0x000D
		uint8_t                         	Slot_3;	//0x0010 - Slot 3
		char                            	pad_0011[3];	//0x0011
		uint8_t                         	Slot_4;	//0x0014 - Slot 4
		char                            	pad_0015[3];	//0x0015
		uint8_t                         	Slot_5;	//0x0018 - Slot 5
		char                            	pad_0019[3];	//0x0019
		uint8_t                         	Slot_6;	//0x001C - Slot 6

	public:
	};	//Size: 0x001D

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSCharacterSpawnData
	{
	private:
		char                            	pad_0000[176];	//0x0000
		float                           	SpawnPosX;	//0x00B0 - SpawnPosX
		float                           	SpawnPosY;	//0x00B4 - SpawnPosY
		float                           	SpawnPosZ;	//0x00B8 - SpawnPosZ
		char                            	pad_00BC[52];	//0x00BC
		int32_t                         	NpcParamID;	//0x00F0 - NpcParamID
		int32_t                         	NpcThinkParamID;	//0x00F4 - NpcThinkParamID
		int32_t                         	EventEntityID;	//0x00F8 - EventEntityID
		int32_t                         	TalkID;	//0x00FC - TalkID
		char                            	pad_0100[120];	//0x0100
		uint8_t                         	EnemyType;	//0x0178 - EnemyType
		uint8_t                         	Unknown_Player_Type;	//0x0179 - Unknown Player Type
		char                            	pad_017A[2];	//0x017A
		int32_t                         	CharacterInitParamID;	//0x017C - CharacterInitParamID
		int32_t                         	SpawnManipulatorType;	//0x0180 - SpawnManipulatorType

	public:
	};	//Size: 0x0184

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSWorldEntityInfo
	{
	private:
		char                            	pad_0000[32];	//0x0000
		int32_t                         	EntityCountOverWorld;	//0x0020 - EntityCountOverWorld

	public:
	};	//Size: 0x0024

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSBuddyData
	{
	private:
		char                            	pad_0000[32];	//0x0000
		int32_t                         	ForceSummon_Buddy_item_Id;	//0x0020 - ForceSummon Buddy {item Id]

	public:
	};	//Size: 0x0024

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSCameraData
	{
	private:
		float                           	X;	//0x0000 - X
		float                           	Y;	//0x0004 - Y
		float                           	Z;	//0x0008 - Z
		char                            	pad_000C[168];	//0x000C
		float                           	Yaw;	//0x00B4 - Yaw
		float                           	Pitch;	//0x00B8 - Pitch

	public:
	};	//Size: 0x00BC

	// Hexinton v8.0.5 PC reference; partial layout.
	class FieldArea
	{
	private:
		char                            	pad_0000[228];	//0x0000
		int32_t                         	FieldArea_PlayRegionId;	//0x00E4 - FieldArea:PlayRegionId

	public:
	};	//Size: 0x00E8

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSPhysicsTransform
	{
	private:
		char                            	pad_0000[24];	//0x0000
		class CSPhysicsCoordinates*     	pCoordinates;	//0x0018

	public:
	};	//Size: 0x0020

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSPhysicsCoordinates
	{
	private:
		char                            	pad_0000[208];	//0x0000
		float                           	X;	//0x00D0 - X
		float                           	Y;	//0x00D4 - Y
		float                           	Z;	//0x00D8 - Z

	public:
	};	//Size: 0x00DC

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSRideData
	{
	private:
		char                            	pad_0000[8];	//0x0000
		float                           	Horse_Z;	//0x0008 - Horse_Z

	public:
	};	//Size: 0x000C

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSWindow
	{
	private:
		char                            	pad_0000[40];	//0x0000
		uint64_t                        	Resolution_read_only;	//0x0028 - Resolution (read only)
		char                            	pad_0030[156];	//0x0030
		uint64_t                        	Windowed_Resolution;	//0x00CC - Windowed Resolution
		uint64_t                        	Fullscreen_Resolution;	//0x00D4 - Fullscreen Resolution
		uint64_t                        	Borderless_Windowed_Resolution;	//0x00DC - Borderless Windowed Resolution
		uint8_t                         	Screen_Mode;	//0x00E4 - Screen Mode
		char                            	pad_00E5[3];	//0x00E5
		int32_t                         	Auto_detect_best_rendering_settings;	//0x00E8 - Auto-detect best rendering settings | 自動描画調整
		int32_t                         	Quality_Setting;	//0x00EC - Quality Setting
		int32_t                         	Texture_quality;	//0x00F0 - Texture quality
		int32_t                         	Antialiasing_Quality;	//0x00F4 - Antialiasing Quality
		int32_t                         	SSAO;	//0x00F8 - SSAO
		int32_t                         	Depth_of_Field;	//0x00FC - Depth of Field
		int32_t                         	Motion_Blur;	//0x0100 - Motion Blur
		int32_t                         	Shadow_Quality;	//0x0104 - Shadow Quality
		int32_t                         	Lightning_Quality;	//0x0108 - Lightning Quality
		int32_t                         	Effects_Quality;	//0x010C - Effects Quality
		int32_t                         	Reflection_Quality;	//0x0110 - Reflection Quality
		int32_t                         	Water_Surface_Quality;	//0x0114 - Water Surface Quality
		int32_t                         	Shader_Quality;	//0x0118 - Shader Quality
		int32_t                         	Volumetric_Quality;	//0x011C - Volumetric Quality
		int32_t                         	Ray_Tracing_Quality;	//0x0120 - Ray Tracing Quality
		int32_t                         	Global_Illumination_Quality;	//0x0124 - Global Illumination Quality
		int32_t                         	Grass_Quality;	//0x0128 - Grass Quality

	public:
	};	//Size: 0x012C

	// Hexinton v8.0.5 PC reference; partial layout.
	class DamageCtrl
	{
	private:
		char                            	pad_0000[160];	//0x0000
		uint8_t                         	Debug_sphere_display;	//0x00A0 - Debug sphere display | デバッグ球表示
		uint8_t                         	Debug_sphere_display_2_2;	//0x00A1 - Debug sphere display 2 | デバッグ球表示2
		uint8_t                         	Display_debug_information;	//0x00A2 - Display debug information | デバッグ情報表示
		uint8_t                         	Display_the_farthest_attack_arrival_point;	//0x00A3 - Display the farthest attack arrival point | 最遠攻撃到達点を表示
		uint8_t                         	Damage_from_weapon_Damipoli;	//0x00A4 - Damage from weapon Damipoli | 武器ダミポリからダメージ発生するか
		uint8_t                         	Whether_damage_occurs_by_referring_to_attack_parameters;	//0x00A5 - Whether damage occurs by referring to attack parameters | 攻撃パラメータ参照してダメージ発生するか
		uint8_t                         	Whether_to_cast_the_damage_with_large_rotation_angle_in_multiple_times;	//0x00A6 - Whether to cast the damage with large rotation angle in multiple times | 回転角が大きいダメージを複数回に分けてシェイプキャストするか

	public:
	};	//Size: 0x00A7

	// Hexinton v8.0.5 PC reference; partial layout.
	class CHR_DBG
	{
	private:
		char                            	pad_0000[102];	//0x0000
		uint8_t                         	All_Draw_Hit;	//0x0066 - All Draw Hit
		uint8_t                         	Headhitbox_draw;	//0x0067 - Headhitbox draw
		char                            	pad_0068[48];	//0x0068
		float                           	HitStop;	//0x0098 - HitStop
		float                           	HitStopTime_sec;	//0x009C - HitStopTime [sec]
		float                           	HitStop_00A0;	//0x00A0 - HitStop
		char                            	pad_00A4[30];	//0x00A4
		uint8_t                         	New_KnockbackMode;	//0x00C2 - New KnockbackMode
		char                            	pad_00C3[61];	//0x00C3
		uint8_t                         	Head_Draw;	//0x0100 - Head Draw

	public:
	};	//Size: 0x0101

	// Hexinton v8.0.5 PC reference; partial layout.
	class VFXDbg
	{
	private:
		char                            	pad_0000[300];	//0x0000
		uint8_t                         	IsUseDistFromCamera;	//0x012C - IsUseDistFromCamera
		char                            	pad_012D[3];	//0x012D
		int32_t                         	VFX_ID;	//0x0130 - VFX ID
		float                           	Dist_From_Camera;	//0x0134 - Dist From Camera

	public:
	};	//Size: 0x0138

	// Hexinton v8.0.5 PC reference; partial layout.
	class CSPcKeyConfig
	{
	private:
		char                            	pad_0000[2096];	//0x0000
		uint8_t                         	Mouse_Sensitivity;	//0x0830 - Mouse Sensitivity
		uint8_t                         	Mouse_X_Axis;	//0x0831 - Mouse X-Axis
		uint8_t                         	Mouse_Y_Axis;	//0x0832 - Mouse Y-Axis

	public:
	};	//Size: 0x0833

	// Hexinton v8.0.5 PC reference; partial layout.
	class FieldAreaExtra
	{
	private:
		char                            	pad_0000[44];	//0x0000
		int32_t                         	FieldArea_MapID;	//0x002C - FieldArea:MapID

	public:
	};	//Size: 0x0030

}
#pragma pack(pop)