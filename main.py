import csv
import matplotlib.pyplot as plt
x = []
y = []

with open('saida.csv') as File:
  plots = csv.reader(File, delimiter = ';')
  for row in plots:
    x.append(int(row[0]))
    y.append(int(row[1])) 


plt.plot(y, x, color='g', linestyle = "solid", marker='o', label = "Clausula")
plt.xlabel('Iterações')
plt.ylabel('Cláusulas não satisfeitas')
plt.ylim(0, max(x))
plt.title('Satisfação do Algoritmo SA para 3-SAT')
plt.grid()
plt.legend()
plt.savefig('saida.png')

