/*
 * ============================================================================
 *  CAIXA PARA MONITOR AMBIENTAL COM ESP32 + TinyML  (OpenSCAD)
 *  Exame Final - Project-based Maker Lab 2026.2
 *  Autor: Felipe Capriotti  |  RM 98460
 * ----------------------------------------------------------------------------
 *  Componentes acomodados:
 *    - ESP32 DevKit (30 pinos, 51.5 x 28.5 mm)  -> base, USB na parede esquerda
 *    - DHT22 (15.1 x 25 x 7.7 mm)               -> base, parede direita c/ aletas
 *    - Display LCD 16x2 I2C (80 x 36 mm)        -> tampa (janela + 4 postes M3)
 *    - 3 LEDs 5 mm (verde, amarelo, vermelho)   -> tampa (furos + suportes)
 *    - Push-button 12 mm (painel)               -> tampa
 *    - LDR 5 mm                                 -> tampa (janela de luz)
 *    - Buzzer 12 mm                             -> tampa (suporte + furos de som)
 *    - Resistores 220 ohm                       -> ficam soltos/fiados no interior
 *
 *  Peças: BASE e TAMPA removível (4 parafusos M3 nos cantos + aba de encaixe).
 *
 *  COMO USAR:
 *    Altere a variável "peca" abaixo e pressione F5 (preview) / F6 (render):
 *      "montagem"  -> caixa fechada
 *      "explodido" -> tampa levantada (para as imagens do relatório)
 *      "lado_a_lado" -> base e tampa lado a lado, tampa com a face gravada p/ cima
 *      "base"      -> só a base          (exportar STL)
 *      "tampa"     -> só a tampa         (exportar STL, posição de montagem)
 *      "impressao" -> base + tampa virada de cabeça p/ baixo (pronta p/ imprimir)
 *
 *  Pela linha de comando:
 *      openscad -D 'peca="base"'  -o base.stl  caixa_monitor_ambiental.scad
 *      openscad -D 'peca="tampa"' -o tampa.stl caixa_monitor_ambiental.scad
 *
 *  Todas as medidas estão em milímetros.
 * ============================================================================
 */

// ----------------------------------------------------------------------------
// 1. SELEÇÃO DA PEÇA
// ----------------------------------------------------------------------------
peca = "lado_a_lado";            // "montagem" | "explodido" | "lado_a_lado" | "base" | "tampa" | "impressao"
mostrar_componentes = true;   // fantasmas dos componentes (só no preview, não vão para o STL)

$fn = 48;

// ----------------------------------------------------------------------------
// 2. IDENTIFICAÇÃO DO AUTOR (gravada na peça)
// ----------------------------------------------------------------------------
autor_nome = "FELIPE CAPRIOTTI";
autor_rm   = "98460";
autor_ini  = "FC";
fonte      = "Liberation Sans:style=Bold";
grav_prof  = 0.6;             // profundidade da gravação

// ----------------------------------------------------------------------------
// 3. DIMENSÕES DOS COMPONENTES (ajuste conforme o seu módulo real)
// ----------------------------------------------------------------------------
// ESP32 DevKit
esp_pcb      = [51.5, 28.5, 1.6];   // comprimento, largura, espessura da placa
esp_standoff = 4.5;                 // altura do apoio (folga p/ pinos soldados)
usb_larg     = 14;                  // abertura USB (cabo com capa)
usb_alt      = 9;

// DHT22 (se usar DHT11: [5.5, 12, 15.5] -> o suporte se adapta sozinho)
dht_corpo    = [7.7, 15.1, 25];     // espessura(x), largura(y), altura(z)
dht_base_z   = 9;                   // altura da base do sensor acima do piso

// LCD 16x2 com módulo I2C
lcd_pcb      = [80, 36];            // placa
lcd_furos    = [75, 31];            // distância entre furos de fixação
lcd_janela   = [66, 17.5];          // janela visível (área útil 64.5 x 16 + folga)
lcd_pos      = [0, 17];             // centro do LCD na tampa (x, y)
lcd_poste_h  = 5;                   // altura dos postes sob a tampa
lcd_poste_d  = 6;

// LEDs, botão, LDR, buzzer
led_d        = 5.2;                 // furo p/ LED 5 mm
led_boss_d   = 8;
botao_d      = 12.2;                // furo p/ botão de painel 12 mm (para tátil 6 mm use ~7)
ldr_d        = 5.6;                 // furo p/ LDR 5 mm
ldr_boss_d   = 9;
buz_d        = 12.4;                // buzzer 12 mm (encaixe)
buz_boss_d   = 16;

// Posições na tampa (x, y) com origem no centro da caixa
led_y        = -20;
led_x        = [-48, -30, -12];     // verde, amarelo, vermelho
led_nome     = ["NORMAL", "ATENCAO", "CRITICO"];
botao_pos    = [12, led_y];
ldr_pos      = [32, led_y];
buz_pos      = [48, led_y];

// ----------------------------------------------------------------------------
// 4. PARÂMETROS DA CAIXA
// ----------------------------------------------------------------------------
parede   = 2.4;          // espessura das paredes
piso     = 2.4;          // espessura do fundo
int_x    = 120;          // medida interna (comprimento)
int_y    = 80;           // medida interna (largura)
int_z    = 40;           // altura interna útil (piso até a tampa)
raio     = 3;            // raio dos cantos externos
folga    = 0.3;          // folga de encaixe tampa/base
tampa_e  = 3;            // espessura da placa da tampa
aba_e    = 1.6;          // espessura da aba de encaixe
aba_h    = 3;            // altura da aba de encaixe

// Fixação: 4 postes nos cantos, parafuso M3
poste_d   = 7;
piloto_d  = 2.6;         // furo-guia (parafuso autorrosqueante M3 x 12)
piloto_h  = 12;
furo_tampa = 3.4;        // furo passante na tampa (M3)

// Valores derivados
ext_x  = int_x + 2*parede;
ext_y  = int_y + 2*parede;
base_h = piso + int_z;

poste_pos = [ for (sx = [-1, 1], sy = [-1, 1])
                [sx*(int_x/2 - poste_d/2 + 0.2), sy*(int_y/2 - poste_d/2 + 0.2)] ];

// ESP32: borda esquerda encostada perto da parede (conector USB para fora)
esp_c = [-int_x/2 + 1.5 + esp_pcb[0]/2, 0];

// ----------------------------------------------------------------------------
// 5. MÓDULOS UTILITÁRIOS
// ----------------------------------------------------------------------------
module retangulo_arredondado(x, y, r) {
    offset(r = r) square([x - 2*r, y - 2*r], center = true);
}

module gravar_texto(txt, tam, pos, h = grav_prof) {
    // texto gravado (subtraído) a partir de z = 0 para cima
    translate([pos[0], pos[1], 0])
        linear_extrude(h + 0.01)
            text(txt, size = tam, font = fonte, halign = "center", valign = "center");
}

// ----------------------------------------------------------------------------
// 6. BASE
// ----------------------------------------------------------------------------
module casca_base() {
    difference() {
        linear_extrude(base_h) retangulo_arredondado(ext_x, ext_y, raio);
        translate([0, 0, piso])
            linear_extrude(int_z + 0.01) square([int_x, int_y], center = true);
    }
}

module postes_parafuso() {
    for (p = poste_pos)
        translate([p[0], p[1], 0])
            difference() {
                cylinder(d = poste_d, h = base_h);
                translate([0, 0, base_h - piloto_h]) cylinder(d = piloto_d, h = piloto_h + 0.01);
            }
}

// Berço do ESP32: apoios nas pontas (entre as fileiras de pinos) + guias laterais
module berco_esp32() {
    alt_guia = esp_standoff + esp_pcb[2] + 2.5;
    ex = esp_pcb[0]; ey = esp_pcb[1];
    // apoios sob as duas extremidades da placa
    for (sx = [-1, 1])
        translate([esp_c[0] + sx*(ex/2 - 2), esp_c[1], piso + (esp_standoff)/2 - 0.005])
            cube([4, 10, esp_standoff + 0.01], center = true);
    // guias laterais (4 blocos) com folga de 0.4 mm
    for (sx = [-1, 1], sy = [-1, 1])
        translate([esp_c[0] + sx*(ex/2 - 5), esp_c[1] + sy*(ey/2 + 0.4 + 0.8), piso])
            translate([-4, -0.8, 0]) cube([8, 1.6, alt_guia]);
    // batente do lado oposto ao USB
    translate([esp_c[0] + ex/2 + 0.4, esp_c[1] - 5, piso]) cube([1.6, 10, alt_guia]);
}

// Suporte do DHT22 encostado na parede direita (face do sensor voltada p/ aletas)
module suporte_dht() {
    gx  = int_x/2;                       // face interna da parede direita
    tol = 0.4;
    w   = dht_corpo[1] + 2*tol;
    z0  = piso + dht_base_z;
    t   = 1.6;
    // guias laterais
    for (s = [-1, 1])
        translate([gx - 10, s*(w/2 + t/2) - t/2, piso])
            cube([10, t, dht_base_z + dht_corpo[2]]);
    // trilhos de apoio (deixam o centro livre p/ os pinos)
    for (s = [-1, 1])
        translate([gx - dht_corpo[0] - tol, s*(w/2 - 1.2) - 1.2, piso])
            cube([dht_corpo[0] + tol, 2.4, dht_base_z]);
    // batente traseiro
    translate([gx - dht_corpo[0] - tol - t, -w/2, piso])
        cube([t, w, dht_base_z + dht_corpo[2]*0.6]);
}

module aberturas_dht() {
    // 5 aletas de ventilação na parede direita, na altura do sensor
    z0 = piso + dht_base_z;
    for (i = [-2 : 2])
        translate([int_x/2 - 0.5, i*3 - 0.9, z0 + 3])
            cube([parede + 1, 1.8, dht_corpo[2] - 6]);
}

module abertura_usb() {
    zc = piso + esp_standoff + esp_pcb[2] + 1.3;     // centro do conector micro-USB
    translate([-int_x/2 - parede - 0.5, esp_c[1] - usb_larg/2, zc - usb_alt/2])
        cube([parede + 1, usb_larg, usb_alt]);
}

module gravacao_base() {
    // iniciais + RM no fundo externo (espelhado p/ ler olhando por baixo)
    translate([0, 0, -0.01])
        mirror([1, 0, 0]) {
            gravar_texto(str(autor_ini, " - RM ", autor_rm), 7, [0, 6]);
            gravar_texto("MONITOR AMBIENTAL ESP32", 4, [0, -6]);
        }
}

module base() {
    difference() {
        union() {
            casca_base();
            postes_parafuso();
            berco_esp32();
            suporte_dht();
        }
        abertura_usb();
        aberturas_dht();
        gravacao_base();
    }
}

// ----------------------------------------------------------------------------
// 7. TAMPA  (sistema local: z = 0 é a face inferior da placa; aba desce em z < 0)
// ----------------------------------------------------------------------------
module aba_encaixe() {
    ix = int_x - 2*folga;
    iy = int_y - 2*folga;
    translate([0, 0, -aba_h])
        linear_extrude(aba_h + 0.01)
            difference() {
                square([ix, iy], center = true);
                square([ix - 2*aba_e, iy - 2*aba_e], center = true);
                for (p = poste_pos) translate(p) circle(d = poste_d + 1);   // folga dos postes
            }
}

module suportes_lcd() {
    for (sx = [-1, 1], sy = [-1, 1])
        translate([lcd_pos[0] + sx*lcd_furos[0]/2, lcd_pos[1] + sy*lcd_furos[1]/2, -lcd_poste_h])
            difference() {
                cylinder(d = lcd_poste_d, h = lcd_poste_h + 0.01);
                translate([0, 0, -0.01]) cylinder(d = piloto_d, h = 8);
            }
}

module anel_suporte(pos, d_int, d_ext, h = 4) {
    translate([pos[0], pos[1], -h])
        difference() {
            cylinder(d = d_ext, h = h + 0.01);
            translate([0, 0, -0.01]) cylinder(d = d_int, h = h + 0.1);
        }
}

module suportes_tampa() {
    suportes_lcd();
    for (x = led_x) anel_suporte([x, led_y], led_d, led_boss_d, 4);
    anel_suporte(ldr_pos, ldr_d, ldr_boss_d, 4);
    anel_suporte(buz_pos, buz_d, buz_boss_d, 5);
}

module furos_tampa() {
    // parafusos de fixação (com rebaixo cônico para a cabeça)
    for (p = poste_pos)
        translate(p) {
            translate([0, 0, -1]) cylinder(d = furo_tampa, h = tampa_e + 2);
            translate([0, 0, tampa_e - 1.7]) cylinder(d1 = furo_tampa, d2 = furo_tampa + 3.4, h = 1.71);
        }
    // janela do LCD
    translate([lcd_pos[0] - lcd_janela[0]/2, lcd_pos[1] - lcd_janela[1]/2, -1])
        cube([lcd_janela[0], lcd_janela[1], tampa_e + 2]);
    // LEDs
    for (x = led_x) translate([x, led_y, -6]) cylinder(d = led_d, h = tampa_e + 7);
    // botão
    translate([botao_pos[0], botao_pos[1], -1]) cylinder(d = botao_d, h = tampa_e + 2);
    // LDR
    translate([ldr_pos[0], ldr_pos[1], -6]) cylinder(d = ldr_d, h = tampa_e + 7);
    // furos de som do buzzer (padrão hexagonal)
    translate([buz_pos[0], buz_pos[1], -1]) {
        cylinder(d = 1.8, h = tampa_e + 2);
        for (a = [0 : 60 : 300])
            rotate(a) translate([3.2, 0, 0]) cylinder(d = 1.8, h = tampa_e + 2);
    }
}

module gravacao_tampa() {
    z = tampa_e - grav_prof;
    translate([0, 0, z]) {
        // identificação do autor
        gravar_texto(str(autor_nome, " - RM ", autor_rm), 4, [0, -35.5]);
        // rótulos
        for (i = [0 : 2]) gravar_texto(led_nome[i], 2.4, [led_x[i], led_y - 8]);
        gravar_texto("SILENCIAR", 2.4, [botao_pos[0], led_y - 8]);
        gravar_texto("LDR", 2.4, [ldr_pos[0], led_y - 8]);
        gravar_texto("BUZZER", 2.4, [buz_pos[0], led_y - 10.5]);
    }
}

module tampa() {
    difference() {
        union() {
            linear_extrude(tampa_e) retangulo_arredondado(ext_x, ext_y, raio);
            aba_encaixe();
            suportes_tampa();
        }
        furos_tampa();
        gravacao_tampa();
    }
}

// ----------------------------------------------------------------------------
// 8. COMPONENTES FANTASMA (apenas para conferir folgas no preview)
// ----------------------------------------------------------------------------
module componentes_fantasma() {
    // ESP32 + módulo
    color("DarkGreen", 0.5)
        translate([esp_c[0] - esp_pcb[0]/2, esp_c[1] - esp_pcb[1]/2, piso + esp_standoff])
            cube([esp_pcb[0], esp_pcb[1], esp_pcb[2]]);
    // DHT22
    color("Gainsboro", 0.6)
        translate([int_x/2 - dht_corpo[0], -dht_corpo[1]/2, piso + dht_base_z])
            cube(dht_corpo);
    // LCD (PCB + módulo I2C)
    color("Blue", 0.4)
        translate([lcd_pos[0] - lcd_pcb[0]/2, lcd_pos[1] - lcd_pcb[1]/2, base_h - lcd_poste_h - 1.6])
            cube([lcd_pcb[0], lcd_pcb[1], 1.6]);
    color("Blue", 0.3)
        translate([lcd_pos[0] - 20, lcd_pos[1] + lcd_pcb[1]/2 - 12, base_h - lcd_poste_h - 1.6 - 11])
            cube([40, 10, 11]);
    // LEDs
    for (i = [0 : 2])
        color(["LimeGreen", "Gold", "Red"][i], 0.8)
            translate([led_x[i], led_y, base_h - 8]) cylinder(d = 5, h = 8 + tampa_e + 5);
    // buzzer
    color("DimGray", 0.7) translate([buz_pos[0], buz_pos[1], base_h - 9.5]) cylinder(d = 12, h = 9.5);
}

// ----------------------------------------------------------------------------
// 9. MONTAGEM / SAÍDA
// ----------------------------------------------------------------------------
module montagem(afastamento = 0) {
    color("SteelBlue") base();
    color("LightSteelBlue") translate([0, 0, base_h + afastamento]) tampa();
    if (mostrar_componentes) %componentes_fantasma();
}

if (peca == "base") {
    base();
} else if (peca == "tampa") {
    translate([0, 0, base_h]) tampa();
} else if (peca == "explodido") {
    montagem(afastamento = 35);
} else if (peca == "lado_a_lado") {
    // base e tampa lado a lado, tampa com a face gravada para cima (ideal p/ imagens)
    color("SteelBlue") base();
    color("LightSteelBlue") translate([ext_x + 10, 0, 0]) tampa();
} else if (peca == "impressao") {
    base();
    translate([ext_x + 10, 0, tampa_e]) rotate([180, 0, 0]) tampa();   // tampa de cabeça p/ baixo
} else {
    montagem();
}

// ----------------------------------------------------------------------------
// 10. PRINCIPAIS DIMENSÕES (aparecem no console do OpenSCAD)
// ----------------------------------------------------------------------------
echo(str("Externa: ", ext_x, " x ", ext_y, " x ", base_h + tampa_e, " mm (C x L x A, fechada)"));
echo(str("Interna util: ", int_x, " x ", int_y, " x ", int_z, " mm"));
echo(str("Parede: ", parede, " mm | Piso: ", piso, " mm | Tampa: ", tampa_e, " mm"));
echo(str("Janela LCD: ", lcd_janela[0], " x ", lcd_janela[1], " mm"));
echo(str("Abertura USB: ", usb_larg, " x ", usb_alt, " mm"));