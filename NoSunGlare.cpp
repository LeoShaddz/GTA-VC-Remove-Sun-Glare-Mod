// NoSunGlare - GTA Vice City 1.0 (PC)
// Desativa CVehicle::DoSunGlare (o brilho do sol sobre os carros).
#include <windows.h>

static const DWORD ADDR_DO_SUN_GLARE = 0x5B3CD0;  // thiscall, sem argumentos (plugin-sdk)
static const DWORD ADDR_VERSION      = 0x667BF0;  // 0x53E58955 = GTA VC 1.0

static void Apply()
{
    DWORD value = 0, read = 0;
    if (!ReadProcessMemory(GetCurrentProcess(), (LPCVOID)ADDR_VERSION, &value, 4, &read) || value != 0x53E58955) {
        MessageBoxA(NULL, "NoSunGlare: este mod so funciona no GTA Vice City 1.0.\nNada foi alterado.",
                    "NoSunGlare", MB_OK | MB_ICONWARNING);
        return;
    }
    BYTE* p = (BYTE*)ADDR_DO_SUN_GLARE;
    DWORD old;
    if (VirtualProtect(p, 1, PAGE_EXECUTE_READWRITE, &old)) {
        *p = 0xC3;  // ret
        VirtualProtect(p, 1, old, &old);
        FlushInstructionCache(GetCurrentProcess(), p, 1);
    }
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(inst);
        Apply();
    }
    return TRUE;
}
