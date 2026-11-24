#include <stdio.h>
#include <stdbool.h>

#define N 6

void matrisSifirla(int adj[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            adj[i][j] = 0;
        }
    }
}

void kenarEkle(int adj[N][N], int u, int v) {
    adj[u - 1][v - 1] = 1;
    adj[v - 1][u - 1] = 1;
}

void dereceHesapla(int adj[N][N]) {
    int toplamDerece = 0;
    printf("\n--- Dugum Dereceleri ---\n");
    for (int i = 0; i < N; i++) {
        int derece = 0;
        for (int j = 0; j < N; j++) {
            derece += adj[i][j];
        }
        toplamDerece += derece;
        printf("Dugum %d Derecesi: %d\n", i + 1, derece);
    }
    printf("Grafin Genel (Toplam) Derecesi: %d\n", toplamDerece);
}

bool bipartiteKontrol(int adj[N][N], int baslangic) {
    int renk[N];
    for (int i = 0; i < N; i++) renk[i] = -1;

    int kuyruk[N];
    int on = 0, arka = 0;

    int startIdx = baslangic - 1;
    renk[startIdx] = 0;
    kuyruk[arka++] = startIdx;

    bool isBipartite = true;

    while (on < arka) {
        int u = kuyruk[on++];

        for (int v = 0; v < N; v++) {
            if (adj[u][v] == 1) {
                if (renk[v] == -1) {
                    renk[v] = 1 - renk[u];
                    kuyruk[arka++] = v;
                } else if (renk[v] == renk[u]) {
                    isBipartite = false;
                }
            }
        }
    }

    printf("\n--- Renklendirme (0: Mavi/Cift, 1: Kirmizi/Tek) ---\n");
    for (int i = 0; i < N; i++) {
        printf("Dugum %d -> Renk: %d (%s)\n", i + 1, renk[i], renk[i] == 0 ? "Mavi" : "Kirmizi");
    }

    return isBipartite;
}

int main() {
    int adj[N][N];
    matrisSifirla(adj);

    kenarEkle(adj, 1, 2);
    kenarEkle(adj, 1, 4);
    kenarEkle(adj, 2, 3);
    kenarEkle(adj, 3, 4);
    kenarEkle(adj, 3, 6);
    kenarEkle(adj, 4, 5);
    kenarEkle(adj, 5, 6);

    printf("================ ILK DURUM ================\n");
    dereceHesapla(adj);
    if (bipartiteKontrol(adj, 1)) {
        printf("Sonuc: Graf BIPARTITE (Iki Parcali) ozelligi tasimaktadir.\n");
    } else {
        printf("Sonuc: Graf BIPARTITE DEGILDIR.\n");
    }

    printf("\n================ DINAMIK TEST: (2, 4) EKLENDI ================\n");
    kenarEkle(adj, 2, 4);
    dereceHesapla(adj);
    if (bipartiteKontrol(adj, 1)) {
        printf("Sonuc: Graf BIPARTITE (Iki Parcali) ozelligi tasimaktadir.\n");
    } else {
        printf("Sonuc: Graf BIPARTITE DEGILDIR.\n");
    }

    return 0;
}
