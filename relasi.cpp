#include "transportasi.h"

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

adrRelasi createElmRelasi(adrAngkutan P, adrDaerah Q) {
    adrRelasi R = new elmRelasi;
    R->parent = P;
    R->child = Q;
    R->next = NULL;
    return R;
}

adrRelasi findRelasi(ListRelasi L, adrAngkutan P, adrDaerah Q) {
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->parent == P && R->child == Q) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// Bandingkan kode angkutan dahulu, lalu kode daerah.
static bool lebihDulu(adrRelasi A, adrRelasi B) {
    if (A->parent->info.kodeAngkutan == B->parent->info.kodeAngkutan) {
        return A->child->info.kodeDaerah < B->child->info.kodeDaerah;
    }
    return A->parent->info.kodeAngkutan < B->parent->info.kodeAngkutan;
}

void insertTerurutRelasi(ListRelasi &L, adrRelasi P) {
    if (L.first == NULL || lebihDulu(P, L.first)) {
        P->next = L.first;
        L.first = P;
    } else {
        adrRelasi Q = L.first;
        while (Q->next != NULL && lebihDulu(Q->next, P)) {
            Q = Q->next;
        }
        P->next = Q->next;
        Q->next = P;
    }
}

bool tambahRelasi(ListRelasi &L, adrAngkutan P, adrDaerah Q) {
    if (P == NULL || Q == NULL || findRelasi(L, P, Q) != NULL) {
        return false;
    }
    adrRelasi R = createElmRelasi(P, Q);
    insertTerurutRelasi(L, R);
    return true;
}

void hapusRelasiParent(ListRelasi &L, adrAngkutan P) {
    adrRelasi R = L.first;
    adrRelasi prev = NULL;
    while (R != NULL) {
        if (R->parent == P) {
            adrRelasi hapus = R;
            R = R->next;
            if (prev == NULL) {
                L.first = R;
            } else {
                prev->next = R;
            }
            delete hapus;
        } else {
            prev = R;
            R = R->next;
        }
    }
}

void hapusRelasiChild(ListRelasi &L, adrDaerah P) {
    adrRelasi R = L.first;
    adrRelasi prev = NULL;
    while (R != NULL) {
        if (R->child == P) {
            adrRelasi hapus = R;
            R = R->next;
            if (prev == NULL) {
                L.first = R;
            } else {
                prev->next = R;
            }
            delete hapus;
        } else {
            prev = R;
            R = R->next;
        }
    }
}

void hapusSemuaRelasi(ListRelasi &L) {
    while (L.first != NULL) {
        adrRelasi P = L.first;
        L.first = P->next;
        delete P;
    }
}
