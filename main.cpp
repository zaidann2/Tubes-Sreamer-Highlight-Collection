#include "SHC.h"
#include <iostream>

using namespace std;

int main() {
    ListStreamer L;
    createList(L);
    seedDummyData(L);

    int pilihan;
    do {
        cout << "\n=== STREAMER HIGHLIGHT COLLECTION (MLL) ===" << endl;
        cout << "1. Tambah Streamer" << endl;
        cout << "2. Cari Streamer (berdasarkan ID)" << endl;
        cout << "3. Hapus Streamer (berdasarkan ID)" << endl;
        cout << "4. Tambah Klip ke Streamer" << endl;
        cout << "5. Cari Klip pada Streamer (berdasarkan ID)" << endl;
        cout << "6. Hapus Klip dari Streamer (berdasarkan ID)" << endl;
        cout << "7. Tampilkan Daftar Streamer" << endl;
        cout << "8. Tampilkan Klip milik Streamer" << endl;
        cout << "9. Tampilkan Semua Data (printAll)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            string idStreamer, username, platform, pengikut;
            cout << "ID Streamer (contoh S04): ";
            getline(cin, idStreamer);
            if (findStreamer(L, idStreamer) != nullptr) {
                cout << "Gagal: ID Streamer '" << idStreamer << "' sudah digunakan." << endl;
            } else {
                cout << "Username Streamer: ";
                getline(cin, username);
                cout << "Platform: ";
                getline(cin, platform);
                cout << "Jumlah Pengikut (contoh 1.5 Juta): ";
                getline(cin, pengikut);
                insertLastStreamer(L, createElmStreamer(idStreamer, username, platform, pengikut));
                cout << "Streamer berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            string idStreamer;
            cout << "Masukkan ID Streamer yang dicari: ";
            getline(cin, idStreamer);
            Streamer* hasil = findStreamer(L, idStreamer);
            if (hasil != nullptr) {
                cout << "Ditemukan -> [" << hasil->idStreamer << "] " << hasil->username
                     << " | Platform: " << hasil->platform
                     << " | Pengikut: " << hasil->jumlahPengikut << endl;
            } else {
                cout << "Streamer tidak ditemukan." << endl;
            }
        } else if (pilihan == 3) {
            string idStreamer;
            cout << "Masukkan ID Streamer yang ingin dihapus: ";
            getline(cin, idStreamer);
            deleteStreamer(L, idStreamer);
        } else if (pilihan == 4) {
            string idStreamer, idKlip, judul;
            int durasi, views, likes;
            cout << "Masukkan ID Streamer tujuan: ";
            getline(cin, idStreamer);
            Streamer* target = findStreamer(L, idStreamer);
            if (target == nullptr) {
                cout << "Streamer tidak ditemukan." << endl;
            } else {
                cout << "ID Klip (contoh K06): ";
                getline(cin, idKlip);
                if (findKlip(target, idKlip) != nullptr) {
                    cout << "Gagal: ID Klip '" << idKlip << "' sudah ada pada streamer ini." << endl;
                } else {
                    cout << "Judul Klip: ";
                    getline(cin, judul);
                    cout << "Durasi (detik): ";
                    cin >> durasi;
                    cout << "Jumlah Views: ";
                    cin >> views;
                    cout << "Jumlah Likes: ";
                    cin >> likes;
                    cin.ignore();
                    insertLastKlip(target, createElmKlip(idKlip, judul, durasi, views, likes));
                    cout << "Klip berhasil ditambahkan ke [" << idStreamer << "] " << target->username << "." << endl;
                }
            }
        } else if (pilihan == 5) {
            string idStreamer, idKlip;
            cout << "Masukkan ID Streamer: ";
            getline(cin, idStreamer);
            Streamer* target = findStreamer(L, idStreamer);
            if (target == nullptr) {
                cout << "Streamer tidak ditemukan." << endl;
            } else {
                cout << "Masukkan ID Klip yang dicari: ";
                getline(cin, idKlip);
                Klip* k = findKlip(target, idKlip);
                if (k != nullptr) {
                    cout << "Ditemukan -> [" << k->idKlip << "] " << k->judul
                         << " | Durasi: " << k->durasi << "s"
                         << " | Views: " << k->jumlahViews
                         << " | Likes: " << k->jumlahLikes << endl;
                } else {
                    cout << "Klip tidak ditemukan pada streamer tersebut." << endl;
                }
            }
        } else if (pilihan == 6) {
            string idStreamer, idKlip;
            cout << "Masukkan ID Streamer: ";
            getline(cin, idStreamer);
            Streamer* target = findStreamer(L, idStreamer);
            if (target == nullptr) {
                cout << "Streamer tidak ditemukan." << endl;
            } else {
                cout << "Masukkan ID Klip yang ingin dihapus: ";
                getline(cin, idKlip);
                deleteKlip(target, idKlip);
            }
        } else if (pilihan == 7) {
            printStreamer(L);
        } else if (pilihan == 8) {
            string idStreamer;
            cout << "Masukkan ID Streamer: ";
            getline(cin, idStreamer);
            Streamer* target = findStreamer(L, idStreamer);
            if (target == nullptr) {
                cout << "Streamer tidak ditemukan." << endl;
            } else {
                printKlip(target);
            }
        } else if (pilihan == 9) {
            printAll(L);
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
