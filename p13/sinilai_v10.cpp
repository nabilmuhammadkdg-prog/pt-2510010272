// Program pengolahan nilai mahasiswa versi 1.0.
// Data setiap mahasiswa disimpan dalam sebuah struct agar mudah dikelola.
// Pertemuan 13 - Pemrograman Terstruktur.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;                            // daya tampung larik
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Menyatukan identitas dan hasil perhitungan mahasiswa.
struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Deklarasi fungsi untuk input dan pengolahan nilai
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi yang menggunakan tipe data Mahasiswa
Mahasiswa bacaMahasiswa();
void cetakBaris(Mahasiswa m);
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e);

int main() {
    cout << "=== SiNilai v1.0 ===\n";
    const int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);

    Mahasiswa daftar[MAKS];

    for (int nomor = 0; nomor < jumlah_mahasiswa; ++nomor) {
        cout << "\n--- Mahasiswa ke-" << nomor + 1 << " dari "
             << jumlah_mahasiswa << " ---\n";
        Mahasiswa dataBaru = bacaMahasiswa();
        daftar[nomor] = dataBaru;
        cetakBaris(dataBaru);
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;
    hitungSebaran(daftar, jumlah_mahasiswa, jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : " << rerataKelas(daftar, jumlah_mahasiswa) << "\n";
    cout << "Tertinggi        : " << daftar[0].nama << " (" << daftar[0].nilai_akhir
         << ")\n";                                // sudah terurut
    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);
    return 0;
}

// ---------- Input dan perhitungan dasar ----------

// Membaca jumlah mahasiswa dan memastikan nilainya berada dalam batas.
int bacaJumlah() {
    int jumlah;
    cout << "Jumlah mahasiswa (1 sampai " << MAKS << "): ";
    while (!(cin >> jumlah) || jumlah < 1 || jumlah > MAKS) {
        cout << "Harus bilangan bulat 1 sampai " << MAKS << ". Coba lagi: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama() {
    string nama;
    bool sah = false;
    do {
        cout << "Nama      : ";
        getline(cin, nama);
        int panjang = nama.length();
        bool ada_huruf = false;
        bool ada_angka = false;
        for (int k = 0; k < panjang; k++) {
            if (nama[k] != ' ') {
                ada_huruf = true;
            }
            if (isdigit(nama[k])) {
                ada_angka = true;
            }
        }
        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            sah = true;
        }
    } while (!sah);

    int panjang = nama.length();
    bool awal_kata = true;
    for (int k = 0; k < panjang; k++) {
        if (nama[k] == ' ') {
            awal_kata = true;
        } else if (awal_kata) {
            nama[k] = toupper(nama[k]);
            awal_kata = false;
        } else {
            nama[k] = tolower(nama[k]);
        }
    }
    return nama;
}

double bacaKomponen(string label) {
    double nilai;
    cout << label << ": ";
    while (!(cin >> nilai) || nilai < 0.0 || nilai > 100.0) {
        cout << "Harus angka 0 sampai 100. " << label << ": ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return nilai;
}

void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas) {
    nama = bacaNama();
    cout << "NPM       : ";
    getline(cin, npm);
    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");
    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas) {
    double hasil = 0.0;
    hasil += kehadiran * BOBOT_KEHADIRAN;
    hasil += mingguan * BOBOT_MINGGUAN;
    hasil += uts * BOBOT_UTS;
    hasil += uas * BOBOT_UAS;
    return hasil;
}

string hurufMutu(double nilai_akhir) {
    if (nilai_akhir < 40) return "E";
    if (nilai_akhir < 60) return "D";
    if (nilai_akhir < 65) return "C";
    if (nilai_akhir < 70) return "C+";
    if (nilai_akhir < 75) return "B";
    if (nilai_akhir < 80) return "B+";
    return "A";
}

void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    if (awal == 'A') ++a;
    else if (awal == 'B') ++b;
    else if (awal == 'C') ++c;
    else if (awal == 'D') ++d;
    else ++e;
}

void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";
    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;
        if (huruf == 'A') {
            banyak = a;
        } else if (huruf == 'B') {
            banyak = b;
        } else if (huruf == 'C') {
            banyak = c;
        } else if (huruf == 'D') {
            banyak = d;
        } else {
            banyak = e;
        }
        cout << huruf << " | ";
        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }
        cout << " " << banyak << "\n";
    }
}

// ---------- Pengolahan data struct ----------

// Mengisi satu objek Mahasiswa dari data yang dimasukkan.
Mahasiswa bacaMahasiswa() {
    Mahasiswa m = {};
    double kehadiran = 0;
    double mingguan = 0;
    double uts = 0;
    double uas = 0;
    bacaData(m.nama, m.npm, kehadiran, mingguan, uts, uas);
    m.nilai_akhir = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
    m.huruf = hurufMutu(m.nilai_akhir);
    return m;
}

// Menampilkan ringkasan nilai seorang mahasiswa.
void cetakBaris(Mahasiswa m) {
    cout << "  " << left << setw(20) << m.nama << right << setw(7) << m.nilai_akhir
         << "  " << left << setw(3) << m.huruf;
    if (m.nilai_akhir >= 60) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double akumulasi = 0.0;
    for (int posisi = 0; posisi < jumlah; ++posisi) {
        akumulasi += daftar[posisi].nilai_akhir;
    }
    return akumulasi / jumlah;
}

int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int totalLulus = 0;
    for (int posisi = 0; posisi < jumlah; ++posisi) {
        if (daftar[posisi].nilai_akhir >= 60.0) ++totalLulus;
    }
    return totalLulus;
}

// Mencari posisi mahasiswa dengan nilai terbesar pada bagian yang belum diurutkan.
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah) {
    int posisiTerbaik = mulai;
    for (int posisi = mulai + 1; posisi < jumlah; ++posisi) {
        if (daftar[posisi].nilai_akhir > daftar[posisiTerbaik].nilai_akhir) {
            posisiTerbaik = posisi;
        }
    }
    return posisiTerbaik;
}

// Menukar isi dua objek Mahasiswa.
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

// Mengurutkan mahasiswa dari nilai tertinggi ke terendah.
void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int posisi = 0; posisi + 1 < jumlah; ++posisi) {
        int terbaik = indeksTertinggi(daftar, posisi, jumlah);
        if (terbaik != posisi) tukarMahasiswa(daftar[posisi], daftar[terbaik]);
    }
}

void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat ===\n";
    for (int i = 0; i < jumlah; i++) {
        int urutan = i + 1;
        cout << "  " << urutan << ". " << daftar[i].npm << "  ";
        cout << left << setw(20) << daftar[i].nama;
        cout << right << setw(7) << daftar[i].nilai_akhir << "  " << daftar[i].huruf << "\n";
    }
}

void hitungSebaran(const Mahasiswa daftar[], int jumlah, int& a, int& b, int& c, int& d, int& e) {
    for (int posisi = 0; posisi < jumlah; ++posisi) {
        perbaruiPenghitung(daftar[posisi].huruf[0], a, b, c, d, e);
    }
}
