#include "mll.h"

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    insertParent(LP, alokasiParent({"J01", "Yoga Pagi", 10, 50000}));
    insertParent(LP, alokasiParent({"J02", "HIIT Cardio", 8, 75000}));
    insertParent(LP, alokasiParent({"J03", "Zumba Sore", 12, 60000}));

    insertChild(LC, alokasiChild({"A01", "Raka", 20, "Gold"}));
    insertChild(LC, alokasiChild({"A02", "Nadia", 21, "Platinum"}));
    insertChild(LC, alokasiChild({"A03", "Dimas", 19, "Reguler"}));

    insertRelasi(LP, LC, "J01", "A01");
    insertRelasi(LP, LC, "J01", "A02");
    insertRelasi(LP, LC, "J02", "A01");

    int pilihan;
    do {
        cout << "\n======================================================\n";
        cout << " SISTEM JADWAL LATIHAN & ANGGOTA GYM (FINAL - 100%)\n";
        cout << "======================================================\n";
        cout << "1.  Tambah Jadwal Latihan (Insert Parent)\n";
        cout << "2.  Tambah Anggota Gym (Insert Child)\n";
        cout << "3.  Daftarkan Anggota ke Jadwal (Insert Relasi)\n";
        cout << "4.  Cari Jadwal Latihan (Find Parent)\n";
        cout << "5.  Cari Anggota Gym (Find Child)\n";
        cout << "6.  Cek Pendaftaran Anggota di Jadwal (Find Relasi)\n";
        cout << "7.  Tampilkan Semua Jadwal (Show All Parent)\n";
        cout << "8.  Tampilkan Semua Anggota (Show All Child)\n";
        cout << "9.  Tampilkan Semua Jadwal & Peserta (Parent -> Child)\n";
        cout << "10. Tampilkan Peserta dari Jadwal Tertentu\n";
        cout << "11. Tampilkan Jadwal dari Anggota Tertentu\n";
        cout << "12. Hitung Jumlah Peserta per Jadwal\n";
        cout << "13. Hitung Jumlah Jadwal yang Diikuti Anggota\n";
        cout << "14. Hapus Jadwal Latihan (Delete Parent)\n";
        cout << "15. Hapus Anggota Gym (Delete Child)\n";
        cout << "16. Batalkan Pendaftaran Anggota (Delete Relasi)\n";
        cout << "17. Tampilkan Semua Anggota & Jadwalnya (Child -> Parent)\n";
        cout << "18. Hitung Jumlah Anggota Tanpa Jadwal\n";
        cout << "19. Edit Relasi / Ganti Anggota di Jadwal\n";
        cout << "0.  Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            infotypeParent data;
            cout << "ID Jadwal     : "; getline(cin, data.idJadwal);
            if (findParent(LP, data.idJadwal) != nullptr) {
                cout << "[Gagal] ID Jadwal '" << data.idJadwal << "' sudah digunakan.\n";
                continue;
            }
            cout << "Nama Kelas    : "; getline(cin, data.namaKelas);
            cout << "Kuota Maks    : "; cin >> data.kuotaMaks;
            cout << "Biaya per Sesi: "; cin >> data.biayaSesi;
            cin.ignore();
            insertParent(LP, alokasiParent(data));
            cout << "[Berhasil] Jadwal ditambahkan.\n";

        } else if (pilihan == 2) {
            infotypeChild data;
            cout << "ID Anggota    : "; getline(cin, data.idAnggota);
            if (findChild(LC, data.idAnggota) != nullptr) {
                cout << "[Gagal] ID Anggota '" << data.idAnggota << "' sudah digunakan.\n";
                continue;
            }
            cout << "Nama Lengkap  : "; getline(cin, data.nama);
            cout << "Usia          : "; cin >> data.usia;
            cin.ignore();
            cout << "Status Member : "; getline(cin, data.statusMember);
            insertChild(LC, alokasiChild(data));
            cout << "[Berhasil] Anggota ditambahkan.\n";

        } else if (pilihan == 3) {
            string idJ, idA;
            cout << "Masukkan ID Jadwal  : "; getline(cin, idJ);
            cout << "Masukkan ID Anggota : "; getline(cin, idA);
            insertRelasi(LP, LC, idJ, idA);

        } else if (pilihan == 4) {
            string idJ;
            cout << "Masukkan ID Jadwal yang dicari: "; getline(cin, idJ);
            adrParent P = findParent(LP, idJ);
            if (P != nullptr) {
                cout << "Ditemukan: " << P->info.namaKelas
                     << " (Kuota: " << P->info.kuotaMaks
                     << ", Biaya: Rp" << P->info.biayaSesi << ")\n";
            } else {
                cout << "Jadwal tidak ditemukan.\n";
            }

        } else if (pilihan == 5) {
            string idA;
            cout << "Masukkan ID Anggota yang dicari: "; getline(cin, idA);
            adrChild C = findChild(LC, idA);
            if (C != nullptr) {
                cout << "Ditemukan: " << C->info.nama
                     << " (Usia: " << C->info.usia
                     << ", Status: " << C->info.statusMember << ")\n";
            } else {
                cout << "Anggota tidak ditemukan.\n";
            }

        } else if (pilihan == 6) {
            string idJ, idA;
            cout << "Masukkan ID Jadwal  : "; getline(cin, idJ);
            cout << "Masukkan ID Anggota : "; getline(cin, idA);
            adrRelasi R = findRelasi(LP, idJ, idA);
            if (R != nullptr) {
                cout << "[Terdaftar] Anggota '" << R->child->info.nama
                     << "' terdaftar pada jadwal " << idJ << ".\n";
            } else {
                cout << "[Tidak Terdaftar] Relasi tidak ditemukan.\n";
            }

        } else if (pilihan == 7) {
            showAllParent(LP);

        } else if (pilihan == 8) {
            showAllChild(LC);

        } else if (pilihan == 9) {
            showParentWithChild(LP);

        } else if (pilihan == 10) {
            string idJ;
            cout << "Masukkan ID Jadwal: "; getline(cin, idJ);
            showChildFromParent(LP, idJ);

        } else if (pilihan == 11) {
            string idA;
            cout << "Masukkan ID Anggota: "; getline(cin, idA);
            showParentFromChild(LP, LC, idA);

        } else if (pilihan == 12) {
            countRelasiPerParent(LP);

        } else if (pilihan == 13) {
            string idA;
            cout << "Masukkan ID Anggota: "; getline(cin, idA);
            adrChild C = findChild(LC, idA);
            if (C == nullptr) {
                cout << "[Gagal] ID Anggota '" << idA << "' tidak ditemukan.\n";
            } else {
                int total = countRelasiOfChild(LP, idA);
                cout << "Anggota " << C->info.nama << " (" << idA << ") mengikuti "
                     << total << " jadwal latihan.\n";
            }

        } else if (pilihan == 14) {
            string idJ;
            cout << "Masukkan ID Jadwal yang akan dihapus: "; getline(cin, idJ);
            deleteParent(LP, idJ);

        } else if (pilihan == 15) {
            string idA;
            cout << "Masukkan ID Anggota yang akan dihapus: "; getline(cin, idA);
            deleteChild(LP, LC, idA);

        } else if (pilihan == 16) {
            string idJ, idA;
            cout << "Masukkan ID Jadwal  : "; getline(cin, idJ);
            cout << "Masukkan ID Anggota : "; getline(cin, idA);
            deleteRelasi(LP, idJ, idA);

        } else if (pilihan == 17) {
            showChildWithParent(LP, LC);

        } else if (pilihan == 18) {
            int total = countChildWithoutRelasi(LP, LC);
            cout << "\nJumlah anggota yang belum mengikuti jadwal latihan mana pun: "
                 << total << " anggota.\n";

        } else if (pilihan == 19) {
            string idJ, idLama, idBaru;
            cout << "Masukkan ID Jadwal       : "; getline(cin, idJ);
            cout << "Masukkan ID Anggota Lama : "; getline(cin, idLama);
            cout << "Masukkan ID Anggota Baru : "; getline(cin, idBaru);
            editRelasi(LP, LC, idJ, idLama, idBaru);

        } else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } else {
            cout << "[Gagal] Pilihan menu tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}
