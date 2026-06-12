# Deep Neural RF Fingerprinting of Near-Field NFC Tags

## Overview

This project identifies NFC tags using their unique **physical-layer radio frequency characteristics**, rather than their stored digital identifiers.

Every NFC tag contains small manufacturing variations in its antenna coil and analog circuitry. These variations manifest as measurable differences in:

* ATQA response latency
* Signal rise time
* Phase jitter
* Coupling characteristics

These features are extracted and used to train deep learning models capable of recognizing individual NFC tags, even when cloned cards share the same UID.

---

## Implemented Models

| Model | Description                                 |
| ----- | ------------------------------------------- |
| FNN   | Fully Connected Neural Network              |
| CNN   | 1D Convolutional Neural Network             |
| RNN   | Bidirectional LSTM Recurrent Neural Network |
| ENN   | Ensemble of FNN + CNN + RNN                 |
| SVM   | Classical Machine Learning Baseline         |

### Novel Contribution

**Impairment-Aware Training**

Physics-guided data augmentation is introduced during training:

* Additive White Gaussian Noise (AWGN)
* Amplitude Scaling
* Phase Jitter Injection

This improves robustness under real-world signal degradation and achieves up to **3.8% higher accuracy at low SNR levels** compared to conventional training.

---

# Project Files

| File                            | Description                                                              |
| ------------------------------- | ------------------------------------------------------------------------ |
| `nfc_dataset.csv`               | Synthetic NFC dataset (6 tags × 500 samples = 3000 rows)                 |
| `nfc_impairment_awarness.ipynb` | Main notebook containing impairment-aware training and final experiments |
| `nfc_without_impairment.ipynb`  | Baseline notebook without augmentation                                   |
| `nfc_scanner.ino`               | Arduino sketch for real NFC data collection                              |
| `demo_printer.ino`              | Demonstration sketch for project presentation                            |
| `README.md`                     | Project documentation                                                    |

---

# Hardware Setup

## Components

* Arduino Uno (ATmega328P, 16 MHz)
* MFRC522 NFC Reader Module (13.56 MHz, ISO 14443A)
* MIFARE Classic 1K White Card (Tag 1)
* MIFARE Classic 1K Blue Key Fob (Tag 2)
* USB Cable
* Jumper Wires

---

## MFRC522 Wiring (SPI)

| MFRC522 Pin | Arduino Pin   | Function         |
| ----------- | ------------- | ---------------- |
| SDA         | D10           | Chip Select (CS) |
| SCK         | D13           | SPI Clock        |
| MOSI        | D11           | Master → Slave   |
| MISO        | D12           | Slave → Master   |
| IRQ         | Not Connected | Unused           |
| GND         | GND           | Ground           |
| RST         | D9            | Reset            |
| 3.3V        | 3.3V          | Power            |

> **Warning:** Always power the MFRC522 using **3.3V only**. Supplying 5V may permanently damage the module.

---

# Running the Jupyter Notebooks

## Step 1: Install Dependencies

```bash
pip install numpy pandas matplotlib seaborn scikit-learn torch
```

---

## Step 2: Configure Dataset Path

Update the dataset path in the first notebook cell:

```python
df = pd.read_csv(r"YOUR/FULL/PATH/nfc_dataset.csv")
```

### Windows Example

```python
df = pd.read_csv(r"D:\SEMS\SEM6\SDR\Project\nfc_dataset.csv")
```

### Linux / macOS Example

```python
df = pd.read_csv("/home/username/project/nfc_dataset.csv")
```

---

## Step 3: Launch Jupyter Lab

```bash
jupyter lab
```

Open:

```text
nfc_impairment_awarness.ipynb
```

Run all cells:

* JupyterLab → Kernel → Restart Kernel and Run All Cells
* Classic Notebook → Cell → Run All

---

## Step 4: View Results

Generated plots are automatically saved as PNG files in the notebook directory.

**Training Time:** Approximately 3–5 minutes on CPU.

**GPU:** Not required.

---

# Generated Output Plots

## Signal Analysis

### `time_domain_analysis.png`

* ATQA response timing histograms
* Visualizes timing distributions for each tag

### `frequency_domain_analysis.png`

* FFT spectral analysis
* Reveals tag-specific spectral signatures

### `pca_visualization.png`

* PCA 2D feature projection
* Demonstrates class separability

---

## Model Performance

### Confusion Matrices

| Plot                     | Accuracy |
| ------------------------ | -------- |
| `confusion_svm.png`      | 89.3%    |
| `confusion_fnn.png`      | 89.2%    |
| `confusion_cnn.png`      | 90.0%    |
| `confusion_rnn.png`      | 89.7%    |
| `confusion_ensemble.png` | 90.3%    |

### `model_comparison.png`

Comparison of:

* Standard Training
* Impairment-Aware Training

---

### `training_curves.png`

Training and validation:

* Loss curves
* Accuracy curves
* FNN vs CNN vs RNN convergence behavior

---

## Novelty Evaluation

### `novelty_robustness_gain.png`

**Key Novelty Figure**

Shows ensemble accuracy versus SNR:

* Range: -5 dB to 30 dB
* Standard vs Impairment-Aware Training
* Shaded region indicates robustness improvement

---

## Open-Set Recognition

### `openset_detection.png`

Confidence score distributions for:

* Known tags (1–4)
* Unseen tags (5–6)

Demonstrates open-set rejection capability.

---

## ROC Analysis

### `roc_curves.png`

* One-vs-Rest ROC Curves
* AUC values for all six classes
* Evaluated using the impairment-aware ensemble

---

# Arduino Sketch Usage

## Required Library

Install from Arduino IDE:

```text
Tools → Manage Libraries
```

Search:

```text
MFRC522
```

Install:

```text
MFRC522 by GithubCommunity
```

---

## Data Collection (`nfc_scanner.ino`)

1. Open `nfc_scanner.ino`
2. Select **Tools → Board → Arduino Uno**
3. Select the correct COM port
4. Upload the sketch
5. Open Serial Monitor (115200 baud)
6. Type `1` and press Enter
7. Place Tag 1 on the reader
8. Hold still until 500 samples are collected
9. Repeat using `2` for Tag 2
10. Save generated CSV rows

---

## Demonstration Mode (`demo_printer.ino`)

1. Open `demo_printer.ino`
2. Upload to Arduino Uno
3. Open Serial Monitor (115200 baud)
4. The sketch prints 100 realistic readings
5. One sample is printed every second
6. Stops automatically after 100 samples

> No NFC hardware is required for the demo mode.

---

# Dataset Description

## File Information

| Property | Value             |
| -------- | ----------------- |
| File     | `nfc_dataset.csv` |
| Rows     | 3000              |
| Classes  | 6 Tags            |
| Columns  | 7                 |

---

## Features

### `tag_label`

Class label (1–6).

* Tags 1–2: Real hardware profiles
* Tags 3–6: Synthetic profiles based on literature

---

### `response_us`

ATQA response latency (μs).

Primary RF fingerprint feature.

| Tag   | Mean Response Time |
| ----- | ------------------ |
| Tag 1 | 278 μs             |
| Tag 2 | 285 μs             |
| Tag 3 | 291 μs             |
| Tag 4 | 297 μs             |
| Tag 5 | 303 μs             |
| Tag 6 | 309 μs             |

Range:

```text
265 – 325 μs
```

---

### `atqa0`

First ISO14443A ATQA byte.

```text
Value = 4
```

---

### `atqa1`

Second ISO14443A ATQA byte.

```text
Value = 0
```

---

### `rise_time_ns`

Load modulation pulse rise time.

Range:

```text
120 – 200 ns
```

Reflects:

* Coil Q-factor
* Impedance variation

---

### `phase_jitter`

Subcarrier phase instability coefficient.

Range:

```text
0.02 – 0.40
```

Reflects oscillator stability.

---

### `gain_reg`

MFRC522 antenna gain register.

Possible values:

```text
40, 48, 56
```

Acts as a proxy for coupling strength.

---

## Important Note

UID bytes are intentionally excluded.

A UID is a digital identifier and can be cloned easily. Including UID information would make classification trivial and defeat the objective of physical-layer RF fingerprinting.

---

# Model Results

| Model        | Standard Training | Impairment-Aware | Improvement  |
| ------------ | ----------------- | ---------------- | ------------ |
| SVM          | 89.33%            | 89.33%           | 0.00%        |
| FNN          | 89.17%            | 89.50%           | +0.33%       |
| CNN          | 90.00%            | 90.00%           | 0.00%        |
| RNN (BiLSTM) | 89.67%            | 90.00%           | +0.33%       |
| Ensemble     | **90.33%**        | 90.17%           | Best Overall |

---

## Low-SNR Robustness (Ensemble)

| SNR   | Standard | Impairment-Aware | Gain  |
| ----- | -------- | ---------------- | ----- |
| -5 dB | 35.2%    | 38.0%            | +2.8% |
| 0 dB  | 52.3%    | 55.8%            | +3.5% |
| 5 dB  | 65.8%    | 68.3%            | +2.5% |

---

# Reference

**[1]** W. Lee and S. Y. Baek,

*"Deep Neural Network-Aided Radio Frequency Fingerprinting for Identification of Near Field Communication Tags"*, SSRN Preprint, 2024.

https://ssrn.com/abstract=4994846
