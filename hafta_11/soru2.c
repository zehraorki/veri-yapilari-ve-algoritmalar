#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define V 6
#define INF 99999

char dugumIsimleri[V] = {'A', 'B', 'C', 'D', 'E', 'F'};

int minMesafe(int dist[], bool known[]) {
    int min = INF, min_index = -1;
    for (int v = 0; v < V; v++) {
        if (!known[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

void yoluYazdir(int path[], int hedef) {
    int rota[V];
    int sayac = 0;
    int mevcut = hedef;

    while (mevcut != -1) {
        rota[sayac++] = mevcut;
        mevcut = path[mevcut];
    }

    for (int i = sayac - 1; i >= 0; i--) {
        printf("%c", dugumIsimleri[rota[i]]);
        if (i > 0) printf(" -> ");
    }
}

int dijkstra(int graph[V][V], int src, bool tabloYazdir) {
    int dist[V];
    bool known[V];
    int path[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        known[i] = false;
        path[i] = -1;
    }

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minMesafe(dist, known);
        if (u == -1) break;
        known[u] = true;

        for (int v = 0; v < V; v++) {
            if (!known[v] && graph[u][v] != 0 && dist[u] != INF && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                path[v] = u;
            }
        }
    }

    int toplamMaliyet = 0;
    for (int i = 0; i < V; i++) {
        toplamMaliyet += dist[i];
    }

    if (tabloYazdir) {
        printf("\n--- Kok Dugum %c Icin Dijkstra Tablosu ---\n", dugumIsimleri[src]);
        printf("Dugum\tKnown\tDistance\tPath (Onceki)\n");
        for (int i = 0; i < V; i++) {
            printf("%c\t%d\t%d\t\t%c\n",
                   dugumIsimleri[i],
                   known[i],
                   dist[i],
                   path[i] == -1 ? '-' : dugumIsimleri[path[i]]);
        }

        if (src == 0) {
            printf("\n--- A Dugumunden B ve D Dugumlerine En Kisa Rotalar ---\n");
            printf("A -> B Rotasi (Maliyet: %d): ", dist[1]);
            yoluYazdir(path, 1);
            printf("\n");

            printf("A -> D Rotasi (Maliyet: %d): ", dist[3]);
            yoluYazdir(path, 3);
            printf("\n");
        }
    }

    return toplamMaliyet;
}

int main() {
    int graph[V][V] = {0};


    graph[0][1] = graph[1][0] = 7;
    graph[0][2] = graph[2][0] = 5;
    graph[0][5] = graph[5][0] = 1;
    graph[1][2] = graph[2][1] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[1][4] = graph[4][1] = 3;
    graph[2][3] = graph[3][2] = 2;
    graph[2][4] = graph[4][2] = 1;
    graph[3][5] = graph[5][3] = 7;
    graph[4][5] = graph[5][4] = 2;

    char secim;
    printf("Kok dugumu giriniz (A-F): ");
    scanf(" %c", &secim);

    int kokIndeks = 0;
    if (secim >= 'A' && secim <= 'F') kokIndeks = secim - 'A';
    else if (secim >= 'a' && secim <= 'f') kokIndeks = secim - 'a';

    dijkstra(graph, kokIndeks, true);

    if (kokIndeks != 0) {
        dijkstra(graph, 0, true);
    }

    printf("\n--- Merkezi Dugum Analizi (Tum Dugumler Icin Toplam Maliyet) ---\n");
    int minToplam = INF;
    int merkeziDugum = -1;

    for (int i = 0; i < V; i++) {
        int maliyet = dijkstra(graph, i, false);
        printf("Kok %c -> En Kisa Yol Agaci Toplam Maliyeti: %d\n", dugumIsimleri[i], maliyet);
        if (maliyet < minToplam) {
            minToplam = maliyet;
            merkeziDugum = i;
        }
    }
    printf("\nSonuc: En dusuk toplam maliyete (%d) sahip olan EN MERKEZI DUGUM: %c\n",
           minToplam, dugumIsimleri[merkeziDugum]);

    return 0;
}
