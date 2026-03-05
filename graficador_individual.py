import os
import glob
import matplotlib.pyplot as plt

def generar_convergencias_individuales():
    dir_resultados = './resultados_berlin52_a280'
    
    if not os.path.exists(dir_resultados):
        print("Error: Carpeta 'resultados_berlin52_a280' no encontrada.")
        return

    carpetas_mapas = [d for d in os.listdir(dir_resultados) if os.path.isdir(os.path.join(dir_resultados, d))]

    for nombre_mapa in carpetas_mapas:
        ruta_resultados = os.path.join(dir_resultados, nombre_mapa)
        
        archivos_rutas = glob.glob(os.path.join(ruta_resultados, '*_rutas.csv'))
        
        if not archivos_rutas:
            continue

        print(f"\nGenerando curvas individuales para: {nombre_mapa}")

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
                fig, ax = plt.subplots(figsize=(10, 6))
                
                ax.step(episodios, z_scores, where='post', color='#00ffa3', linewidth=2, alpha=0.8)
                
                ax.scatter(episodios[-1], z_scores[-1], color='#ff5252', s=80, zorder=5, label=f'Récord Final: {z_scores[-1]:.2f}')
                
                ax.plot(episodios[:-1], z_scores[:-1], 'o', color='#444c56', markersize=4, zorder=4)

                ax.set_title(f'Curva de Aprendizaje - {nombre_mapa}\n(Repetición {rep_str})', fontsize=14, fontweight='bold')
                ax.set_xlabel('Episodios (Iteraciones)', fontsize=12)
                ax.set_ylabel('Ganancia Neta (Z-Score)', fontsize=12)
                
                ax.set_yscale('symlog') 
                
                ax.grid(True, linestyle='--', alpha=0.6)
                ax.legend(loc='lower right', fontsize=11)
                
                plt.tight_layout()
                
                ruta_grafico = os.path.join(ruta_resultados, f'convergencia_individual_{nombre_mapa}_Rep{rep_str}.png')
                plt.savefig(ruta_grafico, dpi=300, bbox_inches='tight')
                plt.close(fig)
                
                print(f" Guardado: convergencia_individual_{nombre_mapa}_Rep{rep_str}.png")

if __name__ == '__main__':
    generar_convergencias_individuales()