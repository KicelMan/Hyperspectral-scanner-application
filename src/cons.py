import pandas as pd
import os

def concatenate_csv_files(directory, output_file):
    csv_files = [f for f in os.listdir(directory) if f.endswith('.csv')]
    csv_files = csv_files[:10]  # Limit to the first 10 CSV files

    dataframes = [pd.read_csv(os.path.join(directory, file)) for file in csv_files]
    concatenated_df = pd.concat(dataframes, ignore_index=True)

    concatenated_df.to_csv(output_file, index=False)

# Usage
directory = 'C:/Users/TVLav1/Desktop'
output_file = 'concatenated_output.csv'
concatenate_csv_files(directory, output_file)
