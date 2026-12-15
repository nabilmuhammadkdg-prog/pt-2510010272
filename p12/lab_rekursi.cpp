#include <iostream>
#include <string>
#include <limits>

using namespace std;

int inputAngka(const string& keterangan, int minimum, int maksimum);
int hitungFaktorial(int angka);
int totalSampai(int angka);
int hitungPangkat(int angkaDasar, int eksponen);
bool cekPalindrom(const string& teks, int awal, int akhir);
void pindahMenara(int cakram, char asal, char tujuan, char perantara, int& jumlahLangkah);
int pencarianBiner(const int data[], int awal, int akhir, int target);

int main() {
    const int ukuranData = 8;
    const int dataUrut[ukuranData] = {3, 8, 15, 21, 27, 34, 42, 50};
    int menu;

    do {
        cout << "\n--- Program Praktik Rekursi ---\n"
             << "1) Faktorial dan penjumlahan\n"
             << "2) Perhitungan pangkat\n"
             << "3) Pemeriksaan palindrom\n"
             << "4) Simulasi Menara Hanoi\n"
             << "5) Pencarian angka\n"
             << "0) Keluar\n";

        menu = inputAngka("Masukkan pilihan", 0, 5);

        if (menu == 1) {
            int n = inputAngka("Masukkan nilai n (0-12)", 0, 12);
            cout << "Hasil faktorial " << n << " adalah " << hitungFaktorial(n) << '\n';
            cout << "Jumlah bilangan 1 sampai " << n << " adalah " << totalSampai(n) << '\n';
        } 
        else if (menu == 2) {
            int dasar = inputAngka("Masukkan bilangan dasar (1-9)", 1, 9);
            int pangkat = inputAngka("Masukkan eksponen (0-9)", 0, 9);
            cout << "Hasil " << dasar << " pangkat " << pangkat
                 << " = " << hitungPangkat(dasar, pangkat) << '\n';
        } 
        else if (menu == 3) {
            string masukan;
            cout << "Masukkan sebuah kata: ";
            cin >> masukan;

            if (cekPalindrom(masukan, 0, static_cast<int>(masukan.length()) - 1)) {
                cout << "Kata tersebut termasuk palindrom.\n";
            } else {
                cout << "Kata tersebut bukan palindrom.\n";
            }
        } 
        else if (menu == 4) {
            int banyakCakram = inputAngka("Jumlah cakram (1-8)", 1, 8);
            int penghitung = 0;
            pindahMenara(banyakCakram, 'A', 'C', 'B', penghitung);
            cout << "Pemindahan selesai. Jumlah langkah: " << penghitung << '\n';
        } 
        else if (menu == 5) {
            cout << "Isi data: ";
            for (int i = 0; i < ukuranData; ++i) {
                cout << dataUrut[i] << (i + 1 == ukuranData ? '\n' : ' ');
            }

            int nilaiCari = inputAngka("Angka yang ingin ditemukan (0-99)", 0, 99);
            int indeks = pencarianBiner(dataUrut, 0, ukuranData - 1, nilaiCari);

            if (indeks < 0) {
                cout << "Angka " << nilaiCari << " tidak ditemukan.\n";
            } else {
                cout << "Angka ditemukan pada indeks ke-" << indeks << ".\n";
            }
        }
    } while (menu != 0);

    cout << "Program berakhir. Terima kasih.\n";
    return 0;
}

int inputAngka(const string& keterangan, int minimum, int maksimum) {
    int nilai;
    cout << keterangan << ": ";

    while (!(cin >> nilai) || nilai < minimum || nilai > maksimum) {
        cout << "Input tidak sesuai. Masukkan angka " << minimum
             << " hingga " << maksimum << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return nilai;
}

int hitungFaktorial(int angka) {
    if (angka <= 1) {
        return 1;
    }
    return angka * hitungFaktorial(angka - 1);
}

int totalSampai(int angka) {
    if (angka <= 0) {
        return 0;
    }
    return angka + totalSampai(angka - 1);
}

int hitungPangkat(int angkaDasar, int eksponen) {
    if (eksponen == 0) {
        return 1;
    }
    return angkaDasar * hitungPangkat(angkaDasar, eksponen - 1);
}

bool cekPalindrom(const string& teks, int awal, int akhir) {
    if (awal >= akhir) {
        return true;
    }
    if (teks[awal] != teks[akhir]) {
        return false;
    }
    return cekPalindrom(teks, awal + 1, akhir - 1);
}

void pindahMenara(int cakram, char asal, char tujuan, char perantara, int& jumlahLangkah) {
    if (cakram == 0) {
        return;
    }

    pindahMenara(cakram - 1, asal, perantara, tujuan, jumlahLangkah);

    ++jumlahLangkah;
    cout << "Langkah " << jumlahLangkah << ": pindahkan cakram "
         << cakram << " dari tiang " << asal << " ke tiang " << tujuan << '\n';

    pindahMenara(cakram - 1, perantara, tujuan, asal, jumlahLangkah);
}

int pencarianBiner(const int data[], int awal, int akhir, int target) {
    if (awal > akhir) {
        return -1;
    }

    int tengah = awal + (akhir - awal) / 2;

    if (data[tengah] == target) {
        return tengah;
    } 
    if (target < data[tengah]) {
        return pencarianBiner(data, awal, tengah - 1, target);
    }
    return pencarianBiner(data, tengah + 1, akhir, target);
}
