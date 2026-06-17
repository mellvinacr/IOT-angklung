import numpy as np

def preprocess_landmarks(hand_landmarks):
    """
    Output:
    - Feature vector (69 fitur)
    """

    # Ambil koordinat
    x = np.array([lm.x for lm in hand_landmarks])
    y = np.array([lm.y for lm in hand_landmarks])
    z = np.array([lm.z for lm in hand_landmarks])

    # =========================
    # 1. Normalisasi posisi (wrist sebagai pusat)
    # =========================
    x -= x[0]
    y -= y[0]
    z -= z[0]

    # =========================
    # 2. Normalisasi skala tangan
    # (wrist → middle finger tip)
    # =========================
    scale = np.sqrt(x[12]**2 + y[12]**2 + z[12]**2)
    if scale != 0:
        x /= scale
        y /= scale
        z /= scale

    # =========================
    # 3. Fitur musikal Kodály
    # =========================

    # Tinggi tangan (pitch)
    hand_height = -np.mean(y)

    # Sudut arah tangan
    angle = np.arctan2(y[12], x[12])

    # Jarak antar jari (bentuk tangan)
    def dist(i, j):
        return np.sqrt((x[i]-x[j])**2 + (y[i]-y[j])**2)

    finger_spread = [
        dist(4, 8),    # thumb - index
        dist(8, 12),   # index - middle
        dist(12, 16),  # middle - ring
        dist(16, 20)   # ring - pinky
    ]

    # =========================
    # 4. Gabungkan semua fitur
    # =========================
    features = np.concatenate([
        x, y, z,                # 63
        [hand_height],          # 1
        [angle],                # 1
        finger_spread           # 4
    ])

    return features
