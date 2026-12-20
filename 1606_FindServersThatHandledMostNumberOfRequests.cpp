#include<bits/stdc++.h>
using namespace std;

//Q 12 [20/12/2026]

class Solution {
public:
    typedef pair<int, int> P; //{finishTime, serverID}

    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        
        set<int> available_server;

        for(int i=0; i<k; i++){
            available_server.insert(i); //k * log(k)
        }
        
        priority_queue<P, vector<P>, greater<P>> busyServers;

        vector<int> countRequests(k, 0);

        for(int i=0; i<arrival.size(); i++){
            int time = arrival[i];

            while(!busyServers.empty() && busyServers.top().first <= time){
                int server = busyServers.top().second;
                busyServers.pop();
                available_server.insert(server);
            }

            int target = i % k;

            auto it = available_server.lower_bound(target);

            if(it == available_server.end()){ //wrap around
                it = available_server.begin();
            }

            if(available_server.empty()){
                continue; // no server available. Drop the current request
            }    

            int targetServer = *it;

            available_server.erase(it); // because this server is going to be busy

            busyServers.push({time + load[i], targetServer});

            countRequests[targetServer]++;
        }

        int maxNumberOfRequests = *max_element(begin(countRequests), end(countRequests)); //O(k)

        vector<int> result;

        for(int i=0; i<k; i++){
            if(countRequests[i] == maxNumberOfRequests){
                result.push_back(i);
            }
        }
        return result;
    }
};