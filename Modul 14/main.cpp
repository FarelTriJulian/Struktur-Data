#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);
    for (char c = 'A'; c <= 'H'; c++) InsertNode(G, c);

    const char *edge[] = {"AB","AC","BD","BE","CF","CG","DH","EH","FH","GH"};
    for (auto e : edge) ConnectNode(FindNode(G, e[0]), FindNode(G, e[1]));

    PrintInfoGraph(G);
    cout << "DFS: "; PrintDFS(G, FindNode(G, 'A'));
    cout << "BFS: "; PrintBFS(G, FindNode(G, 'A'));
}
