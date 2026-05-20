# OpenGL 3D Model Viewer – Phong Shading & Interactive Transformations

Proyek ini adalah implementasi sederhana **OpenGL** untuk menampilkan model 3D (format `.obj`) dengan **pencahayaan Phong**, **berbagai material**, dan **efek kreatif pada shader**.  
Dibuat untuk memenuhi tugas **Teknik Visualisasi Grafik**.

---

## Fitur Utama

1. **Memuat model 3D** dari file `.obj` (contoh: `shark.obj`)  
2. **Vertex shader & Fragment shader** dengan model Phong
3. **Material berbeda** – 6 pilihan material yang bisa diganti dengan tombol  
4. **Menggunakan VBO & VAO** – data model dikirim ke GPU agar cepat  
5. **Berbagai macam matriks** (Model, View, Projection) – bisa diganti interaktif saat program berjalan

---

## Kontrol Keyboard

| Tombol | Fungsi |
|--------|--------|
| `1` … `6` | Ganti material (Silver, Gold, Jade, Karet Hitam, Plastik Mengkilap, Baja Biru) |
| `C`       | Ganti kamera (Depan-atas, Samping-rendah, Atas-bawah, Dekat, Orbit) |
| `P`       | Ganti proyeksi (Perspektif 45°, Perspektif 90°, Ortho statis, Ortho dinamis, Mata ikan) |
| `M`       | Ganti animasi model (Jalan lingkaran, Rotasi, Detak jantung, Diam, Zigzag, Spiral naik, Memantul, Angka 8) |
| `R`       | Reset semua ke pengaturan awal |
| `S`       | Ubah kecepatan animasi (1x / 2x) |
| `ESC`     | Keluar program |

---

## Cara Menjalankan Program

### Yang perlu disiapkan (untuk macOS)
Buka Terminal lalu instal pustaka yang dibutuhkan:

```bash
brew install glfw glew glm

# Masuk ke folder proyek (misal OpenGL_main)
cd OpenGL_main
mkdir -p build
cd build
cmake ..
make
./app
```

