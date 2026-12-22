#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Anggota {
    string idAnggota;
    string nama;
    int usia;
    string statusMember;
};

typedef Anggota infotypeChild;
typedef struct elmChild *adrChild;

struct elmChild {
    infotypeChild info;
    adrChild next;
};

struct ListChild {
    adrChild first;
};

typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    adrChild child;
    adrRelasi next;
};

struct JadwalLatihan {
    string idJadwal;
    string namaKelas;
    int kuotaMaks;
    int biayaSesi;
};

typedef JadwalLatihan infotypeParent;
typedef struct elmParent *adrParent;

struct elmParent {
    infotypeParent info;
    adrParent next;
    adrRelasi firstRelasi;
};

struct ListParent {
    adrParent first;
};

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);

adrParent alokasiParent(infotypeParent data);
adrChild alokasiChild(infotypeChild data);
adrRelasi alokasiRelasi(adrChild C);

void insertParent(ListParent &LP, adrParent P);
void insertChild(ListChild &LC, adrChild C);
void insertRelasi(ListParent &LP, ListChild LC, string idJadwal, string idAnggota);
adrParent findParent(ListParent LP, string idJadwal);
adrChild findChild(ListChild LC, string idAnggota);
void showAllParent(ListParent LP);
void showAllChild(ListChild LC);
void showParentWithChild(ListParent LP);

void deleteParent(ListParent &LP, string idJadwal);
void deleteChild(ListParent &LP, ListChild &LC, string idAnggota);
void deleteRelasi(ListParent &LP, string idJadwal, string idAnggota);
adrRelasi findRelasi(ListParent LP, string idJadwal, string idAnggota);
void showChildFromParent(ListParent LP, string idJadwal);
void showParentFromChild(ListParent LP, ListChild LC, string idAnggota);
void countRelasiPerParent(ListParent LP);
int countRelasiOfChild(ListParent LP, string idAnggota);

void showChildWithParent(ListParent LP, ListChild LC);
int countChildWithoutRelasi(ListParent LP, ListChild LC);
void editRelasi(ListParent &LP, ListChild LC, string idJadwal,
                string idAnggotaLama, string idAnggotaBaru);

#endif // MLL_H_INCLUDED
