#include <math.h>
#include <stdio.h>

#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0
#define PI 3.14159265358979323846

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
    Municipio pf, mossoro;
    IbgeStatus st;

    st = ibgeBuscarMunicipio(2409407, &pf);
    if (st != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar Pau dos Ferros: %s\n", ibgeStatusMensagem(st));
        return 1;
    }

    st = ibgeBuscarMunicipio(2408003, &mossoro);
    if (st != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar Mossoro: %s\n", ibgeStatusMensagem(st));
        return 1;
    }

    double dist = haversine(pf.latitude, pf.longitude, mossoro.latitude, mossoro.longitude);

    printf("Municipio 1: %s (Codigo IBGE: %d)\n", pf.nome, pf.codigo);
    printf("  Latitude: %.6f | Longitude: %.6f\n", pf.latitude, pf.longitude);
    printf("Municipio 2: %s (Codigo IBGE: %d)\n", mossoro.nome, mossoro.codigo);
    printf("  Latitude: %.6f | Longitude: %.6f\n", mossoro.latitude, mossoro.longitude);
    printf("\nDistancia (Haversine): %.2f km\n", dist);

    return 0;
}
