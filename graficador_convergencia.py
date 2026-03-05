import os
import glob
import matplotlib.pyplot as plt

def generar_convergencia():
    dir_resultados = './resultados_berlin52_a28'
    
    if not os.path.exists(dir_resultados):
        print("Error: Carpeta 'resultados_berlin52_a280' no encontrada.")
        return

    carpetas_mapas = [d for d in os.listdir(dir_resultados) if os.path.isdir(os.path.join(dir_resultados, d))]

    for nombre_mapa in carpetas_mapas:
        ruta_resultados = os.path.join(dir_resultados, nombre_mapa)
        
        archivos_rutas = glob.glob(os.path.join(ruta_resultados, '*_rutas.csv'))
        
        if not archivos_rutas:
            continue

        print(f"Generando curva de convergencia para: {nombre_mapa}")

        fig, ax = plt.subplots(figsize=(12, 7))
        
        # Iterar sobre las 10 repeticiones
        for archivo in archivos_rutas:
            nombre_base = os.path.basename(archivo)
            rep_str = nombre_base.replace('historial_repeticion_', '').replace('_rutas.csv', '')
            
            episodios = []
            z_scores = []
            
            with open(archivo, 'r') as f:
                cabecera = f.readline().strip().split(',')
                for col in cabecera[1:]:
                    partes = col.split('_')
                    if len(partes) >= 4 and partes[0] == 'Episodio':
                        try:
                            ep = int(partes[1])
                            z_val = float(partes[3])
                            episodios.append(ep)
                            z_scores.append(z_val)
                        except ValueError:
                            continue
            
            if episodios:
                ax.step(episodios, z_scores, where='post', marker='o', markersize=4, alpha=0.7, label=f'Repetición {rep_str}')

        ax.set_title(f'Curva de Aprendizaje ACO (Best-So-Far) - {nombre_mapa}', fontsize=14, fontweight='bold')
        ax.set_xlabel('Episodios (Iteraciones)', fontsize=12)
        ax.set_ylabel('Ganancia Neta (Z-Score)', fontsize=12)
        
        ax.grid(True, linestyle='--', alpha=0.6)
        ax.legend(bbox_to_anchor=(1.05, 1), loc='upper left')
        
        plt.tight_layout()
        
        ruta_grafico = os.path.join(ruta_resultados, f'convergencia_{nombre_mapa}.png')
        plt.savefig(ruta_grafico, dpi=300, bbox_inches='tight')
        plt.close()
        
        print(f" Guardado: {ruta_grafico}")

if __name__ == '__main__':
    generar_convergencia()