#pragma once

//#include "..\utiliy.h"
//#include "..\commonNOP.h"
#include "ASFunc_Definition.hpp"

#include "ASFunc_OriginalFunctions.h"
#include "ASFunc_HookMap.h"
#include "ASFunc_Graphic.h"
#include "ASFunc_HookIsPs5.h"
#include "ASFunc_MissionLink.h"

extern "C" {
	void __fastcall ASMaddAngelScriptFunction();
}


void hook_addAngelScriptFunction(PBYTE hmodDLL) {

	// find "::bbb& opAssign(const ::bbb& in)", is mov rcx, qword ptr [rbp+5768]
	// edf.dll+1F539E
	int i_addAngelScriptFunction = 0x1F539E;
	hookGameBlockWithInt3((void*)(hmodDLL + i_addAngelScriptFunction), (uintptr_t)ASMaddAngelScriptFunction);
	WriteHookToProcess((void*)(hmodDLL + i_addAngelScriptFunction + 15), (void*)&nop10, 10U);
	WriteHookToProcess((void*)(hmodDLL + i_addAngelScriptFunction + 25), (void*)&nop9, 9U);

	ASFunc_OriginalFunctions_Initialize(hmodDLL);
	ASFunc_HookMapSeries_Initialize(hmodDLL);

	ASFunc_HookIsPs5_Initialize();
	ASFunc_MissionLink_Initialize();
}

extern "C" void __fastcall AngelScript_RegisterGlobalFunction(void* asCScriptEngine, asCScriptEngine_RegisterGlobalFunction callc) {
	using namespace angelscriptFunc;

	asSFuncPtr funcPtr(2);
	funcPtr.ptr.f.func = (asFUNCTION_t)GivePlayerBox;
	callc(asCScriptEngine, "void GivePlayerBox(int, int)", funcPtr, asCALL_CDECL, 0);
	funcPtr.ptr.f.func = (asFUNCTION_t)GivePlayerBonusBox;
	callc(asCScriptEngine, "void GivePlayerBonusBox(int)", funcPtr, asCALL_CDECL, 0);

	funcPtr.ptr.f.func = (asFUNCTION_t)SetEnvAdditionalLightIntensity;
	callc(asCScriptEngine, "void SetEnvAdditionalLightIntensity(int, float)", funcPtr, asCALL_CDECL, 0);

	funcPtr.ptr.f.func = (asFUNCTION_t)SetEnvLightningStatus;
	callc(asCScriptEngine, "void SetEnvLightningStatus(int, float, float, float)", funcPtr, asCALL_CDECL, 0);

	funcPtr.ptr.f.func = (asFUNCTION_t)SetEnvLookupTableBlend;
	callc(asCScriptEngine, "void SetEnvLookupTableBlend(int, float, float)", funcPtr, asCALL_CDECL, 0);

	funcPtr.ptr.f.func = (asFUNCTION_t)MissionLinkDataInfo;
	callc(asCScriptEngine, "bool MissionLinkDataInfo(int, int)", funcPtr, asCALL_CDECL, 0);
}
