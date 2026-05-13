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

# exemplo:
# csv/uf250 -> uf250
nome_pasta = os.path.basename(os.path.normpath(pasta))

# cria img/uf250
pasta_img = os.path.join("img", nome_pasta)

os.makedirs(pasta_img, exist_ok=True)

# -----------------------------------------
# estrutura:
#
# formula_id -> lista de runs
#
# cada run:
# [energia_iter_0, energia_iter_1, ...]
# -----------------------------------------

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

            # ignora cabeçalho
            if row[0] == 'c':
                continue

            energia = int(row[0])

            energias.append(energia)

    dados_formula[formula_id].append(energias)

# ===================================================
# GERA MÉDIA E DESVIO PADRÃO DAS RUNS
# ===================================================

for formula_id, runs in dados_formula.items():

    print(f"\nProcessando fórmula {formula_id}")

    # tamanho mínimo entre runs
    # evita erro caso alguma tenha menos iterações
    menor_tamanho = min(len(run) for run in runs)

    medias = []
    desvios = []

    iteracoes = list(range(menor_tamanho))

    for i in range(menor_tamanho):

        valores_iteracao = []

        for run in runs:
            valores_iteracao.append(run[i])

        media = statistics.mean(valores_iteracao)

        if len(valores_iteracao) > 1:
            desvio = statistics.stdev(valores_iteracao)
        else:
            desvio = 0

        medias.append(media)
        desvios.append(desvio)

    # -----------------------------------------
    # cria limites superior/inferior
    # -----------------------------------------

    superior = []
    inferior = []

    for i in range(menor_tamanho):

        superior.append(medias[i] + desvios[i])
        inferior.append(medias[i] - desvios[i])

    # -----------------------------------------
    # plot
    # -----------------------------------------

    plt.figure(figsize=(12, 6))

    # linha média
    plt.plot(
        iteracoes,
        medias,
        label='Média das Runs'
    )

    # faixa de desvio padrão
    plt.fill_between(
        iteracoes,
        inferior,
        superior,
        alpha=0.3,
        label='Desvio Padrão'
    )

    plt.xlabel('Iterações')
    plt.ylabel('Cláusulas não satisfeitas')

    plt.title(
        f'Convergência Média - Fórmula {formula_id}'
    )

    plt.grid()
    plt.legend()

    nome_img = f'media_formula_{formula_id}.png'

    caminho_img = os.path.join(
        pasta_img,
        nome_img
    )

    plt.savefig(caminho_img)

    plt.close()

    print(f"Gerado: {caminho_img}")
