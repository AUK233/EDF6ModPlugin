#pragma once
#include "EDFVehicleClass.h"

// edf.dll+5FE270
typedef struct XGS_Vehicle404_Tank_t : XGS_Vehicle_TankBase_t {
	char padTitanSlot[0x10][3]; // edf.dll+5FF7A1
	char pad2AD0[0x50];
} *P_XGS_Vehicle404_Tank;
#if 1
static_assert(offsetof(XGS_Vehicle404_Tank_t, padTitanSlot) == 0x2AA0);
static_assert(sizeof(XGS_Vehicle404_Tank_t) == 0x2B20);
#endif

typedef struct NEW_Vehicle404_Tank_t : XGS_Vehicle404_Tank_t {
} *P_NEW_Vehicle404_Tank;
#if 1
#endif

void __fastcall EDF_HookFunction_Vehicle404_Tank(PBYTE hmodDLL);

extern "C" {
	void __fastcall Vehicle404_Tank_Initialization(P_NEW_Vehicle404_Tank pIn);
}

void __fastcall EDF_Vehicle404_Tank_SetAISeat190(P_NEW_Vehicle404_Tank pThis, void* rdx);
void __fastcall EDF_Vehicle404_Tank_CheckSeatIsAllowShooting230(P_NEW_Vehicle404_Tank pThis, int seatIndex, void* r8);
