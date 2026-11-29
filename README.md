**Autores:**
* Pablo Rubens de Moura — Matrícula: 2025022561
* Caio Barreto Meyer — Matrícula: 2023011893
* Carlos Henrique de Queiroz — Matrícula: 2025022528

---

# Introdução e Metodologia

Os exercícios foram implementados em linguagem C (padrão C11) utilizando a biblioteca fornecida (`ibge_api.h` e `libibge.so`) para obtenção dos códigos, nomes, unidades federativas e coordenadas geográficas aproximadas (centro da caixa envolvente da malha municipal do IBGE).

Em todas as questões, cada município representa um vértice e as distâncias entre municípios são calculadas pela fórmula de Haversine, adotando o raio médio da Terra $R = 6371\text{ km}$:

$$
\begin{aligned}
a &= \sin^2\!\left(\frac{\Delta\varphi}{2}\right) + \cos(\varphi_1)\cos(\varphi_2)\sin^2\!\left(\frac{\Delta\lambda}{2}\right) \\
c &= 2\,\mathrm{atan2}\!\left(\sqrt{a},\,\sqrt{1-a}\right) \\
d &= R \cdot c
\end{aligned}
$$

# Questão 1 — Distância entre duas cidades

A consulta aos municípios Pau dos Ferros (`2409407`) e Mossoró (`2408003`) foi feita diretamente por `ibgeBuscarMunicipio` (`src/q1_distancia.c`), retornando os dados da **Tabela 1**.

| Município      | Código IBGE |      Latitude |      Longitude |
|:---------------|------------:|--------------:|---------------:|
| Pau dos Ferros |     2409407 | $-6{,}102950$ | $-38{,}158300$ |
| Mossoró        |     2408003 | $-5{,}185750$ | $-37{,}347100$ |

*Tabela 1 — Dados obtidos pela biblioteca IBGE para Pau dos Ferros e Mossoró.*

Aplicando a fórmula de Haversine às coordenadas obtidas, a distância resultante é de **135,86 km**.

# Questão 2 — Dez cidades mais próximas de Pau dos Ferros

Foram carregados todos os 574 municípios do Rio Grande do Norte (167), Paraíba (223) e Ceará (184). As distâncias em relação a Pau dos Ferros (`2409407`) foram armazenadas em um vetor de estruturas `CidadeDistancia` (excluindo Pau dos Ferros) e ordenadas em ordem crescente via `qsort` (`src/q2_proximas.c`). Os 10 municípios mais próximos estão listados na **Tabela 2**.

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

*Tabela 2 — Dez municípios mais próximos de Pau dos Ferros considerando RN, PB e CE.*

# Questão 3 — Cidades em um raio geográfico

Para os 167 municípios do Rio Grande do Norte, calcularam-se simultaneamente as distâncias até Mossoró (`2408003`) e até Pau dos Ferros (`2409407`), selecionando apenas os municípios com ambas as distâncias menores ou iguais a $100\text{ km}$ (`src/q3_raio.c`). Foram encontrados **8 municípios**, apresentados na Tabela 3.

| Município             | Distância até Mossoró (km) | Distância até Pau dos Ferros (km) |
|:----------------------|---------------------------:|----------------------------------:|
| Apodi                 |                      75,67 |                             61,85 |
| Campo Grande          |                      79,22 |                             96,03 |
| Caraúbas              |                      70,67 |                             72,90 |
| Felipe Guerra         |                      52,18 |                             83,70 |
| Itaú                  |                      94,38 |                             41,73 |
| Janduís               |                      91,14 |                             76,38 |
| Olho d’Água do Borges |                      97,06 |                             51,31 |
| Severiano Melo        |                      95,15 |                             41,94 |

*Tabela 3 — Municípios do RN situados simultaneamente a até 100 km de Mossoró e Pau dos Ferros.*

# Questão 5 — Existe rota entre duas cidades?

Construiu-se um grafo não direcionado com os 167 municípios do Rio Grande do Norte, criando arestas ponderadas pela distância de Haversine sempre que a distância entre dois municípios fosse menor ou igual a 20 km. Em seguida, executou-se uma busca em largura (BFS) a partir de Pau dos Ferros (2409407), com destino a Natal (2408102).

**Resultado:** Não existe rota entre Pau dos Ferros e Natal sob essa restrição. As conexões de até 20 km não são suficientes para ligar as duas cidades, pois o grafo formado fica particionado em componentes desconexas, e Pau dos Ferros e Natal pertencem a componentes distintas.

# Questão 6 — Menor rota por distância

Construiu-se um grafo não direcionado com os 574 municípios do RN, CE e PB, adicionando arestas (inclusive interestaduais) para todo par de municípios cuja distância de Haversine fosse de no máximo 30 km. Aplicando o algoritmo de Dijkstra entre Pau dos Ferros (2409407) e João Pessoa (2507507), encontrou-se uma rota válida com 18 trechos e distância total de **391,06 km**, detalhada na Tabela 4.

| Passo | Município | UF | Trecho (km) |
|---:|---|:---:|---:|
| 1 | Pau dos Ferros | RN | — |
| 2 | Antônio Martins | RN | 29,05 |
| 3 | Catolé do Rocha | PB | 26,66 |
| 4 | São Bento | PB | 28,82 |
| 5 | Serra Negra do Norte | RN | 19,25 |
| 6 | São João do Sabugi | RN | 23,29 |
| 7 | Várzea | PB | 17,51 |
| 8 | São José do Sabugi | PB | 26,13 |
| 9 | Equador | RN | 18,73 |
| 10 | São Vicente do Seridó | PB | 23,95 |
| 11 | Olivedos | PB | 22,60 |
| 12 | Pocinhos | PB | 19,96 |
| 13 | Montadas | PB | 17,46 |
| 14 | Matinhas | PB | 19,11 |
| 15 | Juarez Távora | PB | 22,08 |
| 16 | Gurinhém | PB | 14,16 |
| 17 | Riachão do Poço | PB | 16,47 |
| 18 | Cruz do Espírito Santo | PB | 20,12 |
| 19 | João Pessoa | PB | 25,69 |
| | **Distância total** | | **391,06** |

*Tabela 4 — Menor rota entre Pau dos Ferros e João Pessoa via Dijkstra (limite de 30 km por trecho).*

Observa-se que a permissão de arestas interestaduais foi decisiva para o trajeto, que cruza a divisa entre RN e PB em diferentes trechos até alcançar o litoral paraibano.