#include <planner.hpp>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <queue>
#include <stack>
#include <set>
#include <limits>
#include <cstdio>
#include <map>

long long Planner::time_to_int(const std::string &user_time)
{
    size_t pos = user_time.find(' ');
    if (pos == std::string::npos)
        return -1;
    std::string date_str = user_time.substr(0, pos);
    std::string time_str = user_time.substr(pos + 1);
    int month, day, year, hour, minute;
    sscanf(date_str.c_str(), "%d/%d/%d", &month, &day, &year);
    sscanf(time_str.c_str(), "%d:%d", &hour, &minute);
    return (day - 1) * 24 * 60 + hour * 60 + minute;
}

std::string Planner::int_to_time(long long internal_time)
{
    if (internal_time < 0)
        return "Invalid Time";
    int day = internal_time / (24 * 60) + 1;
    int hour = (internal_time % (24 * 60)) / 60;
    int minute = internal_time % 60;
    char buffer[100];
    sprintf(buffer, "5/%d/2017 %02d:%02d", day, hour, minute);
    return std::string(buffer);
}

Planner::Planner(const std::string &flight_data_path)
{
    load_data(flight_data_path);
}

void Planner::load_data(const std::string &flight_data_path)
{
    std::ifstream file(flight_data_path.c_str());

    if (!file.is_open())
    {
        std::cout << "ERROR: File not found! Program may hang or crash." << std::endl ;
        return;
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string field;
        Vector<std::string> fields;
        while (std::getline(ss, field,','))
        {
            fields.push_back(field);
        }
        if (fields.size() < 11)
        {
            continue;
        }

        Flight f;
        f.id = std::stoi(fields[0]);
        f.from_airport = std::stoi(fields[4]);
        f.to_airport = std::stoi(fields[5]);
        f.fare = std::stoi(fields[10]);
        f.departure_time = time_to_int(fields[6]);
        f.arrival_time = time_to_int(fields[7]);
        flights_by_id[f.id] = f;
        // record airports present
        airports_present.insert(f.from_airport);
        airports_present.insert(f.to_airport);
        // ensure we don't index adj_matrix out of bounds
        if (f.from_airport >= 1 && f.from_airport < 81 && f.to_airport >= 1 && f.to_airport < 81) {
            adj_matrix[f.from_airport][f.to_airport].push_back(f);
        } else {
            std::cerr << "Warning: flight " << f.id << " has airport index out of supported range: "
                      << f.from_airport << " -> " << f.to_airport << ". Skipping adjacency insertion." << std::endl << std::flush;
        }
    }
        std::cout << "Loaded flight data successfully. Total flights: " << flights_by_id.size() << std::endl << std::flush;
}

DFSResult Planner::query_dfs(int airport_id, std::string start_time_str)
{
    long long start_time = time_to_int(start_time_str);
    DFSResult result;
    std::stack<std::pair<int,long long>> s;
    std::set<int> visited;
    s.push(std::pair(airport_id,start_time));
    while (!s.empty())
    {
        int current_airport ;long long current_time;
        current_airport = s.top().first;
        current_time=s.top().second;
        s.pop();
        if (visited.count(current_airport))
        {
            continue;
        }
        visited.insert(current_airport);
        result.airports_path.push_back(current_airport);
        Vector<Flight> valid_flights;
        for (int dest_airport = 1; dest_airport < 81; dest_airport++)
        {
            Vector<Flight> &flights = adj_matrix[current_airport][dest_airport];
            for (auto it = flights.begin(); it != flights.end(); ++it)
            {
                if (it->departure_time >= current_time)
                    valid_flights.push_back(*it);
            }
        }
        std::sort(valid_flights.begin(), valid_flights.end(), [](const Flight& a, const Flight& b){
            if (a.departure_time != b.departure_time) return a.departure_time < b.departure_time;
            return a.to_airport < b.to_airport;
        });
        for (auto it = valid_flights.rbegin(); it != valid_flights.rend(); ++it) {
             if (visited.find(it->to_airport) == visited.end()) {
                s.push({it->to_airport, it->arrival_time});
            }
        }
    }
    return result;
}

BFSResult Planner::query_bfs(int airport_id, std::string start_time_str) {
    long long initial_start_time = time_to_int(start_time_str);
    BFSResult result;
    std::queue<std::pair<int, long long>> q;
    std::set<int> visited;

    q.push({airport_id, initial_start_time});
    visited.insert(airport_id);

    while(!q.empty()){
        auto [current_airport, current_time] = q.front();
        q.pop();

        result.airports_path.push_back(current_airport);

        Vector<Flight> valid_flights;
        for (int dest_airport = 1; dest_airport < 81; ++dest_airport) {
            Vector<Flight>& flights = adj_matrix[current_airport][dest_airport];
            for (auto it = flights.begin(); it != flights.end(); ++it) {
                if (it->departure_time > current_time) {
                    valid_flights.push_back(*it);
                }
            }
        }

        std::sort(valid_flights.begin(), valid_flights.end(), [](const Flight& a, const Flight& b){
            if (a.departure_time != b.departure_time) return a.departure_time < b.departure_time;
            return a.to_airport < b.to_airport;
        });

        for (size_t i=0; i < valid_flights.size(); ++i) {
            if (visited.find(valid_flights[i].to_airport) == visited.end()) {
                visited.insert(valid_flights[i].to_airport);
                q.push({valid_flights[i].to_airport, valid_flights[i].arrival_time});
            }
        }
    }
    return result;
}

ConnectivityResult Planner::query_connectivity(int airport_1, int airport_2) {
    ConnectivityResult res;
    if (!adj_matrix[airport_1][airport_2].empty()) {
        for(int i=0;i<adj_matrix[airport_1][airport_2].size();i++){
            Vector<int>temp;
            temp.push_back(adj_matrix[airport_1][airport_2][i].id);
            res.flight_path.push_back(temp);
        }
    }
    for (int k = 1; k < 81; k++) {
        if (!adj_matrix[airport_1][k].empty() && !adj_matrix[k][airport_2].empty()) {
            const auto& first_legs = adj_matrix[airport_1][k];
            const auto& second_legs = adj_matrix[k][airport_2];
            for(auto it1 = first_legs.begin(); it1 != first_legs.end(); ++it1) {
                for(auto it2 = second_legs.begin(); it2 != second_legs.end(); ++it2) {
                    if (it2->departure_time > it1->arrival_time) {
                        Vector<int>temp;
                        temp.push_back(it1->id);
                        temp.push_back(it2->id);
                        res.flight_path.push_back(temp);
                    }
                }
            }
        }
    }
    return res; 
}

ShortestPathResult Planner::query_shortest_path(int airport_1, int airport_2, int start_time, int end_time) {
    ShortestPathResult res;
    typedef std::tuple<long long,int> PQItem; 
    struct Node {
        long long total_time; 
        int flight_id;
        bool operator<(Node const& o) const { return total_time > o.total_time; } 
    };
    std::priority_queue<Node> pq;
    std::map<int,long long> best; 
    std::map<int,int> parent; 
    std::map<int,long long> first_dep; 
    for (int dest = 1; dest < 81; ++dest) {
        Vector<Flight>& vec = adj_matrix[airport_1][dest];
        for (auto it = vec.begin(); it != vec.end(); ++it) {
            if (it->departure_time >= start_time && it->arrival_time <= end_time) {
                long long tot = it->arrival_time - it->departure_time;
                pq.push({tot, it->id});
                best[it->id] = tot;
                parent[it->id] = -1;
                first_dep[it->id] = it->departure_time;
            }
        }
    }

    int found_fid = -1;
    
    long long found_cost = std::numeric_limits<long long>::max();

    while (!pq.empty()) {
        Node cur = pq.top(); pq.pop();
        int fid = cur.flight_id;
        long long cur_tot = cur.total_time;
        if (best.find(fid) == best.end() || best[fid] != cur_tot) continue;
        if (fid >= (int)flights_by_id.size()) continue;
        Flight f = flights_by_id[fid];
        if (f.to_airport == airport_2) {
            if (cur_tot < found_cost) {
                found_cost = cur_tot;
                found_fid = fid;
            }
            break;
        }
        for (int dest = 1; dest < 81; ++dest) {
            Vector<Flight>& vec2 = adj_matrix[f.to_airport][dest];
            for (auto it2 = vec2.begin(); it2 != vec2.end(); ++it2) {
                if (it2->departure_time > f.arrival_time && it2->arrival_time <= end_time) {
                    long long fd = first_dep[fid];
                    long long new_tot = it2->arrival_time - fd;
                    int nid = it2->id;
                    if (best.find(nid) == best.end() || new_tot < best[nid]) {
                        best[nid] = new_tot;
                        parent[nid] = fid;
                        first_dep[nid] = fd;
                        pq.push({new_tot, nid});
                    }
                }
            }
        }
    }
    if (found_fid == -1) {
        return res;
    }
    Vector<int> path;
    int cur = found_fid;
    while (cur != -1) {
        path.push_back(cur);
        cur = parent[cur];
    }
    std::reverse(path.begin(), path.end());
    res.flight_path = path;
    return res;
}

MinimumCostPathResult Planner::query_minimum_cost_path(int airport_1, int airport_2, int start_time, int end_time) {
    MinimumCostPathResult res;
    struct Node {
        long long cost;
        int flight_id;
        bool operator<(Node const& o) const { return cost > o.cost; } // min-heap
    };
    std::priority_queue<Node> pq;
    std::map<int,long long> best; 
    std::map<int,int> parent; 
    for (int dest = 1; dest < 81; ++dest) {
        Vector<Flight>& vec = adj_matrix[airport_1][dest];
        for (auto it = vec.begin(); it != vec.end(); ++it) {
            if (it->departure_time >= start_time && it->arrival_time <= end_time) {
                long long cost = it->fare;
                pq.push({cost, it->id});
                best[it->id] = cost;
                parent[it->id] = -1;
            }
        }
    }

    int found_fid = -1;
    long long found_cost = std::numeric_limits<long long>::max();

    while (!pq.empty()) {
        Node cur = pq.top(); pq.pop();
        int fid = cur.flight_id;
        long long cur_cost = cur.cost;
        if (best.find(fid) == best.end() || best[fid] != cur_cost) continue;
        Flight f = flights_by_id[fid];
        if (f.to_airport == airport_2) {
            found_cost = cur_cost;
            found_fid = fid;
            break;
        }
        for (int dest = 1; dest < 81; ++dest) {
            Vector<Flight>& vec2 = adj_matrix[f.to_airport][dest];
            for (auto it2 = vec2.begin(); it2 != vec2.end(); ++it2) {
                if (it2->departure_time > f.arrival_time && it2->arrival_time <= end_time) {
                    long long new_cost = cur_cost + it2->fare;
                    int nid = it2->id;
                    if (best.find(nid) == best.end() || new_cost < best[nid]) {
                        best[nid] = new_cost;
                        parent[nid] = fid;
                        pq.push({new_cost, nid});
                    }
                }
            }
        }
    }

    if (found_fid == -1) return res;
    Vector<int> path;
    int cur = found_fid;
    while (cur != -1) {
        path.push_back(cur);
        cur = parent[cur];
    }
    std::reverse(path.begin(), path.end());
    res.flight_path = path;
    return res;
}

AllPathsResult Planner::query_all_paths(int airport_1, int airport_2, int start_time, int end_time) {
    AllPathsResult res;
    for (auto it = adj_matrix[airport_1][airport_2].begin(); it != adj_matrix[airport_1][airport_2].end(); ++it) {
        if (it->departure_time >= start_time && it->arrival_time <= end_time) {
            Vector<int> path;
            path.push_back(it->id);
            res.flight_paths.push_back(path);
        }
    }
    for (int mid = 1; mid < 81; ++mid) {
        if (mid == airport_1 || mid == airport_2) continue;
        Vector<Flight>& firsts = adj_matrix[airport_1][mid];
        Vector<Flight>& seconds = adj_matrix[mid][airport_2];
        if (firsts.empty() || seconds.empty()) continue;
        for (auto it1 = firsts.begin(); it1 != firsts.end(); ++it1) {
            if (it1->departure_time < start_time) continue;
            if (it1->arrival_time > end_time) continue;
            for (auto it2 = seconds.begin(); it2 != seconds.end(); ++it2) {
                if (it2->departure_time <= it1->arrival_time) continue; // must be strictly after
                if (it2->arrival_time > end_time) continue;
                Vector<int> path;
                path.push_back(it1->id);
                path.push_back(it2->id);
                res.flight_paths.push_back(path);
            }
        }
    }
    return res;
}