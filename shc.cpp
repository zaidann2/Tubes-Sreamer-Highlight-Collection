#include "SHC.h"
#include <iostream>

using namespace std;

void createList(ListStreamer &L) {
    L.head = nullptr;
}

Streamer* createElmStreamer(string idStreamer, string username, string platform, string pengikut) {
    Streamer* newStreamer = new Streamer;
    newStreamer->idStreamer = idStreamer;
    newStreamer->username = username;
    newStreamer->platform = platform;
    newStreamer->jumlahPengikut = pengikut;
    newStreamer->nextStreamer = nullptr;
    newStreamer->firstKlip = nullptr;
    return newStreamer;
}

void insertLastStreamer(ListStreamer &L, Streamer* p) {
    if (p == nullptr) return;
    if (L.head == nullptr) {
        L.head = p;
    } else {
        Streamer* temp = L.head;
        while (temp->nextStreamer != nullptr) {
            temp = temp->nextStreamer;
        }
        temp->nextStreamer = p;
    }
}

Streamer* findStreamer(ListStreamer L, string idStreamer) {
    Streamer* temp = L.head;
    while (temp != nullptr) {
        if (temp->idStreamer == idStreamer) {
            return temp;
        }
        temp = temp->nextStreamer;
    }
    return nullptr;
}

void deleteStreamer(ListStreamer &L, string idStreamer) {
    if (L.head == nullptr) {
        cout << "List streamer kosong." << endl;
        return;
    }

    Streamer* curr = L.head;
    Streamer* prev = nullptr;

    while (curr != nullptr && curr->idStreamer != idStreamer) {
        prev = curr;
        curr = curr->nextStreamer;
    }

    if (curr == nullptr) {
        cout << "Streamer dengan ID '" << idStreamer << "' tidak ditemukan." << endl;
        return;
    }

    Klip* klipCurr = curr->firstKlip;
    while (klipCurr != nullptr) {
        Klip* klipNext = klipCurr->nextKlip;
        delete klipCurr;
        klipCurr = klipNext;
    }

    string namaTerhapus = curr->username;
    if (prev == nullptr) {
        L.head = curr->nextStreamer;
    } else {
        prev->nextStreamer = curr->nextStreamer;
    }

    delete curr;
    cout << "Streamer [" << idStreamer << "] " << namaTerhapus << " beserta seluruh klipnya berhasil dihapus." << endl;
}

void printStreamer(ListStreamer L) {
    Streamer* temp = L.head;
    if (temp == nullptr) {
        cout << "Belum ada data streamer." << endl;
        return;
    }

    int idx = 1;
    while (temp != nullptr) {
        cout << idx << ". [" << temp->idStreamer << "] " << temp->username
             << " | Platform: " << temp->platform
             << " | Pengikut: " << temp->jumlahPengikut << endl;
        temp = temp->nextStreamer;
        idx++;
    }
}

Klip* createElmKlip(string idKlip, string judul, int durasi, int views, int likes) {
    Klip* newKlip = new Klip;
    newKlip->idKlip = idKlip;
    newKlip->judul = judul;
    newKlip->durasi = durasi;
    newKlip->jumlahViews = views;
    newKlip->jumlahLikes = likes;
    newKlip->nextKlip = nullptr;
    return newKlip;
}

void insertLastKlip(Streamer* pStreamer, Klip* pKlip) {
    if (pStreamer == nullptr || pKlip == nullptr) return;
    if (pStreamer->firstKlip == nullptr) {
        pStreamer->firstKlip = pKlip;
    } else {
        Klip* temp = pStreamer->firstKlip;
        while (temp->nextKlip != nullptr) {
            temp = temp->nextKlip;
        }
        temp->nextKlip = pKlip;
    }
}

Klip* findKlip(Streamer* pStreamer, string idKlip) {
    if (pStreamer == nullptr) return nullptr;
    Klip* temp = pStreamer->firstKlip;
    while (temp != nullptr) {
        if (temp->idKlip == idKlip) {
            return temp;
        }
        temp = temp->nextKlip;
    }
    return nullptr;
}

void deleteKlip(Streamer* pStreamer, string idKlip) {
    if (pStreamer == nullptr || pStreamer->firstKlip == nullptr) {
        cout << "Tidak ada klip untuk dihapus pada streamer ini." << endl;
        return;
    }

    Klip* curr = pStreamer->firstKlip;
    Klip* prev = nullptr;

    while (curr != nullptr && curr->idKlip != idKlip) {
        prev = curr;
        curr = curr->nextKlip;
    }

    if (curr == nullptr) {
        cout << "Klip dengan ID '" << idKlip << "' tidak ditemukan." << endl;
        return;
    }

    string judulTerhapus = curr->judul;
    if (prev == nullptr) {
        pStreamer->firstKlip = curr->nextKlip;
    } else {
        prev->nextKlip = curr->nextKlip;
    }

    delete curr;
    cout << "Klip [" << idKlip << "] '" << judulTerhapus << "' berhasil dihapus." << endl;
}

void printKlip(Streamer* pStreamer) {
    if (pStreamer == nullptr) {
        cout << "Streamer tidak valid." << endl;
        return;
    }

    cout << "Klip milik [" << pStreamer->idStreamer << "] " << pStreamer->username << ":" << endl;
    Klip* pKlip = pStreamer->firstKlip;
    if (pKlip == nullptr) {
        cout << "  - Belum ada klip yang diunggah." << endl;
        return;
    }

    int noKlip = 1;
    while (pKlip != nullptr) {
        cout << "  " << noKlip << ". [" << pKlip->idKlip << "] " << pKlip->judul
             << " | Durasi: " << pKlip->durasi << "s"
             << " | Views: " << pKlip->jumlahViews
             << " | Likes: " << pKlip->jumlahLikes << endl;
        pKlip = pKlip->nextKlip;
        noKlip++;
    }
}

void printAll(ListStreamer L) {
    Streamer* pStreamer = L.head;
    if (pStreamer == nullptr) {
        cout << "Belum ada data streamer." << endl;
        return;
    }

    int noStreamer = 1;
    while (pStreamer != nullptr) {
        cout << "----------------------------------------" << endl;
        cout << noStreamer << ". Streamer : [" << pStreamer->idStreamer << "] " << pStreamer->username << endl;
        cout << "   Platform : " << pStreamer->platform << endl;
        cout << "   Pengikut : " << pStreamer->jumlahPengikut << endl;
        cout << "   Daftar Klip Highlight:" << endl;

        Klip* pKlip = pStreamer->firstKlip;
        if (pKlip == nullptr) {
            cout << "   - Belum ada klip yang diunggah." << endl;
        } else {
            int noKlip = 1;
            while (pKlip != nullptr) {
                cout << "     " << noKlip << ". [" << pKlip->idKlip << "] " << pKlip->judul
                     << " | Durasi: " << pKlip->durasi << "s"
                     << " | Views: " << pKlip->jumlahViews
                     << " | Likes: " << pKlip->jumlahLikes << endl;
                pKlip = pKlip->nextKlip;
                noKlip++;
            }
        }
        pStreamer = pStreamer->nextStreamer;
        noStreamer++;
    }
    cout << "----------------------------------------" << endl;
}

void seedDummyData(ListStreamer &L) {
    Streamer* s1 = createElmStreamer("S01", "Windah Basudara", "YouTube", "14.2 Juta");
    Streamer* s2 = createElmStreamer("S02", "MiawAug", "YouTube", "22.1 Juta");
    Streamer* s3 = createElmStreamer("S03", "Jess No Limit", "YouTube", "50.4 Juta");

    insertLastStreamer(L, s1);
    insertLastStreamer(L, s2);
    insertLastStreamer(L, s3);

    insertLastKlip(s1, createElmKlip("K01", "Tamat Garapan Game Horror Tersulit", 145, 850000, 92000));
    insertLastKlip(s1, createElmKlip("K02", "Teriakan Legend Jumpscare", 42, 1200000, 145000));

    insertLastKlip(s2, createElmKlip("K03", "Nostalgia Game PS1 Klasik", 210, 430000, 38000));
    insertLastKlip(s2, createElmKlip("K04", "Ngebut Tamatin Game Indie", 180, 310000, 29000));

    insertLastKlip(s3, createElmKlip("K05", "Epic Comeback 1 HP", 65, 670000, 74000));
}
