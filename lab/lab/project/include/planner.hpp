#include <miniSTL/stl.hpp>
#include <string>
#include <tuple>
#include <map>
#include <set>
struct DFSResult {
    Vector <int> airports_path;
};

struct BFSResult {
    Vector <int> airports_path;
};


struct ConnectivityResult {
    Vector<Vector<int>> flight_path;
};

struct ShortestPathResult {
    Vector<int> flight_path;
};

struct MinimumCostPathResult {
    Vector<int> flight_path;
};

struct AllPathsResult {
    Vector<Vector<int>> flight_paths;
};

struct Planner {
    Planner(const std::string& flight_data_path);
    DFSResult query_dfs(int airport_id, std::string start_time);
    BFSResult query_bfs(int airport_id, std::string start_time);
    ConnectivityResult query_connectivity(int airport_1, int airport_2);
    ShortestPathResult query_shortest_path(int airport_1, int airport_2, int start_time, int end_time);
    MinimumCostPathResult query_minimum_cost_path(int airport_1, int airport_2, int start_time, int end_time);
    AllPathsResult query_all_paths(int airport_1, int airport_2, int start_time, int end_time);

    struct Flight{
        int id;
        int from_airport;
        int to_airport;
        long long departure_time;
        long long arrival_time;
        int fare;

        long long duration(){
            return arrival_time-departure_time;
        }
    };    
    Vector<Flight> adj_matrix[81][81];
    std::map<int, Flight> flights_by_id;
    std::set<int> airports_present;
    void load_data(const std::string& flight_data_path);
    bool is_valid_airport(int airport_id) const { return airports_present.find(airport_id) != airports_present.end(); }
    long long time_to_int(const std::string& user_time);
    std::string int_to_time(long long internal_time);
};
