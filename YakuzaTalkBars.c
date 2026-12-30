/* Yakuza Kiwami (2025 PC, yakuzakiwami_r.exe): removes the cinema bars of story conversations.
 *
 * The function at 0x140482930 (game 2.13) draws two 1280x52 black strips, in the 1280x720 UI
 * space, at the top and bottom while a story conversation runs (87 px each on 1200 lines). It has
 * one caller and draws nothing else, so it is patched to return at once. Loaded as an ASI plugin
 * (the Ultimate ASI Loader that DragonTweak ships, dinput8.dll). */
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

static const char BARS_CODE[] =
    "48 89 5c 24 10 48 89 74 24 18 57 48 81 ec a0 00 00 00 0f 29 b4 24 90 00 00 00 "
    "0f 57 c0 f3 0f 10 35 ?? ?? ?? ?? 0f 2f c6 0f 83";

static void note(const char *fmt, ...)
{
    char path[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, path, sizeof path);
    while (n && path[n - 1] != '\\') n--;
    snprintf(path + n, sizeof path - n, "YakuzaTalkBars.log");
    FILE *f = fopen(path, "w");
    if (!f) return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fclose(f);
}

static int parse(int *out, int max)
{
    int n = 0;
    for (const char *p = BARS_CODE; *p && n < max;) {
        if (*p == ' ') { p++; continue; }
        out[n++] = *p == '?' ? -1 : (int)strtol(p, NULL, 16);
        p += 2;
    }
    return n;
}

static DWORD WINAPI patch(LPVOID unused)
{
    uint8_t *base = (uint8_t *)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt);
    int want[64], len = parse(want, 64), found = 0;
    uint8_t *at = NULL;
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++, s++) {
        if (!(s->Characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
        uint8_t *p = base + s->VirtualAddress, *end = p + s->Misc.VirtualSize - len;
        for (; p < end; p++) {
            int k = 0;
            while (k < len && (want[k] < 0 || p[k] == want[k])) k++;
            if (k == len) { at = p; found++; }
        }
    }
    if (found != 1) {
        note("not patched: %d matches (a game update changed the code)\n", found);
        return 1;
    }
    DWORD old;
    if (!VirtualProtect(at, 1, PAGE_EXECUTE_READWRITE, &old)) {
        note("not patched: VirtualProtect failed (%lu)\n", GetLastError());
        return 1;
    }
    *at = 0xC3; /* ret */
    VirtualProtect(at, 1, old, &old);
    FlushInstructionCache(GetCurrentProcess(), at, 1);
    note("patched: story conversation bars off (exe+0x%llx)\n", (unsigned long long)(at - base));
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        HANDLE t = CreateThread(NULL, 0, patch, NULL, 0, NULL);
        if (t) CloseHandle(t);
    }
    return TRUE;
}
