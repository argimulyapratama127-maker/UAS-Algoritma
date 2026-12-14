#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cstdlib>
using namespace std;

const int MAKS_TRANSAKSI = 100;
const int JUMLAH_JENIS = 3;

struct Kendaraan {
    string jenis;
    int tarifPerJam;
};

struct Transaksi {
    int noTiket;
    string namaPemilik;
    string nomorPolisi;
    int indeksJenis;
    int durasiJam;
    int totalBiaya;
};

Kendaraan daftarKendaraan[JUMLAH_JENIS] = {
    {"Sepeda Motor", 2000},
    {"Mobil", 5000},
    {"Truk", 8000}
};

Transaksi riwayat[MAKS_TRANSAKSI];
int jumlahTransaksi = 0;
int tiketBerikutnya = 1001;

// Membaca input angka bulat dan memvalidasi rentangnya.
int bacaInteger(const string &pesan, int batasMin, int batasMaks) {
    while (true) {
        cout << pesan;
        string teks;
        if (!getline(cin, teks)) exit(0);

        stringstream ss(teks);
        int nilai;
        char sisa;

        if (!(ss >> nilai) || (ss >> sisa)) {
            cout << "[!] Input harus berupa bilangan bulat.\n";
            continue;
        }

        if (nilai < batasMin || nilai > batasMaks) {
            cout << "[!] Masukkan angka " << batasMin
                 << " sampai " << batasMaks << ".\n";
            continue;
        }
        return nilai;
    }
}

// Membaca teks yang tidak boleh kosong.
string bacaTeks(const string &pesan) {
    while (true) {
        cout << pesan;
        string teks;
        if (!getline(cin, teks)) exit(0);

        if (teks.find_first_not_of(" \t") != string::npos)
            return teks;

        cout << "[!] Data tidak boleh kosong.\n";
    }
}

// Mengubah angka menjadi format rupiah.
string formatRupiah(int angka) {
    string teks = to_string(angka);
    string hasil = "";
    int hitung = 0;

    for (int i = (int)teks.length() - 1; i >= 0; i--) {
        hasil = teks[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0)
            hasil = "." + hasil;
    }
    return "Rp" + hasil;
}

void garis(char karakter = '=', int panjang = 55) {
    cout << string(panjang, karakter) << endl;
}

// Menghitung total biaya berdasarkan tarif dan durasi parkir.
int hitungBiaya(int tarif, int durasi) {
    return tarif * durasi;
}

// Menampilkan daftar jenis kendaraan dan tarif.
void tampilkanTarif() {
    cout << "\n";
    garis();
    cout << "             DAFTAR TARIF PARKIR\n";
    garis();
    cout << left << setw(22) << "Jenis Kendaraan"
         << "Tarif per Jam\n";
    garis('-');
    for (int i = 0; i < JUMLAH_JENIS; i++) {
        cout << left << setw(22) << daftarKendaraan[i].jenis
             << formatRupiah(daftarKendaraan[i].tarifPerJam) << endl;
    }
    garis();
}

// Mencetak tiket berdasarkan data transaksi.
void cetakTiket(const Transaksi &t) {
    cout << "\n";
    garis();
    cout << "                 TIKET PARKIR\n";
    cout << "              PARKIR AMAN SENTOSA\n";
    garis();
    cout << "Nomor Tiket    : " << t.noTiket << endl;
    cout << "Nama Pemilik   : " << t.namaPemilik << endl;
    cout << "Nomor Polisi   : " << t.nomorPolisi << endl;
    cout << "Jenis Kendaraan: " << daftarKendaraan[t.indeksJenis].jenis << endl;
    cout << "Durasi Parkir  : " << t.durasiJam << " jam" << endl;
    cout << "Tarif per Jam  : "
         << formatRupiah(daftarKendaraan[t.indeksJenis].tarifPerJam) << endl;
    garis('-');
    cout << "TOTAL BIAYA    : " << formatRupiah(t.totalBiaya) << endl;
    garis();
    cout << "       Simpan tiket ini sebagai bukti parkir.\n";
    garis();
}

// Memproses kendaraan yang akan parkir.
void parkirKendaraan() {
    if (jumlahTransaksi >= MAKS_TRANSAKSI) {
        cout << "[!] Kapasitas penyimpanan transaksi sudah penuh.\n";
        return;
    }

    cout << "\n========== INPUT KENDARAAN ==========\n";
    Transaksi &t = riwayat[jumlahTransaksi];

    t.noTiket = tiketBerikutnya;
    t.namaPemilik = bacaTeks("Nama pemilik       : ");
    t.nomorPolisi = bacaTeks("Nomor polisi       : ");

    tampilkanTarif();
    t.indeksJenis = bacaInteger("Pilih jenis kendaraan (1-3): ", 1, 3) - 1;
    t.durasiJam = bacaInteger("Durasi parkir (1-24 jam): ", 1, 24);

    t.totalBiaya = hitungBiaya(
        daftarKendaraan[t.indeksJenis].tarifPerJam, t.durasiJam);

    cetakTiket(t);

    jumlahTransaksi++;
    tiketBerikutnya++;
}

// Mencari posisi transaksi berdasarkan nomor tiket.
int cariIndexTiket(int nomor) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (riwayat[i].noTiket == nomor)
            return i;
    }
    return -1;
}

void cariTiket() {
    if (jumlahTransaksi == 0) {
        cout << "[!] Belum ada data parkir.\n";
        return;
    }

    int nomor = bacaInteger("Masukkan nomor tiket: ", 1, 999999);
    int indeks = cariIndexTiket(nomor);

    if (indeks == -1) {
        cout << "[!] Tiket tidak ditemukan.\n";
    } else {
        cout << "\nData tiket ditemukan:\n";
        cetakTiket(riwayat[indeks]);
    }
}

// Menampilkan rekap seluruh transaksi dan total pendapatan.
void tampilkanRekap() {
    if (jumlahTransaksi == 0) {
        cout << "[!] Belum ada transaksi untuk direkap.\n";
        return;
    }

    int totalPendapatan = 0;
    int totalMotor = 0;
    int totalMobil = 0;
    int totalTruk = 0;

    cout << "\n";
    garis();
    cout << "                 REKAP PARKIR\n";
    garis();
    cout << left << setw(10) << "Tiket"
         << setw(18) << "Nomor Polisi"
         << setw(18) << "Kendaraan"
         << "Biaya\n";
    garis('-');

    for (int i = 0; i < jumlahTransaksi; i++) {
        cout << left << setw(10) << riwayat[i].noTiket
             << setw(18) << riwayat[i].nomorPolisi
             << setw(18) << daftarKendaraan[riwayat[i].indeksJenis].jenis
             << formatRupiah(riwayat[i].totalBiaya) << endl;

        totalPendapatan += riwayat[i].totalBiaya;

        if (riwayat[i].indeksJenis == 0)
            totalMotor++;
        else if (riwayat[i].indeksJenis == 1)
            totalMobil++;
        else
            totalTruk++;
    }

    garis('-');
    cout << "Jumlah transaksi : " << jumlahTransaksi << endl;
    cout << "Jumlah motor     : " << totalMotor << endl;
    cout << "Jumlah mobil     : " << totalMobil << endl;
    cout << "Jumlah truk      : " << totalTruk << endl;
    cout << "Total pendapatan : " << formatRupiah(totalPendapatan) << endl;
    garis();
}

int main() {
    int pilihan;

    do {
        cout << "\n========== SISTEM PARKIR KENDARAAN ==========\n";
        cout << "1. Lihat daftar tarif\n";
        cout << "2. Parkir kendaraan\n";
        cout << "3. Cari tiket parkir\n";
        cout << "4. Rekap transaksi parkir\n";
        cout << "0. Keluar\n";
        garis();

        pilihan = bacaInteger("Pilih menu (0-4): ", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanTarif();
                break;
            case 2:
                parkirKendaraan();
                break;
            case 3:
                cariTiket();
                break;
            case 4:
                tampilkanRekap();
                break;
            case 0:
                cout << "Terima kasih. Program selesai.\n";
                break;
        }
    } while (pilihan != 0);

    return 0;
}