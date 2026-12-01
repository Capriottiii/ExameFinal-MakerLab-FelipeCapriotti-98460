## Testes

### Correspondência com os 7 testes exigidos no enunciado

| Teste exigido | Testes deste documento |
|---|---|
| Condição normal | 7 |
| Condição de atenção | 4 e 5 |
| Condição crítica | 1, 3, 6 e 8 |
| Reconhecimento do alerta pelo botão | 2 e 6 |
| Retorno ao normal e novo alerta crítico | 9 |
| Condição próxima ao limite entre classes | 10 |
| Combinação de valores não utilizada no treinamento | 11 |

### 1. Umido Critico

Houve a alteração do nivel de umidade para averiguar se houve mudança no LED, se apareceu no LCD e se no serial e buzzer informavam a leitura

![alt text](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Umid_crit.png)

### 2. Umido Crítico Mudo

Ao pressionar o botão azul da imagem, o buzzer é silenciado e no LCD aparenta que o erro ou leitura incorreta foi reconhecido

![imagem-teset](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Umid_crit_mudo.png)


### 3. Lux Crítico

Ao sair do padrão de lux, o LDR envia o sinal captado e no leitor LCD e no LED é possivel ver a indicção de Critico, o Buzzer também é acionado

![alt text](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Lux_crit.png)

### 4. Lux Atenção

Para testar a possibilidade de atenção reduzi para metade do valor indicado na tabela de valores aceitados no range de atenção, muda o LCD, atualiza o monitor serial e o led Amarelo é ligado

![alt text](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Lux_atenciao.png)

### 5. Umidade Atenção

Para testar a possibilidade de atenção reduzi o valor para 57% acredito que isso ja é algo a se preocupar se fosse atualmente, porém estamos trabalhando com intervalos maiores para conseguir ter mais precisao na ferramenta

![alt text](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Umid_Atencao.png)


### 6. Temperatura crítica mudo

Estrapolei os valores proximos a zero ºC e maiores de 24ºC, fazendo com que ligasse o led vermelho e soasse o buzzer, porém apertei o botão para ficar como mudo

![Temp_Umid_normal](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Temp_crit_mudo.png)

### 7. Normalidade

Ao inicar a aplicação verificase que nos ranges definidos já estão como normal. Led verde e LCD indicando normalidade

![alt text](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Temp_Umid_normal.png)

### 8. Combinação de desastres

Alterei todos os valores para estrapolar e ligar o alerta critico sem ser mudo

![alt text](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Combinacao.png)

### 9. Retorno ao normal e novo alerta crítico

Teste para verificar se, depois que o alerta crítico termina e o ambiente volta ao normal, uma nova ocorrência crítica faz o buzzer tocar de novo. A temperatura ficou em 24,0 °C e a luz em 76 % o tempo todo, e só a umidade foi alterada. Foram usados dois prints: o retorno do crítico para o normal e o novo crítico.

**Resultado esperado:** ao voltar para a faixa normal o LED verde acende, o LED vermelho apaga e o "MUDO" some do LCD. No novo crítico o LED vermelho acende e o alarme sonoro volta a estar ativo, mesmo que o alarme anterior tenha sido silenciado.

**Valores usados:**
- Retorno ao normal: com o alarme silenciado, a umidade passou de 14,5 % (crítico) para 96,5 % (também crítico), depois 84,5 % (atenção) e por fim 72,5 % (normal).
- Novo crítico: partindo do normal (60,0 % e 69,0 % de umidade), a umidade foi levada a 14,5 %.

**Resultado obtido:**
- No retorno, o Monitor Serial mostrou a sequência "Estado: ATENCAO" e depois "Estado: NORMAL". No fim, o LCD exibia "T24.0C U72% L76% NORMAL", o LED verde estava aceso, e o "MUDO" não aparecia mais. Na passagem direta de 14,5 % para 96,5 % o alarme continuou silenciado, porque o ambiente não saiu do estado crítico.
- No novo crítico, o Serial mostrou "Estado: CRITICO" e o LED vermelho acendeu. Ao apertar o botão, o Serial mostrou "Alarme sonoro silenciado pelo botao" e o LCD passou a exibir "CRITICO MUDO". Essa mensagem só aparece quando o alarme estava ativo no momento do aperto. Se o silêncio anterior tivesse permanecido, o botão teria reativado o som e a mensagem seria outra.

**Análise:** o comportamento bateu com o esperado. O silêncio é desfeito quando o ambiente sai do estado crítico, e uma nova ocorrência crítica volta a ativar o alerta sonoro. O som do buzzer não aparece no print, por isso a comprovação está nas mensagens do Monitor Serial.

![Retorno ao normal](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Retirbi_crit_p2.png)

![Novo alerta crítico](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Retorno_crit.png)

### 10. Condição próxima ao limite entre classes

Teste para verificar se o estado muda no limite definido na tabela de critérios. A temperatura foi mantida em 28,0 °C, que é o limite superior da faixa normal, e a umidade foi movida em torno dos limites de 80 % e 90 %. A luz ficou em 76 %. Foram usados dois prints.

**Resultado esperado:** com os limites do código, 28,0 °C continua NORMAL, porque o limite faz parte da faixa normal. Para a umidade, até 80 % é NORMAL, acima de 80 % e até 90 % é ATENÇÃO, e acima de 90 % é CRÍTICO.

**Valores usados:** temperatura fixa em 28,0 °C. Umidade em 72,5 %, 77,5 %, 83,5 % e 90,5 %.

**Resultado obtido:**
- Com 28,0 °C e 72,5 % de umidade, o LCD mostrou "NORMAL" e o LED verde ficou aceso. O mesmo vale para 77,5 %.
- Com 83,5 % de umidade, o Serial registrou ATENÇÃO.
- Com 90,5 % de umidade, o LCD mostrou "CRITICO" e o LED vermelho acendeu.

**Análise:** o sistema respeitou os limites. A temperatura de 28,0 °C, no limite da faixa normal, não mudou o estado, e a umidade mudou de classe ao cruzar 80 % e 90 %. Os valores de umidade usados ficaram próximos dos limites, e não exatamente neles (por exemplo, 90,5 % em vez de 90,0 %).

![Limite, parte 1](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Estressando_limites.png)

![Limite, parte 2](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Estressando_limites_p2.png)

### 11. Combinação não utilizada no treinamento

Teste para ver como o sistema se comporta com uma combinação de valores que não existe no dataset. A combinação T = 18,0 °C, U = 85,0 % e L ≈ 90 % está numa região reservada: o script `gerar_dataset.py` exclui de propósito temperatura entre 16 e 19 °C, umidade entre 83 e 88 % e luz entre 88 e 95 % (ver `03_tinyml/dataset/metodologia_dataset.md`). Por isso nenhuma amostra de treino ou de teste tem essa combinação.

**Resultado esperado:**
- Regras (ESP32 no Wokwi): ATENÇÃO, porque as três variáveis estão em faixa de atenção. LED amarelo aceso.
- Modelo (Edge Impulse): ATENÇÃO, se generalizar bem. A resposta é registrada na Live classification, cenário 5.

**Valores usados:** temperatura 18,0 °C, umidade 85,0 % e luz ajustada até o LCD mostrar cerca de 90 %.

**Resultado obtido (Wokwi):** [preencher: estado no LCD, LED aceso e linha do Monitor Serial]

**Resultado obtido (Edge Impulse):** o modelo ficou **incerto** (uncertain). As probabilidades foram CRÍTICO 0,55, ATENÇÃO 0,44 e NORMAL 0,01, e nenhuma passou do limiar de confiança de 0,6 do Edge Impulse.

**Análise:** as regras e o modelo não concordaram de forma conclusiva. As regras dão ATENÇÃO, e o modelo não conseguiu decidir, com 0,55 para CRÍTICO e 0,44 para ATENÇÃO. Isso era esperado numa região que ficou fora do treino, e mostra que o modelo generaliza mal para combinações inéditas. O ponto positivo é que ele não afirmou NORMAL (0,01), e o erro mais perigoso seria esse. As regras do ESP32 continuam sendo a referência nos limites. (Resultado do Wokwi: [preencher: estado no LCD, LED aceso e linha do Monitor Serial])

![Combinação inédita no Wokwi](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Combinacao_inedita_wokwi.png)

![Combinação inédita no Edge Impulse](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/03_tinyml/prints/cenarios/cenario_5.png)