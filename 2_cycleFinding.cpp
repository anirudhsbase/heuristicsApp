/**/

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll MOD = 1e9 + 7;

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

		if(a == b && c < 0){
			cout << "YES\n";
			cout << a+1 << " " << a+1 << "\n";
			return 0;
		}
	}

	vector<ll> dist(n, 1e9);
	vector<int> parent(n, -1);
	dist[0] = 0;
	for(int i=0; i<n-1; i++){
		for(int j=0; j<n; j++){
			for(auto &p : adj[j]){
				if(dist[j]+p.second < dist[p.first]){
					dist[p.first] = dist[j]+p.second;
					parent[p.first] = j;
				}
			}
		}
	}

	int curr;
	vector<int> cycle;
	for(int j=0; j<n; j++){
		for(auto &p : adj[j]){
			if(dist[j]+p.second < dist[p.first]){
				cout << "YES\n";

				curr = j;
				for(int i=0; i<n; i++) curr = parent[curr];

				int end = curr;
				cycle.push_back(end+1);
				curr = parent[curr];
				while(curr != end){
					cycle.push_back(curr+1);
					curr = parent[curr];
				}
				cycle.push_back(end+1);
				
				for(int i=cycle.size()-1; i>=0; i--){
					cout << cycle[i] << " ";
				}
				cout << "\n";
				return 0;
			}
		}
	}
	cout << "NO\n";

	return 0;
}
