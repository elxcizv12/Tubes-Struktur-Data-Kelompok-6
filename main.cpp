#include "transportasi.h"

void tampilMenu() {
    cout << "\n=============================================\n";
    cout << "       SISTEM DATA ALAT TRANSPORTASI\n";
    cout << "    Kelompok 6 - Multi Linked List Model 3\n";
    cout << "=============================================\n";
    cout << "1. Tambah alat angkutan\n";
    cout << "2. Tambah daerah\n";
    cout << "3. Tambah relasi angkutan dan daerah\n";
    cout << "4. Hapus alat angkutan\n";
    cout << "5. Hapus daerah\n";
    cout << "6. Tampilkan seluruh angkutan dan daerahnya\n";
    cout << "7. Cari daerah berdasarkan angkutan\n";
    cout << "8. Cari angkutan berdasarkan daerah\n";
    cout << "9. Analisis sarana transportasi\n";
    cout << "0. Keluar\n";
    cout << "=============================================\n";
    cout << "Pilih menu: ";
}

// getline dipakai supaya nama yang mengandung spasi bisa dibaca.
string bacaInput(string pesan) {
    string x;
    cout << pesan;
    getline(cin, x);
    size_t awal = x.find_first_not_of(" \t\r");
    if (awal == string::npos) return "";
    return x.substr(awal, x.find_last_not_of(" \t\r") - awal + 1);
}

int main() {
    ListAngkutan LA;
    ListDaerah LD;
    ListRelasi LR;
    createListAngkutan(LA);
    createListDaerah(LD);
    createListRelasi(LR);

    string pilihan;
    do {
        tampilMenu();
        if (!getline(cin, pilihan)) break;

        if (pilihan == "1") {
            cout << "\n=== TAMBAH ANGKUTAN ===\n";
            Angkutan x;
            x.kodeAngkutan = bacaInput("Kode angkutan: ");
            x.namaAngkutan = bacaInput("Nama angkutan: ");
            if (x.kodeAngkutan.empty() || x.namaAngkutan.empty()) {
                cout << "Kode dan nama tidak boleh kosong.\n";
            } else if (findAngkutan(LA, x.kodeAngkutan) != NULL) {
                cout << "Kode angkutan sudah digunakan.\n";
            } else {
                insertFirstAngkutan(LA, createElmAngkutan(x));
                cout << "Data angkutan berhasil ditambahkan.\n";
            }
        } else if (pilihan == "2") {
            cout << "\n=== TAMBAH DAERAH ===\n";
            Daerah x;
            x.kodeDaerah = bacaInput("Kode daerah: ");
            x.namaDaerah = bacaInput("Nama daerah: ");
            if (x.kodeDaerah.empty() || x.namaDaerah.empty()) {
                cout << "Kode dan nama tidak boleh kosong.\n";
            } else if (findDaerah(LD, x.kodeDaerah) != NULL) {
                cout << "Kode daerah sudah digunakan.\n";
            } else {
                insertLastDaerah(LD, createElmDaerah(x));
                cout << "Data daerah berhasil ditambahkan.\n";
            }
        } else if (pilihan == "3") {
            cout << "\n=== TAMBAH RELASI ===\n";
            if (LA.first == NULL || LD.first == NULL) {
                cout << "Tambahkan data angkutan dan daerah terlebih dahulu.\n";
            } else {
                cout << "Daftar angkutan:\n";
                showAngkutan(LA);
                cout << "Daftar daerah:\n";
                showDaerah(LD);
                string a = bacaInput("Kode angkutan: ");
                string d = bacaInput("Kode daerah: ");
                adrAngkutan P = findAngkutan(LA, a);
                adrDaerah Q = findDaerah(LD, d);
                if (P == NULL || Q == NULL) {
                    cout << "Kode angkutan atau daerah tidak ditemukan.\n";
                } else if (tambahRelasi(LR, P, Q)) {
                    cout << "Relasi berhasil ditambahkan.\n";
                } else {
                    cout << "Relasi sudah ada.\n";
                }
            }
        } else if (pilihan == "4") {
            cout << "\n=== HAPUS ANGKUTAN ===\n";
            showAngkutan(LA);
            if (LA.first != NULL) {
                string kode = bacaInput("Kode angkutan yang dihapus: ");
                if (hapusAngkutan(LA, LR, kode)) {
                    cout << "Angkutan dan relasi terkait berhasil dihapus.\n";
                } else {
                    cout << "Angkutan tidak ditemukan.\n";
                }
            }
        } else if (pilihan == "5") {
            cout << "\n=== HAPUS DAERAH ===\n";
            showDaerah(LD);
            if (LD.first != NULL) {
                string kode = bacaInput("Kode daerah yang dihapus: ");
                if (hapusDaerah(LD, LR, kode)) {
                    cout << "Daerah dan relasi terkait berhasil dihapus.\n";
                } else {
                    cout << "Daerah tidak ditemukan.\n";
                }
            }
        } else if (pilihan == "6") {
            cout << "\n=== SELURUH DATA ANGKUTAN DAN DAERAHNYA ===\n";
            showSemuaData(LA, LR);
        } else if (pilihan == "7") {
            cout << "\n=== CARI DAERAH BERDASARKAN ANGKUTAN ===\n";
            showAngkutan(LA);
            if (LA.first != NULL) {
                string kode = bacaInput("Kode angkutan: ");
                adrAngkutan P = findAngkutan(LA, kode);
                if (P != NULL) {
                    cout << "Daerah yang dijangkau " << P->info.namaAngkutan << ":\n";
                }
                showDaerahDariAngkutan(P, LR);
            }
        } else if (pilihan == "8") {
            cout << "\n=== CARI ANGKUTAN BERDASARKAN DAERAH ===\n";
            showDaerah(LD);
            if (LD.first != NULL) {
                string kode = bacaInput("Kode daerah: ");
                adrDaerah P = findDaerah(LD, kode);
                if (P != NULL) {
                    cout << "Angkutan untuk " << P->info.namaDaerah << ":\n";
                }
                showAngkutanDariDaerah(P, LR);
            }
        } else if (pilihan == "9") {
            cout << "\n=== ANALISIS SARANA TRANSPORTASI ===\n";
            analisisTransportasi(LD, LR);
        } else if (pilihan != "0") {
            cout << "Pilihan menu tidak valid.\n";
        }
    } while (pilihan != "0" && cin);

    // Bersihkan memori ketika program selesai.
    hapusSemuaRelasi(LR);
    while (LA.first != NULL) {
        adrAngkutan P = LA.first;
        LA.first = P->next;
        delete P;
    }
    while (LD.first != NULL) {
        adrDaerah P = LD.first;
        LD.first = P->next;
        delete P;
    }
    LD.last = NULL;
    cout << "Program selesai. Terima kasih.\n";
    return 0;
}
