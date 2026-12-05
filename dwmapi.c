#include <windows.h>

// Warna toolbar - Format: 0xAARRGGBB
// Biru muda Aero Windows 7: Alpha C4, R B5, G D1, B EA
// Ganti angka ini saja kalau mau warna lain
#define WARNA_TOOLBAR 0xC4B5D1EA

__declspec(dllexport) HRESULT __stdcall DwmIsCompositionEnabled(BOOL *pfEnabled)
{
    if (pfEnabled) *pfEnabled = TRUE;
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DwmExtendFrameIntoClientArea(HWND hWnd, const void *pMarInset)
{
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DwmEnableBlurBehindWindow(HWND hWnd, const void *pBlurBehind)
{
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DwmGetColorizationColor(DWORD *pcrColorization, BOOL *pfOpaqueBlend)
{
    if (pcrColorization) *pcrColorization = WARNA_TOOLBAR;
    if (pfOpaqueBlend) *pfOpaqueBlend = FALSE;
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DwmSetWindowAttribute(HWND hWnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute)
{
    return S_OK;
}

BOOL APIENTRY DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
    return TRUE;
}
