#include "pch.h"
#include "utiliy.h"
#include "commonNOP.h"

#include "mod_GlobalManager.h"

PMODGlobalManager g_MODGlobalManager = 0;

void __fastcall MODGlobalManager_Initialize() {
	auto p = (PMODGlobalManager)_aligned_malloc(sizeof(MODGlobalManager_t), 16);
	if (p) {
		p->InitLock();
		p->Reset();
		g_MODGlobalManager = p;
	}
}

void* __fastcall MODGlobalManager_CheckEggBreak(PXGS_System pSys, void* pData) {
	auto p = g_MODGlobalManager;
	if (!p) return pData;

	UINT time = pSys->m_gameTime;

	AcquireSRWLockExclusive(&p->m_eggBreakLock);

	if (p->m_eggBreakTime != time) {
		p->m_eggBreakTime = time;
		p->m_eggBreakCount = 1;
		ReleaseSRWLockExclusive(&p->m_eggBreakLock);
		return pData;
	} else {
		auto count = ++p->m_eggBreakCount;
		ReleaseSRWLockExclusive(&p->m_eggBreakLock);
		if (count > 30) {
			return nullptr;
		}
		return pData;
	}

	/*
	LONG time = pSys->m_gameTime;
	if (p->m_eggBreakTime != time) {
		InterlockedExchange(&p->m_eggBreakTime, time);
		InterlockedExchange(&p->m_eggBreakCount, 1);
		return pData;
	} else {
		auto count = InterlockedIncrement(&p->m_eggBreakCount);
		if (count > 10) {
			return nullptr;
		} else {
			return pData;
		}
	}*/
	// end
}

bool __fastcall MODGlobalManager_CheckEnemyDeath(PXGS_System pSys) {
	auto p = g_MODGlobalManager;
	if (!p) return false;

	UINT time = (pSys->m_gameTime * 2);

	AcquireSRWLockExclusive(&p->m_enemyDeathLock);

	if (p->m_enemyDeathTime != time) {
		p->m_enemyDeathTime = time;
		p->m_enemyDeathCount = 1;
		ReleaseSRWLockExclusive(&p->m_enemyDeathLock);
		return false;
	} else {
		auto count = ++p->m_enemyDeathCount;
		ReleaseSRWLockExclusive(&p->m_enemyDeathLock);
		if (count > 30) {
			return true;
		}
		return false;
	}
}

void MODGlobalManager_t::InitLock() {
	InitializeSRWLock(&m_eggBreakLock);
	InitializeSRWLock(&m_enemyDeathLock);
}

void MODGlobalManager_t::Reset() {
	//ZeroMemory(this, sizeof(MODGlobalManager_t));
	m_eggBreakTime = 0;
	m_eggBreakCount = 0;
	m_enemyDeathTime = 0;
	m_enemyDeathCount = 0;
}
