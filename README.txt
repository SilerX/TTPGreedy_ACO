Travelling Thief Problem (TTP): Implementación ACO y Greedy

Este repositorio contiene la implementación en C++ de algoritmos Greedy y Colonia de Hormigas (ACO) para el TTP, junto con scripts en Python para visualizar resultados.

Estructura de archivos relevante

.
|-- *.cpp, *.h                # Código fuente C++ (incluye main.cpp)
|-- instancias/               # Carpeta con archivos .ttp de las instancias
|-- resultados/               # Carpeta donde se guardan los CSV generados
|-- graficador.py             # Genera mapas de rutas con robos (todas las instancias)
|-- graficador_individual.py  # Grafica evolución del Z-Score para una ejecución
|-- graficador_convergencia.py# Analiza múltiples repeticiones y muestra convergencia
|-- README.md

Compilación y ejecución (C++)

Requisitos

Compilador con soporte C++17 (g++/clang)

Sistema Unix (Linux/macOS) o WSL en Windows

Compilar

g++ *.cpp -o ttp_solver -O3 -std=c++17

Ejecutar

./ttp_solver

Esto procesará las instancias predefinidas (berlin52 y a280) y generará archivos CSV en resultados_berlin52_a280/.

Generación de gráficos (Python)

----Requisitos----

-Python 3

-Instalar dependencias:

pip install pandas matplotlib

Scripts disponibles:

- graficador.py

Genera mapas topológicos para cada instancia, resaltando ciudades con robos.

python3 graficador.py

Requiere:

Carpeta instancias_utilizadas/ con los archivos .ttp originales.

Subcarpetas dentro de resultados_berlin52_a280/ con archivos *_rutas.csv y *_items.csv.

- graficador_individual.py

Muestra la curva de Z-Score a lo largo de los episodios para una ejecución específica.

python3 graficador_individual.py

(Revisa el script para configurar el archivo de entrada si es necesario.)

- graficador_convergencia.py

Analiza múltiples repeticiones de una misma instancia (por ejemplo, 10 ejecuciones) y grafica la convergencia del mejor Z-Score.

python3 graficador_convergencia.py

Asegúrate de tener los CSV generados por las repeticiones en la carpeta correspondiente.