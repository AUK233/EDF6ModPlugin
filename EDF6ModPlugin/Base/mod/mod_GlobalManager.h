#pragma once
#include "../SSE.hpp"
#include "Base/g_system.h"


class MODGlobalManager_t {
public:
	SRWLOCK m_eggBreakLock; UINT m_eggBreakTime, m_eggBreakCount;
	char m_eggBreakAlignCacheline[0x30];
	SRWLOCK m_enemyDeathLock; UINT m_enemyDeathTime, m_enemyDeathCount;
	char m_enemyDeathAlignCacheline[0x30];

	void InitLock();
	void Reset();
};
typedef MODGlobalManager_t* PMODGlobalManager;
#if 1
static_assert(offsetof(MODGlobalManager_t, m_eggBreakLock) % 64 == 0);
static_assert(offsetof(MODGlobalManager_t, m_enemyDeathLock) % 64 == 0);
#endif

void __fastcall MODGlobalManager_Initialize();

extern "C" {
	void* __fastcall MODGlobalManager_CheckEggBreak(PXGS_System pSys, void* pData);
	// true is skip
	bool __fastcall MODGlobalManager_CheckEnemyDeath(PXGS_System pSys);
}
