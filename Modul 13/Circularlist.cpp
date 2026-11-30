#include "circularlist.h"

static address lastOf(List L) {           
    address Q = L.First;
    while (Q->next != L.First) Q = Q->next;
    return Q;
}

void createList(List &L) { L.First = Nil; }
address alokasi(infotype x) { address P = new ElmList; P->info = x; P->next = Nil; return P; }
void dealokasi(address &P) { delete P; P = Nil; }

void insertFirst(List &L, address P) {
    if (!L.First) P->next = P;
    else { P->next = L.First; lastOf(L)->next = P; }
    L.First = P;
}
void insertAfter(List &L, address Prec, address P) { P->next = Prec->next; Prec->next = P; }
void insertLast(List &L, address P) {
    if (!L.First) insertFirst(L, P);
    else { lastOf(L)->next = P; P->next = L.First; }
}

void deleteFirst(List &L, address &P) {
    P = L.First;
    if (!P) return;
    if (P->next == P) L.First = Nil;
    else { lastOf(L)->next = P->next; L.First = P->next; }
    P->next = Nil;
}
void deleteAfter(List &L, address Prec, address &P) {
    P = Prec->next;
    if (P == Prec) L.First = Nil;                   
    else { if (P == L.First) L.First = P->next; Prec->next = P->next; }
    P->next = Nil;
}
void deleteLast(List &L, address &P) {
    P = Nil;
    if (!L.First) return;
    if (L.First->next == L.First) { deleteFirst(L, P); return; }
    address Q = L.First;
    while (Q->next->next != L.First) Q = Q->next;     
    deleteAfter(L, Q, P);
}

address findElm(List L, infotype x) {
    if (!L.First) return Nil;
    address P = L.First;
    do { if (P->info.nim == x.nim) return P; P = P->next; } while (P != L.First);
    return Nil;
}
void printInfo(List L) {
    if (!L.First) { cout << "List kosong\n"; return; }
    address P = L.First;
    do {
        cout << "Nama : " << P->info.nama << "\nNIM  : " << P->info.nim
             << "\nL/P  : " << P->info.jenis_kelamin << "\nIPK  : " << P->info.ipk << "\n\n";
        P = P->next;
    } while (P != L.First);
}