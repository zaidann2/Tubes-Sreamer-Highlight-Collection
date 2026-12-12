#ifndef SHC_H
#define SHC_H

#include <string>

using namespace std;

struct Klip {
    string idKlip;
    string judul;
    int durasi;
    int jumlahViews;
    int jumlahLikes;
    Klip* nextKlip;
};

struct Streamer {
    string idStreamer;
    string username;
    string platform;
    string jumlahPengikut;
    Streamer* nextStreamer;
    Klip* firstKlip;
};

struct ListStreamer {
    Streamer* head;
};

void createList(ListStreamer &L);

Streamer* createElmStreamer(string idStreamer, string username, string platform, string pengikut);
void insertLastStreamer(ListStreamer &L, Streamer* p);
Streamer* findStreamer(ListStreamer L, string idStreamer);
void deleteStreamer(ListStreamer &L, string idStreamer);
void printStreamer(ListStreamer L);

Klip* createElmKlip(string idKlip, string judul, int durasi, int views, int likes);
void insertLastKlip(Streamer* pStreamer, Klip* pKlip);
Klip* findKlip(Streamer* pStreamer, string idKlip);
void deleteKlip(Streamer* pStreamer, string idKlip);
void printKlip(Streamer* pStreamer);

void printAll(ListStreamer L);
void seedDummyData(ListStreamer &L);

#endif
