#include <iostream>
#include <fstream>
using namespace std;

struct Kendaraan {
    string nama;
    string plat;
    string jenis;
    int jamMasuk;
};


Kendaraan parkir[100];
int jumlah = 0;

// =====================================================
// CEK PLAT SUDAH ADA/BELUM
// =====================================================
bool platSudahAda(string plat) {
    for (int i = 0; i < jumlah; i++) {
        if (parkir[i].plat == plat) return true;
    }
    return false;
}

// =====================================================
// LOAD DATA DARI FILE parkir_aktif.txt
// =====================================================
void loadData() {
    ifstream file("parkir_aktif.txt");
    jumlah = 0;

    if (!file.is_open()) return;

    while (getline(file, parkir[jumlah].nama)) {
        getline(file, parkir[jumlah].plat);
        file >> parkir[jumlah].jenis;
        file >> parkir[jumlah].jamMasuk;
        file.ignore(); 
        jumlah++;
    }

    file.close();
}

// =====================================================
// SIMPAN DATA PARKIR AKTIF KE FILE
// =====================================================
void simpanDataKeFile() {
    ofstream file("parkir_aktif.txt", ios::trunc);

    for (int i = 0; i < jumlah; i++) {
        file << parkir[i].nama << endl;
        file << parkir[i].plat << endl;
        file << parkir[i].jenis << endl;
        file << parkir[i].jamMasuk << endl;
    }

    file.close();
}

// =====================================================
// SIMPAN RIWAYAT parkir KE FILE TERPISAH
// =====================================================
void simpanRiwayat(Kendaraan *k, int keluar, int biaya) {
    ofstream file("riwayat_parkir.txt", ios::app);

    file << "Nama       : " << k->nama << endl;
    file << "Plat       : " << k->plat << endl;
    file << "Jenis      : " << k->jenis << endl;
    file << "Jam Masuk  : " << k->jamMasuk << endl;
    file << "Jam Keluar : " << keluar << endl;
    file << "Biaya      : " << biaya << endl;
    file << "----------------------------------------\n";

    file.close();
}

// =====================================================
// HITUNG BIAYA
// =====================================================
int hitungBiaya(int masuk, int keluar, string jenis) {
    int lama;

    // Jika jam keluar lebih kecil → berarti melewati tengah malam
    if (keluar < masuk) {
        lama = (keluar + 24) - masuk;
    } else {
        lama = keluar - masuk;
    }

    // Minimal 1 jam
    if (lama <= 0) lama = 1;

    int tarif = (jenis == "mobil") ? 5000 : 3000;
    return tarif * lama;
}

// =====================================================
// KENDARAAN MASUK
// =====================================================
void kendaraanMasuk() {
    if (jumlah >= 100) {
        cout << "Parkiran penuh!\n";
        return;
    }

    Kendaraan *k = &parkir[jumlah];

    cin.ignore();
    cout << "Nama pengendara   : ";
    getline(cin, k->nama);

    cout << "Plat kendaraan    : ";
    getline(cin, k->plat);

    // CEK PLAT DUPLIKAT
    if (platSudahAda(k->plat)) {
        cout << "ERROR: Kendaraan dengan plat ini sudah parkir!\n";
        return;
    }

    cout << "Jenis (mobil/motor): ";
    cin >> k->jenis;

    if (k->jenis != "mobil" && k->jenis != "motor") {
        cout << "Jenis tidak valid!\n";
        return;
    }

    cout << "Jam masuk (0-23)   : ";
    cin >> k->jamMasuk;

    jumlah++;

    simpanDataKeFile();

    cout << "Kendaraan berhasil dicatat!\n";
}

// =====================================================
// KENDARAAN KELUAR
// =====================================================
void kendaraanKeluar() {
    string plat;
    cout << "Masukkan plat kendaraan: ";
    cin.ignore();
    getline(cin, plat);

    for (int i = 0; i < jumlah; i++) {
        if (parkir[i].plat == plat) {

            Kendaraan *k = &parkir[i];

            int jamKeluar;
            cout << "Jam keluar (0-23): ";
            cin >> jamKeluar;

            int biaya = hitungBiaya(k->jamMasuk, jamKeluar, k->jenis);

            cout << "\n=== Detail Parkir ===\n";
            cout << "Nama       : " << k->nama << endl;
            cout << "Plat       : " << k->plat << endl;
            cout << "Jenis      : " << k->jenis << endl;
            cout << "Jam Masuk  : " << k->jamMasuk << endl;
            cout << "Jam Keluar : " << jamKeluar << endl;
            cout << "Biaya      : " << biaya << endl;

            // simpan riwayat
            simpanRiwayat(k, jamKeluar, biaya);

            // hapus dari array
            for (int j = i; j < jumlah - 1; j++)
                parkir[j] = parkir[j + 1];

            jumlah--;

            // update file aktif
            simpanDataKeFile();

            cout << "\nKendaraan berhasil keluar.\n";
            return;
        }
    }

    cout << "Kendaraan tidak ditemukan!\n";
}

// =====================================================
// TAMPILKAN DATA PARKIR AKTIF
// =====================================================
void tampilkanParkir() {
    if (jumlah == 0) {
        cout << "Tidak ada kendaraan yang sedang parkir.\n";
        return;
    }

    cout << "\n========== DAFTAR KENDARAAN PARKIR ==========\n";

    // Header tabel
    cout << "No  " 
         << "Nama                 "
         << "Plat           "
         << "Jenis     "
         << "Jam Masuk\n";

    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < jumlah; i++) {
        Kendaraan *k = &parkir[i];

        // Convert nomor ke string
        string no = to_string(i + 1);

        // Kolom manual pakai padding spasi
        string nama = k->nama;
        while (nama.length() < 20) nama += " ";

        string plat = k->plat;
        while (plat.length() < 13) plat += " ";

        string jenis = k->jenis;
        while (jenis.length() < 9) jenis += " ";

        cout << no;
        if (no.length() == 1) cout << "   ";  
        else cout << "  ";

        cout << nama
             << plat
             << jenis
             << k->jamMasuk << endl;
    }

    cout << "------------------------------------------------------------\n";
}

// =====================================================
// MENU REKURSIF
// =====================================================
void menu() {
    int pilih;

    cout << "\n==== Sistem Manajemen Parkir ====\n";
    cout << "1. Kendaraan Masuk\n";
    cout << "2. Kendaraan Keluar\n";
    cout << "3. Tampilkan Kendaraan Parkir\n";
    cout << "4. Keluar Program\n";
    cout << "Pilih menu: ";
    cin >> pilih;

    switch (pilih) {
        case 1: kendaraanMasuk(); break;
        case 2: kendaraanKeluar(); break;
        case 3: tampilkanParkir(); break;
        case 4: 
            cout << "Program selesai.\n";
            return;
        default:
            cout << "Pilihan tidak valid!\n";
    }

    menu(); 
}

// =====================================================
// MAIN
// =====================================================
int main() {
    loadData(); 
    menu();
    return 0;
}
