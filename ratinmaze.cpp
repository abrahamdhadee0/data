#include <bits/stdc++.h>
using namespace std;
vector<string> res;
int n;
void solve(int i=0,int j=0,vector<vector<int>>& maze,string str){
        if(i<0||i>=n||j<0||j>=n||maze[i][j]==0){
            return;
        }

    if(i==n-1&&j==n-1){
        res.push_back(str);
        return;
    }


    maze[i][j]=0;
    str.push_back('D');
    solve(i+1,j,maze,str);
    str.pop_back();
    str.push_back('L');
    solve(i,j-1,maze,str);
    str.pop_back();
    str.push_back('R');
    solve(i,j+1,maze,str);
    str.pop_back();
    str.push_back('U');
    solve(i-1,j,maze,str);
    str.pop_back();
    maze[i][j]=1;
}


vector<string> ratinmaze(vector<vector<int>>& maze){

    int n=maze.size();
    res.clear();
     if(n == 0 || maze[0][0] == 0) {
        return res;
    }
    string s="";
    solve(0,0,maze,s);
    return res;
}

int main(){
        vector<vector<int>> maze = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };

    vector<string> ans = ratInMaze(maze);

    for(string x : ans) {
        cout << x << endl;
    }

    return 0;

}