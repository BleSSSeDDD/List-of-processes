#include <stdio.h>
#include <fcntl.h>
#include <io.h>
#include <windows.h>
#include <tlhelp32.h>

int main()
{
	int fd = _fileno(stdout);
	if (_setmode(fd, _isatty(fd) ? _O_U16TEXT : _O_U8TEXT) == -1) {
		perror("stdout");
		return 1;
	}

	PROCESSENTRY32W pe;
	pe.dwSize = sizeof(pe);

	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snap == INVALID_HANDLE_VALUE) {
		fprintf(stderr, "CreateToolhelp32Snapshot failed (%lu)\n", GetLastError());
		return 1;
	}

	if (!Process32FirstW(snap, &pe)) {
		fprintf(stderr, "Process32FirstW failed (%lu)\n", GetLastError());
		CloseHandle(snap);
		return 1;
	}

	do {
		if (wprintf(L"%ls\n", pe.szExeFile) < 0) {
			perror("stdout");
			CloseHandle(snap);
			return 1;
		}
	} while (Process32NextW(snap, &pe));

	DWORD error = GetLastError();
	CloseHandle(snap);
	if (error != ERROR_NO_MORE_FILES) {
		fprintf(stderr, "Process32NextW failed (%lu)\n", error);
		return 1;
	}
	if (fflush(stdout) == EOF) {
		perror("stdout");
		return 1;
	}
	return 0;
}
