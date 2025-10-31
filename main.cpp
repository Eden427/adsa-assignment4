/*
 * @Author: Zichu Zhao 965927155@qq.com
 * @Date: 2025-10-31 14:35:30
 * @LastEditors: Zichu Zhao 965927155@qq.com
 * @LastEditTime: 2025-10-31 15:21:28
 * @FilePath: /assignment-4/main.cpp
 * @Description: ADSA Assignment 4 - use Prim algorithm 
 * to find the minimum road reconstruction cost.
 * simple version with debug notes.
 */

# include <iostream>
# include <vector>
# include <string>
#include <climits>

using namespace std;

// convert letter cost to number (A = 0~Z = 25, a = 26~z = 51)
int cost(char c){
    if(c >= 'A' && c <= 'Z'){
        return c - 'A';
    } else{
        return c - 'a' + 26;
    }  
}

int main(){
    string country_s, build_s, destory_s;
    cin >> country_s >> build_s >> destory_s;
    //cout << country_s << endl << build_s << endl << destory_s << endl; // debug

    // split country
    vector<string> country;
    vector<string> build;
    vector<string> destory;
    string temp = "";
    for (char c : country_s) {
        if (c == ',') {
            country.push_back(temp);
            temp = "";
        } else {
            temp += c;
        }
    }
    country.push_back(temp);
    // split build
    temp = "";
    for (char c : build_s) {
        if (c == ',') {
            build.push_back(temp);
            temp = "";
        } else {
            temp += c;
        }  
    }
    build.push_back(temp);

    // split destory
    temp = "";
    for (char c : destory_s) {
        if (c == ',') {
            destory.push_back(temp);
            temp = "";
        } else {
            temp += c;
        }
    }
    destory.push_back(temp);

    int n = country.size();//number of cities
    //cout << "Number of cities: " << n << endl; // debug

    // build graph
    vector<vector<int> > graph(n, vector<int>(n, 0));
    int base = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(i ==j){
                continue;
            }

            if (country[i][j] == '1'){
                int d = cost(destory[i][j]);
                // I first added base += d; for all (i,j) -> counted twice
                // Fix: only add when i < j so each road added once
                if(i<j){
                    base += d; // add destruction cost only once
                }
                graph[i][j] = -d; // existing road, negative cost to indicate destruction

            } else{
                graph[i][j] = cost(build[i][j]); // non-existing road, positive

            }

            //cout << "graph[" << i << "][" << j << "] = " << graph[i][j] << endl; // debug
        }
    }

    // Prim algorithm to find MST
    vector<bool> visited(n, false);
    visited[0] = true;
    int total = base;
    for(int step =0; step < n-1; step++){
        int best = 1000000000; //very large number
        int next_city = -1;

        //find the smallest edge connecting visited and unvisited
        for (int i = 0; i< n; i++){
            if(visited[i]){
                for(int j =0; j < n; j++){
                    if(!visited[j] && graph[i][j] < best){
                        best = graph[i][j];
                        next_city = j;
                    }
                }
            }
        }
        if (next_city != -1){
            visited[next_city] = true;
            total += best;
            //cout <<"connect city " << next_city << " with cost " << best << endl; // debug
        }
    }
    
    cout<<total<<endl; // final total cost
    //cout << "Final total cost: " << total << endl; // debug



}
