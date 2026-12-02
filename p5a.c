
#include <stdio.h>

int main()
{
    int n, i, time = 0, count = 0, p;
    int at[20], bt[20], pr[20], rt[20];
    int ct[20], wt[20], tat[20];
    int total_wt = 0, total_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter arrival, burst and priority of P%d: ", i + 1);
        scanf("%d%d%d", &at[i], &bt[i], &pr[i]);
        rt[i] = bt[i];
    }

    while (count < n)
    {
        p = -1;

        for (i = 0; i < n; i++)
        {
            if (at[i] <= time && rt[i] > 0)
            {
                if (p == -1 || pr[i] < pr[p])
                    p = i;
            }
        }

        if (p == -1)
        {
            time++;
            continue;
        }

        rt[p]--;
        time++;

        if (rt[p] == 0)
        {
            ct[p] = time;
            tat[p] = ct[p] - at[p];
            wt[p] = tat[p] - bt[p];

            total_wt += wt[p];
            total_tat += tat[p];
            count++;
        }
    }

    printf("\nP\tAT\tBT\tPR\tCT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        i + 1, at[i], bt[i], pr[i], ct[i], wt[i], tat[i]);

    printf("\nAverage WT = %.2f", (float)total_wt / n);
    printf("\nAverage TAT = %.2f\n", (float)total_tat / n);

    return 0;
}
