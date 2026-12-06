#include <windows.h>
#include <uxtheme.h>

// Warna Status Bar - Format COLORREF 0x00BBGGRR
// Abu-abu muda Windows 7
#define WARNA_BG 0x00F0F0F0
#define WARNA_TEXT 0x00000000

// PERBAIKAN v1-fix2:
// 1. IsThemeActive = TRUE, supaya Explorer++ tetap lewat jalur tema
// 2. OpenThemeData = return handle palsu (void*)1, jangan NULL
// 3. DrawThemeText = benar-benar gambar teks pakai DrawTextW

__declspec(dllexport) BOOL __stdcall IsThemeActive(void) { return TRUE; }
__declspec(dllexport) BOOL __stdcall IsAppThemed(void) { return TRUE; }
__declspec(dllexport) BOOL __stdcall IsThemeDialogTextureEnabled(HWND hWnd) { return FALSE; }

__declspec(dllexport) void* __stdcall OpenThemeData(HWND hwnd, LPCWSTR pszClassList) { return (void*)1; }
__declspec(dllexport) void* __stdcall OpenThemeDataEx(HWND hwnd, LPCWSTR pszClassList, DWORD dwFlags) { return (void*)1; }
__declspec(dllexport) HRESULT __stdcall CloseThemeData(void *hTheme) { return S_OK; }

__declspec(dllexport) HRESULT __stdcall GetThemeColor(void *hTheme, int iPartId, int iStateId, int iPropId, COLORREF *pColor)
{
    // 3823 = TMT_TEXTCOLOR, 3822 = TMT_FILLCOLOR, dll - semua kita kembalikan warna terang
    if (pColor) {
        if (iPropId == 3823) *pColor = WARNA_TEXT;
        else *pColor = WARNA_BG;
    }
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DrawThemeBackground(void *hTheme, HDC hdc, int iPartId, int iStateId, const RECT *pRect, const RECT *pClipRect)
{
    if (hdc && pRect) {
        HBRUSH hBrush = CreateSolidBrush(WARNA_BG);
        FillRect(hdc, pRect, hBrush);
        DeleteObject(hBrush);
    }
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DrawThemeBackgroundEx(void *hTheme, HDC hdc, int iPartId, int iStateId, const RECT *pRect, const void *pOptions)
{
    return DrawThemeBackground(hTheme, hdc, iPartId, iStateId, pRect, NULL);
}

__declspec(dllexport) HRESULT __stdcall DrawThemeText(void *hTheme, HDC hdc, int iPartId, int iStateId, LPCWSTR pszText, int iCharCount, DWORD dwTextFlags, DWORD dwTextFlags2, const RECT *pRect)
{
    if (hdc && pszText && pRect) {
        SetTextColor(hdc, WARNA_TEXT);
        SetBkMode(hdc, TRANSPARENT);
        RECT rc = *pRect;
        DrawTextW(hdc, pszText, iCharCount, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    }
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall DrawThemeTextEx(void *hTheme, HDC hdc, int iPartId, int iStateId, LPCWSTR pszText, int iCharCount, DWORD dwTextFlags, RECT *pRect, const void *pOptions)
{
    return DrawThemeText(hTheme, hdc, iPartId, iStateId, pszText, iCharCount, dwTextFlags, 0, pRect);
}

__declspec(dllexport) HRESULT __stdcall GetThemeBackgroundContentRect(void *hTheme, HDC hdc, int iPartId, int iStateId, const RECT *pBoundingRect, RECT *pContentRect)
{
    if (pContentRect && pBoundingRect) *pContentRect = *pBoundingRect;
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall GetThemeBackgroundExtent(void *hTheme, HDC hdc, int iPartId, int iStateId, const RECT *pContentRect, RECT *pExtentRect)
{
    if (pExtentRect && pContentRect) *pExtentRect = *pContentRect;
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall GetThemePartSize(void *hTheme, HDC hdc, int iPartId, int iStateId, RECT *prc, int ts, SIZE *psz)
{
    if (psz) { psz->cx = 0; psz->cy = 0; }
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall SetWindowTheme(HWND hwnd, LPCWSTR pszSubAppName, LPCWSTR pszSubIdList) { return S_OK; }
__declspec(dllexport) HRESULT __stdcall SetWindowThemeAttribute(HWND hwnd, int eAttribute, PVOID pvAttribute, DWORD cbAttribute) { return S_OK; }

__declspec(dllexport) HRESULT __stdcall GetThemeSysColor(void *hTheme, int iColorId, COLORREF *pColor)
{
    if (pColor) *pColor = WARNA_BG;
    return S_OK;
}

__declspec(dllexport) HBRUSH __stdcall GetThemeSysColorBrush(void *hTheme, int iColorId)
{
    return CreateSolidBrush(WARNA_BG);
}

__declspec(dllexport) HRESULT __stdcall GetCurrentThemeName(LPWSTR pszThemeFileName, int cchMaxNameChars, LPWSTR pszColorBuff, int cchMaxColorChars, LPWSTR pszSizeBuff, int cchMaxSizeChars)
{
    return E_FAIL;
}

__declspec(dllexport) DWORD __stdcall GetThemeAppProperties(void) { return 0; }
__declspec(dllexport) void __stdcall SetThemeAppProperties(DWORD dwFlags) { }
__declspec(dllexport) HRESULT __stdcall EnableThemeDialogTexture(HWND hWnd, DWORD dwFlags) { return S_OK; }

__declspec(dllexport) HRESULT __stdcall GetThemeTextExtent(void *hTheme, HDC hdc, int iPartId, int iStateId, LPCWSTR pszText, int iCharCount, DWORD dwTextFlags, const RECT *pBoundingRect, RECT *pExtentRect)
{
    if (pExtentRect && pBoundingRect) *pExtentRect = *pBoundingRect;
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall GetThemeBool(void *hTheme, int iPartId, int iStateId, int iPropId, BOOL *pfVal)
{
    if (pfVal) *pfVal = FALSE;
    return S_OK;
}

__declspec(dllexport) HRESULT __stdcall GetThemeInt(void *hTheme, int iPartId, int iStateId, int iPropId, int *piVal)
{
    if (piVal) *piVal = 0;
    return S_OK;
}

BOOL APIENTRY DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) { return TRUE; }
