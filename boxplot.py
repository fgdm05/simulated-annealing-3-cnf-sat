import csv
import sys
import os
import matplotlib.pyplot as plt
import statistics
from collections import defaultdict

print(sys.argv)

if len(sys.argv) < 2:
    print(f"Uso: python3 {sys.argv[0]} <pasta>")
    exit(1)

pasta = sys.argv[1]

# pega nome da pasta
# exemplo: csv/uf250 -> uf250
nome_pasta = os.path.basename(os.path.normpath(pasta))

# cria img/uf250
pasta_img = os.path.join("img", nome_pasta)

os.makedirs(pasta_img, exist_ok=True)

# formula_id -> lista de resultados finais
dados_formula = defaultdict(list)

for arquivo in os.listdir(pasta):

    if not arquivo.endswith(".csv"):
        continue

    print(f"Lendo {arquivo}")

    # espera:
    # run_0_formula_0.csv
    try:

        nome_limpo = arquivo.replace(".csv", "")
        partes = nome_limpo.split("_")

        run_id = int(partes[1])
        formula_id = int(partes[3])

    except:
        print(f"Nome inválido: {arquivo}")
        continue

    caminho = os.path.join(pasta, arquivo)

    energias = []

    with open(caminho) as File:

        plots = csv.reader(File, delimiter=';')

        for row in plots:

            if row[0] == 'c':
                continue

            energia = int(row[0])

            energias.append(energia)

    # pega resultado final da run
    resultado_final = energias[-1]

    dados_formula[formula_id].append(resultado_final)

# ============================================
# gera boxplot de cada fórmula
# ============================================

for formula_id, resultados in dados_formula.items():

    media = statistics.mean(resultados)

    if len(resultados) > 1:
        desvio = statistics.stdev(resultados)
    else:
        desvio = 0

    print(f"\nFormula {formula_id}")
    print(f"Resultados: {resultados}")
    print(f"Média: {media}")
    print(f"Desvio padrão: {desvio}")

    plt.figure(figsize=(8, 6))

    plt.boxplot(resultados)

    # plota média
    plt.scatter(
        1,
        media,
        label=f"Média = {media:.2f}"
    )

    plt.ylabel("Cláusulas não satisfeitas")

    plt.title(
        f"Boxplot Fórmula {formula_id}\n"
        f"Média={media:.2f} | DP={desvio:.2f}"
    )

    plt.grid()
    plt.legend()

    nome_img = f"boxplot_formula_{formula_id}.png"

    caminho_img = os.path.join(
        pasta_img,
        nome_img
    )

    plt.savefig(caminho_img)

    plt.close()

    print(f"Gerado: {caminho_img}")
