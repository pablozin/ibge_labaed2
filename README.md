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

## Questão 7 — Município com mais vizinhos por estado

Foram consultados todos os municípios retornados por `ibgeListarMunicipios` (5.571 códigos). Apenas o município recém-emancipado de código `5101837` (Boa Esperança do Norte/MT) retornou erro de formato na API do IBGE (`IBGE_ERRO_RESPOSTA`), totalizando 5.570 municípios analisados (`src/q7_vizinhos_uf.c`).

Construiu-se o grafo não direcionado com arestas entre pares a no máximo 15 km de distância (sem restrição de UF) e determinou-se, para cada estado e para o Distrito Federal, o(s) município(s) de maior grau. A Tabela 5 apresenta os resultados completos. Nos estados em que nenhum par de municípios dista até 15 km (AC, MS, MT, RO e RR), todos os municípios da UF empatam com grau 0.

**Tabela 5:** Município(s) com mais vizinhos (até 15 km) por UF e DF.

| UF | Município | Código IBGE | Vizinhos | Outra UF |
| :---: | :--- | :---: | :---: | :---: |
| AC | Todos os 22 municípios empatados | — | 0 | 0 |
| AL | Belém | 2700805 | 4 | 0 |
| AL | Campestre | 2701357 | 4 | 1 |
| AL | Colônia Leopoldina | 2702108 | 4 | 2 |
| AL | Jacaré dos Homens | 2703403 | 4 | 0 |
| AL | Jundiá | 2703908 | 4 | 0 |
| AL | Mar Vermelho | 2704906 | 4 | 0 |
| AL | Monteirópolis | 2705408 | 4 | 0 |
| AL | Novo Lino | 2705606 | 4 | 1 |
| AL | Olho d'Água das Flores | 2705705 | 4 | 0 |
| AL | Porto de Pedras | 2707404 | 4 | 0 |
| AL | São Brás | 2708204 | 4 | 2 |
| AL | Tanque d'Arca | 2709004 | 4 | 0 |
| AL | Taquarana | 2709103 | 4 | 0 |
| AM | Nhamundá | 1303007 | 1 | 1 |
| AP | Itaubal | 1600253 | 1 | 0 |
| AP | Macapá | 1600303 | 1 | 0 |
| BA | Cruz das Almas | 2909802 | 5 | 0 |
| BA | Governador Mangabeira | 2911600 | 5 | 0 |
| BA | Muniz Ferreira | 2922201 | 5 | 0 |
| CE | Acarape | 2300150 | 3 | 0 |
| CE | Itaitinga | 2306256 | 3 | 0 |
| CE | Maracanaú | 2307650 | 3 | 0 |
| CE | Uruburetama | 2313807 | 3 | 0 |
| DF | Brasília | 5300108 | 0 | 0 |
| ES | Apiacá | 3200508 | 3 | 1 |
| ES | Bom Jesus do Norte | 3201100 | 3 | 1 |
| ES | São José do Calçado | 3204807 | 3 | 1 |
| GO | Nova Veneza | 5215009 | 4 | 0 |
| MA | Bernardo do Mearim | 2101939 | 2 | 0 |
| MA | Esperantinópolis | 2104008 | 2 | 0 |
| MA | Igarapé Grande | 2105203 | 2 | 0 |
| MA | Lago do Junco | 2105807 | 2 | 0 |
| MA | Lago dos Rodrigues | 2105948 | 2 | 0 |
| MA | Luís Domingues | 2106201 | 2 | 0 |
| MA | Matinha | 2106508 | 2 | 0 |
| MA | Olinda Nova do Maranhão | 2107456 | 2 | 0 |
| MA | Paço do Lumiar | 2107506 | 2 | 0 |
| MA | Pedreiras | 2108207 | 2 | 0 |
| MA | São Bento | 2110500 | 2 | 0 |
| MA | São Vicente Ferrer | 2111706 | 2 | 0 |
| MA | Trizidela do Vale | 2112233 | 2 | 0 |
| MG | Guarará | 3128501 | 6 | 0 |
| MG | São José da Lapa | 3162955 | 6 | 0 |
| MS | Todos os 79 municípios empatados | — | 0 | 0 |
| MT | Todos os 141 municípios analisados empatados | — | 0 | 0 |
| PA | Ananindeua | 1500800 | 3 | 0 |
| PB | Lagoa de Dentro | 2508208 | 8 | 0 |
| PB | Lagoa Seca | 2508307 | 8 | 0 |
| PB | Pirpirituba | 2511806 | 8 | 0 |
| PE | Igarassu | 2606804 | 6 | 0 |
| PI | Lagoinha do Piauí | 2205540 | 5 | 0 |
| PR | Doutor Camargo | 4107306 | 4 | 0 |
| PR | Flórida | 4108106 | 4 | 0 |
| PR | Indianópolis | 4110409 | 4 | 0 |
| PR | Japurá | 4112405 | 4 | 0 |
| PR | Ourizona | 4117404 | 4 | 0 |
| PR | São Manoel do Paraná | 4125555 | 4 | 0 |
| RJ | Mesquita | 3302858 | 5 | 0 |
| RN | Luís Gomes | 2407005 | 8 | 3 |
| RO | Todos os 52 municípios empatados | — | 0 | 0 |
| RR | Todos os 15 municípios empatados | — | 0 | 0 |
| RS | Bom Princípio | 4302352 | 9 | 0 |
| RS | Lindolfo Collor | 4311627 | 9 | 0 |
| RS | Presidente Lucena | 4315149 | 9 | 0 |
| RS | Tupandi | 4322251 | 9 | 0 |
| SC | Bom Jesus do Oeste | 4202578 | 8 | 0 |
| SC | Sul Brasil | 4217758 | 8 | 0 |
| SE | Divina Pastora | 2802007 | 7 | 0 |
| SP | Carapicuíba | 3510609 | 7 | 0 |
| SP | Itapevi | 3522505 | 7 | 0 |
| SP | Jandira | 3525003 | 7 | 0 |
| SP | Suzano | 3552502 | 7 | 0 |
| TO | Combinado | 1705557 | 2 | 1 |
| TO | Novo Alegre | 1715150 | 2 | 1 |


## Questão 8 — Caixeiro viajante com municípios iniciados por A ou B

Construiu-se um grafo completo ponderado pelas distâncias de Haversine com os 19 municípios do Rio Grande do Norte iniciados por A ou B (`src/q8_caixeiro.c`). Como $n = 19$, utilizou-se programação dinâmica exata (algoritmo de Held-Karp, complexidade $O(n^2 2^n)$) partindo de Acari (`2400109`) e retornando a Acari, garantindo a rota ótima global.

A rota ótima obtida possui distância geográfica total de **993,81 km**, conforme a Tabela 6.

**Tabela 6:** Rota ótima do Caixeiro Viajante partindo e retornando em Acari (Held-Karp).

| Trecho | Origem | Destino | Distância (km) |
| :---: | :--- | :--- | :---: |
| 1 | Acari | Bodó | 56,67 |
| 2 | Bodó | Barcelona | 56,22 |
| 3 | Barcelona | Brejinho | 65,52 |
| 4 | Brejinho | Baía Formosa | 43,86 |
| 5 | Baía Formosa | Arez | 30,33 |
| 6 | Arez | Bom Jesus | 47,92 |
| 7 | Bom Jesus | Bento Fernandes | 42,94 |
| 8 | Bento Fernandes | Angicos | 80,82 |
| 9 | Angicos | Afonso Bezerra | 22,97 |
| 10 | Afonso Bezerra | Alto do Rodrigues | 16,26 |
| 11 | Alto do Rodrigues | Assú | 44,81 |
| 12 | Assú | Areia Branca | 63,45 |
| 13 | Areia Branca | Baraúna | 69,37 |
| 14 | Baraúna | Apodi | 66,29 |
| 15 | Apodi | Água Nova | 81,40 |
| 16 | Água Nova | Alexandria | 40,48 |
| 17 | Alexandria | Antônio Martins | 18,38 |
| 18 | Antônio Martins | Almino Afonso | 19,93 |
| 19 | Almino Afonso | Acari | 126,18 |
| | | **Distância total** | **993,81** |

### Diferença entre distância geográfica e distância rodoviária

A distância total de **993,81 km** calculada pela atividade corresponde à soma das distâncias geodésicas (em linha reta sobre a esfera terrestre, via Haversine) entre os centros aproximados das caixas envolventes das malhas municipais do IBGE. Já a distância exibida pelo Google Maps considera o percurso real pela malha rodoviária (estradas federais, estaduais e municipais), sujeito a curvas, relevo, travessias de rios, acessos urbanos e ausência de ligação direta entre determinados pares de municípios — como nos trechos **Almino Afonso → Acari** ou **Bento Fernandes → Angicos**. Por esse motivo, a distância rodoviária real é sistematicamente maior do que a distância geográfica calculada por Haversine (que funciona como um limite inferior teórico para o deslocamento entre os pontos)[cite: 1, 2, 3, 4, 5, 6].