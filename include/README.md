# ocpulse-visualizer Public API

Folder ini berisi header publik untuk library ocpulse-visualizer.

## `ocpulse_visualizer.h`

Header ini menyediakan API bahasa C untuk berinteraksi dengan library visualizer, agar mudah digunakan dari bahasa pemrograman lain atau komponen sistem lain.

### Struktur Data
- `OCPulseVisualizer`: *Opaque pointer* yang mewakili *instance* dari sistem visualizer secara keseluruhan.

### Fungsi
- `ocpulse_create`: Membuat dan menginisialisasi visualizer. Menerima judul window (string), lebar window (integer), dan tinggi window (integer).
- `ocpulse_run`: Memulai penangkapan audio secara *real-time* dan melakukan rendering visual ke layar. Fungsi ini bersifat *blocking*, artinya akan menjalankan *event loop* milik SDL sampai window ditutup. Mengembalikan `0` bila sukses.
- `ocpulse_destroy`: Menutup window dan membersihkan seluruh resource (memori, audio backend, grafis) yang digunakan oleh instance visualizer tersebut.
