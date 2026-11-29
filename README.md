---
author:
- |
  Pablo \[Nome Completo\] — Matrícula: \[Matrícula\]  
  Caio \[Nome Completo\] — Matrícula: \[Matrícula\]  
  Carlos \[Nome Completo\] — Matrícula: \[Matrícula\]
date: Universidade Federal Rural do Semi-Árido (UFERSA)
title: "**Atividade 03: Grafos e Localização de Municípios**"
---

<div class="center">

**Repositório:**
`[Inserir link do repositório acessível para kennedy.lopes@ufersa.edu.br]`

</div>

# Introdução e Metodologia

Os exercícios foram implementados em linguagem C (padrão C11) utilizando
a biblioteca fornecida (`ibge_api.h` e `libibge.so`) para obtenção dos
códigos, nomes, unidades federativas e coordenadas geográficas
aproximadas (centro da caixa envolvente da malha municipal do IBGE).

Em todas as questões, cada município representa um vértice e as
distâncias entre municípios são calculadas pela fórmula de Haversine,
adotando o raio médio da Terra $R = 6371\text{ km}$:
$$a = \sin^2\!\left(\frac{\Delta\varphi}{2}\right) + \cos(\varphi_1)\cos(\varphi_2)\sin^2\!\left(\frac{\Delta\lambda}{2}\right),
\qquad
c = 2\operatorname{atan2}\!\left(\sqrt{a},\,\sqrt{1-a}\right),
\qquad
d = R \cdot c.$$

# Questão 1 — Distância entre duas cidades

A consulta aos municípios Pau dos Ferros (`2409407`) e Mossoró
(`2408003`) foi feita diretamente por `ibgeBuscarMunicipio`
(`src/q1_distancia.c`), retornando os dados da
Tabela <a href="#tab:q1" data-reference-type="ref"
data-reference="tab:q1">1</a>.

<div id="tab:q1">

| Município      | Código IBGE |      Latitude |      Longitude |
|:---------------|------------:|--------------:|---------------:|
| Pau dos Ferros |     2409407 | $-6{,}102950$ | $-38{,}158300$ |
| Mossoró        |     2408003 | $-5{,}185750$ | $-37{,}347100$ |

Dados obtidos pela biblioteca IBGE para Pau dos Ferros e Mossoró.

</div>

Aplicando a fórmula de Haversine às coordenadas obtidas, a distância
resultante é de **135,86 km**.

Esse valor representa a **distância de grande círculo** (menor arco
sobre a superfície esférica terrestre entre os pontos aproximados dos
municípios), não correspondendo à distância percorrida por rodovias, que
depende do traçado viário, relevo e desvios existentes entre as sedes
municipais.

# Questão 2 — Dez cidades mais próximas de Pau dos Ferros

Foram carregados todos os 574 municípios do Rio Grande do Norte (167),
Paraíba (223) e Ceará (184). As distâncias em relação a Pau dos Ferros
(`2409407`) foram armazenadas em um vetor de estruturas
`CidadeDistancia` (excluindo Pau dos Ferros) e ordenadas em ordem
crescente via `qsort` (`src/q2_proximas.c`). Os 10 municípios mais
próximos estão listados na
Tabela <a href="#tab:q2" data-reference-type="ref"
data-reference="tab:q2">2</a>.

<div id="tab:q2">

| Posição | Município              | UF  | Código IBGE | Distância (km) |
|--------:|:-----------------------|:---:|:-----------:|---------------:|
|       1 | Francisco Dantas       | RN  |   2403905   |           9,38 |
|       2 | São Francisco do Oeste | RN  |   2411908   |          12,58 |
|       3 | Rafael Fernandes       | RN  |   2410504   |          13,21 |
|       4 | Encanto                | RN  |   2403301   |          16,80 |
|       5 | Portalegre             | RN  |   2410207   |          17,13 |
|       6 | Serrinha dos Pintos    | RN  |   2413557   |          18,87 |
|       7 | Ereré                  | CE  |   2304277   |          19,31 |
|       8 | Marcelino Vieira       | RN  |   2407302   |          19,84 |
|       9 | Água Nova              | RN  |   2400406   |          20,94 |
|      10 | Taboleiro Grande       | RN  |   2413805   |          22,96 |

Dez municípios mais próximos de Pau dos Ferros considerando RN, PB e CE.

</div>

