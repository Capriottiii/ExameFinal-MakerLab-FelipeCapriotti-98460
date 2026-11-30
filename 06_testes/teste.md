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