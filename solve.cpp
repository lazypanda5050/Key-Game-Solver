#include <bits/stdc++.h>
using namespace std;

int n = 4;

vector<int> solved;

// ((grid[i] >> j) & 1)

struct VecHash {
    size_t operator()(const vector<int>& v) const {
        size_t h = 1469598103934665603ULL; // FNV offset
        for (int x : v) {
            h ^= (uint32_t)x;
            h *= 1099511628211ULL;
        }
        return h;
    }
};

vector<int> makeMove(int i, int j, vector<int> board) {
    int full = (1 << n) - 1; // full row

    // toggle entire row i
    board[i] ^= full;

    // toggle column j
    for (int k = 0; k < n; k++) {
        board[k] ^= (1 << j);
    }

    board[i] ^= (1 << j);

    return board;
}


vector<pair<int, int>> solve(vector<int> grid){
    queue<pair<vector<int>, vector<pair<int, int>>>> q; // {board, moves to get here}
    unordered_set<vector<int>, VecHash> visited;
    q.push({grid, {}});
    visited.insert(grid);
    while (!q.empty()){
        auto [curBoard, moves] = q.front();
        q.pop();

        if (curBoard == solved){
            return moves;
        }

        for (int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                vector<int> newBoard = makeMove(i,j,curBoard);
                if (visited.find(newBoard) == visited.end()){
                    vector<pair<int, int>> newMoves = moves;
                    newMoves.push_back({i,j});
                    q.push({newBoard, newMoves});
                    visited.insert(newBoard);
                }
            }
        }
    }
    return {{-1, -1}};
}

int main(){
    vector<int> grid(n, 0);

    // get solved state
    for (int i = 0; i < n; i++){
        solved.emplace_back((1 << n) - 1);
    }

    cout << "Enter grid (spaces, no commas, 1=green, 0=yellow): \n";
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            int t;
            cin >> t;
            grid[i] ^= t << j;
        }
    }
    /*for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            cout << ((grid[i] >> j) & 1);
        }
        cout << endl;
    }*/

    cout << "Moves are in the format row, col. For example, 1 3 means click the cell in row 1 column 3\n";

    vector<pair<int, int>> ans = solve(grid);
    if (ans.size() == 0){
        cout << "No moves required\n";
        return 0;
    }
    for (pair<int, int> move : ans){
        if (move == {-1, -1}){
            cout << "Not possible\n";
            return 0;
        }
        cout << move.first+1 << ' ' << move.second+1 << '\n';
    }
}
