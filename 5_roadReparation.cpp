/**/

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll MOD = 1e9 + 7;

ll mincost(vector<vector<pair<int,ll>>> &adj){
	vector<bool> vis((int)adj.size(), false);
	priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
	int m = (int)adj.size() - 1;
	ll cost = 0;
	int numedges = 0;

	vis[0] = true;
	for(auto p0 : adj[0]) pq.push(make_pair(p0.second,p0.first));

	while(!pq.empty() && numedges != m){
		auto [c,idx] = pq.top();
		pq.pop();
		if(vis[idx] == true) continue;
		
		vis[idx] = true;
		cost += c;
		numedges++;
		for(auto p : adj[idx]) pq.push(make_pair(p.second, p.first));
	}

	if(numedges != m) return -1;
	else return cost;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, m;
	int a, b;
	ll c;
	cin >> n >> m;
	vector<vector<pair<int,ll>>> adj(n);
	for(int i=0; i<m; i++){
		cin >> a >> b >> c;
		a--;
		b--;
		adj[a].emplace_back(b, c);
		adj[b].emplace_back(a, c);
	}

	ll cost = mincost(adj);
	if(cost == -1){
		cout << "IMPOSSIBLE\n";
	}
	else cout << cost << "\n";

	return 0;
}
