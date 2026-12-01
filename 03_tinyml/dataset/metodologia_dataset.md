# Metodologia do dataset

Projeto: ExameFinal-MakerLab-FelipeCapriotti-98460

## Origem dos dados

O dataset é **sintético**. Foi gerado pelo script `03_tinyml/scripts/gerar_dataset.py`, que usa uma semente fixa (`SEED = 42`). Rodar o script de novo gera exatamente os mesmos dados. Não foram coletados dados reais de uma estufa.

## Como as amostras foram geradas

1. Cada amostra tem três entradas: temperatura (°C), umidade (%) e luminosidade (%).
2. Os valores são sorteados dentro das faixas definidas para a estufa (mesmos limites do `main.ino`):

| Variável | NORMAL | ATENÇÃO | CRÍTICO |
|---|---|---|---|
| Temperatura | 20 a 28 °C | 15 a 20 ou 28 a 32 °C | 5 a 15 ou 32 a 45 °C |
| Umidade | 60 a 80 % | 50 a 60 ou 80 a 90 % | 20 a 50 ou 90 a 100 % |
| Luminosidade | 40 a 85 % | 20 a 40 ou 85 a 100 % | 0 a 20 % |

3. Cada amostra recebe a classe pelas **mesmas regras do firmware**: o estado final é o pior entre as três variáveis.
4. Para cada classe o script sorteia o nível de cada variável e só aceita a amostra se a regra resultar na classe desejada:
   - **NORMAL:** as três variáveis em faixa normal.
   - **ATENÇÃO:** variáveis normais ou em atenção, com pelo menos uma em atenção.
   - **CRÍTICO:** qualquer nível, com pelo menos uma variável crítica. Assim há críticos de uma só variável e de várias.
5. Não há amostras repetidas.
6. Temperatura e umidade têm uma casa decimal. A luminosidade é inteira.

## Quantidade e divisão

| Classe | Treino | Teste | Total |
|---|---|---|---|
| NORMAL | 60 | 20 | 80 |
| ATENÇÃO | 60 | 20 | 80 |
| CRÍTICO | 60 | 20 | 80 |
| **Total** | **180** | **60** | **240** |

O mínimo exigido é de 150 amostras, com 50 por classe. A divisão é de 75 % para treino e 25 % para teste, por classe, feita depois de embaralhar.

## Formato para o Edge Impulse

Cada amostra vira um arquivo CSV com 5 leituras seguidas (1 por segundo) e um pouco de ruído (aproximadamente ±0,2 °C, ±0,5 % de umidade e ±1 % de luz), simulando a oscilação do sensor. O nome do arquivo traz a classe (`NORMAL.001.csv`), e o Edge Impulse usa esse prefixo como rótulo.

- `dataset/edge_impulse/training/`: 180 arquivos.
- `dataset/edge_impulse/testing/`: 60 arquivos.
- `dataset/dataset_completo.csv`: uma linha por amostra, com os valores centrais, a classe e o conjunto.

## Região reservada (teste 7)

Uma pequena região de valores foi **excluída do dataset de propósito**: temperatura de 16 a 19 °C, umidade de 83 a 88 % e luminosidade de 88 a 95 %. O teste 7 usa a combinação T = 18 °C, U = 85 % e L = 90 %, que cai nessa região. Assim ela não foi usada no treinamento.

## Cenários de comparação

A pasta `dataset/edge_impulse/cenarios/` tem 5 arquivos para a classificação ao vivo no Edge Impulse e para a comparação com as regras do ESP32:

| Cenário | T | U | L | Regras |
|---|---|---|---|---|
| 1. Normal | 24,0 | 70,0 | 60 | NORMAL |
| 2. Atenção | 30,0 | 65,0 | 55 | ATENÇÃO |
| 3. Crítico | 36,0 | 45,0 | 15 | CRÍTICO |
| 4. Limite | 28,1 | 70,0 | 60 | ATENÇÃO |
| 5. Combinação inédita | 18,0 | 85,0 | 90 | ATENÇÃO |

## Limitações

- Os valores são sorteados de forma independente em cada faixa, sem a correlação que existe em uma estufa real (por exemplo, calor e umidade baixa juntos).
- Como os rótulos vêm das regras, o modelo aprende a imitar essas regras e não descobre critérios novos.
- O ruído é simulado, e não medido.
