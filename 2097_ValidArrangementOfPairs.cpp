#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {  //Hierholzer's Algorithm + Euler Path
        
        //Step 1  Adjacency list and Indegree / Outdegree
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        //Key -> node
        //value -> indegree/outdegree

        for(auto &pair : pairs){
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            indegree[v]++;
            outdegree[u]++;
        }

        //Step 2 Find Start Node (u)
        int stNode = pairs[0][0]; // Default StartNode
        for(auto &it : adj){
            int node = it.first;
            if(outdegree[node] - indegree[node] == 1){
                stNode = node;
                break;
            }    
        }

        //Step 3 Perform Hierholzer's Algorithm to find Euler Path
        vector<int> EulerPath;
        stack<int> st;
        st.push(stNode);

        //DFS
        while(!st.empty()){
            int curr = st.top();
            if(!adj[curr].empty()){
                int ngbr = adj[curr].back();
                adj[curr].pop_back();
                st.push(ngbr);
            }
            else{
                EulerPath.push_back(curr);
                st.pop();
            }
        }

        //Step 4 Build result from the Path
        reverse(begin(EulerPath), end(EulerPath));
        vector<vector<int>> result;
        for(int i=0; i<EulerPath.size()-1; i++){
            result.push_back({EulerPath[i], EulerPath[i+1]});
        }

        return result;
    }
};