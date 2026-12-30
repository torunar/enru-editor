#include "stdafx.h"
#include "EnruEditor.h"
#include "Dictionary.h"
#include "IO.h"
#include <commctrl.h>
#include <commdlg.h>

#define LANG_RU 0
#define LANG_EN 1

#define DEBUG_OUTPUT_HEIGHT 17

HINSTANCE	hInst;
HWND		cmdBar;
HWND		textInput;
HWND		debugOutput;
HFONT		font;
WNDPROC		defaultTextInputProc;

int			currentLang = LANG_EN;
int			firstImage;
BOOL        skipKeyMapping = false;
TCHAR		fileName[MAX_PATH];

LRESULT CALLBACK	WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK	TextInputProc(HWND, UINT, WPARAM, LPARAM);

BOOL ShowFileDialog(HWND hWnd, BOOL save)
{
	TCHAR path[MAX_PATH];
	OPENFILENAME ofn;

	_tcscpy(path, fileName);

	memset(&ofn, 0, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = hWnd;
	ofn.lpstrFilter = TEXT("Text (*.txt)\0*.txt\0");
	ofn.lpstrDefExt = TEXT("txt");
	ofn.lpstrFile = path;
	ofn.nMaxFile = MAX_PATH;

	if (!(save ? GetSaveFileName(&ofn) : GetOpenFileName(&ofn)))
		return FALSE;

	_tcscpy(fileName, path);
	return TRUE;
}

void NewFile()
{
	fileName[0] = 0;
	SetWindowText(textInput, TEXT(""));
}

void OpenFile(HWND hWnd)
{
	LPTSTR text;

	if (!ShowFileDialog(hWnd, FALSE)) {
		return;
	}

	text = ReadTextFile(fileName);
	SetWindowText(textInput, text ? text : TEXT(""));
	if (text) {
		LocalFree(text);
	}
}

void SaveFile(HWND hWnd, BOOL saveAs)
{
	int length;
	LPTSTR text;

	if ((saveAs || !fileName[0]) && !ShowFileDialog(hWnd, TRUE)) {
		return;
	}

	length = GetWindowTextLength(textInput);
	text = (LPTSTR)LocalAlloc(LPTR, (length + 1) * sizeof(TCHAR));
	if (!text) {
		return;
	}

	GetWindowText(textInput, text, length + 1);
	WriteTextFile(fileName, text);
	LocalFree(text);
}

void SwitchLang()
{
	currentLang = currentLang == LANG_RU ? LANG_EN : LANG_RU;
	SendMessage(cmdBar, TB_CHANGEBITMAP, IDM_LANG, MAKELONG(firstImage + currentLang, 0));
}

void CreateControls(HWND hWnd)
{
	TBBUTTON btnLang;
	LOGFONT lf;

	cmdBar = CommandBar_Create(hInst, hWnd, 1);
	CommandBar_InsertMenubar(cmdBar, hInst, IDM_MENU, 0);
	firstImage = CommandBar_AddBitmap(cmdBar, hInst, IDB_TOOLBAR, 2, 16, 16);

	memset(&btnLang, 0, sizeof(btnLang));
	btnLang.iBitmap = firstImage + currentLang;
	btnLang.idCommand = IDM_LANG;
	btnLang.fsState = TBSTATE_ENABLED;
	btnLang.fsStyle = TBSTYLE_BUTTON;
	CommandBar_AddButtons(cmdBar, 1, &btnLang);
	CommandBar_AddAdornments(cmdBar, 0, 0);

	textInput = CreateWindow(TEXT("EDIT"), TEXT(""),
		WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN,
		0, 0, 0, 0, hWnd, (HMENU)IDC_TEXT_INPUT, hInst, NULL);
	debugOutput = CreateWindow(TEXT("STATIC"), TEXT(""), WS_CHILD | WS_VISIBLE | SS_NOPREFIX,
		0, 0, 0, 0, hWnd, (HMENU)IDC_DEBUG_OUTPUT, hInst, NULL);

	memset(&lf, 0, sizeof(lf));
	lf.lfHeight = -11;
	lf.lfWeight = FW_NORMAL;
	lf.lfCharSet = RUSSIAN_CHARSET;
	_tcscpy(lf.lfFaceName, TEXT("Tahoma"));
	font = CreateFontIndirect(&lf);
	SendMessage(textInput, WM_SETFONT, (WPARAM)font, FALSE);
	SendMessage(debugOutput, WM_SETFONT, (WPARAM)font, FALSE);

	SendMessage(textInput, EM_LIMITTEXT, 0, 0);
	defaultTextInputProc = (WNDPROC)SetWindowLong(textInput, GWL_WNDPROC, (LONG)TextInputProc);
}

void ResizeControls(int width, int height)
{
	int top = CommandBar_Height(cmdBar);

	MoveWindow(textInput, 0, top, width, height - top - DEBUG_OUTPUT_HEIGHT, TRUE);
	MoveWindow(debugOutput, 0, height - DEBUG_OUTPUT_HEIGHT, width, DEBUG_OUTPUT_HEIGHT, TRUE);
}

LRESULT CALLBACK TextInputProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_CHAR && !skipKeyMapping)
	{
		TCHAR caption[12];
		wsprintf(caption, TEXT("%d"), (int)wParam);
		SetWindowText(debugOutput, caption);

		if (currentLang == LANG_RU)
			wParam = MapToRussian((TCHAR)wParam);
		else
			wParam = MapToEnglish((TCHAR)wParam);

		if (!wParam)
			return 0;
	}

	skipKeyMapping = false;

	return CallWindowProc(defaultTextInputProc, hWnd, message, wParam, lParam);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_CREATE:
		CreateControls(hWnd);
		break;
	case WM_SIZE:
		ResizeControls(LOWORD(lParam), HIWORD(lParam));
		break;
	case WM_SETFOCUS:
		SetFocus(textInput);
		break;
	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDM_FILE_NEW:
			NewFile();
			break;
		case IDM_FILE_OPEN:
			OpenFile(hWnd);
			break;
		case IDM_FILE_SAVE:
			SaveFile(hWnd, FALSE);
			break;
		case IDM_FILE_SAVE_AS:
			SaveFile(hWnd, TRUE);
			break;
		case IDM_FILE_EXIT:
			DestroyWindow(hWnd);
			break;
		case IDM_LANG:
			SwitchLang();
			break;
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
		}
		break;
		case WM_DESTROY:
			CommandBar_Destroy(cmdBar);
			DeleteObject(font);
			PostQuitMessage(0);
			break;
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
	}
	return 0;
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	HWND hWnd;
	WNDCLASS wc;
	TCHAR title[100];
	TCHAR windowClass[100];

	hInst = hInstance;
	LoadString(hInstance, IDS_APP_TITLE, title, 100);
	LoadString(hInstance, IDC_ENRUEDITOR, windowClass, 100);

	memset(&wc, 0, sizeof(wc));
	wc.lpfnWndProc = WndProc;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ENRUEDITOR));
	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wc.lpszClassName = windowClass;
	RegisterClass(&wc);

	hWnd = CreateWindow(windowClass, title, WS_VISIBLE,
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, hInstance, NULL);
	if (!hWnd) {
		return FALSE;
	}

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);
	return TRUE;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
{
	MSG msg;
	HACCEL accelerators;

	InitCommonControls();
	if (!InitInstance(hInstance, nCmdShow)) {
		return FALSE;
	}

	accelerators = LoadAccelerators(hInstance, (LPCTSTR)IDC_ENRUEDITOR);

	while (GetMessage(&msg, NULL, 0, 0))
	{
		// handle accent key as regular =/+
		if (msg.message == WM_KEYDOWN && msg.hwnd == textInput && msg.wParam == 187) {
			skipKeyMapping = true;
			PostMessage(textInput, WM_CHAR, GetKeyState(VK_SHIFT) < 0? '+' : '=', msg.lParam);
			continue;
		}
		// handle umlaut key as regular ]/}
		if (msg.message == WM_KEYDOWN && msg.hwnd == textInput && msg.wParam == 221) {
			PostMessage(textInput, WM_CHAR, GetKeyState(VK_SHIFT) < 0? '}' : ']', msg.lParam);
			continue;
		}
		if (!TranslateAccelerator(msg.hwnd, accelerators, &msg))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	return msg.wParam;
}
