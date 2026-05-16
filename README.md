# ocpulse-visualizer

Sebuah pustaka C++ (Shared Library) dan contoh aplikasi executable untuk menangkap output audio sistem dan merendernya ke dalam bentuk visualisasi dinamis berbasis **SDL2**.

Mendukung lintas platform:
- **Linux**: Menggunakan backend PulseAudio (`libpulse-simple`).
- **Windows**: Menggunakan backend WASAPI Loopback Capture (WinAPI).

## Kebutuhan Sistem & Instalasi (Development)

### Linux (Kubuntu/Ubuntu/Debian)
Untuk melakukan kompilasi di Linux, Anda memerlukan C++ compiler, CMake, dan paket *development* dari SDL2 serta PulseAudio.
Jalankan perintah berikut pada terminal:
```bash
sudo apt update
sudo apt install build-essential cmake libsdl2-dev libpulse-dev pkg-config
```

### Windows
Jika Anda melakukan kompilasi secara natif di OS Windows:
1. Install **Visual Studio** (pilih *workload* "Desktop development with C++").
2. Install **CMake** dari `cmake.org`.
3. Install dependensi SDL2. Cara termudah adalah melalui **vcpkg**:
   ```cmd
   git clone https://github.com/microsoft/vcpkg.git
   cd vcpkg
   bootstrap-vcpkg.bat
   vcpkg install sdl2:x64-windows
   ```
   Lalu panggil CMake dengan opsi toolchain vcpkg (`-DCMAKE_TOOLCHAIN_FILE=...`).

## Cara Build (Kompilasi)

1. Masuk ke direktori utama proyek, lalu buat folder `build`:
   ```bash
   mkdir build && cd build
   ```
2. Konfigurasi menggunakan CMake:
   ```bash
   cmake ..
   ```
3. Lakukan proses kompilasi:
   ```bash
   make
   ```
4. Jalankan program contoh (pastikan ada musik yang sedang diputar di sistem Anda agar visualizer bereaksi):
   ```bash
   ./bin/ocpulse-example
   ```

## Integrasi dengan Proyek Lain

Library ini di-compile menjadi *shared library* (`libocpulse-visualizer.so` di Linux atau `.dll` di Windows).
Untuk menggunakannya di proyek Anda (misal membuat widget desktop atau panel KDE):
1. Masukkan direktori `include/` ke *include path* kompilator Anda.
2. Tambahkan header: `#include "ocpulse_visualizer.h"`.
3. Tautkan (*link*) program Anda dengan library tersebut (`-locpulse-visualizer`).
