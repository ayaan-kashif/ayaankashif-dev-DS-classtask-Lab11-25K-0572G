#include <iostream>
using namespace std;

const int MAXN = 30;
struct Edge
{
    int to;
    Edge *next;
};
char name[MAXN][50];
int adj[MAXN][MAXN], n;
Edge *head[MAXN];

int findBuilding(char s[])
{
    for (int i = 0; i < n; i++)
    {
        int j = 0;
        while (name[i][j] && s[j] && name[i][j] == s[j])
            j++;
        if (!name[i][j] && !s[j])
            return i;
    }
    return -1;
}
void rebuild()
{
    for (int i = 0; i < n; i++)
    {
        Edge *p = head[i];
        while (p)
        {
            Edge *q = p->next;
            delete p;
            p = q;
        }
        head[i] = 0;
        for (int j = n - 1; j >= 0; j--)
            if (adj[i][j])
            {
                Edge *e = new Edge;
                e->to = j;
                e->next = head[i];
                head[i] = e;
            }
    }
}
void bfs(int s, int dist[], int par[])
{
    bool seen[MAXN] = {};
    int q[MAXN], f = 0, r = 0;
    for (int i = 0; i < n; i++)
    {
        dist[i] = -1;
        par[i] = -1;
    }
    seen[s] = true;
    dist[s] = 0;
    q[r++] = s;
    while (f < r)
    {
        int u = q[f++];
        for (Edge *e = head[u]; e; e = e->next)
            if (!seen[e->to])
            {
                seen[e->to] = true;
                dist[e->to] = dist[u] + 1;
                par[e->to] = u;
                q[r++] = e->to;
            }
    }
}
void dfs(int u, bool seen[])
{
    seen[u] = true;
    for (Edge *e = head[u]; e; e = e->next)
        if (!seen[e->to])
            dfs(e->to, seen);
}
int main()
{
    cout << "Number of buildings (max 30): ";
    cin >> n;
    if (n < 1 || n > MAXN)
        return 0;
    for (int i = 0; i < n; i++)
    {
        cout << "Building " << i << " name (one word): ";
        cin >> name[i];
    }
    int gate;
    cout << "Main gate building index: ";
    cin >> gate;
    if (gate < 0 || gate >= n)
        return 0;
    int m;
    cout << "Number of walkways: ";
    cin >> m;
    for (int k = 0; k < m; k++)
    {
        int a, b;
        cout << "Walkway endpoint indices: ";
        cin >> a >> b;
        if (a >= 0 && a < n && b >= 0 && b < n && a != b)
            adj[a][b] = adj[b][a] = 1;
    }
    rebuild();
    int choice;
    do
    {
        cout << "\n1 Add walkway  2 Close walkway  3 Show map  4 Find route  5 Distances from gate  6 Exit\nChoice: ";
        cin >> choice;
        if (choice == 1 || choice == 2)
        {
            int a, b;
            cout << "Endpoint indices: ";
            cin >> a >> b;
            if (a >= 0 && a < n && b >= 0 && b < n && a != b)
            {
                adj[a][b] = adj[b][a] = (choice == 1);
                rebuild();
                if (choice == 2)
                {
                    bool seen[MAXN] = {};
                    dfs(gate, seen);
                    for (int i = 0; i < n; i++)
                        if (!seen[i])
                            cout << "Warning: " << name[i] << " is unreachable from the main gate.\n";
                }
            }
        }
        else if (choice == 3)
        {
            for (int i = 0; i < n; i++)
            {
                cout << name[i] << ":";
                for (Edge *e = head[i]; e; e = e->next)
                    cout << " " << name[e->to];
                cout << "\n";
            }
        }
        else if (choice == 4)
        {
            int a, b;
            cout << "Start and destination indices: ";
            cin >> a >> b;
            if (a < 0 || a >= n || b < 0 || b >= n)
                continue;
            int d[MAXN], p[MAXN];
            bfs(a, d, p);
            if (d[b] < 0)
                cout << "No route exists.\n";
            else
            {
                int path[MAXN], len = 0;
                for (int x = b; x != -1; x = p[x])
                    path[len++] = x;
                cout << "Fewest-walkway route: ";
                for (int i = len - 1; i >= 0; i--)
                    cout << name[path[i]] << (i ? " -> " : "\n");
            }
        }
        else if (choice == 5)
        {
            int d[MAXN], p[MAXN];
            bfs(gate, d, p);
            for (int level = 1; level <= 3; level++)
            {
                cout << level << " walkway(s) away: ";
                bool any = false;
                for (int i = 0; i < n; i++)
                    if (d[i] == level)
                    {
                        cout << name[i] << " ";
                        any = true;
                    }
                if (!any)
                    cout << "none";
                cout << "\n";
            }
        }
    } while (choice != 6);
    rebuild();
    for (int i = 0; i < n; i++)
    {
        while (head[i])
        {
            Edge *e = head[i];
            head[i] = e->next;
            delete e;
        }
    }
    return 0;
}
