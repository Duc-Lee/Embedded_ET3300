import torch
import torch.nn as nn

class FireGuardDeepAI(nn.Module):
    def __init__(self, input_size=7, num_classes=3):
        super(FireGuardDeepAI, self).__init__()
        
        # Deep Layers Architecture (7 -> 16 -> 12 -> 8 -> 4 -> 3)
        self.layer1 = nn.Linear(input_size, 16)
        self.layer2 = nn.Linear(16, 12)
        self.layer3 = nn.Linear(12, 8)
        self.layer4 = nn.Linear(8, 4)
        self.layer5 = nn.Linear(4, num_classes)
        
        self.relu = nn.ReLU()
        self.dropout = nn.Dropout(p=0.1)

    def forward(self, x):
        # Layer 1 & 2
        x = self.relu(self.layer1(x))
        x = self.dropout(x)
        x = self.relu(self.layer2(x))
        
        # Layer 3 & 4
        x = self.relu(self.layer3(x))
        x = self.relu(self.layer4(x))
        
        # Output Logits
        x = self.layer5(x)
        return x

    def predict_proba(self, x):
        logits = self.forward(x)
        return torch.softmax(logits, dim=1)
