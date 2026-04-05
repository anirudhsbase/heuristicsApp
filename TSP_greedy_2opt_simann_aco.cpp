
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
typedef double db;

typedef struct Edge {
	int from;
	int to;
	db edge;
	db pot;
} Edge;

enum edgetype {EUCLIDEAN, EXPLICIT, BOTH};

typedef struct Node {
	int id;
	db x;
	db y;
} Node;

class Graph {
	public:
    Graph (int no_of_nodes){
      n = no_of_nodes;
      dist.assign(n, vector<Edge>(n));
    }
    void newNode(int id, db x, db y){
      lst.push_back({id, x, y});
      return;
    }
    void buildFromNodes(void){
      for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
          db dx = lst[i].x - lst[j].x;
          db dy = lst[i].y - lst[j].y;
          db dt = (db)sqrt(dx*dx + dy*dy);
          setEdge(i, j, dt, dt);
        }
      }
    }

    int getID(int nodenum){
      return lst[nodenum].id;
    }

    db edgeLen(int from, int to, edgetype et){
      if(et == EUCLIDEAN) return dist[from][to].pot;
      if(et == EXPLICIT) return dist[from][to].edge;
      if(et == BOTH) return dist[from][to].edge + dist[from][to].pot;
      return 0;
    }

	private:
    int n;
		vector<vector<Edge>> dist;
	  vector<Node> lst;

    void setEdge(int from, int to, db dt, db pt){
      dist[from][to] = {from, to, dt, pt};
      dist[to][from] = {to, from, dt, pt};
      return;
    }
};

db nearestNeighbour(Graph &, int, int);
db twoopt(Graph &, int, int);
db simAnn(Graph &, int, int, db, db, db);
db ACO(Graph &, int, int, int, db, db, db, db);

int main(int argc, char *argv[]){
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	db n;
	cin >> n;
	db a, b;
	int idno;
	Graph g(n);
	for(int i=0; i<n; i++){
		cin >> idno >> a >> b;
		g.newNode(idno, a, b);
	}
  g.buildFromNodes();

  db ideal;
  cin >> ideal;
/*
  db mincost = 1e9;
  for(int i=0; i<n; i++){
    db nnc = nearestNeighbour(g, n, i);
    cout << "Accuracy: " << nnc/ideal << "\n";
    mincost = min(mincost, nnc);
  }
  cout << mincost/ideal <<"\n";

  db toc = twoopt(g, n);
  cout << "Cost: " << toc << "\n";
  cout << "Accuracy: " << toc/ideal << "\n";

  int startnode = 0;
  db sac = simAnn(g, n, startnode, atof(argv[1]), atof(argv[2]), atof(argv[3]));
  cout << "Final Cost: " << sac << "\n";
  cout << "Final Accuracy: " << sac/ideal << "\n";
*/
  db acoc = ACO(g, n, atoi(argv[1]), atoi(argv[2]), atof(argv[3]), atof(argv[4]), atof(argv[5]), atof(argv[6]));
  cout << "Final Cost: " << acoc << "\n";
  cout << "Final Accuracy: " << acoc/ideal << "\n";

	return 0;
}

db nearestNeighbour(Graph &g, int n, int startnode){
  cout << "\nNearest Neighbour Method\n";
  cout << "Start Node: " << startnode << "\n";
	int start = startnode;
	int curr = start;
	db cost = 0;
  vector<bool> vis(n, false);
  cout << "Tour: ";
	do{
		db m  = 1e9;
		int minnode = curr;
		for(int j=0; j<n; j++){
			if(vis[j] == true) continue;
			if(g.edgeLen(curr, j, EUCLIDEAN) < m){
				m = g.edgeLen(curr, j, EUCLIDEAN);
				minnode = j;
			}
		}
		if(m == 1e9){
			cost += g.edgeLen(curr, start, EUCLIDEAN);
      curr = start;
			break;
		}
		cost += m;
		vis[minnode] = true;
		curr = minnode;
    cout << g.getID(curr) << " -> ";

	} while(true);
  cout << g.getID(curr) << "\n";

	cout << "Cost: " << cost << "\n";
  return cost;
}

db twoopt(Graph &g, int n, int startnode){
	int start = startnode;
	int curr = start;
	db cost = 0;
  vector<bool> vis(n, false);
  vector<int> cycle;
	do{
    cycle.push_back(curr);
		db mval  = 1e9;
		int minnode = curr;
		for(int j=0; j<n; j++){
			if(vis[j] == true) continue;
			if(g.edgeLen(curr, j, EUCLIDEAN) < mval){
				mval = g.edgeLen(curr, j, EUCLIDEAN);
				minnode = j;
			}
		}
		if(mval == 1e9){
			cost += g.edgeLen(curr, start, EUCLIDEAN);
      curr = start;
			break;
		}
		cost += mval;
		vis[minnode] = true;
		curr = minnode;

	} while(true);
  cycle.push_back(curr);
  cout << "Cost after NN: " << cost << "\n";

  bool imp = true;
  while(imp){
    imp = false;
    for(int i=0; i<n; i++){
      for(int j=0; j<n; j++){
        if(j==i || j==i-1 || j==i+1) continue;

        db e1 = g.edgeLen(cycle[i], cycle[i+1], EUCLIDEAN);
        db e2 = g.edgeLen(cycle[j], cycle[j+1], EUCLIDEAN);
        db e3 = g.edgeLen(cycle[i], cycle[j], EUCLIDEAN);
        db e4 = g.edgeLen(cycle[i+1], cycle[j+1], EUCLIDEAN);
        if(e3 + e4 < e1 + e2){
          // Reverse from i+1 to j
          reverse(cycle.begin()+i+1, cycle.begin()+j+1);
          cost -= (e1 + e2);
          cost += (e3 + e4);
          imp = true;
        }
        if(imp) break;
      }
      if(imp) break;
    }
  }

  return cost;
}

db simAnn(Graph &g, int n, int startnode, db temp, db tau, db tempcutoff){
	int start = startnode;
	int curr = start;
	db cost = 0;
  vector<bool> vis(n, false);
  vector<int> cycle;
	do{
    cycle.push_back(curr);
		db mval  = 1e9;
		int minnode = curr;
		for(int j=0; j<n; j++){
			if(vis[j] == true) continue;
			if(g.edgeLen(curr, j, EUCLIDEAN) < mval){
				mval = g.edgeLen(curr, j, EUCLIDEAN);
				minnode = j;
			}
		}
		if(mval == 1e9){
			cost += g.edgeLen(curr, start, EUCLIDEAN);
      curr = start;
			break;
		}
		cost += mval;
		vis[minnode] = true;
		curr = minnode;

	} while(true);
  cycle.push_back(curr);
  cout << "Cost after NN: " << cost << "\n";

  db delta;
  db prob;
  srand(time(0));

  bool imp = true;
  while(imp && temp > tempcutoff){
    cout << "Running cost: " << cost << "\n";

    imp = false;
    for(int i=0; i<n; i++){
      for(int j=0; j<n; j++){
        if(j==i || j==i-1 || j==i+1) continue;

        db e1 = g.edgeLen(cycle[i], cycle[i+1], EUCLIDEAN);
        db e2 = g.edgeLen(cycle[j], cycle[j+1], EUCLIDEAN);
        db e3 = g.edgeLen(cycle[i], cycle[j], EUCLIDEAN);
        db e4 = g.edgeLen(cycle[i+1], cycle[j+1], EUCLIDEAN);
        delta = e3 + e4 - (e1 + e2);
        if(delta < 0){
          // Reverse from i+1 to j
          reverse(cycle.begin()+i+1, cycle.begin()+j+1);
          cost += delta;
          imp = true;
        }
        else{
          prob = exp(-delta/temp);
          db currprob = (db)rand()/(db)RAND_MAX;
          if(currprob < prob){
            reverse(cycle.begin()+i+1, cycle.begin()+j+1);
            cost += delta;
            imp = true;
          }
        }

        if(imp) break;
      }
      if(imp) break;
    }
    temp *= tau;
  }

  return cost;
}

db ACO(Graph &g, int n, int itno, int antno, db hw, db pw, db evap, db pdep){
  srand(time(0));

  db cost = 1e9;
  int start, curr;
  vector<int> cycle(n+1);
  vector<bool> vis(n, false);
  vector<vector<db>> ph(n, vector<db>(n, 1));
  vector<vector<db>> delta(n, vector<db>(n, 0));
  priority_queue<pair<db,int>> matmax;

  while(itno--){
    vector<int> bestantcycle;
    db bestantcost = 1e9;

    for(int i=0; i<n; i++){
      for(int j=0; j<n; j++){
        delta[i][j] = 0;
      }
    }

    for(int antcount=0; antcount<antno; antcount++){
      vector<int> tempcycle;
      db currcost = 0;
      fill(vis.begin(), vis.end(), false);
      start = (int)(antcount);
      curr = start;
      vis[curr] = true;
      tempcycle.push_back(curr);

      db probtot = 0, currprob, len, randprob;
      do{
        probtot = 0;
        while(!matmax.empty()) matmax.pop();
        for(int e=0; e<n; e++){
          if(vis[e]) continue;
          len = g.edgeLen(curr, e, EUCLIDEAN);
          currprob = pow(1.0/len, hw) * pow(ph[curr][e], pw);
          probtot += currprob;
          matmax.push({currprob, e});
        }

        if(matmax.empty()){
          tempcycle.push_back(start);
          currcost += g.edgeLen(curr, start, EUCLIDEAN);
          curr = start;
          break;
        }

        randprob = (db)rand()/(db)RAND_MAX;
        db findprob = matmax.top().first / probtot;
        while(randprob < (1 - findprob)){
            matmax.pop();
            findprob += (matmax.top().first / probtot);
        }
        db prob = matmax.top().first / probtot;
        //delta[curr][matmax.top().second] += (pdep / g.edgeLen(curr, matmax.top().second, EUCLIDEAN));
        currcost += g.edgeLen(curr, matmax.top().second, EUCLIDEAN);
        curr = matmax.top().second;
        vis[curr] = true;
        tempcycle.push_back(curr);

      } while(true);

      if(currcost < cost){
        cost = currcost;
        cycle = tempcycle;
      }
      if(currcost < bestantcost){
        bestantcost = currcost;
        bestantcycle = tempcycle;
      }
    }

    for(int i=0; i<n; i++){
      delta[bestantcycle[i]][bestantcycle[i+1]] += (pdep / g.edgeLen(bestantcycle[i], bestantcycle[i+1], EUCLIDEAN));
    }

    for(int i=0; i<n; i++){
      for(int j=0; j<n; j++){
        ph[i][j] = (1-evap)*ph[i][j] + delta[i][j];
      }
    }
  }



  return cost;
}
