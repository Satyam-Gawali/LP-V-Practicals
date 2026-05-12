# 🧪 Laboratory Practice V (410254)

<div align="center">

![SPPU](https://img.shields.io/badge/SPPU-2019%20Course-blue?style=for-the-badge)
![Python](https://img.shields.io/badge/Python-3.10+-yellow?style=for-the-badge&logo=python)
![TensorFlow](https://img.shields.io/badge/TensorFlow-Deep%20Learning-orange?style=for-the-badge&logo=tensorflow)
![CUDA](https://img.shields.io/badge/CUDA-GPU%20Programming-76B900?style=for-the-badge&logo=nvidia)
![OpenMP](https://img.shields.io/badge/OpenMP-Parallel%20Computing-green?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-purple?style=for-the-badge)

**Savitribai Phule Pune University (SPPU)**  
**Fourth Year Computer Engineering | Semester VIII**

</div>

---

## 📖 Overview

This repository serves as a comprehensive collection of practical assignments and mini-projects for **Laboratory Practice V (410254)**. The coursework integrates two cutting-edge domains of modern computer science:

1.  ⚡ **High Performance Computing (HPC):** Mastering parallel architectures and GPU acceleration.
2.  🤖 **Deep Learning (DL):** Designing and deploying neural networks for predictive analytics and computer vision.

This work follows the official SPPU 2019 Pattern syllabus, providing production-ready code, detailed reports, and implementation insights.

---

## 🗂️ Repository Structure

```text
LP-V/
├── 🤖 DL/                       # Deep Learning
│   ├── Mini_Project/           # Colorization Project & Assets
│   ├── dl_pr_1.ipynb           # Practical 1: Boston Housing
│   ├── dl_pr_2.ipynb           # Practical 2: Letter Recognition
│   ├── dl_pr_3.ipynb           # Practical 3: Fashion MNIST
│   └── *.csv, *.pdf            # Datasets and Reports
│
└── ⚡ HPC/                      # High Performance Computing
    ├── PR1/                    # Parallel BFS & DFS (OpenMP)
    ├── PR2/                    # Parallel Sorting (Bubble & Merge)
    ├── PR3/                    # Parallel Reduction Operations
    ├── PR4/                    # Vector Addition (CUDA)
    └── Mini_Project/           # Parallel QuickSort (Java Fork/Join)
```

---

## ⚡ High Performance Computing (410250)

| Practical | Topic | Technology | Key Concepts |
| :--- | :--- | :--- | :--- |
| **PR1** | Parallel BFS and DFS | `C`, `OpenMP` | Graph Traversal, Thread Synchronization |
| **PR2** | Parallel Sorting Algorithms | `C`, `OpenMP` | Parallel Bubble & Merge Sort |
| **PR3** | Reduction Operations | `C`, `OpenMP` | Min, Max, Sum, Avg using Reduction |
| **PR4** | CUDA Vector Addition | `CUDA C` | Kernel Programming, Device Memory |
| **Mini** | Parallel QuickSort | `Java` | Fork/Join Framework, Divide & Conquer |

---

## 🤖 Deep Learning (410251)

| Practical | Topic | Dataset | Technology |
| :--- | :--- | :--- | :--- |
| **PR1** | Housing Price Prediction | Boston Housing | `Keras`, `TensorFlow` |
| **PR2** | Letter Recognition (OCR) | Letter-Recognition | `MLP`, `Deep NN` |
| **PR3** | Fashion Classification | Fashion MNIST | `CNN`, `Softmax` |
| **Mini** | B&W Image Colorization | ImageNet/Pretrained | `OpenCV`, `DNN`, `Caffe` |

---

## 🛠️ Tech Stack & Prerequisites

### **Languages & Frameworks**
*   **Parallel Computing:** OpenMP (C), NVIDIA CUDA C++, Java Fork/Join.
*   **AI/ML:** Python 3.10+, TensorFlow 2.x, Keras, OpenCV.
*   **Data Science:** NumPy, Pandas, Matplotlib, Scikit-learn.

### **Tools**
*   **Environment:** Jupyter Notebook, VS Code.
*   **Compilers:** `gcc` (with OpenMP support), `nvcc` (NVIDIA CUDA Compiler).

---

## ⚙️ Installation & Execution

### 1. Clone the Repository
```bash
git clone https://github.com/Satyam-Gawali/LP-V-Practicals.git
cd LP-V-Practicals
```

### 2. Running HPC Programs (Linux/WSL recommended)
```bash
# Example for PR2 (Parallel Sort)
gcc HPC/PR2/sort.c -fopenmp -o sort
./sort

# Example for CUDA (Requires NVIDIA GPU & Toolkit)
nvcc HPC/PR4/vector_add.cu -o vector_add
./vector_add
```

### 3. Running Deep Learning Notebooks
It is recommended to use a virtual environment:
```bash
python -m venv venv
source venv/bin/activate  # On Windows: venv\Scripts\activate
pip install tensorflow opencv-python matplotlib pandas
jupyter notebook
```

---

## 🚀 Featured Mini Projects

### **HPC: Parallel QuickSort Optimization**
Implemented an asynchronous Divide-and-Conquer strategy using Java's **Fork/Join** pool. The project benchmarks the speedup achieved by distributing recursion tasks across multiple CPU cores compared to standard sequential execution.

### **DL: Neural Image Colorization**
A computer vision application that utilizes a **Convolutional Neural Network (CNN)** to predict the 'a' and 'b' color channels from a grayscale 'L' channel (Lab color space). It uses a pretrained Caffe model for high-accuracy semantic colorization.

---

## 👨‍💻 Author

**Satyam Kishore Gawali**  
*Computer Engineering Student*  
Shatabdi Institute of Engineering and Research, Nashik  

[![GitHub](https://img.shields.io/badge/GitHub-181717?style=flat&logo=github&logoColor=white)](https://github.com/Satyam-Gawali)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-0077B5?style=flat&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/satyam-gawali-b4623b268/)
[![Email](https://img.shields.io/badge/Email-D14836?style=flat&logo=gmail&logoColor=white)](mailto:satyamgawali.sg@gmail.com)

---

<div align="center">
⭐ If you found this repository helpful, please consider giving it a star!
</div>
