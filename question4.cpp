#include <iostream>
using namespace std;
const int N = 40, INF = 1000000000;
char nm[N][50];
int w[N][N], n;
int shortest(int s, int t, int par[])
{
    int d[N];
    bool used[N] = {};
    for (int i = 0; i < n; i++)
    {
        d[i] = INF;
        par[i] = -1;
    }
    d[s] = 0;
    for (int z = 0; z < n; z++)
    {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!used[i] && (u == -1 || d[i] < d[u]))
                u = i;
        if (u < 0 || d[u] == INF)
            break;
        used[u] = true;
        for (int v = 0; v < n; v++)
            if (w[u][v] > 0 && d[u] + w[u][v] < d[v])
            {
                d[v] = d[u] + w[u][v];
                par[v] = u;
            }
    }
    return d[t];
}
void route(int t, int cost, int par[])
{
    if (cost == INF)
    {
        cout << "Delivery not possible to this area\n";
        return;
    }
    int p[N], k = 0;
    for (int x = t; x != -1; x = par[x])
        p[k++] = x;
    for (int i = k - 1; i >= 0; i--)
        cout << nm[p[i]] << (i ? " -> " : "");
    cout << " (" << cost << " minutes)\n";
}
int main()
{
    cout << "Number of areas (max 40): ";
    cin >> n;
    if (n < 1 || n > N)
        return 0;
    for (int i = 0; i < n; i++)
    {
        cout << "Area " << i << " name: ";
        cin >> nm[i];
    }
    int m;
    cout << "Road count: ";
    cin >> m;
    for (int i = 0; i < m; i++)
    {
        int a, b, t;
        cout << "Area indices and travel minutes: ";
        cin >> a >> b >> t;
        if (a >= 0 && a < n && b >= 0 && b < n && a != b && t > 0)
            w[a][b] = w[b][a] = t;
    }
    int restaurant, customer;
    cout << "Restaurant and customer indices: ";
    cin >> restaurant >> customer;
    if (restaurant < 0 || restaurant >= n || customer < 0 || customer >= n)
        return 0;
    int p[N], base = shortest(restaurant, customer, p);
    cout << "Fastest route: ";
    route(customer, base, p);
    int riders[3];
    cout << "Three rider starting area indices: ";
    for (int i = 0; i < 3; i++)
        cin >> riders[i];
    int best = -1, bt = INF;
    for (int i = 0; i < 3; i++)
    {
        int pp[N], d = shortest(riders[i], restaurant, pp);
        if (d < bt)
        {
            bt = d;
            best = riders[i];
        }
    }
    if (best < 0 || bt == INF || base == INF)
        cout << "No rider can complete the delivery.\n";
    else
    {
        int pp[N], a = shortest(best, restaurant, pp), q[N], d = shortest(restaurant, customer, q);
        cout << "First rider trip: ";
        int path[N], len = 0;
        for (int x = restaurant; x != -1; x = pp[x])
            path[len++] = x;
        for (int i = len - 1; i >= 0; i--)
            cout << nm[path[i]] << " -> ";
        len = 0;
        for (int x = customer; x != -1; x = q[x])
            path[len++] = x;
        for (int i = len - 1; i >= 0; i--)
            cout << nm[path[i]] << (i ? " -> " : "");
        cout << " (total " << a + d << " minutes)\n";
    }
    int a, b;
    cout << "Rush-hour road endpoint indices (0 0 to skip): ";
    cin >> a >> b;
    if (a > 0 || b > 0)
    {
        if (a >= 0 && a < n && b >= 0 && b < n && w[a][b] > 0)
        {
            int old = w[a][b];
            cout << "Enter 1 to double time or 2 to block: ";
            int action;
            cin >> action;
            if (action == 1)
                w[a][b] = w[b][a] = old * 2;
            else if (action == 2)
                w[a][b] = w[b][a] = 0;
            int newer = shortest(restaurant, customer, p);
            cout << "Rush-hour fastest route: ";
            route(customer, newer, p);
            if (base == INF || newer == INF)
                cout << "Additional minutes: not reachable\n";
            else
                cout << "Additional minutes: " << newer - base << "\n";
        }
        else
            cout << "Road not found.\n";
    }
    return 0;
}
