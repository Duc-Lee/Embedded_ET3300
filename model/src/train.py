import torch
import torch.nn as nn
import torch.optim as optim
from torch.utils.data import DataLoader
from architecture import FireGuardDeepAI
from dataset import FireDataset, generate_synthetic_data, get_scaler
from sklearn.model_selection import train_test_split
import os, time

def export_to_c_header(model, scaler, filename="model/export/fire_model_weights.h"):
    """
    Serializes DNN weights and normalization params to a C header file.
    """
    with open(filename, 'w') as f:
        f.write("#ifndef FIRE_MODEL_WEIGHTS_H\n#define FIRE_MODEL_WEIGHTS_H\n\n")
        
        # 1. Normalization parameters
        norm_min_str = ", ".join(f"{v:.4f}f" for v in scaler.data_min_)
        norm_range_str = ", ".join(f"{v:.4f}f" for v in (scaler.data_max_ - scaler.data_min_))
        f.write(f"static const float NORM_MIN[{len(scaler.data_min_)}] = {{ {norm_min_str} }};\n")
        f.write(f"static const float NORM_RANGE[{len(scaler.data_min_)}] = {{ {norm_range_str} }};\n\n")

        # 2. Sequential Weight Extraction
        sd = model.state_dict()
        for key in sd:
            weight = sd[key].cpu().numpy()
            name = key.replace('.', '_')
            if weight.ndim == 2: 
                row, col = weight.shape
                f.write(f"static const float {name}[{row}][{col}] = {{\n")
                for r in range(row):
                    row_str = ", ".join(f"{v:8.5f}f" for v in weight[r])
                    f.write(f"    {{ {row_str} }},\n")
                f.write("};\n\n")
            else: 
                f.write(f"static const float {name}[{len(weight)}] = {{\n    ")
                f.write(", ".join(f"{v:8.5f}f" for v in weight))
                f.write("\n};\n\n")
        f.write("#endif\n")

def train_pipeline(epochs=150, lr=0.001):
    X, y = generate_synthetic_data(3000)
    X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)
    scaler = get_scaler(X_train); X_train_s = scaler.transform(X_train); X_test_s = scaler.transform(X_test)

    train_ld = DataLoader(FireDataset(X_train_s, y_train), batch_size=32, shuffle=True)
    model = FireGuardDeepAI()

    class_weights = torch.tensor([1.0, 1.2, 2.5], dtype=torch.float32)
    criterion = nn.CrossEntropyLoss(weight=class_weights)
    optimizer = optim.Adam(model.parameters(), lr=lr)

    print(f"Training Deep Learning Model ({epochs} epochs)...")
    for ep in range(epochs):
        model.train()
        for bx, by in train_ld:
            optimizer.zero_grad()
            loss = criterion(model(bx), by)
            loss.backward()
            optimizer.step()
        if (ep+1)%30 == 0: print(f"Ep {ep+1} | Loss: {loss.item():.4f}")

    os.makedirs("model/export", exist_ok=True)
    export_to_c_header(model, scaler)
    print("Deep Model Exported System Ready.")

if __name__ == "__main__":
    train_pipeline()
