import os
import math
from PIL import Image

os.makedirs("datos", exist_ok=True)

ancho, alto, capas = 128, 128, 50
centro_x, centro_y, centro_z = ancho // 2, alto // 2, capas // 2
radio = 40

print(f"Generando {capas} rebanadas tomográficas de una esfera 3D...")

for z in range(capas):

    img = Image.new("L", (ancho, alto), 0)
    pixeles = img.load()
    
    dist_z = z - centro_z
    if radio**2 - dist_z**2 > 0:
        radio_capa = math.sqrt(radio**2 - dist_z**2)
        
        for y in range(alto):
            for x in range(ancho):

                if (x - centro_x)**2 + (y - centro_y)**2 <= radio_capa**2:
                    pixeles[x, y] = 255 # Blanco puro (Hueso sólido > 128)
                    
    img.save(f"datos/slice_{z}.png")

print("¡Completado! Las imágenes están listas en la carpeta 'datos/'.")