#include <bits/stdc++.h>
using namespace std;

inline bool is_int(char const *argv)
{
    istringstream in(argv);
    int i;
    if (in >> i && in.eof())
        return true;
    return false;
}

inline bool is_float(char const *argv)
{
    istringstream in(argv);
    float i;
    if (in >> i && in.eof())
        return true;
    return false;
}

/*
inline float fastPow(float a, float b)
{
    union
    {
        float d;
        int x[2];
    } u = {a};
    u.x[1] = (int)(b * (u.x[1] - 1072632447) + 1072632447);
    u.x[0] = 0;
    return u.d;
}
*/

int pheromone_selection(vector<float> &tau, vector<float> &eta, vector<int> &allowed, int alpha, int beta)
{
    vector<float> P(allowed.size() + 1);
    vector<int> vertex(allowed.size());
    P[0] = 0;
    float den = 0.0f;
    int i = 1;
    for (int x : allowed)
    {
        float sum = pow(tau[x], (float)alpha) * pow(eta[x], (float)beta);
        P[i] = P[i - 1] + sum;
        vertex[i - 1] = x;
        den += sum;
        i++;
    }

    if (den <= 0.0f)
        return allowed[rand() % allowed.size()];

    float r = ((float)rand() / (float)RAND_MAX) * den;
    auto it = upper_bound(P.begin(), P.end(), r);
    int pos = (int)(it - P.begin()) - 1;
    pos = min(max(pos, 0), (int)allowed.size() - 1);
    return vertex[pos];
}

void pheromone_update(float p, vector<float> &tau, vector<vector<int>> &misps, vector<int> &sizes, float Q, int n, int ants)
{
    // const float tau_min = 1e-12;
    // const float tau_max = 1e12;

    for (int i = 0; i < n; i++)
    {
        float sum = 0.0;
        for (int j = 0; j < ants; j++)
        {
            if (misps[j][i] == 1)
            {
                sum += (Q * ((float)sizes[j]));
            }
        }

        tau[i] = (1.0 - p) * tau[i];
        tau[i] += sum;
        // tau[i] = clamp(tau[v], tau_min, tau_max);
    }
}

int main(int argc, char const *argv[])
{
    // cout << argc << endl;
    // for (int i = 0; i < argc; i++)
    //     cout << i << ": " << argv[i] << endl;
    srand(static_cast<unsigned>(time(0)));
    if (argc != 11 || (strcmp(argv[1], "-i") != 0 ||
                       strcmp(argv[3], "-t") != 0 ||
                       strcmp(argv[5], "-a") != 0 ||
                       strcmp(argv[7], "-b") != 0 ||
                       strcmp(argv[9], "-p") != 0 ||
                       !(is_int(argv[4]) && atoi(argv[4]) >= 1) ||
                       !(is_int(argv[6]) && atoi(argv[6]) >= 0) ||
                       !(is_int(argv[8]) && atoi(argv[8]) >= 0) ||
                       !(is_float(argv[10]) && atof(argv[10]) >= 0.0f && atof(argv[10]) <= 1.0f)))
    {
        cerr << "Error, command format must be like this: '" << argv[0] << " -i [file direction] -t [max time (seconds)] -a [relative importance of pheromone trail (non-negative integrer)] -b [relative importance of the local heuristic (non-negative integrer)] -p [coeficient of pheromone evaporation (float, 0.0 <= p <= 1.0)]'." << endl;
        return 0;
    }

    long long time = atoll(argv[4]);
    int beta = atoi(argv[6]);
    int alpha = atoi(argv[8]);
    float rho = atof(argv[10]);

    // float time_float = (float)time;

    ifstream file(argv[2]);
    if (!file)
    {
        cerr << "Error: The direction " << argv[2] << " was not found." << endl;
        return 0;
    }

    string str;
    vector<vector<int>> adj;
    auto addEdge = [&](int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    while (getline(file, str))
    {
        int c1, c2;
        istringstream ss(str);
        ss >> c1;

        if (ss >> c2)
        {
            addEdge(c1, c2);
        }
        else
        {
            adj.resize(c1);
        }
    }

    ////////    Preparation of variables and degrees   ////////
    int n = adj.size();
    int ants = max(1, n / 10);
    float Q = (1.0 / (float)n);

    vector<long long> degree(n);
    for (int i = 0; i < n; i++)
        degree[i] = adj[i].size();

    vector<long long> deg_square(n);
    for (int i = 0; i < n; i++)
        deg_square[i] = degree[i] * degree[i];

    ////////    Obtaining Local Heuristic   ////////
    vector<float> local_heuristic(n);
    for (int i = 0; i < n; i++)
    {
        // cerr << "Actual Local Heuristic: " << i << endl;
        long long num_1 = 1;
        long long num_2 = 1;
        long long den = 0;
        int count = 0;
        vector<bool> inS(n, false);
        vector<bool> inNS(n, false);

        inS[i] = true;
        for (int x : adj[i])
            inS[x] = true;

        for (int x : adj[i])
        {
            for (int y : adj[x])
            {
                if (inS[y] || inNS[y])
                    continue;
                count++;
                inNS[y] = true;
                num_2 += deg_square[y];
                den += degree[y];
            }
        }
        if (count == 0 && num_2 == 1)
        {
            local_heuristic[i] = 0.0;
            continue;
        }
        num_1 += count;

        local_heuristic[i] = (float)(num_1 * num_2) / (float)((float)(1 + den) / 2.0);
    }

    ////////    Creating tao    ////////

    vector<float> tau(n, 1.0f);

    ////////    Preparing for upload data   ////////        COMENTAR EN TUNING - DESCOMENTAR POST_TUNING
    string file_dir = argv[2];
    size_t pos = file_dir.find("erdos_");
    string name;
    if (time == 60)
        name = "./ACO_TimeQuality_Results_60s/Time_Quality_table_";
    else
        name = "./ACO_TimeQuality_Results/Time_Quality_table_";
    name = name + file_dir.substr(pos + 6);
    name = name + ".csv";
    ofstream outputFile(name);
    outputFile << "Time,Quality" << endl;

    ////////    Starting ACO      ////////

    long long duration_time = 0;
    vector<int> better_misp(n, 0);
    int better_misp_size = 0;
    long long last_found = 0.0;

    while (duration_time <= time * 1000)
    {
        vector<vector<int>> all_misps(ants, vector<int>(n, -1));
        vector<int> misp_size(ants, 0);
        for (int i = 0; i < ants; i++)
        {
            vector<int> allowed(n);
            iota(allowed.begin(), allowed.end(), 0);
            auto start_time = chrono::high_resolution_clock::now();
            while (!allowed.empty())
            {
                int v = pheromone_selection(tau, local_heuristic, allowed, alpha, beta);
                all_misps[i][v] = 1;
                misp_size[i]++;
                allowed.erase(remove(allowed.begin(), allowed.end(), v), allowed.end());
                for (int u : adj[v])
                {
                    if (all_misps[i][u] == -1)
                    {
                        allowed.erase(remove(allowed.begin(), allowed.end(), u), allowed.end());
                        all_misps[i][u] = 0;
                    }
                }
            }
            auto end_time = chrono::high_resolution_clock::now();
            duration_time += chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();

            if (duration_time > time * 1000)
                break;

            if (better_misp_size < misp_size[i])
            {
                better_misp = all_misps[i];
                better_misp_size = misp_size[i];
                last_found = duration_time;
                outputFile << duration_time << "," << better_misp_size << endl;
                cerr << duration_time << ", " << better_misp_size << endl;
            }
        }
        if (duration_time > time * 1000)
            break;

        auto start_time = chrono::high_resolution_clock::now();
        pheromone_update(rho, tau, all_misps, misp_size, Q, n, ants);
        auto end_time = chrono::high_resolution_clock::now();
        duration_time += chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();
    }

    cout << better_misp_size << ',' << last_found << endl;
    // cout << (better_misp_size * -1) << endl;
    cerr << "Final Value/Time: " << better_misp_size << ", " << last_found << endl
         << endl;

    return 0;
}