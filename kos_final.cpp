#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Penghuni {
    string nama;
    string kamar;
    int umur;
};

Penghuni dataKos[100];
int jumlah = 0;

string toLower(string teks) {
    for (int i = 0; i < teks.length(); i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] + 32;
        }
    }
    return teks;
}

bool kamarSudahAda(string kamar) {
    Penghuni* ptr = dataKos;

    for (int i = 0; i < jumlah; i++) {
        if ((*ptr).kamar == kamar) {
            return true;
        }
        ptr++;
    }
    return false;
}

int muatData() {
    ifstream file("data_kos.txt");
    if (!file) return 0;

    Penghuni* ptr = dataKos;
    jumlah = 0;

    while (getline(file, (*ptr).nama)) {
        getline(file, (*ptr).kamar);
        file >> (*ptr).umur;
        file.ignore();

        ptr++;
        jumlah++;
    }

    file.close();
    return 0;
}

int simpanData() {
    ofstream file("data_kos.txt");
    Penghuni* ptr = dataKos;

    for (int i = 0; i < jumlah; i++) {
        file << (*ptr).nama << endl;
        file << (*ptr).kamar << endl;
        file << (*ptr).umur << endl;
        ptr++;
    }

    file.close();
    return 0;
}

int tambahPenghuni() {
    if (jumlah >= 100) {
        cout << "Data penuh!\n";
        return 0;
    }

    cin.ignore();
    Penghuni* ptr = dataKos + jumlah;
    string kamarBaru;

    cout << "\n--- Tambah Penghuni ---\n";
    cout << "Nama     : ";
    getline(cin, (*ptr).nama);

    cout << "No Kamar : ";
    getline(cin, kamarBaru);

    if (kamarSudahAda(kamarBaru)) {
        cout << "Kamar sudah ditempati!\n";
        return 0;
    }

    (*ptr).kamar = kamarBaru;

    cout << "Umur     : ";
    cin >> (*ptr).umur;

    jumlah++;
    simpanData();
    cout << "Data berhasil ditambahkan!\n";
    return 0;
}

int tampilkanPenghuni() {
    cout << "\n--- Daftar Penghuni ---\n";

    if (jumlah == 0) {
        cout << "Belum ada data.\n";
        return 0;
    }

    Penghuni* ptr = dataKos;

    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". "
             << (*ptr).nama
             << " | Kamar: " << (*ptr).kamar
             << " | Umur: " << (*ptr).umur << endl;
        ptr++;
    }
    return 0;
}

int cariPenghuni() {
    cin.ignore();
    string target;

    cout << "\nMasukkan nama yang dicari: ";
    getline(cin, target);

    target = toLower(target);
    Penghuni* ptr = dataKos;

    for (int i = 0; i < jumlah; i++) {
        if (toLower((*ptr).nama) == target) {
            cout << "\nDitemukan!\n";
            cout << "Nama  : " << (*ptr).nama << endl;
            cout << "Kamar : " << (*ptr).kamar << endl;
            cout << "Umur  : " << (*ptr).umur << endl;
            return 0;
        }
        ptr++;
    }

    cout << "Data tidak ditemukan.\n";
    return 0;
}

int hapusPenghuni() {
    cin.ignore();
    string target;

    cout << "\nMasukkan nama yang akan dihapus: ";
    getline(cin, target);

    target = toLower(target);
    Penghuni* ptr = dataKos;

    for (int i = 0; i < jumlah; i++) {
        if (toLower((*ptr).nama) == target) {
            Penghuni* geser = ptr;

            for (int j = i; j < jumlah - 1; j++) {
                *geser = *(geser + 1);
                geser++;
            }

            jumlah--;
            simpanData();
            cout << "Data berhasil dihapus!\n";
            return 0;
        }
        ptr++;
    }

    cout << "Data tidak ditemukan.\n";
    return 0;
}

int menu() {
    string pilih;

    cout << "\n====== SISTEM PENGHUNI KOS ======\n";
    cout << "1. Tambah Penghuni\n";
    cout << "2. Tampilkan Semua\n";
    cout << "3. Cari Penghuni\n";
    cout << "4. Hapus Penghuni\n";
    cout << "5. Keluar\n";
    cout << "Pilih menu: ";
    cin >> pilih;

    if (pilih == "1") tambahPenghuni();
    else if (pilih == "2") tampilkanPenghuni();
    else if (pilih == "3") cariPenghuni();
    else if (pilih == "4") hapusPenghuni();
    else if (pilih == "5") {
        cout << "Program selesai.\n";
        return 0;
    }
    else cout << "Pilihan tidak valid!\n";

    return menu();
}

int main() {
    muatData();
    menu();
    return 0;
}

