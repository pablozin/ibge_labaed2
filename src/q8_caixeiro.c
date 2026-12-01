#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0
#define PI 3.14159265358979323846
#define N_CIDADES 19
#define M_RESTANTES (N_CIDADES - 1)

static double haversine(double lat1, double lon1, double lat2, double lon2) {
    double phi1 = lat1 * PI / 180.0;
    double phi2 = lat2 * PI / 180.0;
    double dphi = phi2 - phi1;
    double dlambda = (lon2 - lon1) * PI / 180.0;
    double s1 = sin(dphi / 2.0);
    double s2 = sin(dlambda / 2.0);
    double a = s1 * s1 + cos(phi1) * cos(phi2) * s2 * s2;
    if (a > 1.0) {
        a = 1.0;
    }
    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
    return RAIO_TERRA_KM * c;
}

int main(void) {
    const int codigos[N_CIDADES] = {
        2400109, 2400208, 2400307, 2400406, 2400505,
        2400604, 2400703, 2400802, 2400901, 2401008,
        2401107, 2401206, 2401404, 2401453, 2401503,
        2401602, 2401651, 2401701, 2401800
    };

    Municipio cidades[N_CIDADES];
    for (int i = 0; i < N_CIDADES; i++) {
        IbgeStatus st = ibgeBuscarMunicipio(codigos[i], &cidades[i]);
        if (st != IBGE_OK) {
            fprintf(stderr, "Erro ao consultar %d: %s\n", codigos[i], ibgeStatusMensagem(st));
            return 1;
        }
    }

    double dist[N_CIDADES][N_CIDADES];
    for (int i = 0; i < N_CIDADES; i++) {
        for (int j = 0; j < N_CIDADES; j++) {
            dist[i][j] = (i == j) ? 0.0 : haversine(
                cidades[i].latitude, cidades[i].longitude,
                cidades[j].latitude, cidades[j].longitude
            );
        }
    }

    /* Programacao dinamica de Held-Karp para rota otima a partir de Acari (indice 0) */
    int num_masks = 1 << M_RESTANTES;
    size_t total_estados = (size_t)num_masks * M_RESTANTES;
    double *dp = malloc(total_estados * sizeof(double));
    unsigned char *pai = malloc(total_estados * sizeof(unsigned char));
    if (!dp || !pai) {
        fprintf(stderr, "Falha ao alocar memoria.\n");
        free(dp);
        free(pai);
        return 1;
    }

    for (size_t i = 0; i < total_estados; i++) {
        dp[i] = DBL_MAX;
        pai[i] = 255;
    }

    for (int j = 0; j < M_RESTANTES; j++) {
        int mask = 1 << j;
        dp[(size_t)mask * M_RESTANTES + j] = dist[0][j + 1];
    }

    for (int mask = 1; mask < num_masks; mask++) {
        for (int j = 0; j < M_RESTANTES; j++) {
            if (!(mask & (1 << j))) {
                continue;
            }
            double atual = dp[(size_t)mask * M_RESTANTES + j];
            if (atual == DBL_MAX) {
                continue;
            }
            for (int k = 0; k < M_RESTANTES; k++) {
                if (mask & (1 << k)) {
                    continue;
                }
                int nmask = mask | (1 << k);
                double cand = atual + dist[j + 1][k + 1];
                size_t idx = (size_t)nmask * M_RESTANTES + k;
                if (cand < dp[idx]) {
                    dp[idx] = cand;
                    pai[idx] = (unsigned char)j;
                }
            }
        }
    }

    int mask_cheia = num_masks - 1;
    double melhor = DBL_MAX;
    int ultimo = -1;
    for (int j = 0; j < M_RESTANTES; j++) {
        double cand = dp[(size_t)mask_cheia * M_RESTANTES + j] + dist[j + 1][0];
        if (cand < melhor) {
            melhor = cand;
            ultimo = j;
        }
    }

    int ordem[N_CIDADES + 1];
    ordem[0] = 0;
    ordem[N_CIDADES] = 0;
    int mask = mask_cheia;
    int cur = ultimo;
    for (int pos = N_CIDADES - 1; pos >= 1; pos--) {
        ordem[pos] = cur + 1;
        int prev = pai[(size_t)mask * M_RESTANTES + cur];
        mask ^= (1 << cur);
        cur = prev;
    }

    printf("Rota otima do Caixeiro Viajante (Held-Karp, partida e retorno em Acari):\n\n");
    double soma = 0.0;
    for (int i = 0; i < N_CIDADES; i++) {
        int u = ordem[i];
        int v = ordem[i + 1];
        double trecho = dist[u][v];
        soma += trecho;
        printf("%2d. %-20s -> %-20s | %.2f km\n",
               i + 1, cidades[u].nome, cidades[v].nome, trecho);
    }
    printf("\nDistancia total: %.2f km\n", soma);

    free(dp);
    free(pai);
    return 0;
}
