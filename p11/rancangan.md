# Rancangan Top-Down: Pemesanan Tiket Bioskop

Rancangan enam bagian untuk program terminal pemesanan kursi bioskop.

## 1. Masalah dan pengguna

Petugas bioskop perlu melihat kursi yang tersedia, mencatat nama pemesan pada kursi tertentu, membatalkan pesanan, dan mengetahui pendapatan tiket yang masih terpesan. Program digunakan satu petugas melalui terminal. Kursi yang sudah dipesan tidak boleh dipesan lagi; kursi yang kosong tidak boleh dibatalkan; pendapatan dihitung dari jumlah pesanan aktif.

## 2. Data yang disimpan

Larik sejajar: indeks yang sama mewakili satu kursi.

| Data | Tipe | Isi | Perubahan |
|---|---|---|---|
| `nomorKursi[KAPASITAS]` | `string` | label kursi A1–E6 | tetap |
| `terisi[KAPASITAS]` | `bool` | status kursi dipesan atau kosong | saat pesan/batal |
| `namaPesanan[KAPASITAS]` | `string` | nama pemesan; kosong jika kursi kosong | saat pesan/batal |
| `n` | `int` | jumlah kursi (30) | tetap |
| `HARGA_TIKET` | `long long` | harga satu tiket Rp35.000 | tetap |

Konstanta `BARIS = 5`, `KOLOM = 6`, `KAPASITAS = BARIS * KOLOM`, dan `HARGA_TIKET = 35000`. Nomor pilihan kursi di menu adalah 1–30; label denah ditampilkan A1–E6.

## 3. Bagan hierarki

```
main
 |- bacaPilihan
 |- tampilkanDenah
 |   |- cetakStatusKursi
 |- pesanKursi
 |   |- tampilkanDenah
 |   |- bacaPilihan
 |   |- bacaNama
 |- batalkanPesanan
 |   |- tampilkanDenah
 |   |- bacaPilihan
 |- hitungPendapatan
 |- tampilkanPendapatan
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter | Hasil |
|---|---|---|---|
| `main` | Menampilkan menu dan memanggil fitur | larik data lokal | `int` |
| `bacaPilihan` | Membaca angka bulat dalam rentang sah | prompt, batas bawah/atas | `int` |
| `bacaNama` | Membaca nama pemesan yang tidak kosong | prompt | `string` |
| `cetakStatusKursi` | Mencetak label dan status satu kursi | label, status | `void` |
| `tampilkanDenah` | Menampilkan seluruh kursi dalam susunan baris/kolom | label, status, jumlah | `void` |
| `pesanKursi` | Mencatat pesanan pada kursi yang tersedia | larik kursi dan nama | `void` |
| `batalkanPesanan` | Mengosongkan pesanan pada kursi yang terisi | larik kursi dan nama | `void` |
| `hitungPendapatan` | Menghitung pendapatan dari kursi terisi | status, jumlah, harga | `long long` |
| `tampilkanPendapatan` | Menampilkan total pendapatan tiket | status, jumlah, harga | `void` |

## 5. Rencana tahap

1. Kerangka menu dan konstanta.
2. Input aman, denah kursi, dan status boolean.
3. Fitur pesan dan batalkan.
4. Perhitungan dan tampilan pendapatan serta pengujian akhir.

## 6. Uji yang direncanakan

1. Denah awal: semua 30 kursi bertanda `[ ]`, pendapatan Rp0.
2. Pesan kursi A1 untuk nama Budi: A1 berubah `[X] Budi`; pendapatan Rp35.000.
3. Pesan A1 lagi: ditolak karena sudah terisi.
4. Batalkan A1: kursi kembali kosong; pendapatan Rp0.
5. Batalkan kursi kosong: ditolak dan data tidak berubah.
6. Masukan di luar rentang atau bukan angka ditolak; program tetap berjalan.
