#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cstdlib>

using namespace std;

struct Peralatan {
    string kode;
    string nama;
    string lokasi;
    int kondisi;
    int interval;
    int hariTerakhir;
};

struct Pemeliharaan {
    int id;
    string kodeAlat;
    int hari;
    string jenisTindakan;
    double biaya;
    int kondisiSesudah;
};

struct PrioritasAlat {
    Peralatan alat;
    int keterlambatan;
    int tingkat;
    string label;
};

int cariIndexAlat(const vector<Peralatan>& daftarAlat, const string& kode) {
    for (size_t i = 0; i < daftarAlat.size(); i++) {
        if (daftarAlat[i].kode == kode) return (int)i;
    }
    return -1;
}

void bacaData(vector<Peralatan>& daftarAlat, vector<Pemeliharaan>& daftarRiwayat) {
    ifstream fileAlat("alat.txt");
    if (fileAlat.is_open()) {
        daftarAlat.clear();
        Peralatan a;
        string sKondisi, sInterval, sHari;
        while (getline(fileAlat, a.kode, '|')) {
            getline(fileAlat, a.nama, '|');
            getline(fileAlat, a.lokasi, '|');
            getline(fileAlat, sKondisi, '|');
            getline(fileAlat, sInterval, '|');
            getline(fileAlat, sHari);

            a.kondisi = atoi(sKondisi.c_str());
            a.interval = atoi(sInterval.c_str());
            a.hariTerakhir = atoi(sHari.c_str());
            daftarAlat.push_back(a);
        }
        fileAlat.close();
    }

    ifstream fileRiwayat("riwayat.txt");
    if (fileRiwayat.is_open()) {
        daftarRiwayat.clear();
        Pemeliharaan p;
        string sId, sHari, sBiaya, sKondisi;
        while (getline(fileRiwayat, sId, '|')) {
            getline(fileRiwayat, p.kodeAlat, '|');
            getline(fileRiwayat, sHari, '|');
            getline(fileRiwayat, p.jenisTindakan, '|');
            getline(fileRiwayat, sBiaya, '|');
            getline(fileRiwayat, sKondisi);

            p.id = atoi(sId.c_str());
            p.hari = atoi(sHari.c_str());
            p.biaya = atof(sBiaya.c_str());
            p.kondisiSesudah = atoi(sKondisi.c_str());
            daftarRiwayat.push_back(p);
        }
        fileRiwayat.close();
    }
}

void simpanData(const vector<Peralatan>& daftarAlat, const vector<Pemeliharaan>& daftarRiwayat) {
    ofstream fileAlat("alat.txt");
    for (size_t i = 0; i < daftarAlat.size(); i++) {
        fileAlat << daftarAlat[i].kode << "|"
                 << daftarAlat[i].nama << "|"
                 << daftarAlat[i].lokasi << "|"
                 << daftarAlat[i].kondisi << "|"
                 << daftarAlat[i].interval << "|"
                 << daftarAlat[i].hariTerakhir << "\n";
    }
    fileAlat.close();

    ofstream fileRiwayat("riwayat.txt");
    for (size_t i = 0; i < daftarRiwayat.size(); i++) {
        fileRiwayat << daftarRiwayat[i].id << "|"
                    << daftarRiwayat[i].kodeAlat << "|"
                    << daftarRiwayat[i].hari << "|"
                    << daftarRiwayat[i].jenisTindakan << "|"
                    << daftarRiwayat[i].biaya << "|"
                    << daftarRiwayat[i].kondisiSesudah << "\n";
    }
    fileRiwayat.close();
    cout << "Data berhasil disimpan ke alat.txt dan riwayat.txt.\n";
}

void menuDataAlat(vector<Peralatan>& daftarAlat) {
    int sub;
    cout << "\n1. Lihat Semua Alat\n"
         << "2. Tambah Alat Baru\n"
         << "Pilih: ";
    cin >> sub;

    if (sub == 1) {
        cout << "\n" << left
             << setw(10) << "Kode"
             << setw(22) << "Nama Alat"
             << setw(16) << "Lokasi"
             << setw(10) << "Kondisi"
             << setw(12) << "Interval"
             << setw(14) << "Hari Terakhir" << "\n";

        for (size_t i = 0; i < daftarAlat.size(); i++) {
            cout << left
                 << setw(10) << daftarAlat[i].kode
                 << setw(22) << daftarAlat[i].nama
                 << setw(16) << daftarAlat[i].lokasi
                 << setw(10) << daftarAlat[i].kondisi
                 << setw(12) << daftarAlat[i].interval
                 << setw(14) << daftarAlat[i].hariTerakhir << "\n";
        }
    } else if (sub == 2) {
        Peralatan baru;
        cin.ignore(1000, '\n');
        cout << "Kode Alat               : "; getline(cin, baru.kode);
        if (cariIndexAlat(daftarAlat, baru.kode) != -1) {
            cout << "Kode alat sudah terdaftar.\n";
            return;
        }
        cout << "Nama Alat               : "; getline(cin, baru.nama);
        cout << "Lokasi                  : "; getline(cin, baru.lokasi);
        cout << "Kondisi (1-5)           : "; cin >> baru.kondisi;
        cout << "Interval Pemeliharaan   : "; cin >> baru.interval;
        cout << "Hari Pemeliharaan Akhir : "; cin >> baru.hariTerakhir;

        daftarAlat.push_back(baru);
        cout << "Peralatan berhasil ditambahkan.\n";
    }
}

void menuCatatPemeliharaan(vector<Peralatan>& daftarAlat, vector<Pemeliharaan>& daftarRiwayat) {
    string kode;
    cout << "\nMasukkan Kode Alat: ";
    cin >> kode;

    int idx = cariIndexAlat(daftarAlat, kode);
    if (idx == -1) {
        cout << "Kode alat tidak ditemukan.\n";
        return;
    }

    Pemeliharaan p;
    p.id = (int)daftarRiwayat.size() + 1;
    p.kodeAlat = kode;

    cout << "Hari Pemeliharaan (angka) : "; cin >> p.hari;
    cin.ignore(1000, '\n');
    cout << "Jenis Tindakan            : "; getline(cin, p.jenisTindakan);
    cout << "Biaya                     : "; cin >> p.biaya;
    cout << "Kondisi Sesudah (1-5)     : "; cin >> p.kondisiSesudah;

    daftarAlat[idx].kondisi = p.kondisiSesudah;
    daftarAlat[idx].hariTerakhir = p.hari;
    daftarRiwayat.push_back(p);

    cout << "Pemeliharaan tercatat. Kondisi dan jadwal alat diperbarui.\n";
}

bool bandingkanPrioritas(const PrioritasAlat& a, const PrioritasAlat& b) {
    if (a.tingkat != b.tingkat) return a.tingkat < b.tingkat;
    if (a.keterlambatan != b.keterlambatan) return a.keterlambatan > b.keterlambatan;
    return a.alat.kondisi < b.alat.kondisi;
}

void menuPrioritas(const vector<Peralatan>& daftarAlat) {
    if (daftarAlat.empty()) {
        cout << "\nBelum ada data peralatan.\n";
        return;
    }

    int hariSekarang;
    cout << "\nMasukkan hari sekarang (angka): ";
    cin >> hariSekarang;

    vector<PrioritasAlat> hasil;
    for (size_t i = 0; i < daftarAlat.size(); i++) {
        PrioritasAlat item;
        item.alat = daftarAlat[i];
        item.keterlambatan = hariSekarang - (daftarAlat[i].hariTerakhir + daftarAlat[i].interval);

        if (item.alat.kondisi <= 2 || item.keterlambatan > 7) {
            item.tingkat = 1;
            item.label = "Mendesak";
        } else if (item.alat.kondisi == 3 || item.keterlambatan > 0) {
            item.tingkat = 2;
            item.label = "Segera";
        } else if (item.keterlambatan >= -3) {
            item.tingkat = 3;
            item.label = "Terjadwal";
        } else {
            item.tingkat = 4;
            item.label = "Normal";
        }
        hasil.push_back(item);
    }

    sort(hasil.begin(), hasil.end(), bandingkanPrioritas);

    cout << "\n" << left
         << setw(12) << "Prioritas"
         << setw(10) << "Kode"
         << setw(22) << "Nama Alat"
         << setw(10) << "Kondisi"
         << setw(15) << "Terlambat(hr)" << "\n";

    for (size_t i = 0; i < hasil.size(); i++) {
        cout << left
             << setw(12) << hasil[i].label
             << setw(10) << hasil[i].alat.kode
             << setw(22) << hasil[i].alat.nama
             << setw(10) << hasil[i].alat.kondisi
             << setw(15) << hasil[i].keterlambatan << "\n";
    }
}

void menuCariFilter(const vector<Peralatan>& daftarAlat) {
    int sub;
    cout << "\n1. Cari Kode/Nama\n"
         << "2. Filter Kondisi Maksimal (1-5)\n"
         << "Pilih: ";
    cin >> sub;

    if (sub == 1) {
        string kunci;
        cin.ignore(1000, '\n');
        cout << "Masukkan kata kunci: ";
        getline(cin, kunci);

        for (size_t i = 0; i < daftarAlat.size(); i++) {
            if (daftarAlat[i].kode.find(kunci) != string::npos ||
                daftarAlat[i].nama.find(kunci) != string::npos) {
                cout << daftarAlat[i].kode << " - " << daftarAlat[i].nama
                     << " (" << daftarAlat[i].lokasi << ", Kondisi: "
                     << daftarAlat[i].kondisi << ")\n";
            }
        }
    } else if (sub == 2) {
        int batas;
        cout << "Tampilkan alat dengan kondisi <= : ";
        cin >> batas;

        for (size_t i = 0; i < daftarAlat.size(); i++) {
            if (daftarAlat[i].kondisi <= batas) {
                cout << daftarAlat[i].kode << " - " << daftarAlat[i].nama
                     << " (Kondisi: " << daftarAlat[i].kondisi << ")\n";
            }
        }
    }
}

void menuBiayaLaporan(const vector<Peralatan>& daftarAlat, const vector<Pemeliharaan>& daftarRiwayat) {
    double totalSemua = 0;
    cout << "\nRingkasan Biaya per Alat:\n" << left
         << setw(10) << "Kode"
         << setw(22) << "Nama Alat"
         << setw(15) << "Total Biaya" << "\n";

    for (size_t i = 0; i < daftarAlat.size(); i++) {
        double subtotal = 0;
        for (size_t j = 0; j < daftarRiwayat.size(); j++) {
            if (daftarRiwayat[j].kodeAlat == daftarAlat[i].kode) {
                subtotal += daftarRiwayat[j].biaya;
            }
        }
        totalSemua += subtotal;
        cout << left
             << setw(10) << daftarAlat[i].kode
             << setw(22) << daftarAlat[i].nama
             << setw(15) << fixed << setprecision(0) << subtotal << "\n";
    }

    cout << "\nTotal Biaya Keseluruhan: Rp " << fixed << setprecision(0) << totalSemua << "\n";

    cout << "\nRiwayat Pemeliharaan:\n" << left
         << setw(6) << "ID"
         << setw(10) << "Kode"
         << setw(8) << "Hari"
         << setw(22) << "Tindakan"
         << setw(14) << "Biaya"
         << setw(10) << "Kondisi" << "\n";

    for (size_t i = 0; i < daftarRiwayat.size(); i++) {
        cout << left
             << setw(6) << daftarRiwayat[i].id
             << setw(10) << daftarRiwayat[i].kodeAlat
             << setw(8) << daftarRiwayat[i].hari
             << setw(22) << daftarRiwayat[i].jenisTindakan
             << setw(14) << fixed << setprecision(0) << daftarRiwayat[i].biaya
             << setw(10) << daftarRiwayat[i].kondisiSesudah << "\n";
    }
}

int main() {
    vector<Peralatan> daftarAlat;
    vector<Pemeliharaan> daftarRiwayat;
    bacaData(daftarAlat, daftarRiwayat);

    int pilihan;
    do {
        cout << "\n1. Data Alat\n"
             << "2. Catat Pemeliharaan\n"
             << "3. Prioritas\n"
             << "4. Cari/Filter\n"
             << "5. Biaya/Laporan\n"
             << "6. Simpan/Baca Data\n"
             << "0. Keluar\n"
             << "Pilih: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: menuDataAlat(daftarAlat); break;
            case 2: menuCatatPemeliharaan(daftarAlat, daftarRiwayat); break;
            case 3: menuPrioritas(daftarAlat); break;
            case 4: menuCariFilter(daftarAlat); break;
            case 5: menuBiayaLaporan(daftarAlat, daftarRiwayat); break;
            case 6: {
                int sub;
                cout << "\n1. Simpan Data\n"
                     << "2. Baca Data\n"
                     << "Pilih: ";
                cin >> sub;
                if (sub == 1) simpanData(daftarAlat, daftarRiwayat);
                else if (sub == 2) {
                    bacaData(daftarAlat, daftarRiwayat);
                    cout << "Data berhasil dimuat.\n";
                }
                break;
            }
            case 0: break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
