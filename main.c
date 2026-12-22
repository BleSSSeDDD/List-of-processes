#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <tlhelp32.h>

int main()
{
	PROCESSENTRY32W pe;
	pe.dwSize = sizeof(pe);

	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snap == INVALID_HANDLE_VALUE) return 1;

	if (!Process32FirstW(snap, &pe)) {
		CloseHandle(snap);
		return 1;
	}

	do {
		wprintf(L"%ls\n", pe.szExeFile);
	} while (Process32NextW(snap, &pe));

	CloseHandle(snap);
	return 0;
}
