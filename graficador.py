import os
import glob
import pandas as pd
import matplotlib.pyplot as plt

def leer_ttp_completo(ruta_ttp):
    coordenadas = {}
    item_a_nodo = {}
    leyendo_nodos = False
    leyendo_items = False

    with open(ruta_ttp, 'r') as f:
        for linea in f:
            linea = linea.strip()
            if linea.startswith("NODE_COORD_SECTION"):
                leyendo_nodos = True
                leyendo_items = False
                continue
            if linea.startswith("ITEMS SECTION"):
                leyendo_nodos = False
                leyendo_items = True
                continue
            if "EOF" in linea:
                break

            partes = linea.split()
            if leyendo_nodos and len(partes) >= 3:
                try:
                    nodo_id = int(partes[0]) - 1 
                    x, y = float(partes[1]), float(partes[2])
                    coordenadas[nodo_id] = (x, y)
                except ValueError:
                    pass
            elif leyendo_items and len(partes) >= 4:
                try:
                    item_id = int(partes[0])
                    nodo_asignado = int(partes[3]) - 1 
                    item_a_nodo[item_id] = nodo_asignado
                except ValueError:
                    pass
                    
    return coordenadas, item_a_nodo

def generar_graficos():
    dir_instancias = './instancias_utilizadas'
    dir_resultados = './resultados_berlin52_a280'
    
    if not os.path.exists(dir_resultados):
        print("Carpeta de resultados no encontrada.")
        return

    carpetas_mapas = [d for d in os.listdir(dir_resultados) if os.path.isdir(os.path.join(dir_resultados, d))]

    for nombre_mapa in carpetas_mapas:
        ruta_resultados = os.path.join(dir_resultados, nombre_mapa)
        
        archivos_rutas = glob.glob(os.path.join(ruta_resultados, '*_rutas.csv'))
        archivos_items = glob.glob(os.path.join(ruta_resultados, '*_items.csv'))
        
        if not archivos_rutas or not archivos_items:
            continue

        print(f"\nGenerando mapa de densidad para: {nombre_mapa}")

        archivo_ttp_original = os.path.join(dir_instancias, f"{nombre_mapa}.ttp")
        if not os.path.exists(archivo_ttp_original):
            print(f" -> [Aviso] Falta el archivo {archivo_ttp_original}")
            continue
            
        coords, item_a_nodo = leer_ttp_completo(archivo_ttp_original)
        
        archivo_ruta_actual = archivos_rutas[0]
        archivo_item_actual = archivo_ruta_actual.replace('_rutas.csv', '_items.csv')
        
        if not os.path.exists(archivo_item_actual):
            continue

        df_rutas = pd.read_csv(archivo_ruta_actual)
        df_items = pd.read_csv(archivo_item_actual)
        
        columna_record_ruta = df_rutas.columns[-1]
        columna_record_item = df_items.columns[-1]
        
        mejor_ruta = df_rutas[columna_record_ruta].dropna().astype(int).tolist()
        mejores_items = df_items[columna_record_item].dropna().astype(int).tolist()
        
        nodos_robados = set()
        for item_id in mejores_items:
            if item_id in item_a_nodo:
                nodos_robados.add(item_a_nodo[item_id])
            elif (item_id + 1) in item_a_nodo:
                nodos_robados.add(item_a_nodo[item_id + 1])
        
        fig, ax = plt.subplots(figsize=(14, 9))
        fig.patch.set_facecolor('#0d1117')
        ax.set_facecolor('#0d1117')
        
        # Dibuja las ciudades
        x_coords = [coords[i][0] for i in coords]
        y_coords = [coords[i][1] for i in coords]
        ax.scatter(x_coords, y_coords, color='#444c56', s=15, zorder=1, label='Ciudades Vacías / Ignoradas')
        
        # Traza la Ruta de las Hormigas
        rx = [coords[n][0] for n in mejor_ruta if n in coords]
        ry = [coords[n][1] for n in mejor_ruta if n in coords]
        ax.plot(rx, ry, color='#00ffa3', linewidth=1.5, alpha=0.6, zorder=2, label='Ruta ACO')
        
        # Destaca las ciudades donde roba ítems
        robos_x = [coords[n][0] for n in nodos_robados if n in coords]
        robos_y = [coords[n][1] for n in nodos_robados if n in coords]
        if robos_x:
            ax.scatter(robos_x, robos_y, color='#ffd700', s=60, edgecolors='white', linewidth=0.5, zorder=3, label='Ciudades con Robos')
        
        # Nodo Inicial
        ax.scatter([rx[0]], [ry[0]], color='#ff5252', s=200, marker='*', zorder=4, label='Nodo de Partida')
        
        # Estética del Gráfico
        ax.set_title(f'Topología de Ruteo y Recolección - {nombre_mapa}', color='white', fontsize=16, fontweight='bold')
        ax.tick_params(colors='#8b949e')
        for spine in ax.spines.values():
            spine.set_color('#30363d')
            
        # Leyenda bonita
        legend = ax.legend(facecolor='#0d1117', edgecolor='#30363d', labelcolor='white', fontsize=11, loc='best')
        
        ruta_salida = os.path.join(ruta_resultados, f'mapa_robos_{nombre_mapa}.png')
        plt.tight_layout()
        plt.savefig(ruta_salida, dpi=300)
        plt.close()
        print(f" -> Creado mapa con puntos de robo: {ruta_salida}")

if __name__ == '__main__':
    generar_graficos()