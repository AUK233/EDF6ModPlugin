#include "pch.h"
#include "utiliy.h"
#include "commonNOP.h"

#include "Base/mod/mod_GlobalManager.h"
#include "Enemy/1EnemyCommon.h"

#include "GiantAntEgg.h"

extern "C" {
	void __fastcall ASMGiantAntEggToBreak();
	uintptr_t GiantAntEggToBreakRetAddr;

	uintptr_t GiantAnt_SetDeathStatus; // edf.dll+40A6C0
}

void __fastcall Enemy_HookFunction_GiantAntEgg(PBYTE hmodDLL) {
	// edf.dll+4146F6
	int i_EggBreak = 0x4146F6;
	hookGameBlockWithInt3((void*)(hmodDLL + i_EggBreak), (uintptr_t)ASMGiantAntEggToBreak);
	GiantAntEggToBreakRetAddr = (uintptr_t)(hmodDLL + i_EggBreak + 26);

	GiantAnt_SetDeathStatus = (uintptr_t)(hmodDLL + 0x40A6C0);

	// EDF.dll+17BB798
	uintptr_t* GiantAnt_VFT = (uintptr_t*)(hmodDLL + 0x17BB798);
	// EDF.dll+17BC648
	uintptr_t* GiantAntEX_VFT = (uintptr_t*)(hmodDLL + 0x17BC648);

	auto newFunc90 = (uintptr_t)GiantAnt_SetDeathStatus90;
	WriteHookToProcess(&GiantAnt_VFT[0x90 / 8], &newFunc90, 8U);
	WriteHookToProcess(&GiantAntEX_VFT[0x90 / 8], &newFunc90, 8U);
}

void __fastcall GiantAnt_SetDeathStatus90(P_XGS_GameObjectBase pIn, void* pDamageInfo) {
	typedef void(__fastcall* func)(void* pIn, void* pDamageInfo);
	auto fn = (func)GiantAnt_SetDeathStatus;
	auto pRaw = (PBYTE)pIn;
	// maybe 1075
	if (pIn->m_status.m_durability > 0 || pRaw[0x1074]) {
		return fn(pIn, pDamageInfo);
	}

	auto isSkip = MODGlobalManager_CheckEnemyDeath(XGS_GetXGSSystemPointer());
	if (!isSkip) {
		return fn(pIn, pDamageInfo);
	}

	BaseInsect_SetDeathInfoJustRemove(pIn, pDamageInfo);
	GameObjectBase_WaitLock(pIn);
}
