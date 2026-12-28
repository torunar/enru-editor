Attribute VB_Name = "IO"
Option Explicit

Public Declare Function CreateFileW Lib "coredll" (ByVal sName As String, ByVal nAccess As Long, ByVal nShare As Long, ByVal nSecurity As Long, ByVal nCreate As Long, ByVal nFlags As Long, ByVal hTemplate As Long) As Long
Public Declare Function ApiWriteFile Lib "coredll" Alias "WriteFile" (ByVal hFile As Long, ByVal sData As String, ByVal nBytes As Long, nWritten As Long, ByVal nOverlapped As Long) As Long
Public Declare Function ApiReadFile Lib "coredll" Alias "ReadFile" (ByVal hFile As Long, ByVal sData As String, ByVal nBytes As Long, nRead As Long, ByVal nOverlapped As Long) As Long
Public Declare Function GetFileSize Lib "coredll" (ByVal hFile As Long, ByVal nHigh As Long) As Long
Public Declare Function CloseHandle Lib "coredll" (ByVal hObj As Long) As Long

Private Sub WriteFile(sFile As String, sText As String)
  Dim hFile As Long
  Dim nWritten As Long
  Dim sOut As String

  sOut = ChrW(&HFEFF) & sText

  hFile = CreateFileW(sFile, &H40000000, 0, 0, 2, &H80, 0)
  If hFile = -1 Then
      Exit Sub
  End If

  ApiWriteFile hFile, sOut, Len(sOut) * 2, nWritten, 0
  CloseHandle hFile
End Sub

Private Function ReadFile(sFile As String) As String
  Dim hFile As Long
  Dim nSize As Long
  Dim nRead As Long
  Dim sBuf As String

  hFile = CreateFileW(sFile, &H80000000, 1, 0, 3, &H80, 0)
  If hFile = -1 Then
      MsgBox "Can't open " & sFile
      Exit Function
  End If

  nSize = GetFileSize(hFile, 0)
  sBuf = Space(nSize \ 2 + 1)
  ApiReadFile hFile, sBuf, nSize, nRead, 0
  CloseHandle hFile

  If nRead = 0 Then
    ReadFile = ""
  Else
    ReadFile = Mid(sBuf, 2, nRead \ 2 - 1)
  End If
End Function
