# Submodule libultraship (Remake)

Branch `build/lus-remake` mengarahkan submodule `libultraship` ke fork
ReDemake:

- URL: `https://github.com/BluetufieBugado/libultraship-ReDemake.git`
- Branch: `redemake`
- Commit target gitlink: `9146a6501a7c8e43c29716ad4b33fa064009495d`
  (basis LUS ports.3 `da6daf1a` + 25 commit, API aditif, fitur default off)
- Submodule `torch` tidak berubah: HarbourMasters/Torch `main`,
  gitlink `2ab12fe9660aec04e02ee89fe81baed304a1a1d6`.

## Risiko fork personal

Fork ini milik akun personal pihak ketiga, bukan organisasi Harbour
Masters atau linkzenic. Risikonya: repo bisa dihapus, di-rename, atau
branch `redemake` bisa di-force-push sewaktu-waktu, dan tidak ada jaminan
pemeliharaan jangka panjang. Mitigasi yang direncanakan: mirror/fork
libultraship-ReDemake ke akun RaynnCH dan arahkan `.gitmodules` ke sana
sebelum rilis publik, supaya ketersediaan submodule tidak bergantung pada
akun orang lain. Selama gitlink menunjuk commit yang sudah terverifikasi,
isi submodule tidak berubah diam-diam; yang rawan hanya ketersediaan
clone baru bila repo sumber hilang.

## Status gitlink

Perubahan `.gitmodules` saja tidak memindahkan gitlink. Gitlink masih
`da6daf1a` (commit basis ports.3, yang juga ada di fork sebagai leluhur
`redemake`) sampai commit gitlink `9146a650` dipasang lewat git biasa:

```bash
git clone https://github.com/RaynnCH/SoH-Redemake-Android.git
cd SoH-Redemake-Android
git checkout build/lus-remake
git submodule update --init libultraship
git -C libultraship fetch origin redemake
git -C libultraship checkout 9146a6501a7c8e43c29716ad4b33fa064009495d
git add libultraship
git commit -m "libultraship: pin gitlink ke redemake 9146a650"
git push
```

Setelah itu patch Android di `CMake/patches/` tetap diterapkan workflow
build seperti sebelumnya.
