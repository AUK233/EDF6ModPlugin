#include "../pch.h"
#include "../utiliy.h"
#include "../commonNOP.h"

#include "Base/mod_inlineData.hpp"
#include "Base/g_gameSync.h"
#include "Base/base_baseObject.h"

#include "1EnemyCommon.h"

extern "C" {
	uintptr_t BaseInsect_SetDeathInfo; // edf.dll+4A8DA0
}

void __fastcall Enemy_HookFunction_Common(PBYTE hmodDLL) {
	BaseInsect_SetDeathInfo = (uintptr_t)(hmodDLL + 0x4A8DA0);
}

void __fastcall BaseInsect_SetDeathInfo4A8DA0(void* pIn, void* pDamageInfo) {
	typedef void(__fastcall* func)(void* pIn, void* pDamageInfo);
	auto fn = (func)BaseInsect_SetDeathInfo;
	fn(pIn, pDamageInfo);
}

void __fastcall BaseInsect_SetDeathInfoJustRemove(void* pIn, void* pDamageInfo) {
	auto pRaw = (PBYTE)pIn;
	auto pGO = (P_XGS_GameObjectBase)pIn;

	XGS_SetOnlineSyncDamage(&pRaw[0x1440], pDamageInfo, pRaw);
	SceneObject_Remove(pGO);

	/*
	auto pDMG = (PBYTE)pDamageInfo;
	auto dmg = MOD::ReadFP32Data(&pDMG[0x50]);
	dmg /= pGO->m_status.m_durability_max;

	auto vft = (uintptr_t*)MOD::ReadPTRData(pRaw);

	typedef bool(__fastcall* func188)(void* pIn);
	auto fn188 = (func188)vft[0x188 / 8];
	if (fn188(pRaw)) {
		dmg *= 0.5f;
	}

	auto reactionValue = MOD::ReadFP32Data(&pRaw[0x1008]);
	reactionValue -= dmg;
	MOD::WriteFP32Data(&pRaw[0x1008], reactionValue);

	auto dmg58 = MOD::ReadFP32Data(&pDMG[0x58]);
	if (dmg58 <= 0.000001f) dmg58 = 0;

	if (MOD::ReadUInt32Data(&pRaw[0x5C8]) != 1 || dmg58 >= reactionValue){
		auto new_reaction = MOD::ReadFP32Data(&pRaw[0x5D4]);
		MOD::WriteFP32Data(&pRaw[0x1008], new_reaction);

		typedef void(__fastcall* func178)(void* pIn, void* pDamageInfo);
		auto fn178 = (func178)vft[0x178 / 8];
		fn178(pRaw, pDamageInfo);
	}


	typedef void(__fastcall* func190)(void* pIn, void* pDamageInfo);
	auto fn190 = (func190)vft[0x190 / 8];
	fn190(pRaw, pDamageInfo);

	auto maxHP = pGO->m_status.m_durability_max;
	typedef void(__fastcall* func168)(void* pIn);
	auto fn168 = (func168)vft[0x168 / 8];
	*/
	// edf.dll+4A8F0D
}
