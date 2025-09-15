# Apotek-CPP 💊

[![C++](https://img.shields.io/badge/C++-11-blue.svg)](https://en.cppreference.com/w/cpp/11)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)](https://github.com/ahmadrizal1st/apotek-cpp)

Sistem manajemen apotek berbasis desktop yang dibangun menggunakan C++. Aplikasi ini menyediakan fungsi CRUD (Create, Read, Update, Delete) lengkap untuk mengelola inventaris obat, stok, dan tanggal kadaluarsa.

## ✨ Fitur

- ✅ **Manajemen Inventaris** - Kelola data obat secara lengkap
- ✅ **CRUD Operations** - Create, Read, Update, Delete data obat
- ✅ **Pencarian Obat** - Cari obat berdasarkan nama
- ✅ **Tracking Stok** - Pantau jumlah stok obat
- ✅ **Notifikasi Kadaluarsa** - Monitor tanggal kadaluarsa obat
- ✅ **Penyimpanan Data** - Data tersimpan secara persisten dalam file
- ✅ **Antarmuka Konsol** - Mudah digunakan dan intuitif
- ✅ **Validasi Input** - Mencegah input yang tidak valid

## 🛠️ Teknologi

- **C++11** - Bahasa pemrograman
- **STL** - Standard Template Library
- **File I/O** - Penyimpanan data persisten
- **Cross-platform** - Berjalan di Windows, Linux, dan macOS

## 📋 Prerequisites

Pastikan Anda telah menginstall compiler C++ berikut:

### Windows

- [MinGW-w64](https://www.mingw-w64.org/)
- atau [Visual Studio](https://visualstudio.microsoft.com/) dengan C++ tools

### Linux (Debian/Ubuntu)

```bash
sudo apt update
sudo apt install g++ build-essential
```

### Linux (Fedora/RHEL)

```bash
sudo dnf install gcc-c++ make
```

### macOS

```bash
xcode-select --install
brew install gcc
```

## 🚀 Cara Install dan Jalankan

### 1. Clone Repository

```bash
git clone https://github.com/ahmadrizal1st/apotek-cpp.git
cd apotek-cpp
```

### 2. Kompilasi Program

#### Menggunakan Makefile (Linux/macOS)

```bash
make
```

#### Kompilasi Manual

```bash
# Linux/macOS
g++ -std=c++11 -o apotek_manager main.cpp

# Windows dengan MinGW
g++ -std=c++11 -o apotek_manager.exe main.cpp

# Windows dengan Visual Studio Developer Command Prompt
cl /EHsc main.cpp
```

### 3. Jalankan Program

#### Linux/macOS

```bash
./apotek_manager
```

#### Windows

```bash
apotek_manager.exe
```

#### Menggunakan Makefile

```bash
make run
```

## 📁 Struktur Project

```
apotek-cpp/
├── main.cpp          # Source code utama
├── data_obat.txt     # Database obat (tergenerate otomatis)
├── Makefile          # Untuk kompilasi otomatis
├── README.md         # Dokumentasi ini
└── LICENSE           # Lisensi MIT
```

## 🎮 Cara Penggunaan

### Menu Utama

```
=== SISTEM MANAJEMEN APOTEK ===

1. Tambah Obat
2. Lihat Semua Obat
3. Cari Obat
4. Update Obat
5. Hapus Obat
6. Keluar
```

### 1. Tambah Obat

- Input nama, kategori, harga, stok, dan tanggal kadaluarsa
- ID obat digenerate otomatis
- Data langsung tersimpan ke file

### 2. Lihat Semua Obat

- Menampilkan semua data dalam format tabel
- Menunjukkan total jumlah obat

### 3. Cari Obat

- Pencarian berdasarkan nama obat
- Menampilkan hasil pencarian

### 4. Update Obat

- Update data obat berdasarkan ID
- Bisa update sebagian atau seluruh data

### 5. Hapus Obat

- Hapus data obat berdasarkan ID
- Konfirmasi sebelum menghapus

## 📊 Format Data

Data disimpan dalam `data_obat.txt` dengan format:

```
ID Nama|Kategori|Harga Stok TanggalKadaluarsa
```

Contoh:

```
1 Paracetamol|Analgesik|15000.00 50 31-12-2024
2 Amoxicillin|Antibiotik|25000.00 30 30-06-2024
```

## 🐛 Troubleshooting

### Error Kompilasi

```bash
# Jika error std::to_string di Windows
# Tambahkan flag berikut:
g++ -std=c++11 -D_GLIBCXX_USE_C99 -o apotek_manager main.cpp
```

### File Tidak Terbaca

Pastikan file `data_obat.txt` ada di direktori yang sama dengan executable.

### Permission Denied (Linux/macOS)

```bash
chmod +x apotek_manager
```

## 🤝 Berkontribusi

Kontribusi selalu diterima! Ikuti langkah berikut:

1. Fork project ini
2. Buat branch fitur baru (`git checkout -b feature/AmazingFeature`)
3. Commit perubahan (`git commit -m 'Add some AmazingFeature'`)
4. Push ke branch (`git push origin feature/AmazingFeature`)
5. Buat Pull Request

## 📝 License

Distributed under MIT License. See `LICENSE` untuk lebih detail.

## 👨‍💻 Developer

**Ahmad Rizal**

- GitHub: [@ahmadrizal1st](https://github.com/ahmadrizal1st)
- Email: ahmaddrizalul@gmail.com

## 🙏 Acknowledgments

- Terima kasih kepada semua contributor
- Inspired by pharmacy management needs
- Built with C++ Standard Library

---

⭐ Beri bintang di repository ini jika Anda merasa project ini bermanfaat!
