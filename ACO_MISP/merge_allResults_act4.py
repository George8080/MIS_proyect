import pandas as pd

# Load the two CSV files
df1 = pd.read_csv('./allMISP_results_act3.csv')
df2 = pd.read_csv('./results_ACO_MISP_mean.csv')

# Merge the two dataframes on 'Size' and 'Density'
merged_df = pd.merge(df1, df2, on=['Size', 'Density'], how='outer')
merged_df = merged_df.round(2)

# Save the merged dataframe to a new CSV file
merged_df.to_csv('allMISP_results_act4.csv', index=False)

print("Merged CSV has been saved as 'allMISP_results_act2.csv'")
