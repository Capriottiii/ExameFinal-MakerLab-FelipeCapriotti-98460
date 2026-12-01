## Testes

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

Teste para verificar se, depois que o alerta crítico termina e o ambiente volta ao normal, uma nova ocorrência crítica faz o buzzer tocar de novo. Foram usados dois prints: o retorno do crítico para o normal e o novo crítico.

**Resultado esperado:** ao voltar para a faixa normal o LED verde acende, o LED vermelho apaga e o "MUDO" some do LCD. No novo crítico o LED vermelho acende e o buzzer volta a tocar, mesmo que o alarme anterior tenha sido silenciado.

**Valores usados:** [preencher: temperatura, umidade e luz em cada etapa]

**Resultado obtido:** [preencher: o que apareceu no LCD, nos LEDs e no buzzer em cada etapa]

![Retorno ao normal](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Retirbi_crit_p2.png)

![Novo alerta crítico](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Retorno_crit.png)

### 10. Condição próxima ao limite entre classes

Teste para verificar se o estado muda exatamente no limite definido na tabela de critérios, e não antes nem depois. Os valores foram colocados colados na fronteira entre duas classes. Foram usados dois prints, um de cada lado do limite.

**Resultado esperado:** com os limites do código, 28,0 °C continua NORMAL e 28,1 °C passa para ATENÇÃO (o mesmo vale para 32,0 °C em ATENÇÃO e 32,1 °C em CRÍTICO). Para os outros sensores a lógica é a mesma.

**Valores usados:** [preencher: variável testada e os dois valores usados]

**Resultado obtido:** [preencher: estado mostrado em cada valor e se bateu com o esperado]

![Limite, parte 1](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Estressando_limites.png)

![Limite, parte 2](https://github.com/Capriottiii/ExameFinal-MakerLab-FelipeCapriotti-98460/blob/main/06_testes/prints/Estressando_limites_p2.png)