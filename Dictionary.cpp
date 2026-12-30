#include "stdafx.h"
#include "Dictionary.h"

TCHAR MapToRussian(TCHAR KeyAscii)
{
	switch (KeyAscii)
	{
		/*
		case 0: return 49; // 1
		case 0: return 33; // !
		case 0: return 50; // 2
		case 0: return 34; // "
		case 0: return 51; // 3
		case 0: return 8470; // ¹
		case 0: return 52; // 4
		case 0: return 59; // ;
		case 0: return 53; // 5
		case 0: return 37; // %
		case 0: return 54; // 6
		case 0: return 58; // :
		case 0: return 55; // 7
		case 0: return 63; // ?
		case 0: return 56; // 8
		case 0: return 42; // *
		case 0: return 57; // 9
		case 0: return 40; // (
		case 0: return 48; // 0
		case 0: return 41; // )
		case 0: return 45; // -
		case 0: return 95; // _
		case 0: return 61; // =
		case 0: return 43; // +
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
		case 0: return 0; // õ
		case 0: return 0; // Õ
		case 0: return 0; // ú
		case 0: return 0; // Ú
		case 0: return 0; // \ 
		case 0: return 0; // /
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
		case 0: return 0; // æ
		case 0: return 0; // Æ
		case 0: return 0; // ı
		case 0: return 0; // İ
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
		case 0: return 0; // á
		case 0: return 0; // Á
		case 0: return 0; // ş
		case 0: return 0; // Ş
		case 0: return 0; // .
		case 0: return 0; // ,
		*/
		default: return KeyAscii;
	}
}

TCHAR MapToEnglish(TCHAR KeyAscii)
{
	switch (KeyAscii)
	{
		/*
		case 0: return 49; // 1
		case 0: return 33; // !
		case 0: return 50; // 2
		case 0: return 64; // @
		case 0: return 51; // 3
		case 0: return 35; // #
		case 0: return 52; // 4
		case 0: return 36; // $
		case 0: return 53; // 5
		case 0: return 37; // %
		case 0: return 54; // 6
		case 0: return 94; // ^
		case 0: return 55; // 7
		case 0: return 38; // &
		case 0: return 56; // 8
		case 0: return 42; // *
		case 0: return 57; // 9
		case 0: return 40; // (
		case 0: return 48; // 0
		case 0: return 41; // )
		case 0: return 45; // -
		case 0: return 95; // _
		case 0: return 61; // =
		case 0: return 43; // +
		case 0: return 0; // q
		case 0: return 0; // Q
		case 0: return 0; // w
		case 0: return 0; // W
		case 0: return 0; // e
		case 0: return 0; // E
		case 0: return 0; // r
		case 0: return 0; // R
		case 0: return 0; // t
		case 0: return 0; // T
		case 0: return 0; // y
		case 0: return 0; // Y
		case 0: return 0; // u
		case 0: return 0; // U
		case 0: return 0; // i
		case 0: return 0; // I
		case 0: return 0; // o
		case 0: return 0; // O
		case 0: return 0; // p
		case 0: return 0; // P
		case 0: return 0; // [
		case 0: return 0; // {
		case 0: return 0; // ]
		case 0: return 0; // }
		case 0: return 0; // a
		case 0: return 0; // A
		case 0: return 0; // s
		case 0: return 0; // S
		case 0: return 0; // d
		case 0: return 0; // D
		case 0: return 0; // f
		case 0: return 0; // F
		case 0: return 0; // g
		case 0: return 0; // G
		case 0: return 0; // h
		case 0: return 0; // H
		case 0: return 0; // j
		case 0: return 0; // J
		case 0: return 0; // k
		case 0: return 0; // K
		case 0: return 0; // l
		case 0: return 0; // L
		case 0: return 0; // ;
		case 0: return 0; // :
		case 0: return 0; // '
		case 0: return 0; // "
		case 0: return 0; // z
		case 0: return 0; // Z
		case 0: return 0; // x
		case 0: return 0; // X
		case 0: return 0; // c
		case 0: return 0; // C
		case 0: return 0; // v
		case 0: return 0; // V
		case 0: return 0; // b
		case 0: return 0; // B
		case 0: return 0; // n
		case 0: return 0; // N
		case 0: return 0; // m
		case 0: return 0; // M
		case 0: return 0; // ,
		case 0: return 0; // <
		case 0: return 0; // .
		case 0: return 0; // >
		case 0: return 0; // /
		case 0: return 0; // ?
		*/
		default: return KeyAscii;
	}
}
