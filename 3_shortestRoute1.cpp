/* Midway realized its weighted graph so dijkstra not bfs
 * make_pair everywhere (NOPE changed to emplace)
 * pair<ll,int> NOT other way round
 * greater<pair<ll,int>> (default is lesser)
 * */

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll MOD = 1e9 + 7;

void sssp(vector<vector<pair<ll,int>>> &adj, vector<ll> &dist, int s){
	priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
	pq.emplace(0, s);

	while(!pq.empty()){
		auto [len, idx] = pq.top();
		pq.pop();
		if(len >= dist[idx]) continue;
		dist[idx] = len;

		for(const auto &node : adj[idx]){
			if(node.first+len >= dist[node.second]) continue;
			pq.emplace(node.first+len, node.second);
		}
	}
	return;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, m;
	int a, b;
	ll c;
	cin >> n >> m;
	vector<vector<pair<ll,int>>> adj(n, vector<pair<ll,int>> (0));
	vector<ll> dist(n, LLONG_MAX);
	for(int i=0; i<m; i++){
		cin >> a >> b >> c;
		a--;
		b--;
		adj[a].emplace_back(c, b);
	}

	sssp(adj, dist, 0);
	for(ll len : dist){
		cout << len << " ";
	}
	cout << "\n";

	return 0;
}
