import glob
import os
import re
import cv2
import numpy as np
import pydicom

# 1. Definir las rutas de entrada y salida
# (La R antes de la cadena maneja la ruta con espacios sin problemas)
INPUT_DIR = os.path.join('Chiasmodon_1-000581768', 'Chiasmodon 1')
OUTPUT_DIR = '../dataset_png'

os.makedirs(OUTPUT_DIR, exist_ok=True)

# 2. Buscar todos los archivos .dcm
dcm_files = glob.glob(os.path.join(INPUT_DIR, '*.dcm'))


# Función para extraer el número del slice y ordenar de manera natural (Z-axis)
def get_slice_number(filepath):
    match = re.search(r'slice\.(\d+)\.dcm', filepath)
    return int(match.group(1)) if match else 0


# Ordenar los archivos por su número de corte
dcm_files.sort(key=get_slice_number)

print(
    f'Se encontraron {len(dcm_files)} cortes DICOM. Iniciando conversión...'
)

# 3. Procesar y guardar cada corte como PNG
for idx, filepath in enumerate(dcm_files):
    # Leer el archivo DICOM
    ds = pydicom.dcmread(filepath)
    pixel_array = ds.pixel_array.astype(float)

    # Aplicar la escala Hounsfield/pendiente si está disponible en el DICOM
    slope = getattr(ds, 'RescaleSlope', 1)
    intercept = getattr(ds, 'RescaleIntercept', 0)
    pixel_array = pixel_array * slope + intercept

    # Normalizar la matriz a un rango de 0 a 255 (grayscale 8-bit)
    min_val = np.min(pixel_array)
    max_val = np.max(pixel_array)

    if max_val > min_val:
        normalized_img = (
            (pixel_array - min_val) / (max_val - min_val) * 255.0
        ).astype(np.uint8)
    else:
        normalized_img = np.zeros_like(pixel_array, dtype=np.uint8)

    # --- OPCIONAL: Binarización (Hueso = 255, Aire = 0) ---
    # Descomenta la siguiente línea si deseas que la imagen sea puramente binaria
    # (0 para aire y 255 para material sólido) según los requerimientos del proyecto.
    # _, normalized_img = cv2.threshold(normalized_img, 70, 255, cv2.THRESH_BINARY)

    # Guardar en la carpeta de salida con formato correlativo
    output_filename = f'slice_{idx:04d}.png'
    output_filepath = os.path.join(OUTPUT_DIR, output_filename)

    cv2.imwrite(output_filepath, normalized_img)

print(
    f'Conversión exitosa: {len(dcm_files)} imágenes PNG generadas en "{OUTPUT_DIR}".'
)