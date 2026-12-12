#ifndef TRANSPORTASI_H_INCLUDED
#define TRANSPORTASI_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Angkutan {
    string kodeAngkutan;
    string namaAngkutan;
};
struct Daerah {
    string kodeDaerah;
    string namaDaerah;
};

typedef struct elmAngkutan *adrAngkutan;
typedef struct elmDaerah *adrDaerah;
typedef struct elmRelasi *adrRelasi;

struct elmAngkutan {
    Angkutan info;
    adrAngkutan next;
};
struct elmDaerah {
    Daerah info;
    adrDaerah next;
    adrDaerah prev;
};
struct elmRelasi {
    adrAngkutan parent;
    adrDaerah child;
    adrRelasi next;
};

struct ListAngkutan { adrAngkutan first; };
struct ListDaerah { adrDaerah first, last; };
struct ListRelasi { adrRelasi first; };

// Operasi list angkutan (Parent - SLL)
void createListAngkutan(ListAngkutan &L);
adrAngkutan createElmAngkutan(Angkutan x);
void insertFirstAngkutan(ListAngkutan &L, adrAngkutan P);
adrAngkutan findAngkutan(ListAngkutan L, string kode);
void showAngkutan(ListAngkutan L);
bool hapusAngkutan(ListAngkutan &LA, ListRelasi &LR, string kode);
void showSemuaData(ListAngkutan LA, ListRelasi LR);
void showDaerahDariAngkutan(adrAngkutan P, ListRelasi LR);

// Operasi list daerah (Child - DLL)
void createListDaerah(ListDaerah &L);
adrDaerah createElmDaerah(Daerah x);
void insertLastDaerah(ListDaerah &L, adrDaerah P);
adrDaerah findDaerah(ListDaerah L, string kode);
void showDaerah(ListDaerah L);
bool hapusDaerah(ListDaerah &LD, ListRelasi &LR, string kode);
void showAngkutanDariDaerah(adrDaerah P, ListRelasi LR);
int hitungAngkutan(adrDaerah P, ListRelasi LR);
void analisisTransportasi(ListDaerah LD, ListRelasi LR);

// Operasi list relasi (SLL terpisah - Model 3)
void createListRelasi(ListRelasi &L);
adrRelasi createElmRelasi(adrAngkutan P, adrDaerah Q);
adrRelasi findRelasi(ListRelasi L, adrAngkutan P, adrDaerah Q);
void insertTerurutRelasi(ListRelasi &L, adrRelasi P);
bool tambahRelasi(ListRelasi &L, adrAngkutan P, adrDaerah Q);
void hapusRelasiParent(ListRelasi &L, adrAngkutan P);
void hapusRelasiChild(ListRelasi &L, adrDaerah P);
void hapusSemuaRelasi(ListRelasi &L);

#endif
