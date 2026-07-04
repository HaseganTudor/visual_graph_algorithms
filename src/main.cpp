#include "Graph.h"
#include "raylib.h"
#include <vector>

using namespace std;

int width = 1350, height = 800;

int main() {
  InitWindow(width, height, "Graf Vizualizare");

  SetTargetFPS(60);
  Graph g("/home/tudor/proiect_grafuri/fis.txt");
  int algo = 0;
  bool esteConex = g.esteConex();
  vector<int> dist = g.celMaiScurtDrum(0);
  vector<Graph::muchie> arboreMinSuprafata = g.arboreMinSuprafata();
  vector<int> culoriNod = g.colorare(0);
  vector<Color> culori = {RED,GREEN, BLUE, PURPLE, BROWN,PINK,BEIGE,VIOLET,YELLOW};
  while (!WindowShouldClose()) {
    BeginDrawing();

    ClearBackground(RAYWHITE);

    DrawText(
        "1.Verificare conectivitate retea LAN; 2.Rutare optima in retea; "
        "3.Configurare optima a retelei; 4.Alocare canale in retea LAN",
        10, 10, 20, BLACK);

    if (IsKeyPressed(KEY_ZERO)) {
      algo = 0;
    }
    if (IsKeyPressed(KEY_ONE)) {
      algo = 1;
    }
    if (IsKeyPressed(KEY_TWO)) {
      algo = 2;
    }
    if (IsKeyPressed(KEY_THREE)) {
      algo = 3;
    }
    if (IsKeyPressed(KEY_FOUR)) {
      algo = 4;
    }

    g.afisGraf();
    switch (algo) {
    case 1:
      if (esteConex) {
        DrawText("Graful este Conex", width / 2 - 100, height - 30, 30, BLACK);
      } else {
        DrawText("Graful nu este Conex", width / 2 - 100, height - 30, 30,
                 BLACK);
      }
      break;
    case 2:
      for (int i = 0; i < g.n; i++) {
        const char *distanta = to_string(dist[i]).c_str();
        int px = g.noduri[i].pos.x;
        int py = g.noduri[i].pos.y;
        DrawText(distanta, px - 10, py + 20, 20, BLUE);
      }
      break;
    case 3:
      for(int i=0;i<arboreMinSuprafata.size();i++){
        Vector2 n1 = g.getPosNod(arboreMinSuprafata[i].nod1); 
        Vector2 n2 = g.getPosNod(arboreMinSuprafata[i].nod2); 
        DrawLineEx(n1,n2,10,BLUE);
      } 
      break;
    case 4:
      for(int i=0;i<culoriNod.size();i++){
        Vector2 posNod = g.getPosNod(i);
        DrawCircleV(posNod,20, culori[culoriNod[i]]);
      } 
      break;
    default:
      break;
    }

    EndDrawing();
  }

  CloseWindow();
}
