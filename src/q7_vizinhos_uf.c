#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0
#define PI 3.14159265358979323846

typedef struct {
    int *codigos;
    int qtd;
    int cap;
} ListaCodigos;

typedef struct Aresta {
    int destino;
    struct Aresta *prox;
} Aresta;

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

static int coletar_todos(int codigo, const char *nome, void *ctx) {
    (void)nome;
    ListaCodigos *lista = (ListaCodigos *)ctx;
    if (lista->qtd == lista->cap) {
        int nova_cap = lista->cap == 0 ? 1024 : lista->cap * 2;
        int *novo = realloc(lista->codigos, (size_t)nova_cap * sizeof(int));
        if (!novo) {
            return 0;
        }
        lista->codigos = novo;
        lista->cap = nova_cap;
    }
    lista->codigos[lista->qtd++] = codigo;
    return 1;
}

static int buscar_com_tentativas(int codigo, Municipio *m) {
    for (int t = 0; t < 3; t++) {
        if (ibgeBuscarMunicipio(codigo, m) == IBGE_OK) {
            return 1;
        }
    }
    return 0;
}

static void adicionar_aresta(Aresta **adj, int u, int v) {
    Aresta *a = malloc(sizeof(Aresta));
    a->destino = v;
    a->prox = adj[u];
    adj[u] = a;
}

static int comparar_uf(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

int main(void) {
    ListaCodigos codigos = {NULL, 0, 0};
    IbgeStatus st = ibgeListarMunicipios(coletar_todos, &codigos);
    if (st != IBGE_OK) {
        fprintf(stderr, "Erro ao listar municipios: %s\n", ibgeStatusMensagem(st));
        free(codigos.codigos);
        return 1;
    }

    Municipio *municipios = malloc((size_t)codigos.qtd * sizeof(Municipio));
    int n = 0;
    for (int i = 0; i < codigos.qtd; i++) {
        if (!buscar_com_tentativas(codigos.codigos[i], &municipios[n])) {
            fprintf(stderr, "Aviso: falha ao consultar %d\n", codigos.codigos[i]);
            continue;
        }
        n++;
    }
    free(codigos.codigos);

    Aresta **adj = calloc((size_t)n, sizeof(Aresta *));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (fabs(municipios[i].latitude - municipios[j].latitude) > 0.15) {
                continue;
            }
            double d = haversine(
                municipios[i].latitude, municipios[i].longitude,
                municipios[j].latitude, municipios[j].longitude
            );
            if (d <= 15.0) {
                adicionar_aresta(adj, i, j);
                adicionar_aresta(adj, j, i);
            }
        }
    }

    int *grau = calloc((size_t)n, sizeof(int));
    int *outra_uf = calloc((size_t)n, sizeof(int));
    for (int i = 0; i < n; i++) {
        for (Aresta *a = adj[i]; a != NULL; a = a->prox) {
            grau[i]++;
            if (strcmp(municipios[i].uf, municipios[a->destino].uf) != 0) {
                outra_uf[i]++;
            }
        }
    }

    char ufs[32][IBGE_SIGLA_UF_TAMANHO];
    int num_ufs = 0;
    for (int i = 0; i < n; i++) {
        int existe = 0;
        for (int k = 0; k < num_ufs; k++) {
            if (strcmp(ufs[k], municipios[i].uf) == 0) {
                existe = 1;
                break;
            }
        }
        if (!existe && num_ufs < 32) {
            strcpy(ufs[num_ufs++], municipios[i].uf);
        }
    }
    qsort(ufs, (size_t)num_ufs, IBGE_SIGLA_UF_TAMANHO, comparar_uf);

    printf("Municipio(s) com mais vizinhos (ate 15 km) por UF (total analisado: %d municipios):\n\n", n);
    printf("%-3s | %-32s | %-7s | %-8s | %s\n",
           "UF", "Municipio", "Codigo", "Vizinhos", "Outra UF");
    printf("----+----------------------------------+---------+----------+---------\n");

    for (int k = 0; k < num_ufs; k++) {
        int max_grau = -1;
        for (int i = 0; i < n; i++) {
            if (strcmp(municipios[i].uf, ufs[k]) == 0 && grau[i] > max_grau) {
                max_grau = grau[i];
            }
        }
        for (int i = 0; i < n; i++) {
            if (strcmp(municipios[i].uf, ufs[k]) == 0 && grau[i] == max_grau) {
                printf("%-3s | %-32s | %d | %8d | %8d\n",
                       municipios[i].uf,
                       municipios[i].nome,
                       municipios[i].codigo,
                       grau[i],
                       outra_uf[i]);
            }
        }
    }

    for (int i = 0; i < n; i++) {
        Aresta *a = adj[i];
        while (a) {
            Aresta *prox = a->prox;
            free(a);
            a = prox;
        }
    }
    free(adj);
    free(grau);
    free(outra_uf);
    free(municipios);
    return 0;
}
