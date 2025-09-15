#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <fstream>
#include <algorithm>

using namespace std;

struct Obat {
    int id;
    string nama;
    string kategori;
    double harga;
    int stok;
    string tanggalKadaluarsa;
};

class ApotekManager {
private:
    vector<Obat> daftarObat;
    int nextId;

    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    void pauseScreen() {
        cout << "\nTekan Enter untuk melanjutkan...";
        cin.ignore();
        cin.get();
    }

    int getValidInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore();
                return value;
            } else {
                cout << "Input tidak valid! Masukkan angka.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    double getValidDouble(const string& prompt) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore();
                return value;
            } else {
                cout << "Input tidak valid! Masukkan angka.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

public:
    ApotekManager() : nextId(1) {
        loadData();
    }

    ~ApotekManager() {
        saveData();
    }

    void loadData() {
        ifstream file("data_obat.txt");
        if (file.is_open()) {
            daftarObat.clear();
            Obat obat;
            while (file >> obat.id >> ws && 
                   getline(file, obat.nama, '|') &&
                   getline(file, obat.kategori, '|') &&
                   file >> obat.harga >> obat.stok >> ws &&
                   getline(file, obat.tanggalKadaluarsa)) {
                daftarObat.push_back(obat);
                if (obat.id >= nextId) nextId = obat.id + 1;
            }
            file.close();
        }
    }

    void saveData() {
        ofstream file("data_obat.txt");
        if (file.is_open()) {
            for (const auto& obat : daftarObat) {
                file << obat.id << " " 
                     << obat.nama << "|" 
                     << obat.kategori << "|" 
                     << obat.harga << " " 
                     << obat.stok << " " 
                     << obat.tanggalKadaluarsa << "\n";
            }
            file.close();
        }
    }

    void tambahObat() {
        clearScreen();
        cout << "=== TAMBAH OBAT BARU ===\n\n";

        Obat obat;
        obat.id = nextId++;

        cout << "Nama Obat: ";
        getline(cin, obat.nama);

        cout << "Kategori: ";
        getline(cin, obat.kategori);

        obat.harga = getValidDouble("Harga: ");
        obat.stok = getValidInt("Stok: ");

        cout << "Tanggal Kadaluarsa (DD-MM-YYYY): ";
        getline(cin, obat.tanggalKadaluarsa);

        daftarObat.push_back(obat);
        saveData();

        cout << "\nObat berhasil ditambahkan!\n";
        pauseScreen();
    }

    void lihatSemuaObat() {
        clearScreen();
        cout << "=== DAFTAR SEMUA OBAT ===\n\n";

        if (daftarObat.empty()) {
            cout << "Tidak ada data obat.\n";
            pauseScreen();
            return;
        }

        cout << setw(5) << "ID" << setw(20) << "Nama" << setw(15) << "Kategori" 
             << setw(10) << "Harga" << setw(8) << "Stok" << setw(15) << "Kadaluarsa" << endl;
        cout << string(73, '-') << endl;

        for (const auto& obat : daftarObat) {
            cout << setw(5) << obat.id 
                 << setw(20) << obat.nama 
                 << setw(15) << obat.kategori 
                 << setw(10) << fixed << setprecision(2) << obat.harga 
                 << setw(8) << obat.stok 
                 << setw(15) << obat.tanggalKadaluarsa << endl;
        }

        cout << "\nTotal obat: " << daftarObat.size() << endl;
        pauseScreen();
    }

    void cariObat() {
        clearScreen();
        cout << "=== CARI OBAT ===\n\n";

        if (daftarObat.empty()) {
            cout << "Tidak ada data obat.\n";
            pauseScreen();
            return;
        }

        string keyword;
        cout << "Masukkan nama obat yang dicari: ";
        getline(cin, keyword);

        vector<Obat> hasilPencarian;
        for (const auto& obat : daftarObat) {
            if (obat.nama.find(keyword) != string::npos) {
                hasilPencarian.push_back(obat);
            }
        }

        if (hasilPencarian.empty()) {
            cout << "Obat tidak ditemukan.\n";
        } else {
            cout << "\nHasil pencarian:\n";
            cout << setw(5) << "ID" << setw(20) << "Nama" << setw(15) << "Kategori" 
                 << setw(10) << "Harga" << setw(8) << "Stok" << setw(15) << "Kadaluarsa" << endl;
            cout << string(73, '-') << endl;

            for (const auto& obat : hasilPencarian) {
                cout << setw(5) << obat.id 
                     << setw(20) << obat.nama 
                     << setw(15) << obat.kategori 
                     << setw(10) << fixed << setprecision(2) << obat.harga 
                     << setw(8) << obat.stok 
                     << setw(15) << obat.tanggalKadaluarsa << endl;
            }
        }

        pauseScreen();
    }

    void updateObat() {
        clearScreen();
        cout << "=== UPDATE OBAT ===\n\n";

        if (daftarObat.empty()) {
            cout << "Tidak ada data obat.\n";
            pauseScreen();
            return;
        }

        int id = getValidInt("Masukkan ID obat yang akan diupdate: ");

        auto it = find_if(daftarObat.begin(), daftarObat.end(), 
                         [id](const Obat& o) { return o.id == id; });

        if (it == daftarObat.end()) {
            cout << "Obat dengan ID " << id << " tidak ditemukan.\n";
            pauseScreen();
            return;
        }

        cout << "\nData saat ini:\n";
        cout << "Nama: " << it->nama << endl;
        cout << "Kategori: " << it->kategori << endl;
        cout << "Harga: " << it->harga << endl;
        cout << "Stok: " << it->stok << endl;
        cout << "Kadaluarsa: " << it->tanggalKadaluarsa << endl;

        cout << "\nMasukkan data baru (kosongkan jika tidak ingin mengubah):\n";

        string input;
        cout << "Nama Obat: ";
        getline(cin, input);
        if (!input.empty()) it->nama = input;

        cout << "Kategori: ";
        getline(cin, input);
        if (!input.empty()) it->kategori = input;

        cout << "Harga (0 untuk tidak mengubah): ";
        getline(cin, input);
        if (!input.empty() && stod(input) != 0) it->harga = stod(input);

        cout << "Stok (-1 untuk tidak mengubah): ";
        getline(cin, input);
        if (!input.empty() && stoi(input) != -1) it->stok = stoi(input);

        cout << "Tanggal Kadaluarsa: ";
        getline(cin, input);
        if (!input.empty()) it->tanggalKadaluarsa = input;

        saveData();
        cout << "\nData obat berhasil diupdate!\n";
        pauseScreen();
    }

    void hapusObat() {
        clearScreen();
        cout << "=== HAPUS OBAT ===\n\n";

        if (daftarObat.empty()) {
            cout << "Tidak ada data obat.\n";
            pauseScreen();
            return;
        }

        int id = getValidInt("Masukkan ID obat yang akan dihapus: ");

        auto it = find_if(daftarObat.begin(), daftarObat.end(), 
                         [id](const Obat& o) { return o.id == id; });

        if (it == daftarObat.end()) {
            cout << "Obat dengan ID " << id << " tidak ditemukan.\n";
            pauseScreen();
            return;
        }

        cout << "\nData yang akan dihapus:\n";
        cout << "Nama: " << it->nama << endl;
        cout << "Kategori: " << it->kategori << endl;

        char konfirmasi;
        cout << "\nApakah Anda yakin ingin menghapus obat ini? (y/n): ";
        cin >> konfirmasi;
        cin.ignore();

        if (konfirmasi == 'y' || konfirmasi == 'Y') {
            daftarObat.erase(it);
            saveData();
            cout << "Obat berhasil dihapus!\n";
        } else {
            cout << "Penghapusan dibatalkan.\n";
        }

        pauseScreen();
    }

    void tampilkanMenu() {
        while (true) {
            clearScreen();
            cout << "=== SISTEM MANAJEMEN APOTEK ===\n\n";
            cout << "1. Tambah Obat\n";
            cout << "2. Lihat Semua Obat\n";
            cout << "3. Cari Obat\n";
            cout << "4. Update Obat\n";
            cout << "5. Hapus Obat\n";
            cout << "6. Keluar\n\n";

            int pilihan = getValidInt("Pilih menu (1-6): ");

            switch (pilihan) {
                case 1:
                    tambahObat();
                    break;
                case 2:
                    lihatSemuaObat();
                    break;
                case 3:
                    cariObat();
                    break;
                case 4:
                    updateObat();
                    break;
                case 5:
                    hapusObat();
                    break;
                case 6:
                    cout << "Terima kasih telah menggunakan sistem ini!\n";
                    return;
                default:
                    cout << "Pilihan tidak valid! Silakan pilih 1-6.\n";
                    pauseScreen();
            }
        }
    }
};

int main() {
    ApotekManager manager;
    manager.tampilkanMenu();
    return 0;
}