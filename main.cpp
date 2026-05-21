#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
const int MAX_ITER = 5000;
ld sqr(ld x, ld y){
	return (x - y) * (x - y);
}
ld dist(array<ld, 2> x, array<ld, 2> y){
	return sqr(x[0], y[0]) + sqr(x[1], y[1]);
}
vector<array<ld, 2>> K_clusters(vector<array<ld, 2>> points, vector<array<ld, 2>> clusters){
	int n = points.size(), k = clusters.size();
	bool not_converged = 1;
	for(int epoch = 1; (epoch <= MAX_ITER) && (not_converged); epoch++){
		vector<ld> sumx(k, 0), sumy(k, 0), cnt(k, 0);
		for(int i = 0; i < n; i++){
			int bst = 0;
			for(int j = 1; j < k; j++)
				if(dist(points[i], clusters[j]) < dist(points[i], clusters[bst]))
					bst = j;
			sumx[bst] += points[i][0];
			sumy[bst] += points[i][1];
			cnt[bst]++;
		}
		cout << "Epoch: " << epoch << "\n";
		not_converged = 0;
		for(int i = 0; i < k; i++){
			if(cnt[i] == 0)
				continue;
			ld nw_x = (sumx[i] / cnt[i]), nw_y = (sumy[i] / cnt[i]);
			if((nw_x != clusters[i][0]) || (nw_y != clusters[i][1])){
				not_converged = 1;
				clusters[i][0] = nw_x;
				clusters[i][1] = nw_y;
			}
			cout << "Cluster (" << i << "): (" << clusters[i][0] << ", " << clusters[i][1] << ")\n";
		}
	}
	return clusters;
}
int main(){
	ios::sync_with_stdio(0); cin.tie(0);
	vector<array<ld, 2>> points, clusters;
	int n, k; //n points, k clusters
	cin >> n >> k;
	for(int i = 0; i < k; i++){
		ld x, y;
		cin >> x >> y; //initial coordinates of clusters
		clusters.push_back({x, y});
	}
	for(int i = 0; i < n; i++){
		ld x, y;
		cin >> x >> y; //coordinates of the points
		points.push_back({x, y});
	}
	cout << fixed << setprecision(2); //2 dp precision
	vector<array<ld, 2>> ans = K_clusters(points, clusters);
	cout << "Final Cluster Coordinates:\n";
	for(int i = 0; i < k; i++)
		cout << "Cluster (" << i << "): (" << clusters[i][0] << ", " << clusters[i][1] << ")\n";
    return 0;
}