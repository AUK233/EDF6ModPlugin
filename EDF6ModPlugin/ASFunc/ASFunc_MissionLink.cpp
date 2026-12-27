#include "../pch.h"
#include "../utiliy.h"
#include "../commonNOP.h"

#include "EDFPointerStruct.hpp"
#include "ASFunc_OriginalFunctions.h"
#include "ASFunc_MissionLink.h"

extern "C" {
	extern uintptr_t ptr_edf20B2988;
}

bool* pMissionLinkData;
constexpr int MissionLinkDataSize = 3.5 * 1024;

void __fastcall ASFunc_MissionLink_Initialize() {
	auto p = (bool*)_aligned_malloc(MissionLinkDataSize, 0x10);
	pMissionLinkData = p;
	if (p) {
		memset(p, 0, MissionLinkDataSize);
	}
	// end
}

namespace angelscriptFunc {
	enum MissionLinkDataType {
		MissionLinkDataType_Reset = 0,
		MissionLinkDataType_Set = 1,
		MissionLinkDataType_Get = 2,
	};

	bool MissionLinkDataInfo(int index, int type) {
		if(!pMissionLinkData) return false;

		if ((uint32_t)index >= MissionLinkDataSize) return false;

		if (_IsOnlineMode()) return false;

		switch (type) {
		case MissionLinkDataType_Reset:
			pMissionLinkData[index] = false;
			return false;
		case MissionLinkDataType_Set:
			pMissionLinkData[index] = true;
			return true;
		case MissionLinkDataType_Get:
			return pMissionLinkData[index];
		default: return false;
		}
	}

	// other
	void GivePlayerBox(int armor, int weapon) {
		Pedf20B2988 p20B2988 = *(Pedf20B2988*)ptr_edf20B2988;

		p20B2988->TotalWeaponBox += weapon;
		p20B2988->AcquiredWeaponBox += weapon;

		p20B2988->TotalArmorBox += armor;
		p20B2988->AcquiredArmorBox += armor;

		/*std::wstring wstr = L"GivePlayerBox(" + std::to_wstring(armor) + L")";
		MessageBoxW(nullptr, wstr.c_str(), L"check", MB_OK);*/
	}

	void GivePlayerBonusBox(int difficulty) {
		Pedf20B2988 p20B2988 = *(Pedf20B2988*)ptr_edf20B2988;

		// weapon
		UINT32 BonusWeapon = p20B2988->TotalWeaponBox - p20B2988->AcquiredWeaponBox;
		BonusWeapon /= 2;
		if (difficulty < 3) BonusWeapon /= 2;

		p20B2988->AcquiredWeaponBox += BonusWeapon;

		// armor
		UINT32 BonusArmor = p20B2988->TotalArmorBox - p20B2988->AcquiredArmorBox;
		BonusArmor /= 2;
		p20B2988->AcquiredArmorBox += BonusArmor;
	}
	// end
}
