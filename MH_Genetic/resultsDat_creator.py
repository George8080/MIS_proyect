import pandas as pd

file_path = './allMISP_results_act3.csv'
df = pd.read_csv(file_path)

with open('results.dat', 'w') as file:
    file.write("inst\tnstr\tlength\tt\tGREEDY\tRAND_GREEDY\tMH_IT\tMH_EA")