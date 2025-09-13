#include "pch.h"
#include <stdint.h>

template <typename _Is>
static __forceinline void Patch(uintptr_t ptr, _Is byte)
{
    DWORD og;
    VirtualProtect(LPVOID(ptr), sizeof(_Is), PAGE_EXECUTE_READWRITE, &og);
    *(_Is*)ptr = byte;
    VirtualProtect(LPVOID(ptr), sizeof(_Is), og, &og);
}

auto ImageBase = *(uint64_t*)(__readgsqword(0x60) + 0x10);

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        Patch<uint8_t>(ImageBase + 0x08055CB1, 0x75);
        Patch<uint32_t>(ImageBase + 0xA6E89D0, 0xccc3c031);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}