/**/

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll MOD = 1e9 + 7;

int timer = 0;

int findscc(vector<vector<int>> &adj, vector<bool> &onstack, vector<int> &label, vector<int> &timedis, stack<int> &path, vector<int> &cc, int idx){
	onstack[idx] = true;
	path.push(idx);
	label[idx] = timer;
	timedis[idx] = timer;
	timer++;

	for(int nbr : adj[idx]){
		if(label[nbr] != -1 && onstack[nbr] == true){
			label[idx] = min(label[idx], label[nbr]);
		}
		if(label[nbr] == -1){
			int rv = findscc(adj, onstack, label, timedis, path, cc, nbr);
			label[idx] = min(label[idx], rv);
		}
	}

	if(label[idx] == timedis[idx]){
		while(path.top() != idx){
			onstack[path.top()] = false;
			path.pop();
		}
		cc.push_back(path.top());
		onstack[path.top()] = false;
		path.pop();
	}
	return label[idx];
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, m;
	int a, b;
	cin >> n >> m;
	vector<vector<int>> adj(n, vector<int> (0));
	for(int i=0; i<m; i++){
		cin >> a >> b;
		a--;
		b--;
		adj[a].push_back(b);
	}

	vector<int> label(n, -1);
	vector<bool> onstack(n, false);
	vector<int> cc;
	vector<int> timedis(n, -1);
	stack<int> path;

	for(int i=0; i<n; i++){
		if(label[i] != -1) continue;
		findscc(adj, onstack, label, timedis, path, cc, i);
	}
	if(cc.size() == 1) cout << "YES\n";
	else{
		cout << "NO\n";
		cout << cc[0] << " " << cc[1] << "\n";
	}

	return 0;
}
