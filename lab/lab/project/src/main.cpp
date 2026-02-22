#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <planner.hpp>

static bool parse_and_check_airport_token(const std::string &token, int &airport, const Planner &planner, std::string &err) {
    if (token.empty()) {
        err = "Empty airport id";
        return false;
    }

    if (token.find('.') != std::string::npos) {
        err = "Invalid airport id: decimals are not allowed";
        return false;
    }

    if (token[0] == '-') {
        err = "Invalid airport id: negative values are not allowed";
        return false;
    }

    size_t i = 0;
    if (token[0] == '+') i = 1;
    for (; i < token.size(); ++i) {
        if (!std::isdigit((unsigned char)token[i])) {
            err = "Invalid airport id: must be an integer without fractional part";
            return false;
        }
    }
    try {
        long long v = std::stoll(token);
        if (v < 0 || v > INT_MAX) {
            err = "Invalid airport id: out of range";
            return false;
        }
        airport = (int)v;
    } catch (...) {
        err = "Invalid airport id: cannot parse integer";
        return false;
    }
    if (!planner.is_valid_airport(airport)) {
        err = "Invalid airport id: not present in flight data";
        return false;
    }
    return true;
}

int main() {
    Planner planner("./project/data/flight-data.csv");

    while (true) {
        std::string line;
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        for (auto &c : cmd) c = toupper(c);

        if (cmd == "EXIT") break;

        if (cmd == "DFS") {
            std::string airport_token, date, time;
            if (!(iss >> airport_token >> date >> time)) {
                std::cout << "Invalid DFS args\n";
                continue;
            }
            int airport;
            std::string err;
            if (!parse_and_check_airport_token(airport_token, airport, planner, err)) {
                std::cout << "Invalid DFS airport: " << err << "\n";
                continue;
            }
            std::string timestr = date + " " + time;
            DFSResult r = planner.query_dfs(airport, timestr);
            std::cout << "DFS airports path:";
            for (auto it = r.airports_path.begin(); it != r.airports_path.end(); ++it) {
                std::cout << " " << *it;
            }
            std::cout << "\n";
        } else if (cmd == "BFS") {
            std::string airport_token, date, time;
            if (!(iss >> airport_token >> date >> time)) {
                std::cout << "Invalid BFS args\n";
                continue;
            }
            int airport;
            std::string err;
            if (!parse_and_check_airport_token(airport_token, airport, planner, err)) {
                std::cout << "Invalid BFS airport: " << err << "\n";
                continue;
            }
            std::string timestr = date + " " + time;
            BFSResult r = planner.query_bfs(airport, timestr);
            std::cout << "BFS airports path:";
            for (auto it = r.airports_path.begin(); it != r.airports_path.end(); ++it) {
                std::cout << " " << *it;
            }
            std::cout << "\n";
        } else if (cmd == "CONNECT") {
            std::string a_token, b_token;
            if (!(iss >> a_token >> b_token)) {
                std::cout << "Invalid CONNECT args\n";
                continue;
            }
            int a, b;
            std::string err;
            if (!parse_and_check_airport_token(a_token, a, planner, err)) {
                std::cout << "Invalid CONNECT airport A: " << err << "\n";
                continue;
            }
            if (!parse_and_check_airport_token(b_token, b, planner, err)) {
                std::cout << "Invalid CONNECT airport B: " << err << "\n";
                continue;
            }
            ConnectivityResult r = planner.query_connectivity(a, b);
            if (r.flight_path.size() == 0) {
                std::cout << "No connection found\n";
            } else {
                std::cout << "Connections (each line is a flight-id sequence):\n";
                for (auto &vec : r.flight_path) {
                    for (size_t i = 0; i < vec.size(); ++i) {
                        if (i) std::cout << " ";
                        std::cout << vec[i];
                    }
                    std::cout << "\n";
                }
            }
        } else if (cmd == "SHORTEST") {
            std::string a_token, b_token, sd, st, ed, et;
            if (!(iss >> a_token >> b_token >> sd >> st >> ed >> et)) {
                std::cout << "Invalid SHORTEST args\n";
                continue;
            }
            int a, b;
            std::string err;
            if (!parse_and_check_airport_token(a_token, a, planner, err)) {
                std::cout << "Invalid SHORTEST airport A: " << err << "\n";
                continue;
            }
            if (!parse_and_check_airport_token(b_token, b, planner, err)) {
                std::cout << "Invalid SHORTEST airport B: " << err << "\n";
                continue;
            }
            int start_time = (int)planner.time_to_int(sd + " " + st);
            int end_time = (int)planner.time_to_int(ed + " " + et);
            ShortestPathResult r = planner.query_shortest_path(a,b,start_time,end_time);
            if (r.flight_path.size() == 0) {
                std::cout << "No feasible path found\n";
            } else {
                std::cout << "Shortest-time flight ID sequence:";
                for (auto &id : r.flight_path) std::cout << " " << id;
                std::cout << "\n";
            }
        } else if (cmd == "COST") {
            std::string a_token, b_token, sd, st, ed, et;
            if (!(iss >> a_token >> b_token >> sd >> st >> ed >> et)) {
                std::cout << "Invalid COST args\n";
                continue;
            }
            int a, b;
            std::string err;
            if (!parse_and_check_airport_token(a_token, a, planner, err)) {
                std::cout << "Invalid COST airport A: " << err << "\n";
                continue;
            }
            if (!parse_and_check_airport_token(b_token, b, planner, err)) {
                std::cout << "Invalid COST airport B: " << err << "\n";
                continue;
            }
            int start_time = (int)planner.time_to_int(sd + " " + st);
            int end_time = (int)planner.time_to_int(ed + " " + et);
            MinimumCostPathResult r = planner.query_minimum_cost_path(a,b,start_time,end_time);
            if (r.flight_path.size() == 0) {
                std::cout << "No feasible path found\n";
            } else {
                std::cout << "Minimum-cost flight ID sequence:";
                for (auto &id : r.flight_path) std::cout << " " << id;
                std::cout << "\n";
            }
        } else if (cmd == "ALLPATHS") {
            std::string a_token, b_token, sd, st, ed, et;
            if (!(iss >> a_token >> b_token >> sd >> st >> ed >> et)) {
                std::cout << "Invalid ALLPATHS args\n";
                continue;
            }
            int a, b;
            std::string err;
            if (!parse_and_check_airport_token(a_token, a, planner, err)) {
                std::cout << "Invalid ALLPATHS airport A: " << err << "\n";
                continue;
            }
            if (!parse_and_check_airport_token(b_token, b, planner, err)) {
                std::cout << "Invalid ALLPATHS airport B: " << err << "\n";
                continue;
            }
            int start_time = (int)planner.time_to_int(sd + " " + st);
            int end_time = (int)planner.time_to_int(ed + " " + et);
            AllPathsResult r = planner.query_all_paths(a,b,start_time,end_time);
            if (r.flight_paths.size() == 0) {
                std::cout << "No paths found\n";
            } else {
                std::cout << "All paths (each line is flight-id sequence):\n";
                for (auto &path : r.flight_paths) {
                    for (size_t i = 0; i < path.size(); ++i) {
                        if (i) std::cout << " ";
                        std::cout << path[i];
                    }
                    std::cout << "\n";
                }
            }
        } else {
            std::cout << "Unknown command\n";
        }
    }
    return 0;
}
