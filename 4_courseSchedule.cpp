/* Add indeg[i] != 0 at the end to check for cycles
 */

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll MOD = 1e9 + 7;

bool topo(vector<vector<int>> &adj, vector<int> &indeg, vector<int> &out){
	queue<int> q;
	for(int i=0; i<indeg.size(); i++){
		if(indeg[i] == 0) q.push(i);
	}

	while(!q.empty()){
		int idx = q.front();
		q.pop();
		out.push_back(idx);
		for(int nbr : adj[idx]){
			indeg[nbr]--;
			if(indeg[nbr] < 0) return 0;
			if(indeg[nbr] == 0) q.push(nbr);
		}
	}

	for(int i=0; i<indeg.size(); i++){
		if(indeg[i] != 0) return 0;
	}
	return 1;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, m;
	int a, b;
	cin >> n >> m;
	vector<vector<int>> adj(n, vector<int> (0));
	vector<int> out;
	vector<int> indeg(n, 0);
	for(int i=0; i<m; i++){
		cin >> a >> b;
		a--;
		b--;
		adj[a].push_back(b);
		indeg[b]++;
	}

	if(!topo(adj, indeg, out)){
		cout << "IMPOSSIBLE\n";
		return 0;
	}
	for(ll c : out){
		cout << c+1 << " ";
	}
	cout << "\n";

	return 0;
}
