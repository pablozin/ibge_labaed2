#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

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
    double peso;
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

static int coletar_ce_rn_pb(int codigo, const char *nome, void *ctx) {
    (void)nome;
    int uf = codigo / 100000;
    if (uf != 23 && uf != 24 && uf != 25) {
        return 1;
    }
    ListaCodigos *lista = (ListaCodigos *)ctx;
    if (lista->qtd == lista->cap) {
        int nova_cap = lista->cap == 0 ? 256 : lista->cap * 2;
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

static void adicionar_aresta(Aresta **adj, int u, int v, double peso) {
    Aresta *a = malloc(sizeof(Aresta));
    a->destino = v;
    a->peso = peso;
    a->prox = adj[u];
    adj[u] = a;
}

static double limite_minimo_conexao(const Municipio *m, int n, int origem, int destino) {
    double *gargalo = malloc((size_t)n * sizeof(double));
    unsigned char *usado = calloc((size_t)n, sizeof(unsigned char));
    for (int i = 0; i < n; i++) {
        gargalo[i] = DBL_MAX;
    }
    gargalo[origem] = 0.0;

    for (int passo = 0; passo < n; passo++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!usado[i] && (u < 0 || gargalo[i] < gargalo[u])) {
                u = i;
            }
        }
        if (u < 0 || u == destino) {
            break;
        }
        usado[u] = 1;
        for (int v = 0; v < n; v++) {
            if (usado[v]) {
                continue;
            }
            double d = haversine(m[u].latitude, m[u].longitude, m[v].latitude, m[v].longitude);
            double cand = gargalo[u] > d ? gargalo[u] : d;
            if (cand < gargalo[v]) {
                gargalo[v] = cand;
            }
        }
    }

    double res = gargalo[destino];
    free(gargalo);
    free(usado);
    return res;
}

int main(void) {
    ListaCodigos codigos = {NULL, 0, 0};
    IbgeStatus st = ibgeListarMunicipios(coletar_ce_rn_pb, &codigos);
    if (st != IBGE_OK) {
        fprintf(stderr, "Erro ao listar municipios: %s\n", ibgeStatusMensagem(st));
        free(codigos.codigos);
        return 1;
    }

    Municipio *municipios = malloc((size_t)codigos.qtd * sizeof(Municipio));
    int n = 0;
    int origem = -1, destino = -1;
    for (int i = 0; i < codigos.qtd; i++) {
        if (!buscar_com_tentativas(codigos.codigos[i], &municipios[n])) {
            fprintf(stderr, "Aviso: falha ao consultar %d\n", codigos.codigos[i]);
            continue;
        }
        if (municipios[n].codigo == 2409407) {
            origem = n;
        } else if (municipios[n].codigo == 2507507) {
            destino = n;
        }
        n++;
    }
    free(codigos.codigos);

    if (origem < 0 || destino < 0) {
        fprintf(stderr, "Municipio de origem ou destino nao encontrado.\n");
        free(municipios);
        return 1;
    }

    Aresta **adj = calloc((size_t)n, sizeof(Aresta *));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double d = haversine(
                municipios[i].latitude, municipios[i].longitude,
                municipios[j].latitude, municipios[j].longitude
            );
            if (d <= 30.0) {
                adicionar_aresta(adj, i, j, d);
                adicionar_aresta(adj, j, i, d);
            }
        }
    }

    double *dist = malloc((size_t)n * sizeof(double));
    int *anterior = malloc((size_t)n * sizeof(int));
    unsigned char *visitado = calloc((size_t)n, sizeof(unsigned char));
    for (int i = 0; i < n; i++) {
        dist[i] = DBL_MAX;
        anterior[i] = -1;
    }
    dist[origem] = 0.0;

    for (int passo = 0; passo < n; passo++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visitado[i] && (u < 0 || dist[i] < dist[u])) {
                u = i;
            }
        }
        if (u < 0 || dist[u] == DBL_MAX) {
            break;
        }
        visitado[u] = 1;
        if (u == destino) {
            break;
        }
        for (Aresta *a = adj[u]; a != NULL; a = a->prox) {
            if (!visitado[a->destino] && dist[u] + a->peso < dist[a->destino]) {
                dist[a->destino] = dist[u] + a->peso;
                anterior[a->destino] = u;
            }
        }
    }

    if (dist[destino] == DBL_MAX) {
        double minimo = limite_minimo_conexao(municipios, n, origem, destino);
        printf("Nao existe rota entre Pau dos Ferros e Joao Pessoa com limite de 30 km.\n");
        printf("Limite minimo necessario para existir caminho: %.2f km\n", minimo);
    } else {
        int *caminho = malloc((size_t)n * sizeof(int));
        int tam = 0;
        for (int v = destino; v != -1; v = anterior[v]) {
            caminho[tam++] = v;
        }

        printf("Menor rota entre Pau dos Ferros e Joao Pessoa (Dijkstra, limite 30 km):\n\n");
        for (int i = tam - 1; i >= 0; i--) {
            int u = caminho[i];
            if (i == tam - 1) {
                printf(" 1. %s (%s)\n", municipios[u].nome, municipios[u].uf);
            } else {
                int prev = caminho[i + 1];
                double trecho = haversine(
                    municipios[prev].latitude, municipios[prev].longitude,
                    municipios[u].latitude, municipios[u].longitude
                );
                printf("%2d. %-30s (%s) | trecho: %5.2f km\n",
                       tam - i, municipios[u].nome, municipios[u].uf, trecho);
            }
        }
        printf("\nDistancia total: %.2f km (%d trechos)\n", dist[destino], tam - 1);
        free(caminho);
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
    free(dist);
    free(anterior);
    free(visitado);
    free(municipios);
    return 0;
}
