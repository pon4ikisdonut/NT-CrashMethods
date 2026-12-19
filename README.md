# NT-CrashMethods

просто небольшой сборник разных способов уронить Windows в синий экран (BSOD) на C - и из user-mode, и через драйверы ядра. Сделано чисто ради интереса, экспериментов и проверки, как вообще система на это реагирует.

> **Важно:** запускать это на основной системе плохая идея. Если хочется потыкать, лучше делать это в виртуальной машине, иначе несохранённая работа улетит вместе с виндой.

## что внутри

### User-mode (обычные `.exe`, собираются через `gcc`)

- `NtRaiseHardError.c` - классика через `ntdll.dll`: поднимает `SeShutdownPrivilege` и вызывает `NtRaiseHardError` с флагом хард-рестарта. Обычно срабатывает даже без прав админа.
- `critical_process.c` - помечает свой процесс как критический через `NtSetInformationProcess` (`ProcessBreakOnTermination`) и завершается. Требует прав администратора.
- `RtlSetProcessIsCritical.c` - то же самое, но через `RtlSetProcessIsCritical` из `ntdll.dll` и обычный выход из `main`. Нужны права администратора.
- `critical_thread.c` - делает критическим текущий поток через `NtSetInformationThread` и завершает его. Нужны права администратора.
- `fastfall.c` - сначала помечает процесс как критический, а потом триггерит `__fastfail(FAST_FAIL_FATAL_APP_EXIT)`. Нужны права администратора.
- `terminate_csrss.c` - пытается найти `csrss.exe` и прибить его через `NtTerminateProcess`. На современных Windows (8.1/10/11) `csrss.exe` защищён PPL, так что из user-mode без драйвера система просто не даст открыть процесс.
- `RtlFailFast.c` - попытка достать `RtlFailFast` из `ntdll.dll` (такого экспорта там нет, лежит скорее как заметка/эксперимент).

сборка любого user-mode примера через MinGW `gcc`:

```bash
gcc NtRaiseHardError.c -o NtRaiseHardError.exe
```

### Kernel-mode (драйверы, нужен WDK)

- `KeBugCheckEx.c` - самый прямой и честный способ: сразу вызывает `KeBugCheckEx` из `DriverEntry`.
- `null_deref.c` - разыменование `NULL` в ядре (через `volatile`, чтобы оптимизатор не вырезал).
- `irql_violation.c` - поднимает IRQL до `DISPATCH_LEVEL` и вызывает `KeDelayExecutionThread`, что в ядре запрещено.
- `stack_overflow_driver.c` - запись за пределы стекового буфера в `DriverEntry` (через `volatile`, чтобы компилятор не оптимизировал).

обычным `gcc` драйверы не соберутся, нужен Windows Driver Kit (WDK) и соответственно, тест режим / неподписанные драйверы в тестовой виртуалке.





подарите мне пожалуйста денег