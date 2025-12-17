import pandas as pd
import matplotlib.pyplot as plt

data1 = pd.read_csv('./EA_TimeQuality_Results_60s/Time_Quality_table_n3000_p0c0.7_15.graph.csv')
data1.columns = data1.columns.str.strip()

data2 = pd.read_csv('./ItGreedy_TimeQuality_Results_60s/Time_Quality_table_n3000_p0c0.7_15.graph.csv')
data2.columns = data2.columns.str.strip()

data3 = pd.read_csv('./ACO_TimeQuality_Results_60s/Time_Quality_table_n3000_p0c0.7_15.graph.csv')
data3.columns = data3.columns.str.strip()

# print(data)

plt.figure(figsize=(7, 4))
plt.plot(data1['Time'], data1['Quality'], color='r', label="Evolutive Algorithm MISP")
plt.plot(data2['Time'], data2['Quality'], color='b', label="Iterative Greedy MISP")
plt.plot(data3['Time'], data3['Quality'], color='g', label="ACO MISP")
plt.title('Resultados Calidad/Tiempo de IterativeGreedyMISP vs Evolutive Algorithm MISP\n(Tamaño 3000, Densidad 0.7, Tiempo 60 sec)')
plt.xlabel('Tiempo (ms)')
plt.ylabel('Calidad')
plt.legend()
plt.tick_params(axis='x')
plt.tick_params(axis='y')
plt.grid(True)
plt.savefig('ItGreedy&EA&ACO_60s.png')