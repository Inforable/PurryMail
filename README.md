# PurryMail

PurryMail adalah aplikasi klien email berbasis CLI (Command-Line Interface) yang dikembangkan khusus untuk OWCA (Organization Without a Cool Acronym). Aplikasi ini dibuat sebagai respons terhadap insiden keamanan serius yang terjadi pada sistem email sebelumnya, ZMail, di mana kerentanan kritis memungkinkan pihak luar mengakses pesan rahasia OWCA.

## 🌟 Fitur Utama

1. **Manajemen Pengguna**
   - Sistem registrasi dan autentikasi
   - Fungsi login/logout yang aman
   - Mendukung hingga 20 pengguna

2. **Manajemen Email**
   - Pembuatan dan penyuntingan draft
   - Kotak masuk utama dengan paginasi
   - Sistem balasan email dengan threading
   - Pelacakan status kepentingan antar pengguna
   - Notifikasi real-time untuk pesan yang belum dibaca

3. **Penyimpanan Data**
   - Sistem simpan dan muat keadaan
   - Pengelolaan berkas konfigurasi

## 🛠️ Persyaratan Teknis

- Kompilator GCC (standar C17)
- Sistem berbasis UNIX atau WSL untuk pengguna Windows
- Sistem build Make

## 📋 Instalasi

1. Clone repositori:
```bash
git clone <url-repositori>
```

2. Masuk ke direktori proyek:
```bash
cd purrymail
```

3. Kompilasi proyek:
```bash
make build
```

4. Jalankan aplikasi:
```bash
make run
```

## 💻 Penggunaan

### Perintah Dasar
- `REGISTER` - Membuat akun pengguna baru
- `LOGIN` - Mengakses akun Anda
- `LOGOUT` - Keluar dari sesi saat ini
- `QUIT` - Keluar aplikasi

### Manajemen Email
- `BUAT_DRAFT` - Membuat draft email baru
- `KIRIM_DRAFT` - Mengirim draft
- `INBOX` - Mengakses kotak masuk
- `BACA_PESAN <EMAIL_ID>` - Membaca email tertentu
- `BALAS_PESAN <EMAIL_ID>` - Membalas email

### Perintah Sistem
- `SAVE` - Menyimpan keadaan saat ini
- `LOAD` - Memuat keadaan tersimpan

## 🏗️ Struktur Proyek
```
.
├── bin/                    # Berkas binary hasil kompilasi
├── config/                # Berkas konfigurasi
├── doc/                    # Dokumentasi
├── src/
│   ├── modules/           # Modul inti
│   │   ├── ADT/          # Tipe Data Abstrak
│   │   └── ...
│   ├── features/         # Fitur utama
│   └── main.c            # Titik masuk program
├── Makefile              # Konfigurasi build
└── README.md
```

## 📚 ADT yang Digunakan

1. **ADT Datetime (ADT Sederhana)**
   - Menangani operasi timestamp dan waktu
   - Implementasi:
     - Tipe bentukan berisi tahun, bulan, tanggal, jam, menit, detik
     - Operasi dasar: pembuatan, pengaturan, dan pembacaan komponen waktu
     - Fitur konversi format dan perbandingan waktu
   - Digunakan dalam:
     - Pencatatan waktu pengiriman email
     - Pengurutan email berdasarkan waktu
     - Manajemen notifikasi berbasis waktu

2. **ADT List dengan Struktur Data Array Statik**
   - Implementasi menggunakan array dengan ukuran tetap
   - Komponen:
     - Array penampung elemen dengan kapasitas maksimal tetap
     - Jumlah elemen efektif yang tersimpan
   - Digunakan untuk:
     - Manajemen daftar pengguna (maksimal 20 pengguna)
     - Penyimpanan data yang memiliki batas maksimal tetap

3. **ADT List dengan Struktur Data Array Dinamik**
   - Implementasi menggunakan array dengan alokasi dinamis
   - Fitur:
     - Kapasitas dapat bertambah sesuai kebutuhan
     - Alokasi dan dealokasi memori secara dinamis
   - Digunakan dalam:
     - Pengelolaan daftar email
     - Penyimpanan data yang ukurannya tidak dapat diprediksi

4. **ADT Matriks**
   - Implementasi matriks 2 dimensi untuk status kepentingan
   - Karakteristik:
     - Ukuran maksimal ROW_CAP × COL_CAP
     - Indeks efektif disesuaikan dengan jumlah pengguna
   - Digunakan untuk:
     - Pelacakan frekuensi interaksi antar pengguna
     - Penentuan tingkat kepentingan pesan

5. **Mesin Karakter dan Mesin Kata**
   - Mesin Karakter:
     - Membaca input per karakter
     - Menangani input/output dari terminal dan file
   - Mesin Kata:
     - Membaca input per kata dengan delimiter
     - Memproses perintah dan input pengguna
   - Digunakan dalam:
     - Pembacaan perintah
     - Pemrosesan input/output
     - Manajemen berkas konfigurasi

6. **ADT Stack**
   - Implementasi struktur data LIFO (Last In First Out)
   - Operasi utama:
     - Push: menambah elemen di top
     - Pop: mengambil elemen dari top
     - Peek: melihat elemen top tanpa menghapus
   - Digunakan dalam:
     - Fitur undo/redo pada draft email
     - Penyimpanan riwayat perubahan draft

7. **ADT Priority Queue (ADT Queue)**
   - Implementasi antrian dengan prioritas
   - Karakteristik:
     - Elemen dengan prioritas lebih tinggi diproses lebih dulu
     - Menggunakan array siklik untuk efisiensi memori
   - Digunakan untuk:
     - Sistem notifikasi dengan prioritas
     - Manajemen pesan berdasarkan tingkat kepentingan

8. **ADT Tree**
   - Implementasi struktur data hierarkis
   - Komponen:
     - Node berisi informasi email
     - Pointer ke child (balasan) dan sibling (balasan setingkat)
   - Digunakan dalam:
     - Manajemen thread email (email beserta balasan-balasannya)
     - Pelacakan hubungan antar email
     - Visualisasi rantai balasan email

## 👥 Tim Pengembang
#### Amira Izani (13523143)
Menulis Laporan Bab 1 dan 3
#### Andri Nurdianto (13523145)
Main, Draft, Email, Laporan Bab 1, 2, 3, 4, 6, 7, 8, 9, Notulen
#### Frederiko Eldad Mugiyono (13523147)
Inisialisasi, Main, ADT, Save, Load, Config
#### M. Abizzar Gamadrian (13523155)
Main, ADT, Reply, Draft, Inbox, Notifikasi, Laporan Bab 9, README
#### Hasri Fayadh Muqaffa (13523156)
Laporan Bab 1 dan 4, Reply, Main, ADT, Notifikasi, Status Kepentingan

## 📄 Lisensi
Proyek ini merupakan bagian dari mata kuliah IF2110 Algoritma dan Struktur Data di ITB.

## STATUS PENGERJAAN: SELESAI
