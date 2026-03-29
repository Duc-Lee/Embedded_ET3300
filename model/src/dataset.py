import torch
import numpy as np
from torch.utils.data import Dataset
from sklearn.preprocessing import MinMaxScaler

class FireDataset(Dataset):
    def __init__(self, X, y):
        self.X = torch.tensor(X, dtype=torch.float32)
        self.y = torch.tensor(y, dtype=torch.long)

    def __len__(self):
        return len(self.y)

    def __getitem__(self, idx):
        return self.X[idx], self.y[idx]

def generate_synthetic_data(n_samples=2000):
    """
    Tạo dataset giả lập cho 7 tham số: [T(0), H(1), S(2), dT(3), dS(4), dSa(5), Flame(6)]
    """
    per_class = n_samples // 3
    X, y = [], []

    # 0: SAFE (Binh thuong)
    X.append(np.column_stack([
        np.random.normal(27, 3, per_class), np.random.normal(65, 5, per_class), np.random.normal(200, 50, per_class),
        np.random.normal(0.1, 0.1, per_class), np.random.normal(2, 5, per_class), np.random.normal(0, 1, per_class),
        np.random.normal(100, 40, per_class) # Flame thap
    ]))
    y.extend([0] * per_class)

    # 1: WARNING (Co dau hieu nguy hiem)
    X.append(np.column_stack([
        np.random.normal(42, 5, per_class), np.random.normal(45, 5, per_class), np.random.normal(1600, 300, per_class),
        np.random.normal(1.2, 0.4, per_class), np.random.normal(80, 20, per_class), np.random.normal(5, 5, per_class),
        np.random.normal(800, 200, per_class) # Flame trung binh
    ]))
    y.extend([1] * per_class)

    # 2: DANGER (Chay thuc su)
    X.append(np.column_stack([
        np.random.normal(68, 8, per_class), np.random.normal(25, 4, per_class), np.random.normal(3300, 400, per_class),
        np.random.normal(4.5, 1.5, per_class), np.random.normal(350, 100, per_class), np.random.normal(60, 20, per_class),
        np.random.normal(3200, 500, per_class) # Flame cuc cao
    ]))
    y.extend([2] * per_class)

    X = np.vstack(X).astype(np.float32)
    y = np.array(y, dtype=np.int64)
    idx = np.random.permutation(len(y))
    return X[idx], y[idx]



def get_scaler(X_train):
    scaler = MinMaxScaler()
    scaler.fit(X_train)
    return scaler
