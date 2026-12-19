#include <windows.h>

typedef VOID (NTAPI *pfnRtlFailFast)(ULONG Code);

int main(void) {
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    if (hNtdll == NULL) return 1;

    pfnRtlFailFast RtlFailFast = (pfnRtlFailFast)GetProcAddress(hNtdll, "RtlFailFast");
    if (RtlFailFast == NULL) return 1;

    RtlFailFast(FAST_FAIL_FATAL_APP_EXIT);
    return 0;
}