#include <iostream>
using namespace std;
const int M = 50;
int n, oldG[M][M], newG[M][M], par[M], state[M], cyc[M], clen, fromV, toV;
bool oldD(int u, int p)
{
    par[u] = p;
    for (int v = 0; v < n; v++)
        if (oldG[u][v])
        {
            if (v == p)
                continue;
            if (par[v] != -2)
            {
                int t = u;
                clen = 0;
                cyc[clen++] = v;
                while (t != v && t >= 0 && clen < M)
                {
                    cyc[clen++] = t;
                    t = par[t];
                }
                cyc[clen++] = v;
                fromV = u;
                toV = v;
                return true;
            }
            if (par[v] == -2 && oldD(v, u))
                return true;
        }
    return false;
}
bool dirD(int u)
{
    state[u] = 1;
    for (int v = 0; v < n; v++)
        if (newG[u][v])
        {
            if (state[v] == 1)
            {
                int tmp[M], k = 0;
                tmp[k++] = v;
                int x = u;
                while (x != v && x >= 0 && k < M)
                {
                    tmp[k++] = x;
                    x = par[x];
                }
                cyc[0] = v;
                clen = 1;
                for (int i = k - 1; i >= 1; i--)
                    cyc[clen++] = tmp[i];
                cyc[clen++] = v;
                fromV = u;
                toV = v;
                return true;
            }
            if (state[v] == 0)
            {
                par[v] = u;
                if (dirD(v))
                    return true;
            }
        }
    state[u] = 2;
    return false;
}
void printCycle()
{
    cout << "Loop: ";
    for (int i = 0; i < clen; i++)
        cout << cyc[i] << (i + 1 < clen ? " -> " : "\n");
}
bool findOld()
{
    for (int i = 0; i < n; i++)
        par[i] = -2;
    clen = 0;
    for (int i = 0; i < n; i++)
        if (par[i] == -2 && oldD(i, -1))
            return true;
    return false;
}
bool findNew()
{
    for (int i = 0; i < n; i++)
    {
        state[i] = 0;
        par[i] = -1;
    }
    clen = 0;
    for (int i = 0; i < n; i++)
        if (!state[i] && dirD(i))
            return true;
    return false;
}
int main()
{
    cout << "Junction count (max 50): ";
    cin >> n;
    if (n < 1 || n > M)
        return 0;
    int e, a, b;
    cout << "Old two-way pipe count: ";
    cin >> e;
    for (int i = 0; i < e; i++)
    {
        cin >> a >> b;
        if (a >= 0 && a < n && b >= 0 && b < n && a != b)
            oldG[a][b] = oldG[b][a] = 1;
    }
    cout << "New one-way pipe count: ";
    cin >> e;
    for (int i = 0; i < e; i++)
    {
        cin >> a >> b;
        if (a >= 0 && a < n && b >= 0 && b < n && a != b)
            newG[a][b] = 1;
    }
    int removed = 0;
    cout << "Old network repair:\n";
    while (findOld())
    {
        printCycle();
        cout << "Removing pipe " << fromV << " - " << toV << "\n";
        oldG[fromV][toV] = oldG[toV][fromV] = 0;
        removed++;
    }
    cout << "New network repair:\n";
    while (findNew())
    {
        printCycle();
        cout << "Removing pipe " << fromV << " -> " << toV << "\n";
        newG[fromV][toV] = 0;
        removed++;
    }
    cout << "Network is safe\nTotal pipes removed: " << removed << "\n";
    return 0;
}
