#include "pch.h"

#include "g_gameSync.h"

extern "C" {
	uintptr_t _F_SetOnlineSyncDamage_; // edf.dll+777B90
}

void __fastcall XGS_GetGameSync_Initialize(PBYTE hmodDLL) {
	_F_SetOnlineSyncDamage_ = (uintptr_t)(hmodDLL + 0x777B90);
}

void __fastcall XGS_SetOnlineSyncDamage(void* pIn, void* pDamageInfo, void* pObject) {
	typedef void(__fastcall* func)(void* pIn, void* pDamageInfo, void* pObject);
	auto fn = (func)_F_SetOnlineSyncDamage_;
	fn(pIn, pDamageInfo, pObject);
}

