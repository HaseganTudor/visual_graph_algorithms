#include "Graph.h"
#include <algorithm>
#include <queue>
#include <raylib.h>
#include <stack>
#include <string>
#include <vector>

Graph::Graph(string fis) {
  ifstream f(fis);
  if (!f.is_open()) {
    cout << "nu s-a putut deschide fisierul!!!" << endl;
    return;
  }
  f >> n;
  int nod1, p1x, p1y, nod2, p2x, p2y, cost;
  listaAdj = new list<pair<int, int>>[n];
  noduri.resize(n);
  while (f >> nod1 >> p1x >> p1y >> nod2 >> p2x >> p2y >> cost) {
    noduri[nod1] = {nod1, {(float)p1x, (float)p1y}};
    noduri[nod2] = {nod2, {(float)p2x, (float)p2y}};

    listaAdj[nod1].push_back(make_pair(nod2, cost));
    listaAdj[nod2].push_back(make_pair(nod1, cost));

    listaMuchie.push_back({nod1, nod2, cost});
  }
}

void Graph::afisGraf() {
  for (muchie m : listaMuchie) {
    Vector2 p1 = getPosNod(m.nod1);
    Vector2 p2 = getPosNod(m.nod2);
    DrawLine(p1.x, p1.y, p2.x, p2.y, BLACK);
    int mx = (p1.x + p2.x) / 2;
    int my = (p1.y + p2.y) / 2;
    const char *cost = to_string(m.cost).c_str();
    DrawText(cost, mx, my, 20, BROWN);
  }
  for (nod n : noduri) {
    DrawCircle(n.pos.x, n.pos.y, 20, RED);
    const char *nrNod = to_string(n.id).c_str();
    DrawText(nrNod, n.pos.x - 5, n.pos.y - 5, 20, BLACK);
  }
}

void Graph::dfs_util(vector<bool> &visited, int start) {
  stack<int> s;
  s.push(start);
  while (!s.empty()) {
    int x = s.top();
    s.pop();
    if (visited[x] == false) {
      visited[x] = true;
      for (auto v : listaAdj[x]) {
        if (visited[v.first] == false) {
          s.push(v.first);
        }
      }
    }
  }
}

bool Graph::esteConex() {
  vector<bool> visited(n, false);
  int start = 0;
  dfs_util(visited, 0);

  for (int i = 0; i < visited.size(); i++) {
    if (visited[i] == false) {
      return false;
      break;
    }
  }
  return true;
}

vector<int> Graph::celMaiScurtDrum(int start) {
  const int INF = 999999;
  vector<bool> visited(n, false);
  vector<int> dist(n, INF);
  dist[start] = 0;
  for (int i = 0; i < n; i++) {
    int u = -1;
    for (int j = 0; j < dist.size(); j++) {
      if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
        u = j;
      }
    }
    visited[u] = true;
    for (auto it : listaAdj[u]) {
      int v = it.first;
      int w = it.second;
      dist[v] = min(dist[v], dist[u] + w);
    }
  }
  return dist;
}

int Graph::gaseste(int x) {
  if (parinte[x] != x) {
    parinte[x] = gaseste(parinte[x]);
  }
  return parinte[x];
}

void Graph::uneste(int x, int y) {
  int a = gaseste(x);
  int b = gaseste(y);
  parinte[b] = a;
}

vector<Graph::muchie> Graph::arboreMinSuprafata() {
  for (int i = 0; i < listaMuchie.size(); i++) {
    for (int j = i + 1; j < listaMuchie.size(); j++) {
      if (listaMuchie[i].cost > listaMuchie[j].cost) {
        swap(listaMuchie[i], listaMuchie[j]);
      }
    }
  }

  for (int i = 0; i < n; i++)
    parinte.push_back(i);

  vector<muchie> arb;
  for (int i = 0; i < listaMuchie.size(); i++) {
    int a = listaMuchie[i].nod1;
    int b = listaMuchie[i].nod2;
    if (gaseste(a) != gaseste(b)) {
      uneste(a, b);
      arb.push_back(listaMuchie[i]);
    }
  }

  return arb;
}

vector<int> Graph::colorare(int start) {
  vector<int> culoare(n, -1);

  for (int start = 0; start < n; start++) {
    if (culoare[start] != -1)
      continue;

    queue<int> q;
    q.push(start);
    culoare[start] = 0;

    while (!q.empty()) {
      int v = q.front();
      q.pop();

      for (auto it : listaAdj[v]) {
        int u = it.first;

        if (culoare[u] == -1) {
          vector<bool> folosit(n, false);

          for (auto vec : listaAdj[u]) {
            if (culoare[vec.first] != -1)
              folosit[culoare[vec.first]] = true;
          }

          int c;
          for (c = 0; c < n; c++)
            if (!folosit[c])
              break;

          culoare[u] = c;
          q.push(u);
        }
      }
    }
  }
  return culoare;
}
