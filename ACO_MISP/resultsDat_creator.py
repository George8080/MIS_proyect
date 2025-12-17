import pandas as pd
import numpy

file_path1 = './results_MISP.csv'
data1 = pd.read_csv(file_path1)
data2 = data1['GreedyRan_Value']
data1 = data1['Greedy_Value']

file_path3 = './results_ItGreedyMISP.csv'
data3 = pd.read_csv(file_path3)
data3 = data3['IterativeGreedy_Value']

file_path4 = './results_EvoAlgMISP.csv'
data4 = pd.read_csv(file_path4)
data4 = data4['EvolutiveAlgorithm_Value']


file_path5 = './results_ACO_MISP.csv'
data5 = pd.read_csv(file_path5)
data5 = data5['ACO_Value']

with open('results.dat', 'w') as file:
    file.write("Size\tDensity\tIteration\tGreedy\tRand_Greedy\tMH_ItGreedy\tMH_EvoAlg\tACO\n")
    x = int(0)
    for j in [1000, 2000, 3000]:
        for k in numpy.arange(0.1, 1.0 ,0.1):
            for i in range(1,31):
                file.write(f"{j}\t{k:.1f}\t{i}\t{data1[x]}\t{data2[x]}\t{data3[x]}\t{data4[x]}\t{data5[x]}\n")
                x = x+1