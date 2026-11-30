#include <iostream>
#include "multilist.h"
using namespace std;

template<class L, class A> void insFirst(L &l, A P) {
    if (!l.first) l.first = l.last = P;
    else { P->next = l.first; l.first->prev = P; l.first = P; }
}
template<class L, class A> void insAfter(L &l, A P, A Prec) {
    P->next = Prec->next; P->prev = Prec;
    (Prec->next ? Prec->next->prev : l.last) = P;
    Prec->next = P;
}
template<class L, class A> void insLast(L &l, A P) {
    if (!l.first) insFirst(l, P);
    else { P->prev = l.last; l.last->next = P; l.last = P; }
}
template<class L, class A> void delFst(L &l, A &P) {
    P = l.first;
    if (l.first == l.last) l.first = l.last = Nil;
    else { l.first = P->next; l.first->prev = Nil; P->next = Nil; }
}
template<class L, class A> void delLst(L &l, A &P) {
    P = l.last;
    if (l.first == l.last) l.first = l.last = Nil;
    else { l.last = P->prev; l.last->next = Nil; P->prev = Nil; }
}
template<class L, class A> void delAft(L &l, A &P, A Prec) {
    P = Prec->next;
    if (!P) return;
    Prec->next = P->next;
    (P->next ? P->next->prev : l.last) = Prec;
    P->next = P->prev = Nil;
}
template<class L, class A> void delNode(L &l, A P) {   /* lepas P dari list */
    A t;
    if (P == l.first) delFst(l, t); else if (P == l.last) delLst(l, t); else delAft(l, t, P->prev);
}
template<class L, class A> bool ada(L l, A P) {
    for (A Q = l.first; Q; Q = Q->next) if (Q == P) return true;
    return false;
}
template<class L> int hitung(L l) {
    int n = 0;
    for (auto P = l.first; P; P = P->next) n++;
    return n;
}

bool ListEmpty(listinduk L) { return !L.first; }
bool ListEmptyAnak(listanak L) { return !L.first; }
void CreateList(listinduk &L) { L.first = L.last = Nil; }
void CreateListAnak(listanak &L) { L.first = L.last = Nil; }
address alokasi(infotypeinduk X) {
    address P = new elemen_list_induk;
    P->info = X; CreateListAnak(P->lanak); P->next = P->prev = Nil;
    return P;
}
address_anak alokasiAnak(infotypeanak X) {
    address_anak P = new elemen_list_anak;
    P->info = X; P->next = P->prev = Nil;
    return P;
}
void dealokasi(address P) { delete P; }
void dealokasiAnak(address_anak P) { delete P; }

address findElm(listinduk L, infotypeinduk X) { address P = L.first; while (P && P->info != X) P = P->next; return P; }
address_anak findElm(listanak L, infotypeanak X) { address_anak P = L.first; while (P && P->info != X) P = P->next; return P; }
bool fFindElm(listinduk L, address P) { return ada(L, P); }
bool fFindElmanak(listanak L, address_anak P) { return ada(L, P); }
address findBefore(listinduk L, address P) { return ada(L, P) ? P->prev : Nil; }
address_anak findBeforeAnak(listanak L, address_anak P) { return ada(L, P) ? P->prev : Nil; }

void insertFirst(listinduk &L, address P) { insFirst(L, P); }
void insertAfter(listinduk &L, address P, address Prec) { insAfter(L, P, Prec); }
void insertLast(listinduk &L, address P) { insLast(L, P); }
void insertFirstAnak(listanak &L, address_anak P) { insFirst(L, P); }
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) { insAfter(L, P, Prec); }
void insertLastAnak(listanak &L, address_anak P) { insLast(L, P); }

void delFirst(listinduk &L, address &P) { delFst(L, P); }
void delLast(listinduk &L, address &P) { delLst(L, P); }
void delAfter(listinduk &L, address &P, address Prec) { delAft(L, P, Prec); }
void delFirstAnak(listanak &L, address_anak &P) { delFst(L, P); }
void delLastAnak(listanak &L, address_anak &P) { delLst(L, P); }
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) { delAft(L, P, Prec); }
void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (!P) return;
    delNode(L, P); delAllAnak(P->lanak); dealokasi(P);    
}
void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (!P) return;
    delNode(L, P); dealokasiAnak(P);
}

int nbList(listinduk L) { return hitung(L); }
int nbListAnak(listanak L) { return hitung(L); }
void printInfoAnak(listanak L) {
    if (!L.first) cout << "    (tidak punya anak)\n";
    for (address_anak P = L.first; P; P = P->next) cout << "    - anak: " << P->info << "\n";
}
void printInfo(listinduk L) {
    if (!L.first) cout << "(list induk kosong)\n";
    for (address P = L.first; P; P = P->next) {
        cout << "Induk: " << P->info << " (anak = " << nbListAnak(P->lanak) << ")\n";
        printInfoAnak(P->lanak);
    }
}

void delAllAnak(listanak &L) { address_anak P; while (L.first) { delFirstAnak(L, P); dealokasiAnak(P); } }
void delAll(listinduk &L) { address P; while (L.first) { delFirst(L, P); delAllAnak(P->lanak); dealokasi(P); } }