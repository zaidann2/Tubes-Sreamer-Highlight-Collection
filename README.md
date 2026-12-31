# Streamer Highlight Collection (SHC)

Aplikasi konsol berbasis **C++** untuk mengelola data kreator konten (*streamer*) beserta koleksi potongan video terbaik (*highlight clips*) menggunakan struktur data **Multi Linked List (MLL) Dinamis** dengan relasi **1-to-N (*List to List*)**.

Dibuat untuk memenuhi **Tugas Besar Mata Kuliah Struktur Data** — Program Studi Sarjana Teknologi Informasi, Fakultas Informatika, Universitas Telkom.

## Struktur Berkas

```text
.
├── SHC.h      # Deklarasi struct (Klip, Streamer, ListStreamer) dan prototipe fungsi/prosedur ADT
├── SHC.cpp    # Implementasi operasi MLL, pemformatan angka, dan data awal (dummy data)
└── main.cpp   # Antarmuka menu interaktif dan alur utama program
```

## Struktur Data

Program mengimplementasikan **Multi Linked List (MLL) Dinamis** dengan alokasi memori dinamis (`new` dan `delete`) tanpa kapasitas tetap:

- **Parent (`Streamer`)**: `idStreamer`, `username`, `platform`, `jumlahPengikut` (`long long`), pointer `nextStreamer`, dan pointer `firstKlip`.
- **Child (`Klip`)**: `idKlip`, `judul`, `durasi` (detik), `jumlahViews` (`long long`), `jumlahLikes` (`long long`), dan pointer `nextKlip`.
- **Pembungkus List (`ListStreamer`)**: menyimpan pointer `first` yang menunjuk ke elemen streamer pertama.

```text
L.first
  │
  ▼
[ S01 | Windah Basudara ] ────► [ S02 | MiawAug ] ────────────► [ S03 | Jess No Limit ] ──► nullptr
          │                               │                                 │
      firstKlip                       firstKlip                         firstKlip
          ▼                               ▼                                 ▼
[ K01 | Tamat Garapan... ]      [ K03 | Nostalgia Game... ]       [ K05 | Epic Comeback... ]
          │                               │                                 │
      nextKlip                        nextKlip                          nextKlip
          ▼                               ▼                                 ▼
[ K02 | Teriakan Legend... ]    [ K04 | Ngebut Tamatin... ]              nullptr
          │                               │
       nullptr                         nullptr
```

## Fitur Program

| Menu | Fitur | Keterangan |
| :---: | :--- | :--- |
| `1` | Tambah Streamer | Menambah streamer baru di akhir *parent list* dengan validasi duplikasi `idStreamer`. |
| `2` | Cari Streamer | Mencari dan menampilkan detail streamer berdasarkan `idStreamer`. |
| `3` | Hapus Streamer | Menghapus streamer berdasarkan `idStreamer` beserta seluruh klip miliknya (*cascading delete*). |
| `4` | Tambah Klip | Menambah video klip baru ke streamer tertentu dengan validasi duplikasi `idKlip`. |
| `5` | Cari Klip | Mencari dan menampilkan detail klip berdasarkan `idKlip` pada streamer tertentu. |
| `6` | Hapus Klip | Menghapus satu klip tertentu berdasarkan `idKlip` tanpa menghapus streamer atau klip lainnya. |
| `7` | Tampilkan Daftar Streamer | Menampilkan seluruh data *parent* (streamer). |
| `8` | Tampilkan Klip milik Streamer | Menampilkan seluruh klip milik satu streamer tertentu. |
| `9` | Tampilkan Semua Data | Menampilkan seluruh relasi streamer beserta daftar klip di bawahnya (`printAll`). |
| `0` | Keluar | Mengakhiri program. |

## Catatan Teknis

- **Identifikasi Unik Berbasis ID**: `idStreamer` bersifat unik secara global dan `idKlip` unik dalam satu streamer, sehingga data dengan `username` atau `judul` kembar tetap aman saat dicari maupun dihapus.
- **Pencegahan *Memory Leak***: Prosedur `deleteStreamer` menghapus seluruh node `Klip` pada *child list* terlebih dahulu sebelum menghapus node `Streamer`.
- **Penyimpanan Numerik & Pemformatan**: `jumlahPengikut`, `jumlahViews`, dan `jumlahLikes` disimpan sebagai `long long` agar aman untuk angka besar dan siap dikembangkan ke perhitungan/pengurutan, lalu diformat ke `Ribu`, `Juta`, atau `Miliar` lewat fungsi `formatAngka()` saat ditampilkan.
- **Data Awal Otomatis (`seedDummyData`)**: Program langsung memuat 3 streamer (`S01`–`S03`) dan 5 klip (`K01`–`K05`) saat dijalankan agar siap diuji.

## Cara Menjalankan

### Menggunakan Code::Blocks
1. Buat project baru melalui **File > New > Project... > Console Application (C++)**.
2. Masukkan file `SHC.h`, `SHC.cpp`, dan `main.cpp` ke dalam project tersebut (pastikan target **Debug** dan **Release** tercentang).
3. Tekan **F9** (*Build and Run*).

### Menggunakan Terminal (`g++`)
```bash
g++ main.cpp SHC.cpp -o shc
./shc
```
*(Di Windows, jalankan dengan `shc.exe`)*

## Anggota Kelompok

| Nama | NIM | Kelas |
| :--- | :--- | :--- |
| Muhammad Zaidan Azmi | `103032500183` | `IT-49-01` |
| Bintang Nur Fauzaz Dwitama | `103032500108` | `IT-49-01` |


