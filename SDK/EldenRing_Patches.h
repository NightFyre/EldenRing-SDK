#pragma once

/**
 * Name: Elden Ring
 * Source: Team Hexinton v8.0.5 (PC)
 * Research stubs only. Intended for offline testing.
 * Signature names refer to HEXINTON::Signatures::Scans.
 * Resolve unique matches, validate instructions, capture original bytes,
 * and restore all affected sites before releasing hook storage.
 * No patch is implemented; false indicates no change was made.
*/

namespace HEXINTON
{
	namespace Patches
	{
		// CT ID: 1337257998
		// Signature: pausegame
		// Direct immediate edit. The table changes the comparison immediate at match + 6 from 0 to
		// 1. Restore the captured byte on disable.
		inline bool PauseGame(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// {$lua}
			// pausegame=AOBScanModuleUnique("eldenring.exe","80 BB 28 01 00 00 00 0F 84","+X")
			// if pausegame then
			//    writeByte(pausegame+6,1)
			// end
			// [DISABLE]
			// {$lua}
			// if pausegame then
			// writeByte(pausegame+6,0)
			// end
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337092232
		// Signature: loserunes
		// Direct instruction patch. Suppress the five-byte call at match + 3 in the death path.
		// Capture the original call including its relative displacement.
		inline bool NoRunesLossOnDeath(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// aobscanmodule(loserunes,eldenring.exe,48 8B D3 E8 xx xx xx xx 48 8B 5C 24 20 32 C0 48 83 C4 28 C3) // should be unique
			// alloc(newmem,$10,loserunes)
			// registersymbol(loserunes)
			// label(loserunesread)
			// registersymbol(loserunesread)
			// 
			// newmem:
			// loserunesread:
			//  readmem(loserunes+3,5)
			// 
			// loserunes+3:
			//   nop 5
			// 
			// [DISABLE]
			// 
			// loserunes+3:
			//   readmem(loserunesread,5)
			// 
			// dealloc(*)
			// unregistersymbol(*)
			// 
			// {1.07
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe.text+583AC1
			// 
			// eldenring.exe+587081 - 48 8D 0D 98093902     - lea rcx,[eldenring.exe+2917A20]
			// eldenring.exe+587088 - E8 93E28901           - call eldenring.exe+1E25320
			// eldenring.exe+58708D - 48 8B 0D E4706C03     - mov rcx,[eldenring.exe+3C4E178]
			// eldenring.exe+587094 - 48 8B 89 80000000     - mov rcx,[rcx+00000080]
			// eldenring.exe+58709B - 41 B0 01              - mov r8l,01
			// eldenring.exe+58709E - 48 8B D3              - mov rdx,rbx
			// eldenring.exe+5870A1 - E8 7AC10500           - call eldenring.exe+5E3220 <<<<<<<<<< INJECT
			// eldenring.exe+5870A6 - 48 8B 5C 24 20        - mov rbx,[rsp+20]
			// eldenring.exe+5870AB - 32 C0                 - xor al,al
			// eldenring.exe+5870AD - 48 83 C4 28           - add rsp,28
			// eldenring.exe+5870B1 - C3                    - ret
			// eldenring.exe+5870B2 - 48 8B 49 60           - mov rcx,[rcx+60]
			// eldenring.exe+5870B6 - 48 8D 54 24 30        - lea rdx,[rsp+30]
			// eldenring.exe+5870BB - E9 ED710100           - jmp eldenring.exe+59E2AD
			// eldenring.exe+5870C0 - 48 8B C4              - mov rax,rsp
			// eldenring.exe+5870C3 - 57                    - push rdi
			// eldenring.exe+5870C4 - 48 83 EC 60           - sub rsp,60
			// eldenring.exe+5870C8 - 48 C7 40 D8 FEFFFFFF  - mov qword ptr [rax-28],FFFFFFFFFFFFFFFE
			// eldenring.exe+5870D0 - 48 89 58 10           - mov [rax+10],rbx
			// eldenring.exe+5870D4 - 48 8B D9              - mov rbx,rcx
			// eldenring.exe+5870D7 - 48 C7 40 E8 FFFFFFFF  - mov qword ptr [rax-18],FFFFFFFFFFFFFFFF
			// eldenring.exe+5870DF - 48 C7 40 F0 FFFFFFFF  - mov qword ptr [rax-10],FFFFFFFFFFFFFFFF
			// eldenring.exe+5870E7 - C7 40 08 FFFFFFFF     - mov [rax+08],FFFFFFFF
			// 
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337309228
		// Signature: rune_multiplier
		// Detour the rune calculation; substitute the configurable multiplier before the floating-
		// point multiplication and integer conversion. Preserve the displaced eight bytes and
		// resume after them.
		inline bool RuneMultiplier(bool enable, float multiplier = 2.0f)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// 
			// aobscanmodule(rune_multiplier,eldenring.exe,f3 0f 59 c1 f3 0f 2c f8 48 8b 8b) // should be unique
			// alloc(newmem,$1000,rune_multiplier)
			// 
			// label(code)
			// label(return)
			// label(rn_mult)
			// registersymbol(rn_mult)
			// 
			// newmem:
			//   movss xmm0, [rn_mult]
			// code:
			//   mulss xmm0,xmm1
			//   cvttss2si edi,xmm0
			//   jmp return
			// 
			// rn_mult:
			//  dd (float)2
			// 
			// rune_multiplier:
			//   jmp newmem
			//   nop 3
			// return:
			// registersymbol(rune_multiplier)
			// 
			// [DISABLE]
			// 
			// rune_multiplier:
			//   db F3 0F 59 C1 F3 0F 2C F8
			// 
			// unregistersymbol(*)
			// dealloc(*)
			// 
			// {
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+630CB3
			// 
			// eldenring.exe+630C90: 74 37                 - je eldenring.exe+630CC9
			// eldenring.exe+630C92: E8 29 B8 DB FF        - call eldenring.exe+3EC4C0
			// eldenring.exe+630C97: 84 C0                 - test al,al
			// eldenring.exe+630C99: 74 2E                 - je eldenring.exe+630CC9
			// eldenring.exe+630C9B: 40 84 F6              - test sil,sil
			// eldenring.exe+630C9E: 74 1B                 - je eldenring.exe+630CBB
			// eldenring.exe+630CA0: 48 8B 8B 78 01 00 00  - mov rcx,[rbx+00000178]
			// eldenring.exe+630CA7: E8 64 83 EB FF        - call eldenring.exe+4E9010
			// eldenring.exe+630CAC: 66 0F 6E CF           - movd xmm1,edi
			// eldenring.exe+630CB0: 0F 5B C9              - cvtdq2ps xmm1,xmm1
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+630CB3: F3 0F 59 C1           - mulss xmm0,xmm1
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+630CB7: F3 0F 2C F8           - cvttss2si edi,xmm0
			// eldenring.exe+630CBB: 48 8B 8B 70 05 00 00  - mov rcx,[rbx+00000570]
			// eldenring.exe+630CC2: 8B D7                 - mov edx,edi
			// eldenring.exe+630CC4: E8 37 77 C2 FF        - call AddSoul_Call
			// eldenring.exe+630CC9: 48 8B 5C 24 30        - mov rbx,[rsp+30]
			// eldenring.exe+630CCE: 48 8B 74 24 38        - mov rsi,[rsp+38]
			// eldenring.exe+630CD3: 48 83 C4 20           - add rsp,20
			// eldenring.exe+630CD7: 5F                    - pop rdi
			// eldenring.exe+630CD8: C3                    - ret
			// eldenring.exe+630CD9: CC                    - int 3
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			(void)multiplier;
			return false;
		}

		// CT ID: 1337257034
		// Signature: craftitem
		// Signature: smith_rune_cost
		// Signature: no_smith_cost
		// Signature: free_craft_mat
		// Four-site patch. The table suppresses a conditional move and uses three detours to zero
		// rune and material costs. Treat all sites as one transaction; restore captured
		// instructions and any changed data.
		inline bool FreeCraftingAndWeaponUpgrading(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// aobscanmodule(craftitem,eldenring.exe,0f 4f f8 48 83 c3) // should be unique
			// registersymbol(craftitem)
			// aobscanmodule(smith_rune_cost,eldenring.exe,83 38 ? 4c 0f 4f c0) // should be unique
			// alloc(newmem,$1000,smith_rune_cost)
			// aobscanmodule(no_smith_cost,eldenring.exe,8B 7B 0C 48 8B C8) // should be unique
			// alloc(newmem1,$1000,no_smith_cost)
			// aobscanmodule(free_craft_mat,eldenring.exe,0f b7 50 ? 66 3b ca 77) // should be unique
			// alloc(newmem2,$1000,free_craft_mat)
			// 
			// craftitem:
			//   nop 3
			// 
			// label(code)
			// label(return)
			// label(code1)
			// label(return1)
			// label(no_smith_costread)
			// registersymbol(no_smith_costread)
			// label(code2)
			// label(return2)
			// label(free_craft_matread)
			// registersymbol(free_craft_matread)
			// 
			// newmem:
			//   mov [rax],#0
			// code:
			//   cmp dword ptr [rax],00
			//   cmovg r8,rax
			//   jmp return
			// 
			// newmem1:
			//   db C7 43
			//   readmem(no_smith_cost+2,1)            // mov [rbx+0C], 0
			//   db 00 00 00 00
			//  code1:
			//   readmem(no_smith_cost,6)
			//   jmp return1
			// 
			// no_smith_costread:
			//  readmem(no_smith_cost,6)
			// 
			// newmem2:
			//   db 66 C7 40
			//   readmem(free_craft_mat+3,1)     //mov word ptr [rax+1A], 0
			//   db 00 00
			// code2:
			//   readmem(free_craft_mat,7)
			//   jmp return2
			// 
			// free_craft_matread:
			//  readmem(free_craft_mat,7)
			// 
			// smith_rune_cost:
			//   jmp newmem
			//   nop 2
			// return:
			// registersymbol(smith_rune_cost)
			// 
			// no_smith_cost:
			//   jmp newmem1
			//   nop
			// return1:
			// registersymbol(no_smith_cost)
			// 
			// free_craft_mat:
			//   jmp newmem2
			//   nop 2
			// return2:
			// registersymbol(free_craft_mat)
			// 
			// 
			// [DISABLE]
			// craftitem:
			//   db 0F 4F F8
			// smith_rune_cost:
			//   db 83 38 00 4C 0F 4F C0
			// no_smith_cost:
			//   readmem(no_smith_costread,6)
			// free_craft_mat:
			//   readmem(free_craft_matread,7)
			// 
			// unregistersymbol(*)
			// dealloc(*)
			// 
			// {
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+7995F5
			// 
			// eldenring.exe+7995CF: 48 89 5C 24 40  - mov [rsp+40],rbx
			// eldenring.exe+7995D4: 48 89 74 24 58  - mov [rsp+58],rsi
			// eldenring.exe+7995D9: 48 8B F2        - mov rsi,rdx
			// eldenring.exe+7995DC: 0F B6 52 08     - movzx edx,byte ptr [rdx+08]
			// eldenring.exe+7995E0: 45 33 C0        - xor r8d,r8d
			// eldenring.exe+7995E3: 48 8D 46 0C     - lea rax,[rsi+0C]
			// eldenring.exe+7995E7: 44 89 44 24 48  - mov [rsp+48],r8d
			// eldenring.exe+7995EC: 84 D2           - test dl,dl
			// eldenring.exe+7995EE: 75 1F           - jne eldenring.exe+79960F
			// eldenring.exe+7995F0: 4C 8D 44 24 48  - lea r8,[rsp+48]
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+7995F5: 83 38 00        - cmp dword ptr [rax],00
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+7995F8: 4C 0F 4F C0     - cmovg r8,rax
			// eldenring.exe+7995FC: 41 8B 18        - mov ebx,[r8]
			// eldenring.exe+7995FF: E8 FC 09 00 00  - call eldenring.exe+79A000
			// eldenring.exe+799604: 3B D8           - cmp ebx,eax
			// eldenring.exe+799606: 76 56           - jna eldenring.exe+79965E
			// eldenring.exe+799608: 32 C0           - xor al,al
			// eldenring.exe+79960A: E9 98 00 00 00  - jmp eldenring.exe+7996A7
			// eldenring.exe+79960F: 48 8D 4C 24 48  - lea rcx,[rsp+48]
			// eldenring.exe+799614: 44 39 00        - cmp [rax],r8d
			// eldenring.exe+799617: 48 0F 4F C8     - cmovg rcx,rax
			// }
			// {no_smith_cost
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+799688
			// 
			// eldenring.exe+79965E: 48 8B 5E 18              - mov rbx,[rsi+18]
			// eldenring.exe+799662: 48 3B 5E 20              - cmp rbx,[rsi+20]
			// eldenring.exe+799666: 74 3D                    - je eldenring.exe+7996A5
			// eldenring.exe+799668: 0F 1F 84 00 00 00 00 00  - nop dword ptr [rax+rax+00000000]
			// eldenring.exe+799670: 48 8D 44 24 48           - lea rax,[rsp+48]
			// eldenring.exe+799675: 48 89 44 24 50           - mov [rsp+50],rax
			// eldenring.exe+79967A: 48 8D 54 24 48           - lea rdx,[rsp+48]
			// eldenring.exe+79967F: 48 8B CB                 - mov rcx,rbx
			// eldenring.exe+799682: E8 F9 16 FC FF           - call eldenring.exe+75AD80
			// eldenring.exe+799687: 90                       - nop
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+799688: 8B 7B 0C                 - mov edi,[rbx+0C]
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+79968B: 48 8B C8                 - mov rcx,rax
			// eldenring.exe+79968E: E8 AD 18 FC FF           - call eldenring.exe+75AF40
			// eldenring.exe+799693: 3B C7                    - cmp eax,edi
			// eldenring.exe+799695: 0F 82 6D FF FF FF        - jb eldenring.exe+799608
			// eldenring.exe+79969B: 48 83 C3 18              - add rbx,18
			// eldenring.exe+79969F: 48 3B 5E 20              - cmp rbx,[rsi+20]
			// eldenring.exe+7996A3: 75 CB                    - jne eldenring.exe+799670
			// eldenring.exe+7996A5: B0 01                    - mov al,01
			// eldenring.exe+7996A7: 48 8B 5C 24 40           - mov rbx,[rsp+40]
			// eldenring.exe+7996AC: 48 8B 74 24 58           - mov rsi,[rsp+58]
			// }
			// {craftitem
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+75B126
			// 
			// eldenring.exe+75B107: EB 02                 - jmp eldenring.exe+75B10B
			// eldenring.exe+75B109: 33 C9                 - xor ecx,ecx
			// eldenring.exe+75B10B: 48 81 C1 B0 02 00 00  - add rcx,000002B0
			// eldenring.exe+75B112: 49 8B D6              - mov rdx,r14
			// eldenring.exe+75B115: E8 46 85 AE FF        - call eldenring.exe+243660
			// eldenring.exe+75B11A: 33 D2                 - xor edx,edx
			// eldenring.exe+75B11C: F7 73 0C              - div [rbx+0C]
			// eldenring.exe+75B11F: EB 03                 - jmp eldenring.exe+75B124
			// eldenring.exe+75B121: 41 8B C7              - mov eax,r15d
			// eldenring.exe+75B124: 3B F8                 - cmp edi,eax
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+75B126: 0F 4F F8              - cmovg edi,eax
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+75B129: 48 83 C3 18           - add rbx,18
			// eldenring.exe+75B12D: 48 3B 5E 20           - cmp rbx,[rsi+20]
			// eldenring.exe+75B131: 0F 85 79 FF FF FF     - jne eldenring.exe+75B0B0
			// eldenring.exe+75B137: 4C 8B 74 24 60        - mov r14,[rsp+60]
			// eldenring.exe+75B13C: 41 3B EF              - cmp ebp,r15d
			// eldenring.exe+75B13F: 41 0F 4F EF           - cmovg ebp,r15d
			// eldenring.exe+75B143: 3B EF                 - cmp ebp,edi
			// eldenring.exe+75B145: 0F 4C FD              - cmovl edi,ebp
			// eldenring.exe+75B148: 8B C7                 - mov eax,edi
			// eldenring.exe+75B14A: 48 83 C4 20           - add rsp,20
			// }
			// {free_craft_mat
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe.text+75991A
			// 
			// eldenring.exe.text+7598F8: 48 8B CB        - mov rcx,rbx
			// eldenring.exe.text+7598FB: E8 E0 C8 FB FF  - call 7FF601ED71E0
			// eldenring.exe.text+759900: 48 8B C8        - mov rcx,rax
			// eldenring.exe.text+759903: E8 D8 ED F0 FF  - call 7FF601E296E0
			// eldenring.exe.text+759908: B9 01 00 00 00  - mov ecx,00000001
			// eldenring.exe.text+75990D: 84 C0           - test al,al
			// eldenring.exe.text+75990F: 74 21           - je 7FF601F1A932
			// eldenring.exe.text+759911: 48 8B 43 60     - mov rax,[rbx+60]
			// eldenring.exe.text+759915: 48 85 C0        - test rax,rax
			// eldenring.exe.text+759918: 74 0F           - je 7FF601F1A929
			// // ---------- INJECTING HERE ----------
			// eldenring.exe.text+75991A: 0F B7 50 1A     - movzx edx,word ptr [rax+1A]
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe.text+75991E: 66 3B CA        - cmp cx,dx
			// eldenring.exe.text+759921: 77 03           - ja 7FF601F1A926
			// eldenring.exe.text+759923: 0F B7 CA        - movzx ecx,dx
			// eldenring.exe.text+759926: 0F B7 C9        - movzx ecx,cx
			// eldenring.exe.text+759929: 8B C7           - mov eax,edi
			// eldenring.exe.text+75992B: 99              - cdq
			// eldenring.exe.text+75992C: F7 F9           - idiv ecx
			// eldenring.exe.text+75992E: 8B C8           - mov ecx,eax
			// eldenring.exe.text+759930: EB 05           - jmp 7FF601F1A937
			// eldenring.exe.text+759932: 3B F9           - cmp edi,ecx
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337257018
		// Signature: requirements
		// The table detours a weapon parameter read and zeros strength, dexterity, intelligence,
		// faith and arcane requirements. It also changes unrelated weapon fields; avoid those side
		// effects. Cache and restore any modified parameter rows.
		inline bool IgnoreWeaponStatRequirements(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// 
			// aobscanmodule(requirements,eldenring.exe,44 0f b6 80 ? ? ? ? 8b d3 e8 ? ? ? ? e9 ? ? ? ? 81 fb ? ? ? ? 75 ? 4d 8b c7 48 8d 55 ? 48 8b cf e8 ? ? ? ? 48 8b 45 ? 49 8b ce 48 85 c0 0f 84 ? ? ? ? 44 0f b6 80 ? ? ? ? 8b d3 e8 ? ? ? ? e9 ? ? ? ? 81 fb ? ? ? ? 75 ? 4d 8b c7 48 8d 55 ? 48 8b cf e8 ? ? ? ? 48 8b 45 ? 49 8b ce 48 85 c0 0f 84 ? ? ? ? 44 0f b6 80 ? ? ? ? 8b d3 e8 ? ? ? ? e9 ? ? ? ? 81 fb ? ? ? ? 75 ? 4d 8b c7 48 8d 55 ? 48 8b cf e8 ? ? ? ? 48 8b 45 ? 49 8b ce 48 85 c0 0f 84 ? ? ? ? 44 0f b6 80 ? ? ? ? 8b d3 e8 ? ? ? ? e9 ? ? ? ? 81 fb ? ? ? ? 75 ? 4d 8b c7 48 8d 55 ? 48 8b cf e8 ? ? ? ? 48 8b 45 ? 49 8b ce) // should be unique
			// alloc(newmem,$1000,requirements)
			// 
			// label(code)
			// label(return)
			// 
			// newmem:
			//   mov byte ptr [rax+00000105], #231       //equip hands
			//   mov byte ptr [rax+000000F2], 0         //requirement2-5
			//   mov byte ptr [rax+000000F3], 0
			//   mov byte ptr [rax+000000F4], 0
			//   mov byte ptr [rax+000000F5], 0
			//   mov byte ptr [rax+000000F7], #200     //Attack Base Parry
			//   mov byte ptr [rax+000000F8], #200     //defense Base Parry
			//   mov byte ptr [rax+0000019C], (float)999 //correct luck
			//   mov byte ptr [rax+00000195], 0           //Arcane Req
			// code:
			//   movzx r8d,byte ptr [rax+000000F2]
			//   jmp return
			// 
			// requirements:
			//   jmp newmem
			//   nop 3
			// return:
			// registersymbol(requirements)
			// 
			// [DISABLE]
			// 
			// requirements:
			//   db 44 0F B6 80 F2 00 00 00
			// 
			// unregistersymbol(*)
			// dealloc(*)
			// 
			// {
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+857D16
			// eldenring.exe.text+85A01F: E8 2C 3E 00 00           - call eldenring.exe.text+85DE50
			// eldenring.exe.text+85A024: E9 9F E5 FF FF           - jmp eldenring.exe.text+8585C8
			// eldenring.exe.text+85A029: 81 FB 76 01 00 00        - cmp ebx,00000176
			// eldenring.exe.text+85A02F: 75 3E                    - jne eldenring.exe.text+85A06F
			// eldenring.exe.text+85A031: 4D 8B C7                 - mov r8,r15
			// eldenring.exe.text+85A034: 48 8D 55 80              - lea rdx,[rbp-80]
			// eldenring.exe.text+85A038: 48 8B CF                 - mov rcx,rdi
			// eldenring.exe.text+85A03B: E8 D0 3C 00 00           - call eldenring.exe.text+85DD10
			// eldenring.exe.text+85A040: 4C 39 6D 88              - cmp [rbp-78],r13
			// eldenring.exe.text+85A044: 0F 84 FE FB FF FF        - je eldenring.exe.text+859C48
			// eldenring.exe.text+85A04A: F3 0F 10 0D CA 41 98 02  - movss xmm1,[eldenring.exe.rdata+8E121C]
			// eldenring.exe.text+85A052: 48 8D 4D 80              - lea rcx,[rbp-80]
			// eldenring.exe.text+85A056: E8 F5 A5 48 00           - call eldenring.exe.text+CE4650
			// eldenring.exe.text+85A05B: F3 44 0F 2C C0           - cvttss2si r8d,xmm0
			// eldenring.exe.text+85A060: 8B D3                    - mov edx,ebx
			// eldenring.exe.text+85A062: 49 8B CE                 - mov rcx,r14
			// eldenring.exe.text+85A065: E8 E6 3D 00 00           - call eldenring.exe.text+85DE50
			// eldenring.exe.text+85A06A: E9 59 E5 FF FF           - jmp eldenring.exe.text+8585C8
			// eldenring.exe+857CEF: 81 FB 68 01 00 00        - cmp ebx,00000168
			// eldenring.exe+857CF5: 75 33                    - jne eldenring.exe+857D2A
			// eldenring.exe+857CF7: 4D 8B C7                 - mov r8,r15
			// eldenring.exe+857CFA: 48 8D 55 80              - lea rdx,[rbp-80]
			// eldenring.exe+857CFE: 48 8B CF                 - mov rcx,rdi
			// eldenring.exe+857D01: E8 8A 3C 00 00           - call eldenring.exe+85B990
			// eldenring.exe+857D06: 48 8B 45 88              - mov rax,[rbp-78]
			// eldenring.exe+857D0A: 49 8B CE                 - mov rcx,r14
			// eldenring.exe+857D0D: 48 85 C0                 - test rax,rax
			// eldenring.exe+857D10: 0F 84 B5 FB FF FF        - je eldenring.exe+8578CB
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+857D16: 44 0F B6 80 F2 00 00 00  - movzx r8d,byte ptr [rax+000000F2]
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+857D1E: 8B D3                    - mov edx,ebx
			// eldenring.exe+857D20: E8 AB 3D 00 00           - call eldenring.exe+85BAD0
			// eldenring.exe+857D25: E9 1E E5 FF FF           - jmp eldenring.exe+856248
			// eldenring.exe+857D2A: 81 FB 69 01 00 00        - cmp ebx,00000169
			// eldenring.exe+857D30: 75 33                    - jne eldenring.exe+857D65
			// eldenring.exe+857D32: 4D 8B C7                 - mov r8,r15
			// eldenring.exe+857D35: 48 8D 55 80              - lea rdx,[rbp-80]
			// eldenring.exe+857D39: 48 8B CF                 - mov rcx,rdi
			// eldenring.exe+857D3C: E8 4F 3C 00 00           - call eldenring.exe+85B990
			// eldenring.exe+857D41: 48 8B 45 88              - mov rax,[rbp-78]
			// eldenring.exe.text+85A0C5: 49 8B CE                 - mov rcx,r14
			// eldenring.exe.text+85A0C8: 48 85 C0                 - test rax,rax
			// eldenring.exe.text+85A0CB: 0F 84 7A FB FF FF        - je eldenring.exe.text+859C4B
			// eldenring.exe.text+85A0D1: 44 0F B6 80 F3 00 00 00  - movzx r8d,byte ptr [rax+000000F3]
			// eldenring.exe.text+85A0D9: 8B D3                    - mov edx,ebx
			// eldenring.exe.text+85A0DB: E8 70 3D 00 00           - call eldenring.exe.text+85DE50
			// eldenring.exe.text+85A0E0: E9 E3 E4 FF FF           - jmp eldenring.exe.text+8585C8
			// eldenring.exe.text+85A0E5: 81 FB 6A 01 00 00        - cmp ebx,0000016A
			// eldenring.exe.text+85A0EB: 75 33                    - jne eldenring.exe.text+85A120
			// eldenring.exe.text+85A0ED: 4D 8B C7                 - mov r8,r15
			// eldenring.exe.text+85A0F0: 48 8D 55 80              - lea rdx,[rbp-80]
			// eldenring.exe.text+85A0F4: 48 8B CF                 - mov rcx,rdi
			// eldenring.exe.text+85A0F7: E8 14 3C 00 00           - call eldenring.exe.text+85DD10
			// eldenring.exe.text+85A0FC: 48 8B 45 88              - mov rax,[rbp-78]
			// eldenring.exe.text+85A100: 49 8B CE                 - mov rcx,r14
			// eldenring.exe.text+85A103: 48 85 C0
			// }
			// {aob for function  above:48 85 c0 74 ? f3 0f 10 40 ? f3 0f 59 42 ? c3 f3 0f 10 05 ? ? ? ? f3 0f 59 42 ? c3 0f 57 c0 c3 90 48 8b c4
			// aob for function below:
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337257019
		// Signature: spell_req
		// The table detours a magic parameter read, zeros attribute requirements and sets slot
		// cost to one. Preserve the original read; restore any changed parameter rows as well as
		// the detour.
		inline bool NoSpellRequirements(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// 
			// aobscanmodule(spell_req,eldenring.exe,44 0f b6 68 ? 45 0f b6 c5 ba ? ? ? ? e9 ? ? ? ? 81 fb ? ? ? ? 75 ? 48 8d 4c 24) // should be unique
			// alloc(newmem,$1000,spell_req)
			// 
			// label(code)
			// label(return)
			// 
			// newmem:
			//   mov byte ptr [rax+21], 1            //slots
			//   mov byte ptr [rax+22], 0            //Int
			//   mov byte ptr [rax+23], 0            //Faith
			//   mov byte ptr [rax+0E], 0            //arcane
			// code:
			//   movzx r13d,byte ptr [rax+0E]
			//   jmp return
			// 
			// spell_req:
			//   jmp newmem
			// return:
			// registersymbol(spell_req)
			// 
			// [DISABLE]
			// 
			// spell_req:
			//   db 44 0F B6 68 0E
			// 
			// unregistersymbol(spell_req)
			// dealloc(newmem)
			// 
			// {
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+85987F
			// 
			// eldenring.exe+859858: 74 05                 - je eldenring.exe+85985F
			// eldenring.exe+85985A: 44 0F B6 68 23        - movzx r13d,byte ptr [rax+23]
			// eldenring.exe+85985F: 45 0F B6 C5           - movzx r8d,r13l
			// eldenring.exe+859863: BA F9 01 00 00        - mov edx,000001F9
			// eldenring.exe+859868: E9 7B F5 FF FF        - jmp eldenring.exe+858DE8
			// eldenring.exe+85986D: 81 FB FA 01 00 00     - cmp ebx,000001FA
			// eldenring.exe+859873: 75 1D                 - jne eldenring.exe+859892
			// eldenring.exe+859875: 48 8B 44 24 48        - mov rax,[rsp+48]
			// eldenring.exe+85987A: 48 85 C0              - test rax,rax
			// eldenring.exe+85987D: 74 05                 - je eldenring.exe+859884
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+85987F: 44 0F B6 68 0E        - movzx r13d,byte ptr [rax+0E]
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+859884: 45 0F B6 C5           - movzx r8d,r13l
			// eldenring.exe+859888: BA FA 01 00 00        - mov edx,000001FA
			// eldenring.exe+85988D: E9 56 F5 FF FF        - jmp eldenring.exe+858DE8
			// eldenring.exe+859892: 81 FB 08 02 00 00     - cmp ebx,00000208
			// eldenring.exe+859898: 75 43                 - jne eldenring.exe+8598DD
			// eldenring.exe+85989A: 48 8D 4C 24 38        - lea rcx,[rsp+38]
			// eldenring.exe+85989F: E8 3C C7 FF FF        - call eldenring.exe+855FE0
			// eldenring.exe+8598A4: 48 8B 05 6D 19 3F 03  - mov rax,[GameDataMan]
			// eldenring.exe+8598AB: 48 85 C0              - test rax,rax
			// eldenring.exe+8598AE: 74 04                 - je eldenring.exe+8598B4
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337095357
		// Signature: weighttwo
		// Detour the equipment weight accumulation path; the table clears the floating-point
		// accumulator before replaying five displaced bytes.
		inline bool NoWeight(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// 
			// aobscanmodule(weighttwo,eldenring.exe,ff c3 83 fb ? 7c ? 4c 8d 5c 24) // should be unique
			// alloc(newmem,$100,weighttwo)
			// 
			// label(code)
			// label(return)
			// label(weighttworead)
			// registersymbol(weighttworead)
			// 
			// newmem:
			//   xorps xmm6, xmm6
			// code:
			//   readmem(weighttwo,5)
			//   jmp return
			// 
			// weighttworead:
			//  readmem(weighttwo,5)
			// 
			// weighttwo:
			//   jmp newmem
			// return:
			// registersymbol(weighttwo)
			// 
			// [DISABLE]
			// 
			// weighttwo:
			//   readmem(weighttworead,5)
			// 
			// unregistersymbol(*)
			// dealloc(*)
			// 
			// {
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe.text+24260E
			// 
			// eldenring.exe.text+2425E5: E8 66 45 17 00        - call eldenring.exe.text+3B6B50
			// eldenring.exe.text+2425EA: 8B D0                 - mov edx,eax
			// eldenring.exe.text+2425EC: C7 45 B0 FF FF FF FF  - mov [rbp-50],FFFFFFFF
			// eldenring.exe.text+2425F3: 48 8D 4D B0           - lea rcx,[rbp-50]
			// eldenring.exe.text+2425F7: 4C 89 75 B8           - mov [rbp-48],r14
			// eldenring.exe.text+2425FB: E8 D0 FF A6 00        - call eldenring.exe.text+CB25D0
			// eldenring.exe.text+242600: 48 8B 45 B8           - mov rax,[rbp-48]
			// eldenring.exe.text+242604: 48 85 C0              - test rax,rax
			// eldenring.exe.text+242607: 74 05                 - je eldenring.exe.text+24260E
			// eldenring.exe.text+242609: F3 0F 58 70 0C        - addss xmm6,[rax+0C]
			// // ---------- INJECTING HERE ----------
			// eldenring.exe.text+24260E: FF C3                 - inc ebx
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe.text+242610: 83 FB 05              - cmp ebx,05
			// eldenring.exe.text+242613: 7C CB                 - jl eldenring.exe.text+2425E0
			// eldenring.exe.text+242615: 4C 8D 5C 24 70        - lea r11,[rsp+70]
			// eldenring.exe.text+24261A: 0F 28 C6              - movaps xmm0,xmm6
			// eldenring.exe.text+24261D: 49 8B 5B 10           - mov rbx,[r11+10]
			// eldenring.exe.text+242621: 49 8B 73 18           - mov rsi,[r11+18]
			// eldenring.exe.text+242625: 49 8B 7B 20           - mov rdi,[r11+20]
			// eldenring.exe.text+242629: 4D 8B 73 28           - mov r14,[r11+28]
			// eldenring.exe.text+24262D: 0F 28 74 24 60        - movaps xmm6,[rsp+60]
			// eldenring.exe.text+242632: 49 8B E3              - mov rsp,r11
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337257013
		// Signature: buffsj
		// Detour the effect-duration store. The table conditionally substitutes the original
		// duration for the remaining duration. Preserve the original predicates and ordinary
		// effect path; this is not a flask-count patch.
		inline bool UnlimitedWondrousPhysick(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// { Game   : eldenring.exe
			//   Version:
			//   Date   : 2022-03-01
			//   Author : Limno
			// 
			//   This script does blah blah blah
			// }
			// 
			// [ENABLE]
			// aobscanmodule(buffsj,eldenring.exe,f3 0f 11 43 ? 48 8d 4b ? e8 ? ? ? ? 80 63) // should be unique
			// alloc(newmem,$1000,buffsj)
			// 
			// label(code)
			// label(return)
			// 
			// newmem:
			// cmp r10d,ff
			// jne code
			// cmp r11d,ffffffff
			// jne code
			// 
			// movss xmm6,[rbx+40]
			// comiss xmm6,[rbx+48]
			// je code
			// 
			// mov rcx,[rdi+10]
			// cmp dword [rcx+c],ffffffff
			// jne code
			// 
			// movss xmm6,[rbx+48]
			// comiss xmm6,[exit2]
			// jb code
			// 
			// mov rcx,[rbx]
			// cmp dword [rcx+128],1f9
			// je code
			// 
			// movss xmm0,[rbx+48]
			// movss [rbx+44],xmm0
			// jmp return
			// 
			// code:
			// movss [rbx+44],xmm0
			// jmp return
			// 
			// exit2:
			// dd (float)10.0
			// 
			// buffsj:
			// jmp newmem
			// return:
			// registersymbol(buffsj)
			// 
			// [DISABLE]
			// 
			// buffsj:
			//   db F3 0F 11 43 44
			// 
			// unregistersymbol(*)
			// dealloc(*)
			// 
			// {
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+4F0CD2
			// 
			// eldenring.exe+4F0CAB: A9 FF FF 7F 00           - test eax,007FFFFF
			// eldenring.exe+4F0CB0: 0F 95 C1                 - setne cl
			// eldenring.exe+4F0CB3: 25 00 00 80 7F           - and eax,7F800000
			// eldenring.exe+4F0CB8: 3D 00 00 80 7F           - cmp eax,7F800000
			// eldenring.exe+4F0CBD: 0F 94 C0                 - sete al
			// eldenring.exe+4F0CC0: 84 C8                    - test al,cl
			// eldenring.exe+4F0CC2: 75 06                    - jne eldenring.exe+4F0CCA
			// eldenring.exe+4F0CC4: F3 0F 5F C1              - maxss xmm0,xmm1
			// eldenring.exe+4F0CC8: EB 08                    - jmp eldenring.exe+4F0CD2
			// eldenring.exe+4F0CCA: F3 0F 10 05 96 D2 62 03  - movss xmm0,[eldenring.exe+3B1DF68]
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+4F0CD2: F3 0F 11 43 44           - movss [rbx+44],xmm0
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+4F0CD7: 48 8D 4B 10              - lea rcx,[rbx+10]
			// eldenring.exe+4F0CDB: E8 40 D1 FF FF           - call eldenring.exe+4EDE20
			// eldenring.exe+4F0CE0: 80 63 70 FB              - and byte ptr [rbx+70],-05
			// eldenring.exe+4F0CE4: 8B 43 60                 - mov eax,[rbx+60]
			// eldenring.exe+4F0CE7: A9 03 00 0C 80           - test eax,800C0003
			// eldenring.exe+4F0CEC: 75 08                    - jne eldenring.exe+4F0CF6
			// eldenring.exe+4F0CEE: A8 04                    - test al,04
			// eldenring.exe+4F0CF0: 74 04                    - je eldenring.exe+4F0CF6
			// eldenring.exe+4F0CF2: B0 01                    - mov al,01
			// eldenring.exe+4F0CF4: EB 02                    - jmp eldenring.exe+4F0CF8
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337256999
		// Signature: massive_poise
		// Detour the armor poise contribution read. The table writes 5.0 to the referenced
		// parameter field before replaying the load. Cache original parameter values if using this
		// approach.
		inline bool SuperPoise(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// 
			// aobscanmodule(massive_poise,eldenring.exe,f3 0f 10 40 ? eb ? 0f 57 c0 f3 0f 58 f0) // should be unique
			// alloc(newmem,$1000,massive_poise)
			// 
			// label(code)
			// label(return)
			// label(massive_poiseread)
			// registersymbol(massive_poiseread)
			// 
			// 
			// newmem:
			//   db C7 40
			//   readmem(massive_poise+4,1)                      //mov [rax+14], (float)5 = 5000 per armor item
			//   db 00 00 A0 40
			// code:
			//   readmem(massive_poise,5)
			//   jmp return
			// 
			// massive_poiseread:
			//  readmem(massive_poise,5)
			// 
			// massive_poise:
			//   jmp newmem
			// return:
			// registersymbol(massive_poise)
			// 
			// [DISABLE]
			// 
			// massive_poise:
			//   readmem(massive_poiseread,5)
			// 
			// unregistersymbol(*)
			// dealloc(*)
			// 
			// {
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe.text+663A83
			// 
			// eldenring.exe.text+663A56: C7 44 24 38 FF FF FF FF  - mov [rsp+38],FFFFFFFF
			// eldenring.exe.text+663A5E: 4C 89 74 24 40           - mov [rsp+40],r14
			// eldenring.exe.text+663A63: E8 E8 12 67 00           - call eldenring.exe.text+CD4D50
			// eldenring.exe.text+663A68: 8B D3                    - mov edx,ebx
			// eldenring.exe.text+663A6A: 44 89 74 24 48           - mov [rsp+48],r14d
			// eldenring.exe.text+663A6F: 48 8D 4C 24 20           - lea rcx,[rsp+20]
			// eldenring.exe.text+663A74: E8 37 09 67 00           - call eldenring.exe.text+CD43B0
			// eldenring.exe.text+663A79: 48 8B 44 24 28           - mov rax,[rsp+28]
			// eldenring.exe.text+663A7E: 48 85 C0                 - test rax,rax
			// eldenring.exe.text+663A81: 74 07                    - je eldenring.exe.text+663A8A
			// // ---------- INJECTING HERE ----------
			// eldenring.exe.text+663A83: F3 0F 10 40 14           - movss xmm0,[rax+14]
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe.text+663A88: EB 03                    - jmp eldenring.exe.text+663A8D
			// eldenring.exe.text+663A8A: 0F 57 C0                 - xorps xmm0,xmm0
			// eldenring.exe.text+663A8D: F3 0F 58 F0              - addss xmm6,xmm0
			// eldenring.exe.text+663A91: 48 FF C7                 - inc rdi
			// eldenring.exe.text+663A94: 48 83 FF 05              - cmp rdi,05
			// eldenring.exe.text+663A98: 7C 96                    - jl eldenring.exe.text+663A30
			// eldenring.exe.text+663A9A: 4C 8B 74 24 60           - mov r14,[rsp+60]
			// eldenring.exe.text+663A9F: 48 8B 7C 24 68           - mov rdi,[rsp+68]
			// eldenring.exe.text+663AA4: 48 8B B4 24 90 00 00 00  - mov rsi,[rsp+00000090]
			// eldenring.exe.text+663AAC: 48 8B 9C 24 80 00 00 00  - mov rbx,[rsp+00000080]
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337192918
		// Signature: horse_jump
		// Signature: inf_horse_two
		// Signature: InfJump
		// Three-site modification: two horse state-write detours and one player jump-check
		// immediate edit. Validate each instruction and preserve all original bytes.
		inline bool InfiniteJumps(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// aobscanmodule(horse_jump,eldenring.exe,88 87 ? ? ? ? 48 8b 83 ? ? ? ? 48 8b 48 ? 80 b9) // should be unique
			// alloc(newmem1,$100,horse_jump)
			// aobscanmodule(inf_horse_two,eldenring.exe,88 87 ? ? ? ? 48 8b 83 ? ? ? ? 48 8b 48 ? e8 ? ? ? ? 88 87) // should be unique
			// alloc(newmem,$1000,inf_horse_two)
			// aobscanmodule(InfJump,eldenring.exe,83 EC ?? 80 B9 D1 01 00 00 00 74 ?? 48) // should be unique
			// alloc(codejump,$10,InfJump)
			// 
			// registersymbol(InfJump)
			// registersymbol(codejump)
			// 
			// label(code1)
			// label(return1)
			// label(horse_jumpread)
			// registersymbol(horse_jumpread)
			// label(code)
			// label(return)
			// label(inf_horse_tworead)
			// registersymbol(inf_horse_tworead)
			// 
			// codejump:
			//    InfJump+9:
			// 	db 92
			// 
			// newmem1:
			//   mov al,1
			// code1:
			//   readmem(horse_jump,6)
			//   jmp return1
			// 
			// horse_jumpread:
			//  readmem(horse_jump,6)
			// 
			// newmem:
			//   mov al,1
			// code:
			//   readmem(inf_horse_two,6)
			//   jmp return
			// 
			// inf_horse_tworead:
			//  readmem(inf_horse_two,6)
			// 
			// horse_jump:
			//   jmp newmem1
			//   nop
			// return1:
			// registersymbol(horse_jump)
			// 
			// inf_horse_two:
			//   jmp newmem
			//   nop
			// return:
			// registersymbol(inf_horse_two)
			// 
			// 
			// [DISABLE]
			// InfJump+9:
			// 	db 00
			// horse_jump:
			//   readmem(horse_jumpread,6)
			// inf_horse_two:
			//   readmem(inf_horse_tworead,6)
			// 
			// unregistersymbol(*)
			// dealloc(*)
			// {horse_jump
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe.text+46B41C
			// 
			// eldenring.exe.text+46B3E2: 48 8D 97 E0 00 00 00     - lea rdx,[rdi+000000E0]
			// eldenring.exe.text+46B3E9: 48 8B 49 68              - mov rcx,[rcx+68]
			// eldenring.exe.text+46B3ED: E8 6E 8B FE FF           - call eldenring.exe.text+453F60
			// eldenring.exe.text+46B3F2: 48 8B 8B 90 01 00 00     - mov rcx,[rbx+00000190]
			// eldenring.exe.text+46B3F9: 48 8B 49 70              - mov rcx,[rcx+70]
			// eldenring.exe.text+46B3FD: E8 8E 84 FD FF           - call eldenring.exe.text+443890
			// eldenring.exe.text+46B402: F3 0F 11 87 30 01 00 00  - movss [rdi+00000130],xmm0
			// eldenring.exe.text+46B40A: 48 8B 83 90 01 00 00     - mov rax,[rbx+00000190]
			// eldenring.exe.text+46B411: 48 8B 48 68              - mov rcx,[rax+68]
			// eldenring.exe.text+46B415: 0F B6 81 93 00 00 00     - movzx eax,byte ptr [rcx+00000093]
			// // ---------- INJECTING HERE ----------
			// eldenring.exe.text+46B41C: 88 87 34 01 00 00        - mov [rdi+00000134],al
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe.text+46B422: 48 8B 83 90 01 00 00     - mov rax,[rbx+00000190]
			// eldenring.exe.text+46B429: 48 8B 48 68              - mov rcx,[rax+68]
			// eldenring.exe.text+46B42D: 80 B9 D1 01 00 00 00     - cmp byte ptr [rcx+000001D1],00
			// eldenring.exe.text+46B434: 74 17                    - je eldenring.exe.text+46B44D
			// eldenring.exe.text+46B436: 48 81 C1 60 02 00 00     - add rcx,00000260
			// eldenring.exe.text+46B43D: E8 4E CC FF FF           - call eldenring.exe.text+468090
			// eldenring.exe.text+46B442: 84 C0                    - test al,al
			// eldenring.exe.text+46B444: 75 07                    - jne eldenring.exe.text+46B44D
			// eldenring.exe.text+46B446: B8 01 00 00 00           - mov eax,00000001
			// eldenring.exe.text+46B44B: EB 02                    - jmp eldenring.exe.text+46B44F
			// }
			// {Inf horse Two
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+46C56F
			// 
			// eldenring.exe+46C549: 48 8B 48 68           - mov rcx,[rax+68]
			// eldenring.exe+46C54D: 80 B9 D1 01 00 00 00  - cmp byte ptr [rcx+000001D1],00
			// eldenring.exe+46C554: 74 17                 - je eldenring.exe+46C56D
			// eldenring.exe+46C556: 48 81 C1 60 02 00 00  - add rcx,00000260
			// eldenring.exe+46C55D: E8 4E CC FF FF        - call eldenring.exe+4691B0
			// eldenring.exe+46C562: 84 C0                 - test al,al
			// eldenring.exe+46C564: 75 07                 - jne eldenring.exe+46C56D
			// eldenring.exe+46C566: B8 01 00 00 00        - mov eax,00000001
			// eldenring.exe+46C56B: EB 02                 - jmp eldenring.exe+46C56F
			// eldenring.exe+46C56D: 33 C0                 - xor eax,eax
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+46C56F: 88 87 35 01 00 00     - mov [rdi+00000135],al
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+46C575: 48 8B 83 90 01 00 00  - mov rax,[rbx+00000190]
			// eldenring.exe+46C57C: 48 8B 48 70           - mov rcx,[rax+70]
			// eldenring.exe+46C580: E8 2B 85 FD FF        - call eldenring.exe+444AB0
			// eldenring.exe+46C585: 88 87 36 01 00 00     - mov [rdi+00000136],al
			// eldenring.exe+46C58B: 48 8B 83 90 01 00 00  - mov rax,[rbx+00000190]
			// eldenring.exe+46C592: 48 8B 48 68           - mov rcx,[rax+68]
			// eldenring.exe+46C596: E8 B5 06 F8 FF        - call eldenring.exe+3ECC50
			// eldenring.exe+46C59B: 48 8B CF              - mov rcx,rdi
			// eldenring.exe+46C59E: 88 87 37 01 00 00     - mov [rdi+00000137],al
			// eldenring.exe+46C5A4: E8 E7 EE FF FF        - call eldenring.exe+46B490
			// }
			// {InfJump
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+407D4B
			// 
			// eldenring.exe+407CD1: 48 89 7D A0                 - mov [rbp-60],rdi
			// eldenring.exe+407CD5: C6 45 90 00                 - mov byte ptr [rbp-70],00
			// eldenring.exe+407CD9: 48 83 7C 24 78 08           - cmp qword ptr [rsp+78],08
			// eldenring.exe+407CDF: 72 10                       - jb eldenring.exe+407CF1
			// eldenring.exe+407CE1: 48 8B 4C 24 58              - mov rcx,[rsp+58]
			// eldenring.exe+407CE6: 48 8B 01                    - mov rax,[rcx]
			// eldenring.exe+407CE9: 48 8B 54 24 60              - mov rdx,[rsp+60]
			// eldenring.exe+407CEE: FF 50 68                    - call qword ptr [rax+68]
			// eldenring.exe+407CF1: 48 C7 44 24 78 07 00 00 00  - mov qword ptr [rsp+78],00000007
			// eldenring.exe+407CFA: 48 89 7C 24 70              - mov [rsp+70],rdi
			// eldenring.exe+407CFF: 66 89 7C 24 60              - mov [rsp+60],di
			// eldenring.exe+407D04: 49 83 C6 10                 - add r14,10
			// eldenring.exe+407D08: 49 83 EF 01                 - sub r15,01
			// eldenring.exe+407D0C: 0F 85 80 FE FF FF           - jne eldenring.exe+407B92
			// eldenring.exe+407D12: 48 8B 4D 40                 - mov rcx,[rbp+40]
			// eldenring.exe+407D16: 48 33 CC                    - xor rcx,rsp
			// eldenring.exe+407D19: E8 82 49 04 02              - call eldenring.exe+244C6A0
			// eldenring.exe+407D1E: 4C 8D 9C 24 50 01 00 00     - lea r11,[rsp+00000150]
			// eldenring.exe+407D26: 49 8B 5B 20                 - mov rbx,[r11+20]
			// eldenring.exe+407D2A: 49 8B 73 28                 - mov rsi,[r11+28]
			// eldenring.exe+407D2E: 49 8B 7B 30                 - mov rdi,[r11+30]
			// eldenring.exe+407D32: 49 8B E3                    - mov rsp,r11
			// eldenring.exe+407D35: 41 5F                       - pop r15
			// eldenring.exe+407D37: 41 5E                       - pop r14
			// eldenring.exe+407D39: 5D                          - pop rbp
			// eldenring.exe+407D3A: C3                          - ret
			// eldenring.exe+407D3B: 90                          - nop
			// eldenring.exe+407D3C: 48 8D 64 24 48              - lea rsp,[rsp+48]
			// eldenring.exe+407D41: 83 EC 28                    - sub esp,28
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+407D44: 80 B9 D1 01 00 00 00        - cmp byte ptr [rcx+000001D1],00
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+407D4B: 74 17                       - je eldenring.exe+407D64
			// eldenring.exe+407D4D: 48 81 C1 60 02 00 00        - add rcx,00000260
			// eldenring.exe+407D54: E8 37 13 06 00              - call eldenring.exe+469090
			// eldenring.exe+407D59: 84 C0                       - test al,al
			// eldenring.exe+407D5B: 75 07                       - jne eldenring.exe+407D64
			// eldenring.exe+407D5D: B0 01                       - mov al,01
			// eldenring.exe+407D5F: 48 83 C4 28                 - add rsp,28
			// eldenring.exe+407D63: C3                          - ret
			// eldenring.exe+407D64: 32 C0                       - xor al,al
			// eldenring.exe+407D66: 48 83 C4 28                 - add rsp,28
			// eldenring.exe+407D6A: C3                          - ret
			// eldenring.exe+407D6B: 90                          - nop
			// eldenring.exe+407D6C: 48 8B C2                    - mov rax,rdx
			// eldenring.exe+407D6F: 48 48                       - dec rax
			// eldenring.exe+407D71: 89 4C 24 08                 - mov [rsp+08],ecx
			// eldenring.exe+407D75: 48 83 EC 38                 - sub rsp,38
			// eldenring.exe+407D79: 48 C7 44 24 20 FE FF FF FF  - mov qword ptr [rsp+20],FFFFFFFFFFFFFFFE
			// eldenring.exe+407D82: BA 01 00 00 00              - mov edx,00000001
			// eldenring.exe+407D87: E8 94 34 00 00              - call eldenring.exe+40B220
			// eldenring.exe+407D8C: 48 89 44 24 48              - mov [rsp+48],rax
			// eldenring.exe+407D91: 48 85 C0                    - test rax,rax
			// eldenring.exe+407D94: 74 03                       - je eldenring.exe+407D99
			// eldenring.exe+407D96: 48 89 00                    - mov [rax],rax
			// eldenring.exe+407D99: 48 8D 48 08                 - lea rcx,[rax+08]
			// eldenring.exe+407D9D: 48 85 C9                    - test rcx,rcx
			// eldenring.exe+407DA0: 74 03                       - je eldenring.exe+407DA5
			// eldenring.exe+407DA2: 48 89 01                    - mov [rcx],rax
			// eldenring.exe+407DA5: 48 8D 48 10                 - lea rcx,[rax+10]
			// eldenring.exe+407DA9: 48 85 C9                    - test rcx,rcx
			// eldenring.exe+407DAC: 74 03                       - je eldenring.exe+407DB1
			// eldenring.exe+407DAE: 48 89 01                    - mov [rcx],rax
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 398
		// Signature: qm1
		// Direct restriction-check patch. The table clears the riding restriction field and
		// returns false from the check. Restore the seven captured code bytes; assess persistent
		// state changes separately.
		inline bool RideAnywhere(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// //Zei
			// [ENABLE]
			// 
			// // Re-scanned for 1.17.1 (2026-09-09) - eldenring.exe+706FD6
			// aobscanmodule(qm1,eldenring.exe,807936000f95c04883c428c3)
			// registersymbol(qm1)
			// 
			// alloc(bytesqm1,7)
			// registersymbol(bytesqm1)
			// 
			// bytesqm1:
			//   readmem(qm1,7)
			// 
			// qm1:
			//   db C6 41 36 00 B0 00 90
			//   //;mov byte ptr [rcx+36],00
			//   //;mov al,0
			//   //;nop
			// 
			// [DISABLE]
			// 
			// qm1:
			//   readmem(bytesqm1,7)
			// 
			// unregistersymbol(qm1)
			// unregistersymbol(bytesqm1)
			// dealloc(bytesqm1)
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337314482
		// Signature: zyzh2
		// Detour the parameter float load. The table substitutes 1000.0 only for row ID 2000,
		// retaining the original load for other rows. This appears to extend a range check rather
		// than guarantee unrestricted summoning.
		inline bool SummonSpiritAshesAnywhere(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// { Game   : eldenring.exe
			//   Version:
			//   Date   : 2022-03-14
			//   Author : Limno
			// 
			//   This script does blah blah blah
			// }
			// 
			// [ENABLE]
			// //code from here to '[DISABLE]' will be used to enable the cheat
			// 
			// 
			// 
			// aobscanmodule(zyzh2,eldenring.exe,48 8b 47 ? f3 0f 10 90 ? ? ? ? 0f 2f d0) // should be unique
			// alloc(newmem,$1000,zyzh2)
			// 
			// label(code)
			// label(return)
			// 
			// newmem:
			// mov rax,[rdi+28]
			// 
			// cmp dword [rax],7d0
			// jne code
			// 
			// movss xmm2,[code2]
			// //movss [rax+00000084],xmm2
			// jmp return
			// 
			// code:
			// movss xmm2,[rax+00000084]
			// jmp return
			// 
			// code2:
			// dd (float)1000.0
			// 
			// zyzh2:
			// jmp newmem
			// nop 7
			// return:
			// registersymbol(zyzh2)
			// 
			// [DISABLE]
			// //code from here till the end of the code will be used to disable the cheat
			// zyzh2:
			//   db 48 8B 47 28 F3 0F 10 90 84 00 00 00
			// 
			// unregistersymbol(zyzh2)
			// dealloc(newmem)
			// 
			// {
			// // ORIGINAL CODE - INJECTION POINT: eldenring.exe+E1987A
			// 
			// eldenring.exe+E19841: 48 8D 0D 3A 6A E3 02     - lea rcx,[eldenring.exe+3C50282]
			// eldenring.exe+E19848: E8 23 CD FF 00           - call eldenring.exe+1E16570
			// eldenring.exe+E1984D: 4C 8B C8                 - mov r9,rax
			// eldenring.exe+E19850: 4C 8D 05 31 BE 3A 02     - lea r8,[eldenring.exe+31C5688]
			// eldenring.exe+E19857: BA B4 00 00 00           - mov edx,000000B4
			// eldenring.exe+E1985C: 48 8D 0D BD 11 AF 01     - lea rcx,[eldenring.exe+290AA20]
			// eldenring.exe+E19863: E8 C8 50 FF 00           - call eldenring.exe+1E0E930
			// eldenring.exe+E19868: 48 8B 05 89 DA 65 03     - mov rax,[eldenring.exe+44772F8]
			// eldenring.exe+E1986F: F3 0F 10 88 A4 66 00 00  - movss xmm1,[rax+000066A4]
			// eldenring.exe+E19877: 0F 57 C0                 - xorps xmm0,xmm0
			// // ---------- INJECTING HERE ----------
			// eldenring.exe+E1987A: 48 8B 47 28              - mov rax,[rdi+28]
			// // ---------- DONE INJECTING  ----------
			// eldenring.exe+E1987E: F3 0F 10 90 84 00 00 00  - movss xmm2,[rax+00000084]
			// eldenring.exe+E19886: 0F 2F D0                 - comiss xmm2,xmm0
			// eldenring.exe+E19889: 72 03                    - jb eldenring.exe+E1988E
			// eldenring.exe+E1988B: 0F 28 CA                 - movaps xmm1,xmm2
			// eldenring.exe+E1988E: F3 0F 59 C9              - mulss xmm1,xmm1
			// eldenring.exe+E19892: 0F 2F 8E E4 03 00 00     - comiss xmm1,[rsi+000003E4]
			// eldenring.exe+E19899: 76 46                    - jna eldenring.exe+E198E1
			// eldenring.exe+E1989B: 48 8B 4F 10              - mov rcx,[rdi+10]
			// eldenring.exe+E1989F: 48 8D 54 24 38           - lea rdx,[rsp+38]
			// eldenring.exe+E198A4: E8 A7 4D 00 00           - call eldenring.exe+E1E650
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1987705391
		// Signature: MapInCombat1
		// Signature: MapInCombat2
		// Two-site direct patch: suppress a combat-check call and change a conditional branch to
		// unconditional. Capture both sites; do not reuse the hard-coded relative call bytes in
		// the disable script.
		inline bool MapInCombat(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// aobscanmodule(MapInCombat1,eldenring.exe,E8 xx xx xx xx 84 C0 75 xx 38 83 CC 00 00 00)
			// registersymbol(MapInCombat1)
			// aobscanmodule(MapInCombat2,eldenring.exe,74 2E C7 45 50 58 02 00 00 C7 45 54 02 00 00 00 C7 45 58 01 00 00 00)
			// registersymbol(MapInCombat2)
			// 
			// MapInCombat1:
			// db 48 31 C0 90 90
			// 
			// MapInCombat2:
			// db EB 2E
			// 
			// [DISABLE]
			// 
			// MapInCombat1:
			// db E8 67 6A F6 FF
			// 
			// MapInCombat2:
			// db 74 2E
			// 
			// unregistersymbol(MapInCombat1)
			// unregistersymbol(MapInCombat2)
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337309152
		// Signature: tupo99
		// Direct immediate edit. The table changes the stat clamp from 99 to 1000; this is a
		// raised cap, not removal of all limits. Restore the original immediate.
		inline bool UncapStats(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// //Zei
			// [ENABLE]
			// aobscanmodule(tupo99,eldenring.exe,BA 63 00 00 00 8B 83 88 02 00 00 8B CA 3B C2 44 8B DA 8B F2 8B EA 0F 4C C8 8B FA) // should be unique
			// tupo99:
			// db BA e8 03
			// 
			// registersymbol(tupo99)
			// 
			// [DISABLE]
			// 
			// tupo99:
			// db BA 63 00
			// unregistersymbol(tupo99)
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1987707204
		// Signature: FrameLock_AoB
		// Signature: HertzLock_AoB
		// Edit frame interval and refresh-lock immediates. The table uses a zero interval for
		// uncapped mode, otherwise 1/fps, and polls for changes. Capture original values and stop
		// any update mechanism before restoration.
		inline bool UnlockRefreshRate(bool enable, float fps = 60.0f)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// {
			//   Game Executable : eldenring.exe
			//   Feature         : Unlock Refresh Rate
			//   Anchored for the current game build. Removes the hardcoded 60Hz-in-fullscreen lock. Refresh Rate
			//   Cap below is a plain number, default 60. a background timer (128ms) watches it and re-patches the
			//   game's frame-time the moment it changes, so picking a new option applies immediately. Pick Unlimited
			//   (0) to remove the frame-time target entirely. no artificial cap at all. You do NOT
			//   need to check the Refresh Rate Cap box below. just double-click its value/dropdown directly.
			// }
			// 
			// [ENABLE]
			// aobscanmodule(FrameLock_AoB,eldenring.exe,C7 ?? ?? ?? 88 88 3C EB)
			// aobscanmodule(HertzLock_AoB,eldenring.exe,EB ?? C7 ?? ?? 3C 00 00 00 C7 ?? ?? 01 00 00 00)
			// alloc(FrameLock_FPS,4)
			// registersymbol(FrameLock_AoB)
			// registersymbol(HertzLock_AoB)
			// registersymbol(FrameLock_FPS)
			// 
			// FrameLock_FPS:
			// dd #60
			// 
			// HertzLock_AoB+5:
			// db 00 00 00 00
			// 
			// HertzLock_AoB+12:
			// db 00 00 00 00
			// 
			// {$lua}
			// local function FrameLock_Apply(fps)
			//   if fps == nil then return end
			//   if fps == 0 then
			//     if fps ~= FrameLock_LastFPS then
			//       writeFloat(getAddress("FrameLock_AoB") + 3, 0.0)
			//       FrameLock_LastFPS = fps
			//     end
			//     return
			//   end
			//   if fps < 1 then
			//     fps = 60
			//   elseif fps > 1 and fps < 30 then
			//     fps = 30
			//   elseif fps > 360 then
			//     fps = 360
			//   end
			//   if fps ~= FrameLock_LastFPS then
			//     writeFloat(getAddress("FrameLock_AoB") + 3, (1000.0 / fps) / 1000.0)
			//     FrameLock_LastFPS = fps
			//   end
			// end
			// 
			// FrameLock_LastFPS = nil
			// FrameLock_Apply(readInteger("FrameLock_FPS"))
			// 
			// FrameLock_PollTimer = createTimer()
			// FrameLock_PollTimer.Interval = 128
			// FrameLock_PollTimer.OnTimer = function(timer)
			//   FrameLock_Apply(readInteger("FrameLock_FPS"))
			// end
			// FrameLock_PollTimer.Enabled = true
			// {$asm}
			// 
			// [DISABLE]
			// {$lua}
			// if FrameLock_PollTimer ~= nil then
			//   FrameLock_PollTimer.Enabled = false
			//   FrameLock_PollTimer.destroy()
			//   FrameLock_PollTimer = nil
			// end
			// {$asm}
			// 
			// FrameLock_AoB+3:
			// db 89 88 88 3C
			// 
			// HertzLock_AoB+5:
			// db 3C 00 00 00
			// 
			// HertzLock_AoB+12:
			// db 01 00 00 00
			// 
			// unregistersymbol(FrameLock_AoB)
			// unregistersymbol(HertzLock_AoB)
			// unregistersymbol(FrameLock_FPS)
			// dealloc(FrameLock_FPS)
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			(void)fps;
			return false;
		}

		// CT ID: 1987707202
		// Signature: FOV_AoB
		// Detour the FOV calculation and multiply the existing value by a configurable factor.
		// Replay the displaced comparison; restore the original code before releasing hook
		// storage.
		inline bool SetFOVMultiplier(bool enable, float multiplier = 1.0f)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// {
			//   Game Executable : eldenring.exe
			//   Feature         : FOV Changer
			//   Anchored for the current game build. Multiplies the game's own FOV multiplier (normally always
			//   1.0) by FOV Multiplier below -- decimals like 1.3 are fine. Always resets to a safe 1.0 default on
			//   enable. You do NOT need to check the FOV Multiplier box below. it isn't being fought over by the
			//   game each frame, so just double-click its value and type/edit it directly.
			// }
			// 
			// [ENABLE]
			// aobscanmodule(FOV_AoB,eldenring.exe,80 BB 88 04 00 00 00 44 0F 28 E0 F3 44 0F 10 05 ?? ?? ?? ?? 45)
			// alloc(FOV_Newmem,$200,FOV_AoB)
			// alloc(FOV_Value,4)
			// registersymbol(FOV_AoB)
			// registersymbol(FOV_Value)
			// 
			// FOV_Value:
			// dd (float)1.0
			// 
			// FOV_Newmem:
			// mulss xmm0,[FOV_Value]
			// 
			// FOV_OriginalCode:
			// cmp byte ptr [rbx+488],0
			// 
			// FOV_Exit:
			// jmp FOV_Return
			// 
			// FOV_AoB:
			// jmp FOV_Newmem
			// nop
			// nop
			// FOV_Return:
			// 
			// [DISABLE]
			// FOV_AoB:
			// db 80 BB 88 04 00 00 00
			// 
			// unregistersymbol(FOV_AoB)
			// unregistersymbol(FOV_Value)
			// dealloc(FOV_Newmem)
			// dealloc(FOV_Value)
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			(void)multiplier;
			return false;
		}

		// CT ID: 5537
		// Signature: SetCameraBound
		// The table replaces the camera-bound store with a hook that sets lower and upper limits
		// and replays the multiply. Verify register and flag preservation; restore the original
		// instructions.
		inline bool NoCameraBound(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// aobScanModule(SetCameraBound,eldenring.exe,F3 44 0F 11 9B 58 02 00 00 F3 44 0F 59 EE)
			// alloc(CameraBoundHook,2048)
			// CameraBoundHook:
			// mov dword ptr[rbx+00000258],bfc80000
			// mov dword ptr[rbx+0000025C],3fc80000
			// mulss xmm13,xmm6
			// ret
			// 
			// SetCameraBound:
			// mov rax,CameraBoundHook
			// call rax
			// db 90 90
			// [DISABLE]
			// SetCameraBound:
			// db F3 44 0F 11 9B 58 02 00 00 F3 44 0F 59 EE
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 22021401
		// Signature: CameraStateCheck
		// The table attempts to suppress an indirect camera-state jump. Its +11 offset does not
		// align with the displayed FF E1 instruction in the signature; disassemble and resolve the
		// discrepancy before implementing.
		inline bool NoFallCamera(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// AOBScanModule(CameraStateCheck,eldenring.exe,0F 87 ?? ?? ?? ?? 41 8B 8C 85 ?? ?? ?? ?? 49 03 CD FF E1 48 8B 4F 60 4D 8B CE 4C 8B C6 41 0F 28 C9 E8)
			// registersymbol(CameraStateCheck)
			// CameraStateCheck+11:
			// db 90 90
			// [DISABLE]
			// CameraStateCheck+11:
			// db FF E1
			// unregistersymbol(CameraStateCheck)
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 1337199144
		// Signature: REMOVECLOTH
		// The table skips a five-byte scalar load in the cloth calculation. Verify the resulting
		// register state and visual behavior before adopting this approach; restore the original
		// load.
		inline bool HideCloth(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// { Game   : eldenring.exe
			//   Version:
			//   Date   : 2022-03-05
			//   Author : malcolmreynolds
			// 
			//   This script does blah blah blah
			// }
			// 
			// [ENABLE]
			// 
			// aobscanmodule(REMOVECLOTH,eldenring.exe,F3 41 0F 10 08 0F C6) // should be unique
			// alloc(newmem,$1000,REMOVECLOTH)
			// 
			// label(code)
			// label(return)
			// 
			// newmem:
			//   nop
			//   nop
			//   nop
			//   nop
			//   nop
			//   jmp return
			// 
			// code:
			//   movss xmm1,[r8]
			//   jmp return
			// 
			// REMOVECLOTH:
			//   jmp newmem
			// return:
			// registersymbol(REMOVECLOTH)
			// 
			// [DISABLE]
			// 
			// REMOVECLOTH:
			//   db F3 41 0F 10 08
			// 
			// unregistersymbol(REMOVECLOTH)
			// dealloc(newmem)
			// 
			// {
			// // ORIGINAL CODE - REMOVECLOTHION POINT: 7FF61450CCC6
			// 
			// 7FF61450CCA4: 0F 5C 24 C2        - subps xmm4,[rdx+rax*8]
			// 7FF61450CCA8: 0F 28 CC           - movaps xmm1,xmm4
			// 7FF61450CCAB: 0F 59 CC           - mulps xmm1,xmm4
			// 7FF61450CCAE: 0F 28 D9           - movaps xmm3,xmm1
			// 7FF61450CCB1: 0F 28 C1           - movaps xmm0,xmm1
			// 7FF61450CCB4: 0F C6 C1 00        - shufps xmm0,xmm1,00
			// 7FF61450CCB8: 0F C6 D9 55        - shufps xmm3,xmm1,55
			// 7FF61450CCBC: 0F C6 C9 AA        - shufps xmm1,xmm1,-56
			// 7FF61450CCC0: 0F 58 D8           - addps xmm3,xmm0
			// 7FF61450CCC3: 0F 58 D9           - addps xmm3,xmm1
			// // ---------- REMOVECLOTHING HERE ----------
			// 7FF61450CCC6: F3 41 0F 10 08     - movss xmm1,[r8]
			// // ---------- DONE REMOVECLOTHING  ----------
			// 7FF61450CCCB: 0F C6 C9 00        - shufps xmm1,xmm1,00
			// 7FF61450CCCF: 0F 52 C3           - rsqrtps xmm0,xmm3
			// 7FF61450CCD2: 0F 28 D3           - movaps xmm2,xmm3
			// 7FF61450CCD5: 0F C2 D5 02        - cmpps xmm2,xmm5,02
			// 7FF61450CCD9: 0F 55 D0           - andnps xmm2,xmm0
			// 7FF61450CCDC: F3 41 0F 10 40 04  - movss xmm0,[r8+04]
			// 7FF61450CCE2: 0F 59 DA           - mulps xmm3,xmm2
			// 7FF61450CCE5: 49 83 C0 0C        - add r8,0C
			// 7FF61450CCE9: 0F C6 C0 00        - shufps xmm0,xmm0,00
			// 7FF61450CCED: 0F 59 E2           - mulps xmm4,xmm2
			// }
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

		// CT ID: 601366
		// Signature: GetMagicIntReq
		// Signature: GetMagicIntReq1
		// Signature: GetMagicFaiReq
		// Signature: GetMagicFaiReq1
		// Signature: GetMagicArcReq
		// Signature: GetMagicArcReq1
		// Signature: GetMagicSlotReq
		// Signature: GetMagicSlotReq1
		// Signature: GetMagicSlotReq2
		// Alternative nine-site direct patch for magic attribute and slot checks. Do not combine
		// with NoSpellRequirements until interactions are understood; capture all original bytes.
		inline bool MagicNoRequirements(bool enable)
		{
			// Original Hexinton Auto Assembler reference (not executed):
			// [ENABLE]
			// aobScanModule(GetMagicIntReq,eldenring.exe,0F B6 47 22 EB 02 8B C6 0F B6 C0)
			// aobScanModule(GetMagicIntReq1,eldenring.exe,44 0F B6 68 22 45 0F B6 C5 BA F8 01 00 00)
			// aobScanModule(GetMagicFaiReq,eldenring.exe,0F B6 47 23 EB 02 8B C6 0F B6 C0)
			// aobScanModule(GetMagicFaiReq1,eldenring.exe,44 0F B6 68 23 45 0F B6 C5 BA F9 01 00 00)
			// aobScanModule(GetMagicArcReq,eldenring.exe,0F B6 47 0E EB 02 8B C6 0F B6 C0) //https://i.imgur.com/U1xqgAW.png
			// aobScanModule(GetMagicArcReq1,eldenring.exe,44 0F B6 68 0E 45 0F B6 C5 BA FA 01 00 00) //https://i.imgur.com/2FbO8Kx.png
			// aobScanModule(GetMagicSlotReq,eldenring.exe,74 06 0F B6 40 21 EB 02)
			// aobScanModule(GetMagicSlotReq1,eldenring.exe,74 04 0F B6 70 21 8B D7)
			// aobScanModule(GetMagicSlotReq2,eldenring.exe,74 06 0F B6 49 21 03 F1)
			// GetMagicIntReq:
			// db 31 C0 90 90
			// GetMagicIntReq1:
			// db 45 31 ED 90 90
			// GetMagicFaiReq:
			// db 31 C0 90 90
			// GetMagicFaiReq1:
			// db 45 31 ED 90 90
			// GetMagicArcReq:
			// db 31 C0 90 90
			// GetMagicArcReq1:
			// db 45 31 ED 90 90
			// GetMagicSlotReq:
			// db B8 01 00 00 00 90
			// GetMagicSlotReq1:
			// db BE 01 00 00 00 90
			// GetMagicSlotReq2:
			// db 74 06 0F B6 49 20 03 F1
			// [DISABLE]
			// GetMagicIntReq:
			// db 0F B6 47 22 EB 02 8B C6 0F B6 C0
			// GetMagicIntReq1:
			// db 44 0F B6 68 22 45 0F B6 C5 BA F8 01 00 00
			// GetMagicFaiReq:
			// db 0F B6 47 23 EB 02 8B C6 0F B6 C0
			// GetMagicFaiReq1:
			// db 44 0F B6 68 23 45 0F B6 C5 BA F9 01 00 00
			// GetMagicArcReq:
			// db 0F B6 47 0E EB 02 8B C6 0F B6 C0
			// GetMagicArcReq1:
			// db 44 0F B6 68 0E 45 0F B6 C5 BA FA 01 00 00
			// GetMagicSlotReq:
			// db 74 06 0F B6 40 21 EB 02
			// GetMagicSlotReq1:
			// db 74 04 0F B6 70 21 8B D7
			// GetMagicSlotReq2:
			// db 74 06 0F B6 49 21 03 F1
			// End original reference.

			// TODO: Implement enable / disable.
			(void)enable;
			return false;
		}

	}
}

