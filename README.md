[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/OxmXQmdu)
# IF2110 - Algoritma dan Struktur Data 2024 
> Tugas Besar - IF2110 Algoritma dan Struktur Data 2024
# NOTE: README INI MASIH BERSIFAT SEMENTARA
# PurryMail

PurryMail adalah aplikasi klien email berbasis CLI (Command-Line Interface) yang dikembangkan khusus untuk OWCA (Organization Without a Cool Acronym). Aplikasi ini dibuat sebagai respons terhadap insiden keamanan serius yang terjadi pada sistem email sebelumnya, ZMail, di mana kerentanan kritis memungkinkan pihak luar mengakses pesan rahasia OWCA.

## 📋 Daftar Isi
- [Fitur Utama](#fitur-utama)
- [Struktur Program](#struktur-program)
- [Daftar ADT](#daftar-adt)
- [Perintah Program](#perintah-program)
- [Fitur Bonus](#fitur-bonus)
- [Cara Kompilasi](#cara-kompilasi)
- [Batasan Program](#batasan-program)

## 🌟 Fitur Utama
1. Manajemen Pengguna (Register, Login, Logout)
2. Manajemen Draft Email
3. Inbox Utama Email
4. Sistem Balas Email
5. Status Kepentingan
6. Notifikasi Email
7. Save & Load Data

## 🏗️ Struktur Program
Program diimplementasikan dalam bahasa C dengan struktur direktori sebagai berikut:
```
.
├── bin/                    
├── config/                
├── doc/                    
│   └── .gitkeep
├── src/
│   ├── modules/           
│   │   ├── Matrix/        
│   │   │   ├── matrix.c
│   │   │   └── matrix.h
│   │   ├── MesinKarakter/ 
│   │   │   ├── mesinkarakter.c
│   │   │   └── mesinkarakter.h
│   │   └── MesinKata/    
│   │       ├── mesinkata.c
│   │       └── mesinkata.h
│   ├── boolean.h          
│   └── main.c             
├── .gitignore
├── Makefile               
└── README.md              
```

## 📚 Daftar ADT
Program menggunakan beberapa ADT berikut:
1. ADT Datetime 
2. ADT Matriks
3. Mesin Karakter
4. Mesin Kata
5. ADT Priority Queue/Queue
6. ADT Tree

## 💻 Perintah Program

### 1. Manajemen Pengguna
- `REGISTER` - Mendaftarkan pengguna baru
- `LOGIN` - Masuk ke akun
- `LOGOUT` - Keluar dari akun

### 2. Manajemen Draft
- `BUAT_DRAFT` - Membuat draft email baru
- `BATAL` - Membatalkan draft
- `UBAH_DRAFT` - Mengubah draft
- `KIRIM_DRAFT` - Mengirim draft
- `LIHAT_DRAFT` - Melihat draft
- `UNDO` - Membatalkan perubahan terakhir
- `REDO` - Mengulangi perubahan yang dibatalkan

### 3. Inbox
- `DAFTAR_INBOX` - Melihat daftar email
- `BACA_PESAN <ID_EMAIL>` - Membaca email
- `LANJUT` - Melihat halaman berikutnya
- `SEBELUM` - Melihat halaman sebelumnya

### 4. Balas Email
- `BALAS_PESAN <EMAIL_ID>` - Membalas email

### 5. Status & Notifikasi
- `STATUS_KEPENTINGAN` - Melihat status interaksi antar pengguna

### 6. Save & Load
- `SAVE` - Menyimpan kondisi program
- `LOAD` - Memuat kondisi program

## 🎯 Fitur Bonus (Yang 'kalo sempet' dikerjakan)

### 1. Starred Email
- `STAR [EmailID]` - Menandai email sebagai penting
- `UNSTAR [EmailID]` - Menghapus tanda penting
- `DAFTAR_STARRED` - Melihat daftar email penting

### 2. Mailing List
- `BUAT_GROUP` - Membuat grup email
- `DAFTAR_GROUP` - Melihat daftar grup
- `BROADCAST [GroupID]` - Mengirim email ke grup

## 🛠️ Cara Kompilasi
Program wajib dapat dikompilasi menggunakan Makefile pada sistem UNIX. Untuk Windows, gunakan WSL.

## ⚠️ Batasan Program
Program hanya diperbolehkan menggunakan pustaka eksternal berikut:
- Math
- Stdio
- Stdlib
- Time
- Sys/stat
