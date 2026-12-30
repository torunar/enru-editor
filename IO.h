#pragma once

void WriteTextFile(LPCTSTR path, LPCTSTR text);

// The caller frees the result with LocalFree. Returns NULL on failure.
LPTSTR ReadTextFile(LPCTSTR path);
