#include "mll.h"

void createListParent(ListParent &LP) {
    LP.first = nullptr;
}

void createListChild(ListChild &LC) {
    LC.first = nullptr;
}

adrParent alokasiParent(infotypeParent data) {
    adrParent P = new elmParent;
    P->info = data;
    P->next = nullptr;
    P->firstRelasi = nullptr;
    return P;
}

adrChild alokasiChild(infotypeChild data) {
    adrChild C = new elmChild;
    C->info = data;
    C->next = nullptr;
    return C;
}

adrRelasi alokasiRelasi(adrChild C) {
    adrRelasi R = new elmRelasi;
    R->child = C;
    R->next = nullptr;
    return R;
}

void insertParent(ListParent &LP, adrParent P) {
    if (LP.first == nullptr) {
        LP.first = P;
    } else {
        adrParent Q = LP.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertChild(ListChild &LC, adrChild C) {
    if (LC.first == nullptr) {
        LC.first = C;
    } else {
        adrChild Q = LC.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrParent findParent(ListParent LP, string idJadwal) {
    adrParent P = LP.first;
    while (P != nullptr) {
        if (P->info.idJadwal == idJadwal) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

adrChild findChild(ListChild LC, string idAnggota) {
    adrChild C = LC.first;
    while (C != nullptr) {
        if (C->info.idAnggota == idAnggota) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

void insertRelasi(ListParent &LP, ListChild LC, string idJadwal, string idAnggota) {
    adrParent P = findParent(LP, idJadwal);
    adrChild C = findChild(LC, idAnggota);

    if (P == nullptr) {
        cout << "[Gagal] ID Jadwal '" << idJadwal << "' tidak ditemukan.\n";
        return;
    }
    if (C == nullptr) {
        cout << "[Gagal] ID Anggota '" << idAnggota << "' tidak ditemukan.\n";
        return;
    }

    int jumlahPeserta = 0;
    adrRelasi cek = P->firstRelasi;
    while (cek != nullptr) {
        if (cek->child == C) {
            cout << "[Gagal] Anggota " << C->info.nama << " sudah terdaftar di kelas ini.\n";
            return;
        }
        jumlahPeserta++;
        cek = cek->next;
    }

    if (jumlahPeserta >= P->info.kuotaMaks) {
        cout << "[Gagal] Kuota kelas " << P->info.namaKelas << " sudah penuh.\n";
        return;
    }

    adrRelasi R = alokasiRelasi(C);
    if (P->firstRelasi == nullptr) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = R;
    }
    cout << "[Berhasil] " << C->info.nama << " terdaftar ke jadwal "
         << P->info.namaKelas << ".\n";
}

void showAllParent(ListParent LP) {
    cout << "\n=== DAFTAR JADWAL LATIHAN (PARENT) ===\n";
    if (LP.first == nullptr) {
        cout << "Belum ada data jadwal latihan.\n";
        return;
    }
    adrParent P = LP.first;
    int no = 1;
    while (P != nullptr) {
        cout << no++ << ". [" << P->info.idJadwal << "] " << P->info.namaKelas
             << " | Kuota: " << P->info.kuotaMaks
             << " | Biaya: Rp" << P->info.biayaSesi << "\n";
        P = P->next;
    }
}

void showAllChild(ListChild LC) {
    cout << "\n=== DAFTAR ANGGOTA GYM (CHILD) ===\n";
    if (LC.first == nullptr) {
        cout << "Belum ada data anggota.\n";
        return;
    }
    adrChild C = LC.first;
    int no = 1;
    while (C != nullptr) {
        cout << no++ << ". [" << C->info.idAnggota << "] " << C->info.nama
             << " | Usia: " << C->info.usia << " thn"
             << " | Status: " << C->info.statusMember << "\n";
        C = C->next;
    }
}

void showParentWithChild(ListParent LP) {
    cout << "\n=== JADWAL LATIHAN & PESERTA TERDAFTAR ===\n";
    if (LP.first == nullptr) {
        cout << "Belum ada data jadwal latihan.\n";
        return;
    }
    adrParent P = LP.first;
    while (P != nullptr) {
        cout << "\nJadwal : [" << P->info.idJadwal << "] " << P->info.namaKelas
             << " (Kuota Maks: " << P->info.kuotaMaks << ")\n";
        adrRelasi R = P->firstRelasi;
        if (R == nullptr) {
            cout << "   -> Belum ada anggota yang mendaftar.\n";
        } else {
            int no = 1;
            while (R != nullptr) {
                cout << "   " << no++ << ". " << R->child->info.nama
                     << " (" << R->child->info.idAnggota << " - "
                     << R->child->info.statusMember << ")\n";
                R = R->next;
            }
        }
        P = P->next;
    }
}

void deleteParent(ListParent &LP, string idJadwal) {
    adrParent P = LP.first;
    adrParent prev = nullptr;

    while (P != nullptr && P->info.idJadwal != idJadwal) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "[Gagal] ID Jadwal '" << idJadwal << "' tidak ditemukan.\n";
        return;
    }

    adrRelasi R = P->firstRelasi;
    while (R != nullptr) {
        adrRelasi tempR = R;
        R = R->next;
        delete tempR;
    }
    P->firstRelasi = nullptr;

    if (prev == nullptr) {
        LP.first = P->next;
    } else {
        prev->next = P->next;
    }
    cout << "[Berhasil] Jadwal '" << P->info.namaKelas
         << "' beserta seluruh relasinya telah dihapus.\n";
    delete P;
}

void deleteChild(ListParent &LP, ListChild &LC, string idAnggota) {
    adrChild C = LC.first;
    adrChild prevC = nullptr;

    while (C != nullptr && C->info.idAnggota != idAnggota) {
        prevC = C;
        C = C->next;
    }

    if (C == nullptr) {
        cout << "[Gagal] ID Anggota '" << idAnggota << "' tidak ditemukan.\n";
        return;
    }

    adrParent P = LP.first;
    while (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        adrRelasi prevR = nullptr;
        while (R != nullptr) {
            if (R->child == C) {
                adrRelasi hapusR = R;
                if (prevR == nullptr) {
                    P->firstRelasi = R->next;
                    R = P->firstRelasi;
                } else {
                    prevR->next = R->next;
                    R = prevR->next;
                }
                delete hapusR;
            } else {
                prevR = R;
                R = R->next;
            }
        }
        P = P->next;
    }

    if (prevC == nullptr) {
        LC.first = C->next;
    } else {
        prevC->next = C->next;
    }
    cout << "[Berhasil] Anggota '" << C->info.nama
         << "' beserta seluruh relasinya telah dihapus.\n";
    delete C;
}

void deleteRelasi(ListParent &LP, string idJadwal, string idAnggota) {
    adrParent P = findParent(LP, idJadwal);
    if (P == nullptr) {
        cout << "[Gagal] ID Jadwal '" << idJadwal << "' tidak ditemukan.\n";
        return;
    }

    adrRelasi R = P->firstRelasi;
    adrRelasi prevR = nullptr;
    while (R != nullptr && R->child->info.idAnggota != idAnggota) {
        prevR = R;
        R = R->next;
    }

    if (R == nullptr) {
        cout << "[Gagal] Anggota '" << idAnggota
             << "' tidak terdaftar pada jadwal '" << P->info.namaKelas << "'.\n";
        return;
    }

    if (prevR == nullptr) {
        P->firstRelasi = R->next;
    } else {
        prevR->next = R->next;
    }
    cout << "[Berhasil] Pendaftaran " << R->child->info.nama
         << " pada jadwal " << P->info.namaKelas << " dibatalkan.\n";
    delete R;
}

adrRelasi findRelasi(ListParent LP, string idJadwal, string idAnggota) {
    adrParent P = findParent(LP, idJadwal);
    if (P == nullptr) {
        return nullptr;
    }
    adrRelasi R = P->firstRelasi;
    while (R != nullptr) {
        if (R->child->info.idAnggota == idAnggota) {
            return R;
        }
        R = R->next;
    }
    return nullptr;
}

void showChildFromParent(ListParent LP, string idJadwal) {
    adrParent P = findParent(LP, idJadwal);
    if (P == nullptr) {
        cout << "[Gagal] ID Jadwal '" << idJadwal << "' tidak ditemukan.\n";
        return;
    }

    cout << "\n=== PESERTA PADA JADWAL: [" << P->info.idJadwal << "] "
         << P->info.namaKelas << " ===\n";
    adrRelasi R = P->firstRelasi;
    if (R == nullptr) {
        cout << "Belum ada anggota yang terdaftar pada jadwal ini.\n";
        return;
    }
    int no = 1;
    while (R != nullptr) {
        cout << no++ << ". [" << R->child->info.idAnggota << "] " << R->child->info.nama
             << " | Usia: " << R->child->info.usia
             << " | Status: " << R->child->info.statusMember << "\n";
        R = R->next;
    }
}

void showParentFromChild(ListParent LP, ListChild LC, string idAnggota) {
    adrChild C = findChild(LC, idAnggota);
    if (C == nullptr) {
        cout << "[Gagal] ID Anggota '" << idAnggota << "' tidak ditemukan.\n";
        return;
    }

    cout << "\n=== JADWAL LATIHAN YANG DIIKUTI: [" << C->info.idAnggota << "] "
         << C->info.nama << " ===\n";
    adrParent P = LP.first;
    bool found = false;
    int no = 1;
    while (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            if (R->child == C) {
                cout << no++ << ". [" << P->info.idJadwal << "] " << P->info.namaKelas
                     << " | Biaya: Rp" << P->info.biayaSesi << "\n";
                found = true;
                break;
            }
            R = R->next;
        }
        P = P->next;
    }

    if (!found) {
        cout << "Anggota ini belum mendaftar pada jadwal latihan mana pun.\n";
    }
}

void countRelasiPerParent(ListParent LP) {
    cout << "\n=== JUMLAH PESERTA SETIAP JADWAL LATIHAN ===\n";
    if (LP.first == nullptr) {
        cout << "Belum ada data jadwal latihan.\n";
        return;
    }
    adrParent P = LP.first;
    int no = 1;
    while (P != nullptr) {
        int jumlah = 0;
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            jumlah++;
            R = R->next;
        }
        cout << no++ << ". [" << P->info.idJadwal << "] " << P->info.namaKelas
             << " : " << jumlah << " / " << P->info.kuotaMaks << " peserta\n";
        P = P->next;
    }
}

int countRelasiOfChild(ListParent LP, string idAnggota) {
    int jumlah = 0;
    adrParent P = LP.first;
    while (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            if (R->child->info.idAnggota == idAnggota) {
                jumlah++;
            }
            R = R->next;
        }
        P = P->next;
    }
    return jumlah;
}

void showChildWithParent(ListParent LP, ListChild LC) {
    cout << "\n=== ANGGOTA GYM & JADWAL LATIHAN YANG DIIKUTI ===\n";
    if (LC.first == nullptr) {
        cout << "Belum ada data anggota.\n";
        return;
    }
    adrChild C = LC.first;
    while (C != nullptr) {
        cout << "\nAnggota : [" << C->info.idAnggota << "] " << C->info.nama
             << " (Usia: " << C->info.usia << " thn | Status: "
             << C->info.statusMember << ")\n";
        adrParent P = LP.first;
        bool adaJadwal = false;
        int no = 1;
        while (P != nullptr) {
            adrRelasi R = P->firstRelasi;
            while (R != nullptr) {
                if (R->child == C) {
                    cout << "   " << no++ << ". [" << P->info.idJadwal << "] "
                         << P->info.namaKelas << " (Biaya: Rp" << P->info.biayaSesi << ")\n";
                    adaJadwal = true;
                    break;
                }
                R = R->next;
            }
            P = P->next;
        }
        if (!adaJadwal) {
            cout << "   -> Belum mendaftar pada jadwal latihan mana pun.\n";
        }
        C = C->next;
    }
}

int countChildWithoutRelasi(ListParent LP, ListChild LC) {
    int jumlah = 0;
    adrChild C = LC.first;
    while (C != nullptr) {
        bool punyaRelasi = false;
        adrParent P = LP.first;
        while (P != nullptr && !punyaRelasi) {
            adrRelasi R = P->firstRelasi;
            while (R != nullptr) {
                if (R->child == C) {
                    punyaRelasi = true;
                    break;
                }
                R = R->next;
            }
            P = P->next;
        }
        if (!punyaRelasi) {
            jumlah++;
        }
        C = C->next;
    }
    return jumlah;
}

void editRelasi(ListParent &LP, ListChild LC, string idJadwal,
                string idAnggotaLama, string idAnggotaBaru) {
    adrParent P = findParent(LP, idJadwal);
    if (P == nullptr) {
        cout << "[Gagal] ID Jadwal '" << idJadwal << "' tidak ditemukan.\n";
        return;
    }

    adrChild oldC = findChild(LC, idAnggotaLama);
    if (oldC == nullptr) {
        cout << "[Gagal] ID Anggota lama '" << idAnggotaLama << "' tidak ditemukan.\n";
        return;
    }

    adrChild newC = findChild(LC, idAnggotaBaru);
    if (newC == nullptr) {
        cout << "[Gagal] ID Anggota baru '" << idAnggotaBaru << "' tidak ditemukan.\n";
        return;
    }

    if (oldC == newC) {
        cout << "[Gagal] Anggota lama dan anggota baru tidak boleh sama.\n";
        return;
    }

    adrRelasi R = P->firstRelasi;
    while (R != nullptr && R->child != oldC) {
        R = R->next;
    }
    if (R == nullptr) {
        cout << "[Gagal] Anggota '" << oldC->info.nama << "' tidak terdaftar pada jadwal '"
             << P->info.namaKelas << "'.\n";
        return;
    }

    adrRelasi cek = P->firstRelasi;
    while (cek != nullptr) {
        if (cek->child == newC) {
            cout << "[Gagal] Anggota '" << newC->info.nama << "' sudah terdaftar pada jadwal '"
                 << P->info.namaKelas << "'.\n";
            return;
        }
        cek = cek->next;
    }

    R->child = newC;
    cout << "[Berhasil] Peserta pada jadwal '" << P->info.namaKelas << "' diganti dari "
         << oldC->info.nama << " (" << oldC->info.idAnggota << ") menjadi "
         << newC->info.nama << " (" << newC->info.idAnggota << ").\n";
}
