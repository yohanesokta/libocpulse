# Direktori `src/`

Folder ini berisi implementasi kode sumber utama yang akan digabungkan menjadi sebuah library lintas platform (`.so` atau `.dll`). 

Sesuai dengan instruksi, seluruh file kode C/C++ dan script CMake di dalam folder ini **tidak mengandung komentar inline**. Dokumentasi diletakkan di file Markdown ini.

## Daftar File

- **`CMakeLists.txt`**
  Script CMake untuk menyusun library berdasarkan sistem operasi. Mendeteksi OS UNIX (menggunakan libpulse) atau Windows (menggunakan WinAPI/WASAPI).

- **`audio_capture.h`**
  Antarmuka dasar (*Abstract Base Class*) `AudioCapture` yang mendefinisikan metode standar penangkapan audio. Menetapkan pola *callback* di mana data float audio yang ditangkap backend diteruskan ke visualizer.

- **`visualizer_core.h` / `visualizer_core.cpp`**
  Kelas sentral `VisualizerCore` yang menghubungkan modul penangkap audio dan modul renderer SDL. Bertanggung jawab menerima sampel audio secara asinkron (menggunakan pengamanan `std::mutex`), menahannya ke memori, lalu menyerahkannya saat `RendererSDL` meminta digambar. File ini juga menampung jembatan API gaya bahasa C `OCPulseVisualizer` agar bisa dipanggil dari luar.

- **`renderer_sdl.h` / `renderer_sdl.cpp`**
  Modul rendering yang memanfaatkan *hardware acceleration* SDL2. Komponen ini membuka jendela aplikasi baru, mengelola *event loop* antarmuka pengguna (seperti fungsi silang/close), dan memetakan rentang amplitudo sampel audio secara komputasional menjadi diagram bar vertikal yang diperbarui secara berkesinambungan.

- **`audio_pulseaudio.cpp`** *(Akan Ditulis)*
  Komponen khusus Linux untuk berinteraksi dengan server PulseAudio. 

- **`audio_wasapi.cpp`** *(Akan Ditulis)*
  Komponen khusus Windows yang mengakses subsistem WASAPI untuk merekam suara global Windows.
