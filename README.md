# 🚦 Sistema de Semáforo Inteligente para Vehículos de Emergencia

Este proyecto implementa un sistema de visión artificial *end-to-end* capaz de detectar vehículos de emergencia (ambulancias, camiones de bomberos y patrullas) y clasificar su estado operativo (luces encendidas o apagadas). El sistema toma decisiones en tiempo real para controlar un prototipo de semáforo basado en Arduino, otorgando prioridad de paso a las emergencias.

![Badge YOLOv8](https://img.shields.io/badge/Model-YOLOv8n-blue)
![Badge Python](https://img.shields.io/badge/Code-Python-green)
![Badge Arduino](https://img.shields.io/badge/Hardware-Arduino-teal)
![Badge Accuracy](https://img.shields.io/badge/mAP50-93.8%25-orange)

## 📋 Descripción Técnica

El sistema utiliza técnicas de **Deep Learning** mediante una Red Neuronal Convolucional (CNN) basada en la arquitectura **YOLOv8 Nano**. El modelo fue entrenado mediante **Transfer Learning (Fine-Tuning)** para realizar detección de objetos multi-clase y clasificación de estado.

El pipeline del proyecto incluye:
1.  **Ingeniería de Datos:** Recolección, limpieza y aumentación de datos (~48,000 imágenes).
2.  **Entrenamiento:** Ejecutado en la nube (Google Colab T4 GPU) con optimización mediante *Early Stopping*.
3.  **Despliegue (Edge Computing):** Inferencia local acelerada por GPU (RTX 2050) y comunicación serial con microcontrolador.

## ⚙️ Tecnologías Utilizadas

* **Software IA:** Python 3.12, Ultralytics YOLOv8, OpenCV, PyTorch (CUDA).
* **Hardware:** Arduino Uno, Laptop con GPU NVIDIA RTX 2050, LEDs, Resistencias.
* **Comunicación:** Protocolo Serial (UART) vía USB (`pyserial`).
* **Herramientas:** Google Colab, JupyterLab, Roboflow (para gestión inicial de datos).

## 🚀 Pipeline del Proyecto

### 1. Preparación del Dataset
Se estructuró un dataset balanceado con 6 clases compuestas para evitar conflictos de clasificación:
* `ambulancia_apagada` (0) / `ambulancia_encendida` (1)
* `bomberos_apagado` (2) / `bomberos_encendido` (3)
* `policia_apagado` (4) / `policia_encendido` (5)

Se aplicaron transformaciones geométricas y de ruido (Data Augmentation) para robustecer el modelo.

### 2. Resultados del Modelo
El modelo final (`best.pt`) alcanzó métricas de nivel profesional tras 71 épocas de entrenamiento:

* **mAP50 (Precisión Promedio):** **93.8%**
* **mAP50-95 (Precisión de localización):** **82.4%**

**Matriz de Confusión:**
*(Sube tu imagen confusion_matrix.png a la carpeta 'docs' y descomenta la línea de abajo)*
## 🛠️ Instalación y Uso

### Requisitos Previos
* Python 3.10 o superior.
* Arduino IDE.

### Pasos
1.  **Clonar el repositorio:**
    ```bash
    git clone [https://github.com/TU_USUARIO/Semaforo-Inteligente-IA.git](https://github.com/TU_USUARIO/Semaforo-Inteligente-IA.git)
    cd Semaforo-Inteligente-IA
    ```

2.  **Instalar dependencias:**
    ```bash
    pip install -r requirements.txt
    ```

3.  **Configuración de Hardware:**
    * Cargar el script `arduino/semaforo_inteligente.ino` en la placa Arduino.
    * Montar el circuito según el diagrama en `docs/circuito.png`.

4.  **Ejecutar el Sistema:**
    * Conectar el Arduino al puerto USB.
    * Verificar el puerto COM en `src/main.py`.
    * Correr el script:
    ```bash
    python src/main.py
    ```

## 📂 Estructura del Repositorio

```text
├── arduino/           # Código C++ para el microcontrolador
├── docs/              # Diagramas, gráficas y documentación
├── modelo/            # Archivos del modelo entrenado (.pt)
├── notebooks/         # Jupyter Notebooks de entrenamiento (Colab)
├── src/               # Código fuente Python para inferencia
├── requirements.txt   # Librerías necesarias
└── README.md          # Este archivo