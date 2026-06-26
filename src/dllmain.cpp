#include <Windows.h>
#include <stdio.h>

#include "debug.h"

HMODULE hInstance;
extern FILE *dbgfile;

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ulReason, LPVOID lpReserved) {
	UNREFERENCED_PARAMETER(lpReserved);
	if (ulReason == DLL_PROCESS_ATTACH) {
		hInstance = hModule;
		if (dbgfile != nullptr) {
			fclose(dbgfile);
			dbgfile = nullptr;
		}
		DisableThreadLibraryCalls(hModule);
	} else if (ulReason == DLL_PROCESS_DETACH) {
		if (dbgfile != nullptr) {
			fclose(dbgfile);
			dbgfile = nullptr;
		}
	}
	return TRUE;
}
