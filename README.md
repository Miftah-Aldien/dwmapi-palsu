# dwmapi palsu untuk Explorer++ di Wine 8

DLL ini menjawab panggilan DWM supaya Explorer++ tidak jatuh ke warna hitam
saat jalan di Wine, karena Wine gagal menerjemahkan DWM asli Windows 7.

Cara pakai:
1. Upload repo ini ke GitHub
2. Buka tab Actions, tunggu sampai hijau
3. Download Artifact: dwmapi-dll -> dapat dwmapi.dll
4. Taruh dwmapi.dll sebelahan dengan explorer++.exe
5. Di winecfg > Libraries, set dwmapi = native, builtin
6. Jalankan lagi Explorer++

Ganti warna:
Edit WARNA_TOOLBAR di dwmapi.c, format 0xAARRGGBB, push lagi.
