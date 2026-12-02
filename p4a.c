
#include <stdio.h>

int main()
{
    int n, i, time = 0, count = 0, shortest;
    int at[20], bt[20], ct[20], wt[20], tat[20];
    int done[20] = {0};
    int total_wt = 0, total_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter arrival and burst time of P%d: ", i + 1);
        scanf("%d%d", &at[i], &bt[i]);
    }

    while (count < n)
    {
        shortest = -1;

        for (i = 0; i < n; i++)
        {
            if (!done[i] && at[i] <= time)
            {
                if (shortest == -1 || bt[i] < bt[shortest])
                    shortest = i;
            }
        }

        if (shortest == -1)
        {
            time++;
            continue;
        }

        time += bt[shortest];
        ct[shortest] = time;
        tat[shortest] = ct[shortest] - at[shortest];
        wt[shortest] = tat[shortest] - bt[shortest];

        done[shortest] = 1;
        count++;

        total_wt += wt[shortest];
        total_tat += tat[shortest];
    }

    printf("\nP\tAT\tBT\tCT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        i + 1, at[i], bt[i], ct[i], wt[i], tat[i]);

    printf("\nAverage Waiting Time = %.2f", (float)total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", (float)total_tat / n);

    return 0;
}
