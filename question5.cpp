#include <iostream>
using namespace std;
const int V = 50, INF = 1000000000;
char name[V][40];
int cost[V][V], par[V];
int root(int x)
{
    while (par[x] != x)
    {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}
int main()
{
    int n;
    cout << "Village count (max 50): ";
    cin >> n;
    if (n < 1 || n > V)
        return 0;
    for (int i = 0; i < n; i++)
    {
        cout << "Village " << i << " name: ";
        cin >> name[i];
        for (int j = 0; j < n; j++)
            cost[i][j] = INF;
        cost[i][i] = 0;
    }
    int m;
    cout << "Possible cable link count: ";
    cin >> m;
    for (int i = 0; i < m; i++)
    {
        int a, b, c;
        cout << "Village indices and cost (lakh): ";
        cin >> a >> b >> c;
        if (a >= 0 && a < n && b >= 0 && b < n && a != b && c >= 0)
            cost[a][b] = cost[b][a] = c;
    }
    int old;
    cout << "Old cable link count: ";
    cin >> old;
    for (int i = 0; i < old; i++)
    {
        int a, b;
        cout << "Old link endpoint indices: ";
        cin >> a >> b;
        if (a >= 0 && a < n && b >= 0 && b < n && a != b)
            cost[a][b] = cost[b][a] = 0;
    }
    int budget;
    cout << "Budget (lakh): ";
    cin >> budget;
    int edgesA[V * V], edgesB[V * V], edgesC[V * V], e = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (cost[i][j] < INF)
            {
                edgesA[e] = i;
                edgesB[e] = j;
                edgesC[e++] = cost[i][j];
            }
    for (int i = 0; i < e; i++)
        for (int j = i + 1; j < e; j++)
            if (edgesC[j] < edgesC[i])
            {
                int t = edgesC[i];
                edgesC[i] = edgesC[j];
                edgesC[j] = t;
                t = edgesA[i];
                edgesA[i] = edgesA[j];
                edgesA[j] = t;
                t = edgesB[i];
                edgesB[i] = edgesB[j];
                edgesB[j] = t;
            }
    for (int i = 0; i < n; i++)
        par[i] = i;
    int kr = 0, used = 0;
    cout << "Kruskal selected new links:\n";
    for (int i = 0; i < e && used < n - 1; i++)
    {
        int a = edgesA[i], b = edgesB[i], ra = root(a), rb = root(b);
        if (ra != rb)
        {
            par[ra] = rb;
            used++;
            if (edgesC[i] > 0)
            {
                cout << name[a] << " - " << name[b] << ": " << edgesC[i] << " lakh\n";
                kr += edgesC[i];
            }
        }
    }
    if (used < n - 1)
        cout << "Some villages are disconnected; a full network is impossible.\n";
    cout << "Kruskal extra cost: " << kr << " lakh\n";
    bool seen[V] = {}, included[V] = {};
    int prim = 0, pc = 0;
    included[0] = true;
    pc = 1;
    while (pc < n)
    {
        int best = INF, a = -1, b = -1;
        for (int i = 0; i < n; i++)
            if (included[i])
                for (int j = 0; j < n; j++)
                    if (!included[j] && cost[i][j] < best)
                    {
                        best = cost[i][j];
                        a = i;
                        b = j;
                    }
        if (a < 0)
            break;
        included[b] = true;
        pc++;
        prim += best;
        if (best > 0)
            cout << "Prim selected new link: " << name[a] << " - " << name[b] << " (" << best << " lakh)\n";
    }
    cout << "Prim extra cost: " << prim << " lakh\n";
    if (used == n - 1 && kr == prim)
        cout << "Prim and Kruskal totals match.\n";
    if (kr > budget)
    {
        bool reached[V] = {};
        int count = 1, total = 0;
        reached[0] = true;
        while (true)
        {
            int best = INF, a = -1, b = -1;
            for (int i = 0; i < n; i++)
                if (reached[i])
                    for (int j = 0; j < n; j++)
                        if (!reached[j] && cost[i][j] < best)
                        {
                            best = cost[i][j];
                            a = i;
                            b = j;
                        }
            if (a < 0 || total + best > budget)
                break;
            reached[b] = true;
            count++;
            total += best;
        }
        cout << "Within budget from village 0: " << count << " villages, cost " << total << " lakh\n";
        for (int i = 0; i < n; i++)
            if (!reached[i])
                cout << "Not reached within budget: " << name[i] << "\n";
    }
    for (int i = 0; i < n; i++)
        seen[i] = false;
    for (int s = 0; s < n; s++)
        if (!seen[s])
        {
            int stack[V], top = 0;
            stack[top++] = s;
            seen[s] = true;
            while (top)
            {
                int u = stack[--top];
                for (int v = 0; v < n; v++)
                    if (cost[u][v] < INF && !seen[v])
                    {
                        seen[v] = true;
                        stack[top++] = v;
                    }
            }
            bool comp = false;
            for (int v = 0; v < n; v++)
                if (seen[v] && v == s)
                    comp = true;
            if (!comp)
                cout << "Village cannot be connected: " << name[s] << "\n";
        }
    bool conn[V] = {};
    int q[V], f = 0, r = 0;
    q[r++] = 0;
    conn[0] = true;
    while (f < r)
    {
        int u = q[f++];
        for (int v = 0; v < n; v++)
            if (cost[u][v] < INF && !conn[v])
            {
                conn[v] = true;
                q[r++] = v;
            }
    }
    for (int i = 0; i < n; i++)
        if (!conn[i])
            cout << "Village cannot be connected to village 0: " << name[i] << "\n";
    return 0;
}
