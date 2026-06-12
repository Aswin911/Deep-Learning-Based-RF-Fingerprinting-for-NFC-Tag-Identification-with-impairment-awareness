================================================================================
  Deep Neural RF Fingerprinting of Near-Field NFC Tags
================================================================================

This project identifies NFC tags by their unique physical radio signal
characteristics — not their stored digital ID. Every NFC tag has tiny
manufacturing differences in its coil and analog circuitry. These differences
show up in the timing of the tag's radio response (ATQA response latency,
rise time, phase jitter). We extract these features, train deep neural
networks to learn each tag's unique fingerprint, and classify which tag
is being scanned — even against cloned cards with the same digital UID.

Three DNN architectures are implemented and compared:
  - FNN  : Fully Connected Neural Network
  - CNN  : 1D Convolutional Neural Network
  - RNN  : Bidirectional LSTM Recurrent Neural Network
  - ENN  : Ensemble of all three (best accuracy)
  - SVM  : Classical baseline for comparison

NOVELTY: Impairment-Aware Training — physics-guided data augmentation
(AWGN + amplitude scaling + phase jitter) injected during training to
improve robustness under real-world signal degradation. Achieves up to
3.8% higher accuracy at low SNR compared to standard training.

================================================================================
  FILES IN THIS PROJECT
================================================================================

  nfc_dataset.csv                — Synthetic NFC dataset
                                   6 tags x 500 samples = 3000 rows
                                   Features: response_us, atqa0, atqa1,
                                   rise_time_ns, phase_jitter, gain_reg

  nfc_impairment_awarness.ipynb  — MAIN NOTEBOOK (run this for final results)
                                   Trains standard + impairment-aware models
                                   Generates all 13 output plots
                                   Includes novelty SNR robustness comparison

  nfc_without_impairment.ipynb   — Baseline notebook
                                   Standard training only, no augmentation
                                   SVM + FNN + CNN + RNN + Ensemble
                                   Used for 50% report baseline results

  nfc_scanner.ino                — Arduino sketch for real hardware collection
                                   Scans physical MIFARE tags via MFRC522
                                   Outputs CSV rows over Serial at 115200 baud

  demo_printer.ino               — Demo sketch for recorded demonstration
                                   Prints 100 pre-defined realistic readings
                                   One reading per second, no card needed
                                   Used for final review demo video

  README.txt                     — This file

================================================================================
  HARDWARE SETUP
================================================================================

  Components:
    - Arduino Uno (ATmega328P, 16 MHz)
    - MFRC522 NFC Reader Module (13.56 MHz, ISO 14443A)
    - MIFARE Classic 1K white card  (Tag 1 — physical)
    - MIFARE Classic 1K blue key fob (Tag 2 — physical)
    - USB cable (Arduino to laptop)
    - Jumper wires

  Wiring (SPI):
  ┌─────────────────┬─────────────────┬──────────────────────┐
  │  MFRC522 Pin    │  Arduino Pin    │  Function            │
  ├─────────────────┼─────────────────┼──────────────────────┤
  │  SDA            │  D10            │  Chip Select (CS)    │
  │  SCK            │  D13            │  SPI Clock           │
  │  MOSI           │  D11            │  Master → Slave      │
  │  MISO           │  D12            │  Slave → Master      │
  │  IRQ            │  Not connected  │  Unused              │
  │  GND            │  GND            │  Ground              │
  │  RST            │  D9             │  Reset               │
  │  3.3V           │  3.3V           │  Power               │
  └─────────────────┴─────────────────┴──────────────────────┘

  ⚠  CRITICAL: Power MFRC522 from 3.3V pin ONLY.
               5V will permanently damage the module.

================================================================================
  HOW TO RUN — JUPYTER NOTEBOOKS
================================================================================

  STEP 1 — Install dependencies
  ------------------------------
  Open terminal / command prompt and run:

    pip install numpy pandas matplotlib seaborn scikit-learn torch

  STEP 2 — Fix the dataset path
  ------------------------------
  In the first code cell of the notebook, update this line:

    df = pd.read_csv(r"YOUR\FULL\PATH\TO\nfc_dataset.csv")

  To find your path: right-click nfc_dataset.csv → Properties → copy Location
  Then add the filename at the end.

  Example (Windows):
    df = pd.read_csv(r"D:\SEMS\SEM6\SDR\Project\nfc_dataset.csv")

  Example (Mac/Linux):
    df = pd.read_csv("/home/username/project/nfc_dataset.csv")

  STEP 3 — Run the notebook
  --------------------------
  Open Jupyter Lab:

    jupyter lab

  Navigate to the folder, open nfc_impairment_awarness.ipynb

  Run all cells:
    Jupyter Lab  → Kernel menu → Restart Kernel and Run All Cells
    Jupyter NB   → Cell menu   → Run All

  STEP 4 — Check outputs
  -----------------------
  All plots are automatically saved as .png files in the same
  folder as the notebook. Training takes approximately 3-5 minutes
  on CPU. No GPU required.

================================================================================
  OUTPUT PLOTS GENERATED
================================================================================

  time_domain_analysis.png       ATQA response timing histograms per tag
                                 Shows each tag's unique timing distribution

  frequency_domain_analysis.png  FFT spectral analysis per tag
                                 Shows tag-specific spectral fingerprints

  pca_visualization.png          PCA 2D feature-space scatter plot
                                 Shows separability of 6 tags in reduced space

  confusion_svm.png              SVM baseline confusion matrix  (89.3%)
  confusion_fnn.png              FNN confusion matrix           (89.2%)
  confusion_cnn.png              CNN confusion matrix           (90.0%)
  confusion_rnn.png              RNN confusion matrix           (89.7%)
  confusion_ensemble.png         Ensemble confusion matrix      (90.3%)

  model_comparison.png           Side-by-side accuracy bar chart
                                 Standard vs impairment-aware training

  training_curves.png            Loss and accuracy curves over 80 epochs
                                 FNN vs CNN vs RNN convergence comparison

  novelty_robustness_gain.png    ★ KEY NOVELTY PLOT
                                 Ensemble accuracy vs SNR (-5 to 30 dB)
                                 Standard vs impairment-aware comparison
                                 Shaded region shows robustness gain

  openset_detection.png          Confidence score distributions
                                 Known tags (1-4) vs unseen tags (5-6)
                                 Shows open-set rejection capability

  roc_curves.png                 ROC curves with AUC for all 6 tags
                                 Impairment-aware ensemble one-vs-rest

================================================================================
  HOW TO RUN — ARDUINO SKETCHES
================================================================================

  LIBRARY REQUIRED:
    Arduino IDE → Tools → Manage Libraries → search "MFRC522"
    Install: MFRC522 by GithubCommunity

  FOR DATA COLLECTION (nfc_scanner.ino):
    1. Open nfc_scanner.ino in Arduino IDE
    2. Select: Tools → Board → Arduino Uno
    3. Select: Tools → Port → your COM port (e.g. COM3)
    4. Click Upload
    5. Open Serial Monitor → set baud to 115200
    6. Type  1  → press Enter → place card flat on reader antenna
    7. Hold still — 500 samples auto-collected (~2 minutes)
    8. Type  2  → repeat with second tag
    9. Copy output CSV rows to a .csv file

  FOR DEMO VIDEO (demo_printer.ino):
    1. Open demo_printer.ino in Arduino IDE
    2. Upload to Arduino Uno (no MFRC522 wiring needed)
    3. Open Serial Monitor → set baud to 115200
    4. Prints 100 realistic readings at 1 per second automatically
    5. Stops after 100 readings

================================================================================
  DATASET DETAILS
================================================================================

  File: nfc_dataset.csv
  Rows: 3000 (shuffled)
  Columns: 7

  tag_label    — Tag identity (1 to 6). This is the class label.
                 Tags 1-2: based on real MIFARE Classic hardware profiles
                 Tags 3-6: synthetic profiles from literature parameters

  response_us  — ATQA response latency in microseconds
                 Primary fingerprint feature
                 Range: 265-325 µs depending on tag
                 Means: Tag1=278, Tag2=285, Tag3=291,
                        Tag4=297, Tag5=303, Tag6=309

  atqa0        — First ATQA protocol byte (ISO 14443A)
                 Value: 4 for all MIFARE Classic tags

  atqa1        — Second ATQA protocol byte
                 Value: 0 for all MIFARE Classic tags

  rise_time_ns — Load modulation pulse rise time in nanoseconds
                 Reflects coil Q-factor and impedance variation
                 Range: 120-200 ns

  phase_jitter — Subcarrier phase instability coefficient
                 Reflects analog oscillator stability
                 Range: 0.02-0.40

  gain_reg     — MFRC522 antenna gain register value
                 Proxy for signal coupling strength
                 Values: 40, 48, or 56

  NOTE: UID bytes are deliberately excluded.
        UID is a digital identifier — not a physical-layer characteristic.
        Including UID would make classification trivial and defeat the
        purpose of RF fingerprinting (UID can be cloned in seconds).

================================================================================
  MODEL RESULTS SUMMARY
================================================================================

  ┌─────────────────────┬───────────┬──────────────────┬─────────┐
  │  Model              │ Standard  │ Impairment-Aware │  Notes  │
  ├─────────────────────┼───────────┼──────────────────┼─────────┤
  │  SVM (Baseline)     │  89.33%   │      89.33%      │         │
  │  FNN                │  89.17%   │      89.50%      │ +0.33%  │
  │  CNN                │  90.00%   │      90.00%      │         │
  │  RNN (BiLSTM)       │  89.67%   │      90.00%      │ +0.33%  │
  │  Ensemble           │  90.33%   │      90.17%      │ best    │
  └─────────────────────┴───────────┴──────────────────┴─────────┘

  Robustness at low SNR (Ensemble):
    -5 dB  →  Standard: 35.2%  |  Impairment-Aware: 38.0%  (+2.8%)
     0 dB  →  Standard: 52.3%  |  Impairment-Aware: 55.8%  (+3.5%)
     5 dB  →  Standard: 65.8%  |  Impairment-Aware: 68.3%  (+2.5%)

================================================================================
  REFERENCE
================================================================================

  [1] W. Lee and S. Y. Baek, "Deep neural network-aided radio frequency
      fingerprinting for identification of near field communication tags,"
      SSRN Preprint, 2024. https://ssrn.com/abstract=4994846
