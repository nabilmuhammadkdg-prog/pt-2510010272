// Pemesanan Tiket Bioskop - P11 Perancangan Top-Down.
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

constexpr int BARIS = 5;
constexpr int KOLOM = 6;
constexpr int KAPASITAS = BARIS * KOLOM;
constexpr long long HARGA_TIKET = 35000;

int bacaPilihan(const std::string &prompt, int minimum, int maksimum);
std::string bacaNama(const std::string &prompt);
void cetakStatusKursi(const std::string &nomorKursi, bool terisi);
void tampilkanDenah(const std::string nomorKursi[], const bool terisi[], int n);
void pesanKursi(const std::string nomorKursi[], bool terisi[], std::string namaPesanan[], int n);
void batalkanPesanan(const std::string nomorKursi[], bool terisi[], std::string namaPesanan[], int n);
long long hitungPendapatan(const bool terisi[], int n, long long harga);
void tampilkanPendapatan(const bool terisi[], int n, long long harga);

int main() {
    std::string nomorKursi[KAPASITAS];
    bool terisi[KAPASITAS] = {};
    std::string namaPesanan[KAPASITAS] = {};
    for (int i = 0; i < KAPASITAS; ++i) {
        char baris = static_cast<char>('A' + i / KOLOM);
        nomorKursi[i] = std::string(1, baris) + std::to_string(i % KOLOM + 1);
    }

    while (true) {
        std::cout << "\n===== BIOSKOP - PEMESANAN TIKET =====\n"
                  << "1) Denah kursi\n"
                  << "2) Pesan tiket\n"
                  << "3) Batalkan pesanan\n"
                  << "4) Pendapatan\n"
                  << "0) Keluar\n";
        int pilih = bacaPilihan("Pilih menu", 0, 4);
        if (pilih == 0) {
            std::cout << "Terima kasih.\n";
            break;
        } else if (pilih == 1) {
            tampilkanDenah(nomorKursi, terisi, KAPASITAS);
        } else if (pilih == 2) {
            pesanKursi(nomorKursi, terisi, namaPesanan, KAPASITAS);
        } else if (pilih == 3) {
            batalkanPesanan(nomorKursi, terisi, namaPesanan, KAPASITAS);
        } else {
            tampilkanPendapatan(terisi, KAPASITAS, HARGA_TIKET);
        }
    }
    return 0;
}

// Membaca bilangan bulat dan menolak masukan yang tidak valid atau di luar rentang.
int bacaPilihan(const std::string &prompt, int minimum, int maksimum) {
    while (true) {
        std::cout << prompt << " (" << minimum << "-" << maksimum << "): ";
        std::string baris;
        if (!std::getline(std::cin, baris)) return minimum;
        std::istringstream input(baris);
        int nilai;
        char sisa;
        if ((input >> nilai) && !(input >> sisa) && nilai >= minimum && nilai <= maksimum) return nilai;
        std::cout << "Masukan tidak valid. Coba lagi.\n";
    }
}

// Membaca nama pemesan dan memastikan isinya tidak kosong.
std::string bacaNama(const std::string &prompt) {
    while (true) {
        std::cout << prompt << ": ";
        std::string nama;
        if (!std::getline(std::cin, nama)) return "";
        if (nama.find_first_not_of(" \t") != std::string::npos) return nama;
        std::cout << "Nama tidak boleh kosong.\n";
    }
}

// Mencetak satu kursi dengan penanda tersedia atau terisi.
void cetakStatusKursi(const std::string &nomorKursi, bool terisi) {
    std::cout << std::left << std::setw(5) << nomorKursi
              << (terisi ? "[X] Terisi" : "[ ] Kosong");
}

// Menampilkan denah kursi sesuai susunan baris dan kolom.
void tampilkanDenah(const std::string nomorKursi[], const bool terisi[], int n) {
    std::cout << "\nDENAH KURSI  ([ ] kosong, [X] terisi)\n";
    for (int i = 0; i < n; ++i) {
        cetakStatusKursi(nomorKursi[i], terisi[i]);
        if ((i + 1) % KOLOM == 0) std::cout << '\n';
        else std::cout << "    ";
    }
}

// Memesan kursi yang masih kosong dan menyimpan nama pemesan.
void pesanKursi(const std::string nomorKursi[], bool terisi[], std::string namaPesanan[], int n) {
    tampilkanDenah(nomorKursi, terisi, n);
    int nomor = bacaPilihan("Pilih nomor kursi (1-30, 0 untuk batal)", 0, n);
    if (nomor == 0) { std::cout << "Pemesanan dibatalkan.\n"; return; }
    int idx = nomor - 1;
    if (terisi[idx]) {
        std::cout << "Kursi " << nomorKursi[idx] << " sudah dipesan oleh " << namaPesanan[idx] << ".\n";
        return;
    }
    std::string nama = bacaNama("Nama pemesan");
    if (nama.empty()) { std::cout << "Pemesanan tidak dilanjutkan.\n"; return; }
    namaPesanan[idx] = nama;
    terisi[idx] = true;
    std::cout << "Berhasil: kursi " << nomorKursi[idx] << " dipesan atas nama " << nama << ".\n";
}

// Membatalkan pesanan dan mengosongkan nama pada kursi yang dipilih.
void batalkanPesanan(const std::string nomorKursi[], bool terisi[], std::string namaPesanan[], int n) {
    tampilkanDenah(nomorKursi, terisi, n);
    int nomor = bacaPilihan("Pilih nomor kursi yang dibatalkan (0 untuk kembali)", 0, n);
    if (nomor == 0) { std::cout << "Pembatalan dibatalkan.\n"; return; }
    int idx = nomor - 1;
    if (!terisi[idx]) {
        std::cout << "Kursi " << nomorKursi[idx] << " masih kosong. Tidak ada pesanan untuk dibatalkan.\n";
        return;
    }
    std::cout << "Pesanan " << namaPesanan[idx] << " pada kursi " << nomorKursi[idx] << " dibatalkan.\n";
    terisi[idx] = false;
    namaPesanan[idx].clear();
}

// Menghitung pendapatan berdasarkan jumlah kursi yang masih terisi.
long long hitungPendapatan(const bool terisi[], int n, long long harga) {
    int jumlahPesanan = 0;
    for (int i = 0; i < n; ++i) if (terisi[i]) ++jumlahPesanan;
    return static_cast<long long>(jumlahPesanan) * harga;
}

// Menampilkan pendapatan dan jumlah tiket yang masih dipesan.
void tampilkanPendapatan(const bool terisi[], int n, long long harga) {
    int jumlahPesanan = 0;
    for (int i = 0; i < n; ++i) if (terisi[i]) ++jumlahPesanan;
    std::cout << "\nTiket terpesan: " << jumlahPesanan << "\n"
              << "Harga per tiket: Rp" << harga << "\n"
              << "Total pendapatan: Rp" << hitungPendapatan(terisi, n, harga) << "\n";
}
