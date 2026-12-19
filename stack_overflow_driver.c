#include <ntddk.h>

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    UNREFERENCED_PARAMETER(DriverObject);
    UNREFERENCED_PARAMETER(RegistryPath);

    volatile char buf[16];
    for (volatile SIZE_T i = 0; i < 100; i++) {
        buf[i] = 'A';
    }

    return STATUS_SUCCESS;
}