/**/

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll MOD = 1e9 + 7;

void dfs(vector<vector<int>> &adj, vector<bool> &vis, int c){
	if(vis[c] == true) return;
	vis[c] = true;
	for(int nbr : adj[c]){
		dfs(adj, vis, nbr);
	}
	return;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, m;
	int a, b;
	cin >> n >> m;
	vector<vector<int>> adj(n, vector<int> (0));
	vector<bool> vis(n, false);
	for(int i=0; i<m; i++){
		cin >> a >> b;
		a--;
		b--;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}

	int cc = 0;
	vector<int> vcc;
	for(int i=0; i<n; i++){
		if(vis[i] == true) continue;
		dfs(adj, vis, i);
		cc++;
		vcc.push_back(i);
	}

	cout << cc-1 << "\n";
	for(int i=0; i<vcc.size()-1; i++){
		cout << vcc[i]+1 << " " << vcc[i+1]+1 << "\n";
	}

	return 0;
}
