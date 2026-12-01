# Gerador do dataset sintetico para o monitor de estufa (Edge Impulse)
# Exame Final Maker Lab - Felipe Capriotti - RM 98460
#
# Gera amostras de temperatura, umidade e luminosidade e classifica cada uma
# com as MESMAS regras do main.ino (NORMAL, ATENCAO, CRITICO).
# Como e sintetico, a origem dos dados e esse script (seed fixa, entao sempre gera o mesmo resultado).

import csv
import random
from pathlib import Path

SEED = 42
AMOSTRAS_POR_CLASSE = 80
TREINO_POR_CLASSE = 60
LINHAS_POR_JANELA = 5
INTERVALO_MS = 1000

CLASSES = ["NORMAL", "ATENCAO", "CRITICO"]
NIVEIS = {"NORMAL": 0, "ATENCAO": 1, "CRITICO": 2}

# regiao reservada: nenhuma amostra do dataset cai aqui (usada no teste 7, combinacao inedita)
REGIAO_RESERVADA = {"temperatura": (16.0, 19.0), "umidade": (83.0, 88.0), "luminosidade": (88, 95)}

# faixas de cada nivel (mesmos limites do main.ino)
FAIXAS = {
    "temperatura": {"NORMAL": [(20.0, 28.0)], "ATENCAO": [(15.0, 20.0), (28.0, 32.0)], "CRITICO": [(5.0, 15.0), (32.0, 45.0)]},
    "umidade": {"NORMAL": [(60.0, 80.0)], "ATENCAO": [(50.0, 60.0), (80.0, 90.0)], "CRITICO": [(20.0, 50.0), (90.0, 100.0)]},
    "luminosidade": {"NORMAL": [(40, 85)], "ATENCAO": [(20, 40), (85, 100)], "CRITICO": [(0, 20)]},
}


def classificar_temperatura(t):
    if t < 15.0 or t > 32.0:
        return "CRITICO"
    if 20.0 <= t <= 28.0:
        return "NORMAL"
    return "ATENCAO"


def classificar_umidade(u):
    if u < 50.0 or u > 90.0:
        return "CRITICO"
    if 60.0 <= u <= 80.0:
        return "NORMAL"
    return "ATENCAO"


def classificar_luminosidade(l):
    if l < 20:
        return "CRITICO"
    if 40 <= l <= 85:
        return "NORMAL"
    return "ATENCAO"


def classificar(t, u, l):
    # o estado final e o pior entre as tres variaveis
    niveis = [classificar_temperatura(t), classificar_umidade(u), classificar_luminosidade(l)]
    return max(niveis, key=lambda n: NIVEIS[n])


def sortear_valor(rng, variavel, nivel):
    faixa = rng.choice(FAIXAS[variavel][nivel])
    if variavel == "luminosidade":
        return rng.randint(faixa[0], faixa[1])
    return round(rng.uniform(faixa[0], faixa[1]), 1)


def na_regiao_reservada(t, u, l):
    r = REGIAO_RESERVADA
    return (r["temperatura"][0] <= t <= r["temperatura"][1]
            and r["umidade"][0] <= u <= r["umidade"][1]
            and r["luminosidade"][0] <= l <= r["luminosidade"][1])


def gerar_amostra(rng, classe):
    # NORMAL: tudo normal | ATENCAO: normal ou atencao | CRITICO: qualquer nivel
    if classe == "NORMAL":
        opcoes, pesos = ["NORMAL"], [1]
    elif classe == "ATENCAO":
        opcoes, pesos = ["NORMAL", "ATENCAO"], [0.4, 0.6]
    else:
        opcoes, pesos = ["NORMAL", "ATENCAO", "CRITICO"], [0.3, 0.3, 0.4]
    while True:
        t = sortear_valor(rng, "temperatura", rng.choices(opcoes, pesos)[0])
        u = sortear_valor(rng, "umidade", rng.choices(opcoes, pesos)[0])
        l = sortear_valor(rng, "luminosidade", rng.choices(opcoes, pesos)[0])
        if classificar(t, u, l) == classe and not na_regiao_reservada(t, u, l):
            return t, u, l


def gerar_todas(rng):
    amostras = []
    usados = set()
    for classe in CLASSES:
        novas = []
        while len(novas) < AMOSTRAS_POR_CLASSE:
            valores = gerar_amostra(rng, classe)
            if valores in usados:
                continue
            usados.add(valores)
            novas.append(valores)
        rng.shuffle(novas)
        for i, (t, u, l) in enumerate(novas):
            conjunto = "treino" if i < TREINO_POR_CLASSE else "teste"
            amostras.append({"classe": classe, "temperatura": t, "umidade": u, "luminosidade": l, "conjunto": conjunto})
    return amostras


def janela_com_ruido(rng, t, u, l):
    # simula varias leituras seguidas do sensor com um pouco de ruido
    linhas = []
    for i in range(LINHAS_POR_JANELA):
        tt = round(t + rng.gauss(0, 0.2), 1)
        uu = round(min(100.0, max(0.0, u + rng.gauss(0, 0.5))), 1)
        ll = int(min(100, max(0, round(l + rng.gauss(0, 1)))))
        linhas.append((i * INTERVALO_MS, tt, uu, ll))
    return linhas


def salvar_csv_amostra(caminho, linhas):
    with open(caminho, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["timestamp", "temperatura", "umidade", "luminosidade"])
        w.writerows(linhas)


def main():
    rng = random.Random(SEED)
    base = Path(__file__).resolve().parent.parent / "dataset"
    pasta_ei = base / "edge_impulse"
    for sub in ["training", "testing", "cenarios"]:
        (pasta_ei / sub).mkdir(parents=True, exist_ok=True)

    amostras = gerar_todas(rng)

    with open(base / "dataset_completo.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["id", "temperatura", "umidade", "luminosidade", "classe", "conjunto"])
        for i, a in enumerate(amostras, start=1):
            w.writerow([i, a["temperatura"], a["umidade"], a["luminosidade"], a["classe"], a["conjunto"]])

    contador = {c: 0 for c in CLASSES}
    for a in amostras:
        contador[a["classe"]] += 1
        pasta = "training" if a["conjunto"] == "treino" else "testing"
        nome = f'{a["classe"]}.{contador[a["classe"]]:03d}.csv'
        linhas = janela_com_ruido(rng, a["temperatura"], a["umidade"], a["luminosidade"])
        salvar_csv_amostra(pasta_ei / pasta / nome, linhas)

    cenarios = {
        "cenario1_normal": (24.0, 70.0, 60),
        "cenario2_atencao": (30.0, 65.0, 55),
        "cenario3_critico": (36.0, 45.0, 15),
        "cenario4_limite": (28.1, 70.0, 60),
        "cenario5_combinacao_inedita": (18.0, 85.0, 90),
    }
    for nome, (t, u, l) in cenarios.items():
        linhas = [(i * INTERVALO_MS, t, u, l) for i in range(LINHAS_POR_JANELA)]
        salvar_csv_amostra(pasta_ei / "cenarios" / f"{nome}.csv", linhas)

    verificar(amostras, cenarios)


def verificar(amostras, cenarios):
    print("Total de amostras:", len(amostras))
    for c in CLASSES:
        tr = sum(1 for a in amostras if a["classe"] == c and a["conjunto"] == "treino")
        te = sum(1 for a in amostras if a["classe"] == c and a["conjunto"] == "teste")
        print(f"  {c}: treino={tr} teste={te}")
    for a in amostras:
        assert classificar(a["temperatura"], a["umidade"], a["luminosidade"]) == a["classe"]
        assert not na_regiao_reservada(a["temperatura"], a["umidade"], a["luminosidade"])
    print("Todas as amostras batem com as regras do firmware e nenhuma cai na regiao reservada.")
    print("Resultado das regras nos cenarios:")
    for nome, (t, u, l) in cenarios.items():
        print(f"  {nome}: T={t} U={u} L={l} -> {classificar(t, u, l)}")


if __name__ == "__main__":
    main()
