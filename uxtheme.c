#include <windows.h>

// Warna Status Bar / Toolbar yang mau dipakai
// Format COLORREF: 0x00BBGGRR
// Ini abu-abu muda Windows 7: R F0, G F0, B F0 -> 0x00F0F0F0
// Kalau mau biru muda Aero: R EA, G D1, B B5 -> 0x00B5D1EA
#define WARNA_STATUSBAR 0x00F0F0F0

// KUNCI UTAMA:
// Bilang tema TIDAK aktif, supaya Explorer++ pakai gambar klasik
// yang bisa diterjemahkan Wine, bukan gambar Aero yang gagal jadi hitam
__declspec(dllexport) BOOL __stdcall IsThemeActive(void)
{
    return FALSE;
}

__declspec(dllexport) BOOL __stdcall IsAppThemed(void)
{
    return FALSE;
}

__declspec(dllexport) HRESULT __stdcall GetThemeColor(void *hTheme, int iPartId, int iStateId, int iPropId, COLORREF *pColor)
{
    if (pColor) *pColor = WARNA_STATUSBAR;
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DrawThemeBackground(void *hTheme, HDC hdc, int iPartId, int iStateId, const RECT *pRect, const RECT *pClipRect)
{
    if (hdc && pRect) {
        HBRUSH hBrush = CreateSolidBrush(WARNA_STATUSBAR);
        FillRect(hdc, pRect, hBrush);
        DeleteObject(hBrush);
    }
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DrawThemeText(void *hTheme, HDC hdc, int iPartId, int iStateId, LPCWSTR pszText, int iCharCount, DWORD dwTextFlags, DWORD dwTextFlags2, const RECT *pRect)
{
    return S_OK;
}

__declspec(dllexport) void* __stdcall OpenThemeData(HWND hwnd, LPCWSTR pszClassList)
{
    return NULL;
}

__declspec(dllexport) HRESULT __stdcall CloseThemeData(void *hTheme)
{
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall GetThemeBackgroundContentRect(void *hTheme, HDC hdc, int iPartId, int iStateId, const RECT *pBoundingRect, RECT *pContentRect)
{
    if (pContentRect && pBoundingRect) *pContentRect = *pBoundingRect;
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall GetThemePartSize(void *hTheme, HDC hdc, int iPartId, int iStateId, RECT *prc, int ts, SIZE *psz)
{
    if (psz) { psz->cx = 0; psz->cy = 0; }
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall SetWindowTheme(HWND hwnd, LPCWSTR pszSubAppName, LPCWSTR pszSubIdList)
{
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall GetThemeSysColor(void *hTheme, int iColorId, COLORREF *pColor)
{
    if (pColor) *pColor = WARNA_STATUSBAR;
    return S_OK;
}

__declspec(dllexport) COLORREF __stdcall GetThemeSysColorBrush(void *hTheme, int iColorId)
{
    return WARNA_STATUSBAR;
}

__declspec(dllexport) HRESULT __stdcall GetCurrentThemeName(LPWSTR pszThemeFileName, int cchMaxNameChars, LPWSTR pszColorBuff, int cchMaxColorChars, LPWSTR pszSizeBuff, int cchMaxSizeChars)
{
    return E_FAIL;
}

__declspec(dllexport) HRESULT __stdcall GetThemeAppProperties(void)
{
    return 0;
}

BOOL APIENTRY DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
    return TRUE;
}
