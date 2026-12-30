#include "stdafx.h"
#include "IO.h"

void WriteTextFile(LPCTSTR path, LPCTSTR text)
{
	const WCHAR marker = 0xFEFF;
	DWORD written;

	HANDLE file = CreateFile(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (file == INVALID_HANDLE_VALUE)
		return;

	WriteFile(file, &marker, sizeof(marker), &written, NULL);
	WriteFile(file, text, _tcslen(text) * sizeof(TCHAR), &written, NULL);
	CloseHandle(file);
}

LPTSTR ReadTextFile(LPCTSTR path)
{
	DWORD size;
	DWORD read = 0;
	LPTSTR text;

	HANDLE file = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (file == INVALID_HANDLE_VALUE)
	{
		return NULL;
	}

	size = GetFileSize(file, NULL);
	text = (LPTSTR)LocalAlloc(LPTR, size + 2 * sizeof(TCHAR));
	if (text)
	{
		ReadFile(file, text, size, &read, NULL);
		if (read >= sizeof(TCHAR))
			memmove(text, text + 1, read);
	}

	CloseHandle(file);
	return text;
}
