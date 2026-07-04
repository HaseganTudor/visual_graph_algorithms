# Vizualizare Grafuri - Proiect Facultate

O aplicație interactivă în **C++** cu **raylib** pentru vizualizarea și analiza grafurilor neorientate ponderate, gândită ca simulare a unei **rețele LAN**.

## 🚀 Funcționalități

| Taste | Algoritm | Descriere |
|-------|----------|-----------|
| `1` | **Conectivitate** | Verifică dacă rețeaua este conexă (DFS) |
| `2` | **Rutare optimă** | Calculează drumurile minime de la un nod sursă (Dijkstra) |
| `3` | **Configurare rețea** | Evidențiază arborele parțial de cost minim (Kruskal) |
| `4` | **Alocare canale** | Colorează nodurile astfel încât nodurile adiacente să aibă culori diferite |

## 🛠️ Build & Rulare

```bash
cd build
cmake ..
make
./main
```

## 📁 Format fișier intrare

```
nr_noduri
nod_sursa x_sursa y_sursa nod_destinatie x_dest y_dest cost
...
```

Exemplu: `fis.txt`
```
20
0 50 50 1 200 80 158
0 50 50 5 80 220 173
...
```

## 📚 Algoritmi implementați

- **DFS** – verificare conectivitate
- **Dijkstra** – drumuri minime
- **Kruskal** (cu union-find) – arbore parțial de cost minim
- **Greedy coloring** – colorare graf

## 🔧 Dependențe

- [raylib](https://www.raylib.com/) – bibliotecă grafică
- CMake ≥ 3.16
- Compilator C++ (g++ / clang++)
