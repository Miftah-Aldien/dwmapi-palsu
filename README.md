# uxtheme palsu untuk Status Bar Explorer++ di Wine 8

Masalah:
Strip di atas tulisan "5 items" (Status Bar) di Explorer++ jadi hitam di Wine,
karena Wine bilang tema aktif tapi gagal menggambar temanya.

Solusi:
DLL ini bilang IsThemeActive = FALSE, supaya Explorer++ pakai gambar klasik
yang bisa diterjemahkan Wine, bukan gambar Aero yang gagal jadi hitam.

Cara pakai:
1. Upload repo ini ke GitHub, tab Actions -> download Artifact uxtheme-dll
2. Taruh uxtheme.dll sebelahan dengan explorer++.exe
   (jangan hapus dwmapi.dll yang sudah ada, biarkan dua-duanya)
3. winecfg > Libraries, tambah uxtheme, set = native, builtin
4. Jalankan lagi Explorer++ dengan WINEDEBUG=+loaddll untuk cek:
   harus ada "Loaded ... uxtheme.dll : native"

Ganti warna:
Edit WARNA_STATUSBAR di uxtheme.c, format 0x00BBGGRR, push lagi.
