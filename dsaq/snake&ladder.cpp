#include <bits/stdc++.h>
using namespace std;

int minthrows(int n, vector<int>& lad, vector<int>& sn) {
    int destination = n*n;
    vector<int> jump(destination + 1, -1);
    for(int i = 0; i<lad.size(); i +=2){
        int start = lad[i];
        int end = lad[i+1];
        jump[start] = end;
    }

    for(int i =0; i<sn.size(); i += 2){
        int start = sn[i];
        int end =sn[i+1];
        jump[start] = end;
    }

    queue<pair<int,int>> q;
    q.push({1,0});
    vector<bool> visited(destination+1,false);
    visited[1] = true;

    while(!q.empty()){
        auto [current, throws] = q.front();
        q.pop();
        for(int dice = 1; dice <= 6; dice++){
            int next = current + dice;
            if(next>destination){
                continue;
            }
            if(jump[next] != -1){
                next = jump[next];
            }
            if(!visited[next]){
                if(next == destination){
                    return throws + 1;
                }
                visited[next] = true;
                q.push({next, throws+1});
            }
        }
    }
    return -1;
}

int main(){
int n, l, s;
cin >> n >> l >> s;
vector<int> lad(2*l), sn(2*s);
for(int i=0; i<2*l; i++) cin >> lad[i];
for(int i=0; i<2*s; i++) cin >> sn[i];

cout << minthrows(n, lad, sn);

}