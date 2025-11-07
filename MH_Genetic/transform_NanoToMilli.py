import pandas as pd

# Load the data
file_path = './allMISP_results_act2.csv'
df = pd.read_csv(file_path)

# Convert "_Time" columns from nanoseconds to milliseconds
time_columns = [col for col in df.columns if '_Time' in col]
df[time_columns] = df[time_columns] / 1_000_000  # Convert from nanoseconds to milliseconds

# Round all values to 2 decimal digits
df = df.round(2)

# Print the results to verify
print(df)

# Save the modified data to a new CSV file
df.to_csv('allMISP_results_act2_modified.csv', index=False)
