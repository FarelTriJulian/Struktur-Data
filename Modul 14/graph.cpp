#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = NULL;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AllocateNode(X);
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

// Helper internal untuk menambahkan edge searah (insert last)
// agar urutan tetangga rapi sesuai urutan koneksi
static void addEdgeLast(adrNode asal, adrNode tujuan) {
    adrEdge E = AllocateEdge(tujuan);
    if (asal->firstEdge == NULL) {
        asal->firstEdge = E;
    } else {
        adrEdge Q = asal->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        // Graph tidak berarah: hubungkan dua arah (N1 <-> N2)
        // Cegah duplikasi edge sederhana bila sudah terhubung
        adrEdge cek = N1->firstEdge;
        while (cek != NULL) {
            if (cek->Node == N2) {
                return;
            }
            cek = cek->Next;
        }
        addEdgeLast(N1, N2);
        if (N1 != N2) {
            addEdgeLast(N2, N1);
        }
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    if (P == NULL) {
        cout << "Graph kosong." << endl;
        return;
    }
    while (P != NULL) {
        cout << P->info << " -> ";
        adrEdge E = P->firstEdge;
        if (E == NULL) {
            cout << "(tidak ada edge)";
        }
        while (E != NULL) {
            cout << E->Node->info;
            if (E->Next != NULL) {
                cout << " -> ";
            }
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }
    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            PrintDFS(G, E->Node);
        }
        E = E->Next;
    }
}