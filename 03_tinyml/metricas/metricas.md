# Métricas do modelo TinyML (Edge Impulse)

Projeto: ExameFinal-MakerLab-FelipeCapriotti-98460
Modalidade: **A** (regras no ESP32 + modelo demonstrado no Edge Impulse)
Projeto no Edge Impulse: _adicionar o link_

## Configuração do Impulse

| Item | Valor |
|---|---|
| Tipo de dado | Série temporal, 3 eixos (temperatura, umidade, luminosidade) |
| Janela | 5000 ms |
| Passo da janela | 5000 ms |
| Frequência | 1 Hz |
| Bloco de processamento | Flatten (Average, Minimum e Maximum) |
| Escala dos eixos (Scale axes) | 0,1 |
| Bloco de aprendizado | Classification (rede neural) |
| Entrada da rede | 9 features |
| Camadas | Dense 20, Dense 10, saída com 3 classes |
| Ciclos de treino | 300 |
| Taxa de aprendizado | 0,005 |
| Validação | 20 % dos dados de treino |

## Dados

| Conjunto | NORMAL | ATENÇÃO | CRÍTICO | Total |
|---|---|---|---|---|
| Treino | 60 | 60 | 60 | 180 |
| Teste | 20 | 20 | 20 | 60 |

## Resultado do treino (conjunto de validação)

| Métrica | Valor |
|---|---|
| Acurácia | 80,6 % |
| Loss | 0,44 |
| Área sob a curva ROC | 0,91 |
| Precisão média ponderada | 0,80 |

### Matriz de confusão (validação)

Linhas são a classe real, colunas são a classe prevista pelo modelo.

| Real \ Previsto | ATENÇÃO | CRÍTICO | NORMAL | F1 |
|---|---|---|---|---|
| ATENÇÃO | 55,6 % | 11,1 % | 33,3 % | 0,59 |
| CRÍTICO | 14,3 % | 85,7 % | 0 % | 0,89 |
| NORMAL | 7,7 % | 0 % | 92,3 % | 0,86 |

### Evolução dos treinos

| Tentativa | O que mudou | Acurácia | Loss |
|---|---|---|---|
| 1 | Flatten com 21 features (todas as medidas) | 44,4 % | 2,25 |
| 2 | Flatten reduzido para 9 features (Average, Minimum e Maximum) | 50,0 % | 2,13 |
| 3 | Escala dos eixos em 0,1 | 55,6 % | 1,04 |
| 4 | 300 ciclos e taxa de aprendizado 0,005 | 80,6 % | 0,44 |

## Resultado no conjunto de teste (Model testing)

| Métrica | Valor |
|---|---|
| Acurácia | _preencher após Classify all_ |

Matriz de confusão do teste: _preencher ou anexar o print_

## Demonstração (Live classification) e comparação com as regras

| Cenário | T | U | L | Regras (ESP32) | Modelo (Edge Impulse) | Confiança | Concordam? |
|---|---|---|---|---|---|---|---|
| 1. Normal | 24,0 | 70,0 | 60 | NORMAL | _preencher_ | _preencher_ | |
| 2. Atenção | 30,0 | 65,0 | 55 | ATENÇÃO | _preencher_ | _preencher_ | |
| 3. Crítico | 36,0 | 45,0 | 15 | CRÍTICO | _preencher_ | _preencher_ | |
| 4. Limite | 28,1 | 70,0 | 60 | ATENÇÃO | _preencher_ | _preencher_ | |
| 5. Combinação inédita | 18,0 | 85,0 | 90 | ATENÇÃO | _preencher_ | _preencher_ | |

## Análise

- O modelo reconhece bem o estado **CRÍTICO** (F1 de 0,89) e o **NORMAL** (F1 de 0,86). Essas classes ocupam regiões mais definidas do espaço de valores.
- O estado **ATENÇÃO** é o mais difícil (F1 de 0,59). Ele é a faixa de fronteira entre as outras duas classes, e os valores dessa classe ficam colados aos limites. Por isso o modelo confunde ATENÇÃO com NORMAL em 33,3 % dos casos e com CRÍTICO em 11,1 %.
- Na prática da estufa, o erro mais custoso é prever NORMAL quando o real é CRÍTICO. Na validação isso aconteceu em 0 % dos casos críticos, mas a validação tem poucas amostras e esse número pode variar entre treinos.
- A melhora de 44,4 % para 80,6 % veio de reduzir as features ruidosas (assimetria e curtose em janelas de apenas 5 leituras), reduzir a escala dos eixos e treinar por mais ciclos.
- O dataset é sintético e os rótulos vêm das regras do firmware. Por isso o modelo aprende a imitar essas regras, e não a descobrir critérios novos. As regras do ESP32 seguem como referência de comportamento exato nos limites.
- _Completar a análise com os resultados do Model testing e dos cenários._
