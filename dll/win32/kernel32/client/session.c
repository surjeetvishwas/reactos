/*
 * PROJECT:         ReactOS Win32 Base API
 * LICENSE:         GPL - See COPYING in the top level directory
 * FILE:            dll/win32/kernel32/client/session.c
 * PURPOSE:         Session Support APIs
 * PROGRAMMERS:     Alex Ionescu (alex.ionescu@reactos.org)
 */

/* INCLUDES *******************************************************************/

#include <k32.h>

#define NDEBUG
#include <debug.h>

/* FUNCTIONS ******************************************************************/

/*
 * @implemented
 */
DWORD
WINAPI
DosPathToSessionPathW(IN DWORD SessionID,
                      IN LPWSTR InPath,
                      OUT LPWSTR *OutPath)
{
    SIZE_T Length;
    LPWSTR Buffer;

    UNREFERENCED_PARAMETER(SessionID);

    if (!InPath || !OutPath)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }

    Length = (wcslen(InPath) + 1) * sizeof(WCHAR);
    Buffer = LocalAlloc(LMEM_FIXED, Length);
    if (!Buffer)
    {
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return FALSE;
    }

    RtlCopyMemory(Buffer, InPath, Length);
    *OutPath = Buffer;
    return TRUE;
}

/*
 * @implemented
 */
DWORD
WINAPI
DosPathToSessionPathA(IN DWORD SessionId,
                      IN LPSTR InPath,
                      OUT LPSTR *OutPath)
{
    UNICODE_STRING InPathU;
    ANSI_STRING InPathA;
    LPWSTR OutPathW = NULL;
    LPSTR OutPathA = NULL;
    INT AnsiLen;
    NTSTATUS Status;

    if (!InPath || !OutPath)
    {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }

    RtlInitAnsiString(&InPathA, InPath);
    Status = Basep8BitStringToUnicodeString(&InPathU, &InPathA, TRUE);
    if (!NT_SUCCESS(Status))
    {
        BaseSetLastNTError(Status);
        return FALSE;
    }

    if (!DosPathToSessionPathW(SessionId, InPathU.Buffer, &OutPathW))
    {
        RtlFreeUnicodeString(&InPathU);
        return FALSE;
    }

    RtlFreeUnicodeString(&InPathU);

    AnsiLen = WideCharToMultiByte(CP_ACP, 0, OutPathW, -1, NULL, 0, NULL, NULL);
    if (AnsiLen <= 0)
    {
        LocalFree(OutPathW);
        return FALSE;
    }

    OutPathA = LocalAlloc(LMEM_FIXED, AnsiLen);
    if (!OutPathA)
    {
        LocalFree(OutPathW);
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return FALSE;
    }

    if (WideCharToMultiByte(CP_ACP, 0, OutPathW, -1, OutPathA, AnsiLen, NULL, NULL) <= 0)
    {
        LocalFree(OutPathA);
        LocalFree(OutPathW);
        return FALSE;
    }

    LocalFree(OutPathW);
    *OutPath = OutPathA;
    return TRUE;
}

/*
 * @implemented
 */
DWORD
WINAPI
WTSGetActiveConsoleSessionId(VOID)
{
    return SharedUserData->ActiveConsoleId;
}

/* EOF */
