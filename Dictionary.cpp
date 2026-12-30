#include "stdafx.h"
#include "Dictionary.h"

TCHAR MapToRussian(TCHAR KeyAscii)
{
	switch (KeyAscii)
	{
		case 35: return 8470; // ¹
		case 164: return 59; // ;
		case 38: return 58; // :
		case 47: return 63; // ?
		case 40: return 42; // *
		case 41: return 40; // (
		case 61: return 41; // )
		case 43: return 45; // -
		case 63: return 95; // _
		// accent key is mapped to =/+ directly in the main soop, see WinMain
		// case 0: return 61; // =
		// case 0: return 43; // +
		/*
		case 0: return 0; // é
		case 0: return 0; // É
		case 0: return 0; // ö
		case 0: return 0; // Ö
		case 0: return 0; // ó
		case 0: return 0; // Ó
		case 0: return 0; // ê
		case 0: return 0; // Ê
		case 0: return 0; // å
		case 0: return 0; // Å
		case 0: return 0; // í
		case 0: return 0; // Í
		case 0: return 0; // ã
		case 0: return 0; // Ã
		case 0: return 0; // ø
		case 0: return 0; // Ø
		case 0: return 0; // ù
		case 0: return 0; // Ù
		case 0: return 0; // ç
		case 0: return 0; // Ç
		*/
		case 229: return 1093; // õ
		case 197: return 1061; // Õ
		case 93: return 1098; // ú
		case 125: return 1066; // Ú
		case 8217: return 92; // \ (backslash)
		case 42: return 47; // /
		/*
		case 0: return 0; // ô
		case 0: return 0; // Ô
		case 0: return 0; // û
		case 0: return 0; // Û
		case 0: return 0; // â
		case 0: return 0; // Â
		case 0: return 0; // à
		case 0: return 0; // À
		case 0: return 0; // ï
		case 0: return 0; // Ï
		case 0: return 0; // ğ
		case 0: return 0; // Ğ
		case 0: return 0; // î
		case 0: return 0; // Î
		case 0: return 0; // ë
		case 0: return 0; // Ë
		case 0: return 0; // ä
		case 0: return 0; // Ä
		*/
		case 246: return 1078; // æ
		case 214: return 1046; // Æ
		case 228: return 1101; // ı
		case 196: return 1069; // İ
		/*
		case 0: return 0; // ÿ
		case 0: return 0; // ß
		case 0: return 0; // ÷
		case 0: return 0; // ×
		case 0: return 0; // ñ
		case 0: return 0; // Ñ
		case 0: return 0; // ì
		case 0: return 0; // Ì
		case 0: return 0; // è
		case 0: return 0; // È
		case 0: return 0; // ò
		case 0: return 0; // Ò
		case 0: return 0; // ü
		case 0: return 0; // Ü
		*/
		case 44: return 1073; // á
		case 59: return 1041; // Á
		case 46: return 1102; // ş
		case 58: return 1070; // Ş
		case 45: return 46; // .
		case 95: return 44; // ,
		default: return KeyAscii;
	}
}

TCHAR MapToEnglish(TCHAR KeyAscii)
{
	switch (KeyAscii)
	{
		case 34: return 64; // @
		case 164: return 36; // $
		case 38: return 94; // ^
		case 47: return 38; // &
		case 40: return 42; // *
		case 41: return 40; // (
		case 61: return 41; // )
		case 43: return 45; // -
		case 63: return 95; // _
		// accent key is mapped to =/+ directly in the main soop, see WinMain
		// case 0: return 61; // =
		// case 0: return 43; // +
		case 229: return 91; // [
		case 197: return 123; // {
		case 8217: return 92; // \ (backslash)
		case 42: return 124; // |
		case 246: return 59; // ;
		case 214: return 58; // :
		case 228: return 39; // '
		case 196: return 34; // "
		case 59: return 60; // <
		case 58: return 62; // >
		case 45: return 47; // /
		case 95: return 63; // ?
		default: return KeyAscii;
	}
}
