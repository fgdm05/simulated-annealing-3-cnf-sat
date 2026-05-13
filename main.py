import csv
import sys
import os
import matplotlib.pyplot as plt

print(sys.argv)
# argv[0] nome do arquivo
# argv[1] nome da pasta de csv
print(len(sys.argv))
if len(sys.argv) < 3:
    print(f"Uso: python3 {sys.argv[0]} <pasta>")
    exit(1)

pasta = sys.argv[1]

# pega o nome da última pasta
# exemplo: csv/uf250 -> uf250
nome_pasta = os.path.basename(os.path.normpath(pasta))

# cria img/uf250
pasta_img = os.path.join("img", nome_pasta)

os.makedirs(pasta_img, exist_ok=True)

otimo = -1
pior = -1
arquivos = os.listdir(pasta)

print(arquivos)

for arquivo in os.listdir(pasta):

    if not arquivo.endswith(".csv"):
        continue
    print('Arquivo '+ arquivo)
    x = []
    y = []

    caminho = os.path.join(pasta, arquivo)

    with open(caminho) as File:

        plots = csv.reader(File, delimiter=';')

        for row in plots:
            if(row[0] == 'c'):
              otimo = int(row[1])
              pior = int(row[2])
              continue
            x.append(int(row[0]))  # energia
            y.append(int(row[1]))  # iteração

    plt.figure(figsize=(10, 5))
    print(f'Melhor: {otimo}, Pior: {pior}')
    
    plt.plot(
        y,
        x,
        color='g',
        linestyle="solid",
        marker='o',
        label=arquivo.replace(".csv", "")
    )

    plt.xlabel('Iterações')
    plt.ylabel('Cláusulas não satisfeitas')
    #plt.ylim(0, pior)
    #pior = int(sys.argv[2])
    pior = int(max(x))
    plt.ylim(0, pior)

    plt.title(f'SA para 3-SAT - {arquivo}')

    plt.grid()
    plt.legend()

    nome_img = arquivo.replace(".csv", ".png")

    # salva em img/uf250/
    caminho_img = os.path.join(pasta_img, nome_img)

    plt.savefig(caminho_img)

    plt.close()

    print(f"Gerado: {caminho_img}")