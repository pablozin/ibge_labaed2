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

int main(void) {
    Municipio mossoro, pf;
    if (!buscar_com_tentativas(2408003, &mossoro) || !buscar_com_tentativas(2409407, &pf)) {
        fprintf(stderr, "Erro ao consultar municipios de referencia.\n");
        return 1;
    }

    ListaCodigos codigos = {NULL, 0, 0};
    IbgeStatus st = ibgeListarMunicipios(coletar_rn, &codigos);
    if (st != IBGE_OK) {
        fprintf(stderr, "Erro ao listar municipios: %s\n", ibgeStatusMensagem(st));
        free(codigos.codigos);
        return 1;
    }

    printf("Municipios do RN a no maximo 100 km de Mossoro e de Pau dos Ferros:\n\n");
    int encontrados = 0;
    for (int i = 0; i < codigos.qtd; i++) {
        Municipio m;
        if (!buscar_com_tentativas(codigos.codigos[i], &m)) {
            fprintf(stderr, "Aviso: falha ao consultar %d\n", codigos.codigos[i]);
            continue;
        }
        double d_mos = haversine(m.latitude, m.longitude, mossoro.latitude, mossoro.longitude);
        double d_pf = haversine(m.latitude, m.longitude, pf.latitude, pf.longitude);
        if (d_mos <= 100.0 && d_pf <= 100.0) {
            printf("%-30s | Mossoro: %6.2f km | Pau dos Ferros: %6.2f km\n",
                   m.nome, d_mos, d_pf);
            encontrados++;
        }
    }

    printf("\nTotal de municipios encontrados: %d\n", encontrados);
    free(codigos.codigos);
    return 0;
}
