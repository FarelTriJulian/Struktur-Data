#include "graph.h"
#include <queue>

void CreateGraph(Graph &G) { G.first = NULL; }

void InsertNode(Graph &G, infoGraph X) {
    adrNode *p = &G.first;
    while (*p) p = &(*p)->Next;
    *p = new ElmNode{X, 0, NULL, NULL};
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P && P->info != X) P = P->Next;
    return P;
}

void ConnectNode(adrNode N1, adrNode N2) {   // tidak berarah
    N1->firstEdge = new ElmEdge{N2, N1->firstEdge};
    N2->firstEdge = new ElmEdge{N1, N2->firstEdge};
}

void PrintInfoGraph(Graph G) {
    for (adrNode P = G.first; P; P = P->Next) {
        cout << P->info << " : ";
        for (adrEdge E = P->firstEdge; E; E = E->Next) cout << E->Node->info << " ";
        cout << endl;
    }
}

static void Reset(Graph &G) { for (adrNode P = G.first; P; P = P->Next) P->visited = 0; }

static void DFS(adrNode N) {
    N->visited = 1;
    cout << N->info << " ";
    for (adrEdge E = N->firstEdge; E; E = E->Next)
        if (!E->Node->visited) DFS(E->Node);
}

void PrintDFS(Graph &G, adrNode N) { Reset(G); DFS(N); cout << endl; }

void PrintBFS(Graph &G, adrNode N) {
    Reset(G);
    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);
    while (!Q.empty()) {
        adrNode P = Q.front(); Q.pop();
        cout << P->info << " ";
        for (adrEdge E = P->firstEdge; E; E = E->Next)
            if (!E->Node->visited) { E->Node->visited = 1; Q.push(E->Node); }
    }
    cout << endl;
}
