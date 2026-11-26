#include <iostream>
using namespace std;

const int MAX_STEPS = 50;

int main()
{
    int n, m;
    char name[MAX_STEPS][50];
    int duration[MAX_STEPS] = {};
    int dependsOn[MAX_STEPS][MAX_STEPS] = {};
    int inDegree[MAX_STEPS] = {};
    int start[MAX_STEPS] = {};
    int finish[MAX_STEPS] = {};
    int predecessor[MAX_STEPS];

    cout << "Number of production steps (max 50): ";
    cin >> n;
    if (n < 1 || n > MAX_STEPS)
    {
        cout << "Invalid number of steps.\n";
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "Step name and duration in hours: ";
        cin >> name[i] >> duration[i];
        if (duration[i] < 0)
        {
            cout << "Duration cannot be negative.\n";
            return 0;
        }
        predecessor[i] = -1;
    }

    cout << "Dependency count: ";
    cin >> m;
    if (m < 0 || m > n * n)
    {
        cout << "Invalid dependency count.\n";
        return 0;
    }

    for (int i = 0; i < m; i++)
    {
        int before, after;
        cout << "Enter prerequisite index and dependent index: ";
        cin >> before >> after;
        if (before < 0 || before >= n || after < 0 || after >= n || before == after)
        {
            cout << "Invalid dependency. Use different valid step indices.\n";
            return 0;
        }
        if (!dependsOn[before][after])
        {
            dependsOn[before][after] = 1;
            inDegree[after]++;
        }
    }

    int queue[MAX_STEPS];
    int front = 0, back = 0;
    for (int i = 0; i < n; i++)
        if (inDegree[i] == 0)
            queue[back++] = i;

    int order[MAX_STEPS];
    int count = 0;
    while (front < back)
    {
        int current = queue[front++];
        order[count++] = current;
        finish[current] = start[current] + duration[current];

        for (int next = 0; next < n; next++)
        {
            if (dependsOn[current][next])
            {
                if (finish[current] > start[next])
                {
                    start[next] = finish[current];
                    predecessor[next] = current;
                }
                inDegree[next]--;
                if (inDegree[next] == 0)
                    queue[back++] = next;
            }
        }
    }

    if (count != n)
    {
        cout << "Invalid production plan\n";
        return 0;
    }

    cout << "Valid step order: ";
    for (int i = 0; i < count; i++)
        cout << name[order[i]] << (i + 1 < count ? " -> " : "\n");

    int last = 0;
    for (int i = 1; i < n; i++)
        if (finish[i] > finish[last])
            last = i;

    cout << "\nStep\tStart\tFinish\n";
    for (int i = 0; i < n; i++)
        cout << name[i] << "\t" << start[i] << "\t" << finish[i] << "\n";

    cout << "Minimum hours: " << finish[last] << "\n";
    cout << "Critical path: ";
    int path[MAX_STEPS], length = 0;
    for (int step = last; step != -1; step = predecessor[step])
        path[length++] = step;
    for (int i = length - 1; i >= 0; i--)
        cout << name[path[i]] << (i ? " -> " : "\n");

    return 0;
}
