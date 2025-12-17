import pandas as pd

file_path = './results_ACO_MISP.csv'
df = pd.read_csv(file_path)

df_grouped = df.drop(columns='Number').groupby(['Size', 'Density']).mean().reset_index()
df_grouped = df_grouped.round(2)
df_grouped.to_csv('results_ACO_MISP_mean.csv', index=False)
