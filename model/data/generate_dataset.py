import pandas as pd
import numpy as np
import os

def generate_csv_dataset(filename="model/data/dataset.csv", n_samples=3000):
    """
    Sinh du lieu thực nghiệm (Safe, Warning, Danger) va luu thanh file CSV.
    Day la bước "Data Collection" trong pipeline thực tế.
    """
    os.makedirs(os.path.dirname(filename), exist_ok=True)
    per_class = n_samples // 3
    
    data = []
    # 0: SAFE
    for _ in range(per_class):
        data.append([np.random.normal(27, 3), np.random.normal(65, 5), np.random.normal(200, 50), 0])
    
    # 1: WARNING
    for _ in range(per_class):
        data.append([np.random.normal(42, 5), np.random.normal(45, 5), np.random.normal(1500, 300), 1])
        
    # 2: DANGER
    for _ in range(per_class):
        data.append([np.random.normal(68, 8), np.random.normal(25, 4), np.random.normal(3200, 400), 2])

    df = pd.DataFrame(data, columns=['temp', 'humi', 'smoke', 'label'])
    df.to_csv(filename, index=False)
    print(f"Dataset generated success: {filename}")

if __name__ == "__main__":
    generate_csv_dataset()
