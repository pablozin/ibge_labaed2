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

static int coletar_rn(int codigo, const char *nome, void *ctx) {
    (void)nome;
    if (codigo / 100000 != 24) {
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

int main(void) {
    ListaCodigos codigos = {NULL, 0, 0};
    IbgeStatus st = ibgeListarMunicipios(coletar_rn, &codigos);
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
        } else if (municipios[n].codigo == 2408102) {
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
            if (d <= 20.0) {
                adicionar_aresta(adj, i, j, d);
                adicionar_aresta(adj, j, i, d);
            }
        }
    }

    unsigned char *visitado = calloc((size_t)n, sizeof(unsigned char));
    int *anterior = malloc((size_t)n * sizeof(int));
    int *fila = malloc((size_t)n * sizeof(int));
    for (int i = 0; i < n; i++) {
        anterior[i] = -1;
    }

    int ini = 0, fim = 0;
    visitado[origem] = 1;
    fila[fim++] = origem;

    while (ini < fim) {
        int u = fila[ini++];
        if (u == destino) {
            break;
        }
        for (Aresta *a = adj[u]; a != NULL; a = a->prox) {
            if (!visitado[a->destino]) {
                visitado[a->destino] = 1;
                anterior[a->destino] = u;
                fila[fim++] = a->destino;
            }
        }
    }

    if (!visitado[destino]) {
        printf("Nao existe rota entre Pau dos Ferros e Natal usando conexoes de ate 20 km. As conexoes de ate 20 km nao sao suficientes para ligar as duas cidades.\n");
    } else {
        int *caminho = malloc((size_t)n * sizeof(int));
        int tam = 0;
        for (int v = destino; v != -1; v = anterior[v]) {
            caminho[tam++] = v;
        }

        printf("Rota encontrada entre Pau dos Ferros e Natal (BFS, limite 20 km):\n\n");
        double total = 0.0;
        for (int i = tam - 1; i >= 0; i--) {
            int u = caminho[i];
            if (i == tam - 1) {
                printf("1. %s (%d)\n", municipios[u].nome, municipios[u].codigo);
            } else {
                int prev = caminho[i + 1];
                double trecho = haversine(
                    municipios[prev].latitude, municipios[prev].longitude,
                    municipios[u].latitude, municipios[u].longitude
                );
                total += trecho;
                printf("%d. %s (%d) [trecho: %.2f km]\n",
                       tam - i, municipios[u].nome, municipios[u].codigo, trecho);
            }
        }
        printf("\nTotal de municipios na rota: %d | Distancia acumulada: %.2f km\n", tam, total);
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
    free(visitado);
    free(anterior);
    free(fila);
    free(municipios);
    return 0;
}
