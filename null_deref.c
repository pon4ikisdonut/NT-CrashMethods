#include <ntddk.h>

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    UNREFERENCED_PARAMETER(DriverObject);
    UNREFERENCED_PARAMETER(RegistryPath);

    volatile ULONG * volatile ptr = (volatile ULONG *)(ULONG_PTR)0;
    *ptr = 0;

    return STATUS_SUCCESS;
}