#include <ntddk.h>

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    UNREFERENCED_PARAMETER(DriverObject);
    UNREFERENCED_PARAMETER(RegistryPath);

    KIRQL oldIrql;
    LARGE_INTEGER interval;
    interval.QuadPart = -100000;

    KeRaiseIrql(DISPATCH_LEVEL, &oldIrql);
    KeDelayExecutionThread(KernelMode, FALSE, &interval);

    KeLowerIrql(oldIrql);
    return STATUS_SUCCESS;
}