import glob
import os
import re
import cv2
import numpy as np

# 1. Definir la carpeta de origen y de destino
# Puedes cambiar INPUT_DIR por cualquiera de las dos carpetas:
INPUT_DIR = 'Rooneyia-TMM-40688-7-000012585'
#INPUT_DIR = 'Rooneyia_whole-000008094'
#OUTPUT_DIR = '../data/rooneyia_animal'
OUTPUT_DIR = '../data/rooneyiaTMM_vertebra'

os.makedirs(OUTPUT_DIR, exist_ok=True)

# 2. Buscar todos los archivos .tif (incluye casos como .tif.tif)
tif_files = glob.glob(os.path.join(INPUT_DIR, '*.tif*'))


# Función de ordenamiento numérico
def get_slice_number(filepath):
    filename = os.path.basename(filepath)
    numbers = re.findall(r'\d+', filename)
    return int(numbers[0]) if numbers else 0


# Ordenar los archivos secuencialmente (roone0001, roone0002, ...)
tif_files.sort(key=get_slice_number)

print(
    f'Se encontraron {len(tif_files)} cortes TIF en "{INPUT_DIR}". Iniciando conversión...'
)

# 3. Procesar y guardar en PNG
for idx, filepath in enumerate(tif_files):
    # Leer preservando la profundidad de bits original (8-bit o 16-bit)
    img = cv2.imread(filepath, cv2.IMREAD_UNCHANGED)

    if img is None:
        print(f'Error al leer el archivo: {filepath}')
        continue

    # Convertir a float para normalizar intensidades
    img_float = img.astype(float)

    min_val = np.min(img_float)
    max_val = np.max(img_float)

    # Normalizar al rango 0 - 255 (8-bit grayscale)
    if max_val > min_val:
        normalized_img = (
            (img_float - min_val) / (max_val - min_val) * 255.0
        ).astype(np.uint8)
    else:
        normalized_img = np.zeros_like(img_float, dtype=np.uint8)

    # Guardar en la carpeta de salida ordenada
    output_filename = f'slice_{idx:04d}.png'
    output_filepath = os.path.join(OUTPUT_DIR, output_filename)

    cv2.imwrite(output_filepath, normalized_img)

print(
    f' Conversión finalizada: {len(tif_files)} imágenes PNG guardadas en "{OUTPUT_DIR}".'
)