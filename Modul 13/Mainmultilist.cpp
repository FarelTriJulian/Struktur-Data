#include <iostream>
#include "multilist.h"
using namespace std;

void tambahAnak(listinduk &L, infotypeinduk induk, infotypeanak anak) {
    address P = findElm(L, induk);                    
    if (P) insertLastAnak(P->lanak, alokasiAnak(anak));
}

int main() {
    listinduk L; CreateList(L);
    for (int i = 1; i <= 3; i++) insertLast(L, alokasi(i));
    insertFirst(L, alokasi(0));
    insertAfter(L, alokasi(99), findElm(L, 2));

    tambahAnak(L, 1, 11); tambahAnak(L, 1, 12); tambahAnak(L, 1, 13);
    tambahAnak(L, 3, 31); tambahAnak(L, 3, 32);
    cout << "== insert ==\n"; printInfo(L);

    address_anak A;
    delLastAnak(findElm(L, 1)->lanak, A); dealokasiAnak(A);
    delPAnak(findElm(L, 3)->lanak, 31);
    cout << "\n== delete anak ==\n"; printInfo(L);

    delP(L, 1); delP(L, 99);
    cout << "\n== delete induk 1 & 99 ==\n"; printInfo(L);

    delAll(L);
    cout << "\n== delAll ==\n"; printInfo(L);
}