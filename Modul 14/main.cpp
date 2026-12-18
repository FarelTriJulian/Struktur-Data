#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    // 1. Insert Node A sampai H (sesuai Gambar 14-14)
    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    // Ambil alamat tiap node
    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode Gnode = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    // 2. Hubungkan Node (Undirected Graph sesuai Gambar 14-14)
    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gnode);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gnode, H);

    // 3. Tampilkan representasi Multi Linked List Graph
    cout << "=== Representasi Graph ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    // 4. Penelusuran DFS dari node A
    cout << "=== Hasil Penelusuran DFS (mulai dari A) ===" << endl;
    ResetVisited(G);
    PrintDFS(G, A);
    cout << endl;

    return 0;
}