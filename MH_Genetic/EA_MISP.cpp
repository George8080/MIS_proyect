#include <bits/stdc++.h>
using namespace std;

vector<int> greedyRandomMISP_noDeterminist(vector<vector<int>> &adj, int alpha, int n, vector<int> &degree)
{
    vector<int> independentSet;

    int remaining = n;
    vector<bool> removed(n, false);

    for (remaining; remaining > 0;)
    {
        int v = -1, bestDeg = INT_MAX;
        priority_queue<pair<int, int>> bestDegs;
        for (int i = 0; i < n; i++)
        {
            if (!removed[i])
            {
                if (degree[i] < bestDeg)
                {
                    bestDeg = degree[i];
                    v = i;
                }
                bestDegs.push({degree[i], i});
                if (bestDegs.size() > alpha)
                {
                    bestDegs.pop();
                }
            }
        }

        if (v == -1)
            break;

        int del = rand() % bestDegs.size();
        for (int i = 0; i < del; i++)
        {
            bestDegs.pop();
        }
        v = bestDegs.top().second;

        independentSet.push_back(v);

        removed[v] = true;
        remaining--;
        for (int u : adj[v])
        {
            if (!removed[u])
            {
                removed[u] = true;
                remaining--;
            }
        }
    }

    return independentSet;
}

bool is_int(char const *argv)
{
    istringstream in(argv);
    int i;
    if (in >> i && in.eof())
        return true;
    return false;
}

//// New in MetaHeuristic ////

void destroyMISP(vector<vector<int>> &adj, vector<int> &independentSet, vector<bool> &removed, int *count)
{
    int n = rand() % (independentSet.size() - independentSet.size() / 2) + independentSet.size() / 2 + 1;
    for (int i = 0; i < n; i++)
    {
        int del = rand() % independentSet.size();
        removed[independentSet[del]] = false;
        (*count)++;
        for (int u : adj[independentSet[del]])
        {
            removed[u] = false;
            (*count)++;
            for (int j : adj[u])
            {
                if (j == independentSet[del])
                    continue;
                if (find(independentSet.begin(), independentSet.end(), j) != independentSet.end())
                {
                    removed[u] = true;
                    (*count)--;
                    break;
                }
            }
        }
        independentSet.erase(independentSet.begin() + del);
    }
}

void recreateMISP(vector<vector<int>> &adj, vector<int> &degree, vector<int> &independentSet, vector<bool> &removed, int n, int d_level, int alpha)
{
    int remaining = n;

    for (remaining; remaining > 0;)
    {
        int v = -1, bestDeg = INT_MAX;
        priority_queue<pair<int, int>> bestDegs;
        for (int i = 0; i < adj.size(); i++)
        {
            if (!removed[i])
            {
                if (degree[i] < bestDeg)
                {
                    bestDeg = degree[i];
                    v = i;
                }
                bestDegs.push({degree[i], i});
                if (bestDegs.size() > alpha)
                {
                    bestDegs.pop();
                }
            }
        }

        if (v == -1)
            break;

        int r = rand() % 100 + 1;

        if (r > d_level)
        {
            int del = rand() % bestDegs.size();
            for (int i = 0; i < del; i++)
            {
                bestDegs.pop();
            }
            v = bestDegs.top().second;
        }

        independentSet.push_back(v);

        removed[v] = true;
        remaining--;
        for (int u : adj[v])
        {
            if (!removed[u])
            {
                removed[u] = true;
                remaining--;
            }
        }
    }
    sort(independentSet.begin(), independentSet.end());
}

bool compareMISP(vector<int> &new_misp, vector<int> &misp, vector<bool> &new_removed, vector<bool> &removed)
{
    // cerr << "Comparing " << new_misp.size() << " with " << misp.size() << endl;
    if (new_misp.size() > misp.size())
    {
        removed = new_removed;
        misp = new_misp;
        return true;
    }
    return false;
}

//////  New in Genetic Algorithm    //////
struct CompareVectorSize
{
    bool operator()(const std::vector<int> &a, const std::vector<int> &b) const
    {
        if (a.size() != b.size())
        {
            return a.size() > b.size();
        }
        return a > b;
    }
};

vector<int> HIX(vector<int> &p1, vector<int> &p2, vector<int> &degree, vector<vector<int>> &adj, vector<bool> &removed, int *count)
{
    vector<int> new_v;
    vector<pair<int, int>> s1, s2;

    vector<int> freq(adj.size(), 0);
    for (int v : p1)
        ++freq[v];
    for (int v : p2)
        ++freq[v];

    vector<int> pool = p1;
    pool.insert(pool.end(), p2.begin(), p2.end());
    sort(pool.begin(), pool.end());
    pool.erase(unique(pool.begin(), pool.end()), pool.end());

    vector<uint32_t> rkey(adj.size());
    for (int i = 0; i < adj.size(); ++i)
        rkey[i] = (uint32_t)rand();
    sort(pool.begin(), pool.end(), [&](int a, int b)
         {
        if (degree[a] != degree[b]) return degree[a] < degree[b];
        if (freq[a]   != freq[b])   return freq[a]   > freq[b]; // 2 > 1 > 0
        return rkey[a] < rkey[b]; });

    vector<int> child;
    child.reserve(pool.size());
    for (int v : pool)
    {
        if (removed[v])
            continue;
        child.push_back(v);
        removed[v] = true;
        (*count)--;
        for (int u : adj[v])
            if (!removed[u])
            {
                removed[u] = true;
                (*count)--;
            }
    }

    sort(child.begin(), child.end());
    return child;
}

int main(int argc, char const *argv[])
{
    // cout << argc << endl;
    // for (int i = 0; i < argc; i++)
    //     cout << i << ": " << argv[i] << endl;
    srand(time(0));
    if (argc != 11 || (strcmp(argv[1], "-i") != 0 ||
                       strcmp(argv[3], "-t") != 0 ||
                       strcmp(argv[5], "-s") != 0 ||
                       strcmp(argv[7], "-d") != 0 ||
                       strcmp(argv[9], "-a") != 0 ||
                       !(is_int(argv[4]) && atoi(argv[4]) >= 1) ||
                       !(is_int(argv[6]) && atoll(argv[6]) >= 1) ||
                       !(is_int(argv[8]) && atoi(argv[8]) >= 0 && atoi(argv[8]) <= 100) ||
                       !(is_int(argv[10]) && atoi(argv[10]) >= 1)))
    {
        cerr << "Error, command format must be like this: '" << argv[0] << " -i [file direction] -t [max time (seconds)] -s [first poblational size (positive integrer excluding 0)] -d [determinism level (between 0 and 100)] -a [alpha value (positive integrer excluding 0)]'." << endl;
        return 0;
    }

    long long time = atoll(argv[4]);
    int initial_size = atoi(argv[6]);
    int d_level = atoi(argv[8]);
    int alpha = atoi(argv[10]);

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

    ////////    Preparation of variables    ////////
    int n = adj.size();
    vector<int> degree(n);

    ////////    Preparing for upload data   ////////        DESCOMENTAR POST_TUNING
    string file_dir = argv[2];
    size_t pos = file_dir.find("erdos_");
    string name;
    if (time == 60)
        name = "./EA_TimeQuality_Results_60s/Time_Quality_table_";
    else
        name = "./EA_TimeQuality_Results/Time_Quality_table_";
    name = name + file_dir.substr(pos + 6);
    name = name + ".csv";
    ofstream outputFile(name);
    outputFile << "Time,Quality" << endl;

    ////////    First misp      ////////
    cerr << "Creating initial poblation: \n";
    set<vector<int>, CompareVectorSize> all_misps;
    auto start_time = chrono::high_resolution_clock::now();

    for (int i = 0; i < n; i++)
        degree[i] = adj[i].size();
    vector<int> better_misp = greedyRandomMISP_noDeterminist(adj, alpha, n, degree);
    sort(better_misp.begin(), better_misp.end());
    all_misps.insert(better_misp);

    auto end_time = chrono::high_resolution_clock::now();
    auto duration_time = chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();
    auto last_time_update = duration_time;

    outputFile << duration_time << "," << better_misp.size() << endl;
    cerr << duration_time << ", " << better_misp.size() << endl;

    ////////    Generating initial poblation    ////////
    for (int i = 1; i < initial_size; i++)
    {
        start_time = chrono::high_resolution_clock::now();
        vector<int> misp = greedyRandomMISP_noDeterminist(adj, alpha, n, degree);
        end_time = chrono::high_resolution_clock::now();

        duration_time += chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();

        if (duration_time > time * 1000)
            break;

        sort(misp.begin(), misp.end());
        all_misps.insert(misp);

        if (misp.size() > better_misp.size())
        {
            better_misp = misp;
            last_time_update = duration_time;
            outputFile << duration_time << "," << better_misp.size() << endl;
            cerr << duration_time << ", " << better_misp.size() << endl;
        }
    }

    cerr << "Starting with Evolutive Algorithm: \n";
    while (duration_time <= time * 1000)
    {
        ////////    Getting the cumulative probability  ////////
        vector<int> q_p(all_misps.size() + 1, 0);
        int auxiliar_i = 1;
        start_time = chrono::high_resolution_clock::now();
        for (vector<int> v : all_misps)
        {
            q_p[auxiliar_i] = q_p[auxiliar_i - 1] + v.size();
            auxiliar_i++;
        }
        end_time = chrono::high_resolution_clock::now();
        duration_time += chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();
        int q_limit = q_p[auxiliar_i - 1];

        set<vector<int>, CompareVectorSize> new_misps;
        while (new_misps.size() < (initial_size / 2 + initial_size % 2))
        {
            ////////    Selection using Rhoulette-wheel-selection   ////////
            start_time = chrono::high_resolution_clock::now();
            int r1 = (rand() % q_limit) + 1;
            int pos1 = (lower_bound(q_p.begin(), q_p.end(), r1) - q_p.begin()) - 1;
            int r2, pos2;
            do
            {
                r2 = (rand() % q_limit) + 1;
                pos2 = (lower_bound(q_p.begin(), q_p.end(), r2) - q_p.begin()) - 1;
            } while (pos2 == pos1);
            vector<int> p1, p2;

            auto it1 = all_misps.begin();
            auto it2 = all_misps.begin();
            advance(it1, pos1);
            advance(it2, pos2);
            p1 = *it1;
            p2 = *it2;
            end_time = chrono::high_resolution_clock::now();
            duration_time += chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();

            ////////    Recombine using HIX     ////////
            int count = n;
            vector<bool> visited(n, false);
            start_time = chrono::high_resolution_clock::now();
            vector<int> aux_vec = HIX(p1, p2, degree, adj, visited, &count);
            end_time = chrono::high_resolution_clock::now();
            duration_time += chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();

            if (duration_time > time * 1000)
                break;
            ////////    Mutate the offspring    ////////
            start_time = chrono::high_resolution_clock::now();
            destroyMISP(adj, aux_vec, visited, &count);
            recreateMISP(adj, degree, aux_vec, visited, count, d_level, alpha);
            new_misps.insert(aux_vec);
            end_time = chrono::high_resolution_clock::now();
            duration_time += chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();

            if (aux_vec.size() > better_misp.size())
            {
                better_misp = aux_vec;
                last_time_update = duration_time;
                outputFile << duration_time << "," << better_misp.size() << endl;
                cerr << duration_time << ", " << better_misp.size() << endl;
            }
        }

        if (duration_time > time * 1000)
        {
            cout << better_misp.size() << ',' << last_time_update << endl;
            // cout << (better_misp.size() * -1) << endl;
            cerr << better_misp.size() << ',' << last_time_update << endl
                 << endl;
            break;
        }
        else
        {
            ////////    Insert bests MISP from the old generation   ////////
            start_time = chrono::high_resolution_clock::now();
            for (vector<int> v : all_misps)
            {
                new_misps.insert(v);
                if (new_misps.size() == initial_size)
                    break;
            }
            end_time = chrono::high_resolution_clock::now();
            duration_time += chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();

            all_misps = new_misps;
        }
    }

    return 0;
}