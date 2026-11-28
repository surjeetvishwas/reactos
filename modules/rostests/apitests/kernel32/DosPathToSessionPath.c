/*
 * PROJECT:     ReactOS api tests
 * LICENSE:     GPL-2.0-or-later (https://spdx.org/licenses/GPL-2.0-or-later)
 * PURPOSE:     Tests for DosPathToSessionPathA/W
 */

#include "precomp.h"

typedef DWORD (WINAPI *PFN_DosPathToSessionPathW)(DWORD SessionID, LPWSTR InPath, LPWSTR *OutPath);
typedef DWORD (WINAPI *PFN_DosPathToSessionPathA)(DWORD SessionId, LPSTR InPath, LPSTR *OutPath);

START_TEST(DosPathToSessionPath)
{
    HMODULE hKernel32;
    PFN_DosPathToSessionPathW pDosPathToSessionPathW;
    PFN_DosPathToSessionPathA pDosPathToSessionPathA;
    LPWSTR OutW;
    LPSTR OutA;
    DWORD Ret;

    hKernel32 = GetModuleHandleW(L"kernel32.dll");
    ok(hKernel32 != NULL, "GetModuleHandleW(kernel32.dll) failed\n");
    if (!hKernel32)
        return;

    pDosPathToSessionPathW = (PFN_DosPathToSessionPathW)GetProcAddress(hKernel32, "DosPathToSessionPathW");
    pDosPathToSessionPathA = (PFN_DosPathToSessionPathA)GetProcAddress(hKernel32, "DosPathToSessionPathA");
    ok(pDosPathToSessionPathW != NULL, "DosPathToSessionPathW not exported\n");
    ok(pDosPathToSessionPathA != NULL, "DosPathToSessionPathA not exported\n");
    if (!pDosPathToSessionPathW || !pDosPathToSessionPathA)
        return;

    /* NULL OutPath */
    SetLastError(0xdeadbeef);
    Ret = pDosPathToSessionPathW(0, L"C:\\test.txt", NULL);
    ok_int(Ret, 0);
    ok_err(ERROR_INVALID_PARAMETER);

    SetLastError(0xdeadbeef);
    Ret = pDosPathToSessionPathA(0, "C:\\test.txt", NULL);
    ok_int(Ret, 0);
    ok_err(ERROR_INVALID_PARAMETER);

    /* NULL InPath */
    OutW = (LPWSTR)(ULONG_PTR)0xdeadbeef;
    SetLastError(0xdeadbeef);
    Ret = pDosPathToSessionPathW(0, NULL, &OutW);
    ok_int(Ret, 0);
    ok_err(ERROR_INVALID_PARAMETER);
    ok_ptr(OutW, (PVOID)(ULONG_PTR)0xdeadbeef);

    OutA = (LPSTR)(ULONG_PTR)0xdeadbeef;
    SetLastError(0xdeadbeef);
    Ret = pDosPathToSessionPathA(0, NULL, &OutA);
    ok_int(Ret, 0);
    ok_err(ERROR_INVALID_PARAMETER);
    ok_ptr(OutA, (PVOID)(ULONG_PTR)0xdeadbeef);

    /* Empty string */
    OutW = NULL;
    SetLastError(0x12345678);
    Ret = pDosPathToSessionPathW(0, L"", &OutW);
    ok_int(Ret, 1);
    ok_err(0x12345678);
    ok(OutW != NULL, "OutW is NULL\n");
    if (OutW)
    {
        ok_wstr(OutW, L"");
        ok_ptr(LocalFree(OutW), NULL);
    }

    OutA = NULL;
    SetLastError(0x12345678);
    Ret = pDosPathToSessionPathA(0, "", &OutA);
    ok_int(Ret, 1);
    ok_err(0x12345678);
    ok(OutA != NULL, "OutA is NULL\n");
    if (OutA)
    {
        ok_str(OutA, "");
        ok_ptr(LocalFree(OutA), NULL);
    }

    /* Standard DOS path */
    OutW = NULL;
    SetLastError(0x12345678);
    Ret = pDosPathToSessionPathW(1, L"C:\\test.txt", &OutW);
    ok_int(Ret, 1);
    ok_err(0x12345678);
    ok(OutW != NULL, "OutW is NULL\n");
    if (OutW)
    {
        ok_wstr(OutW, L"C:\\test.txt");
        ok_ptr(LocalFree(OutW), NULL);
    }

    OutA = NULL;
    SetLastError(0x12345678);
    Ret = pDosPathToSessionPathA(1, "C:\\test.txt", &OutA);
    ok_int(Ret, 1);
    ok_err(0x12345678);
    ok(OutA != NULL, "OutA is NULL\n");
    if (OutA)
    {
        ok_str(OutA, "C:\\test.txt");
        ok_ptr(LocalFree(OutA), NULL);
    }
}
