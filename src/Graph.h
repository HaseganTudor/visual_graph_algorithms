#pragma once

#include <fstream>
#include <iostream>
#include <list>
#include <raylib.h>
#include <vector>

using namespace std;

class Graph {
public:
  struct nod{
    int id;
    Vector2 pos;
  };
  struct muchie {
    int nod1, nod2;
    int cost;
  };
  int n;
  list<pair<int, int>> *listaAdj;
  vector<muchie> listaMuchie;
  vector<nod> noduri;
  vector<int> parinte;
  Graph(string fis);
  void afisGraf();
  void dfs_util(vector<bool> &visited, int start);
  bool esteConex();
  vector<int> celMaiScurtDrum(int start);
  vector<muchie> arboreMinSuprafata();
  vector<int> colorare(int start);
  Vector2 getPosNod(int nod){
    return noduri[nod].pos;
  }
  int gaseste(int x);
  void uneste(int x, int y);
};
