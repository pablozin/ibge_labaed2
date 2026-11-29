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

typedef struct {
    Municipio municipio;
    double distancia;
} CidadeDistancia;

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

static int comparar_distancia(const void *a, const void *b) {
    const CidadeDistancia *ca = (const CidadeDistancia *)a;
    const CidadeDistancia *cb = (const CidadeDistancia *)b;
    if (ca->distancia < cb->distancia) {
        return -1;
    }
    if (ca->distancia > cb->distancia) {
        return 1;
    }
    return (ca->municipio.codigo > cb->municipio.codigo) -
           (ca->municipio.codigo < cb->municipio.codigo);
}

int main(void) {
    Municipio pf;
    if (!buscar_com_tentativas(2409407, &pf)) {
        fprintf(stderr, "Erro ao consultar Pau dos Ferros.\n");
        return 1;
    }

    ListaCodigos codigos = {NULL, 0, 0};
    IbgeStatus st = ibgeListarMunicipios(coletar_ce_rn_pb, &codigos);
    if (st != IBGE_OK) {
        fprintf(stderr, "Erro ao listar municipios: %s\n", ibgeStatusMensagem(st));
        free(codigos.codigos);
        return 1;
    }

    CidadeDistancia *lista = malloc((size_t)codigos.qtd * sizeof(CidadeDistancia));
    int qtd = 0;
    for (int i = 0; i < codigos.qtd; i++) {
        if (codigos.codigos[i] == 2409407) {
            continue;
        }
        Municipio m;
        if (!buscar_com_tentativas(codigos.codigos[i], &m)) {
            fprintf(stderr, "Aviso: falha ao consultar %d\n", codigos.codigos[i]);
            continue;
        }
        lista[qtd].municipio = m;
        lista[qtd].distancia = haversine(pf.latitude, pf.longitude, m.latitude, m.longitude);
        qtd++;
    }

    qsort(lista, (size_t)qtd, sizeof(CidadeDistancia), comparar_distancia);

    printf("10 municipios mais proximos de %s (%s - %d):\n\n", pf.nome, pf.uf, pf.codigo);
    int limite = qtd < 10 ? qtd : 10;
    for (int i = 0; i < limite; i++) {
        printf("%2d. %-30s (%s) | Codigo: %d | Distancia: %.2f km\n",
               i + 1,
               lista[i].municipio.nome,
               lista[i].municipio.uf,
               lista[i].municipio.codigo,
               lista[i].distancia);
    }

    free(lista);
    free(codigos.codigos);
    return 0;
}
