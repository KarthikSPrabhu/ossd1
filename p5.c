
#include <stdio.h>

int main()
{
    int n, i, time = 0, tq, count = 0;
    int at[20], bt[20], rt[20], ct[20], wt[20], tat[20];
    int done[20] = {0};
    int q[10000], front = 0, rear = 0;
    int total_wt = 0, total_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter arrival and burst time of P%d: ", i + 1);
        scanf("%d%d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    printf("Enter time quantum: ");
    scanf("%d", &tq);

    while (count < n)
    {
        for (i = 0; i < n; i++)
        {
            if (!done[i] && rt[i] > 0 && at[i] <= time)
            {
                q[rear++] = i;
                done[i] = 1;
            }
        }

        if (front == rear)
        {
            time++;
            continue;
        }

        int p = q[front++];
        int t = (rt[p] < tq) ? rt[p] : tq;

        time += t;
        rt[p] -= t;

        for (i = 0; i < n; i++)
        {
            if (!done[i] && at[i] <= time)
            {
                q[rear++] = i;
                done[i] = 1;
            }
        }

        if (rt[p] > 0)
            q[rear++] = p;
        else
        {
            ct[p] = time;
            tat[p] = ct[p] - at[p];
            wt[p] = tat[p] - bt[p];

            total_wt += wt[p];
            total_tat += tat[p];
            count++;
        }
    }

    printf("\nP\tAT\tBT\tCT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        i + 1, at[i], bt[i], ct[i], wt[i], tat[i]);

    printf("\nAverage WT = %.2f", (float)total_wt / n);
    printf("\nAverage TAT = %.2f\n", (float)total_tat / n);

    return 0;
}
