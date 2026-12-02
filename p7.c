
#include <stdio.h>

int main()
{
    int b[20], f[20], used[20] = {0};
    int nb, nf, i, j, choice, pos, frag[20];

    printf("Enter number of blocks: ");
    scanf("%d", &nb);

    printf("Enter number of files: ");
    scanf("%d", &nf);

    printf("Enter block sizes:\n");
    for (i = 0; i < nb; i++)
        scanf("%d", &b[i]);

    printf("Enter file sizes:\n");
    for (i = 0; i < nf; i++)
        scanf("%d", &f[i]);

    printf("\n1.First Fit\n2.Best Fit\n3.Worst Fit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    for (i = 0; i < nf; i++)
    {
        pos = -1;

        for (j = 0; j < nb; j++)
        {
            if (!used[j] && b[j] >= f[i])
            {
                if (choice == 1)
                {
                    pos = j;
                    break;
                }
                else if (choice == 2)
                {
                    if (pos == -1 || b[j] < b[pos])
                        pos = j;
                }
                else if (choice == 3)
                {
                    if (pos == -1 || b[j] > b[pos])
                        pos = j;
                }
            }
        }

        if (pos != -1)
        {
            used[pos] = 1;
            frag[i] = b[pos] - f[i];
            printf("File %d: Block %d, Fragment = %d\n",
                   i + 1, pos + 1, frag[i]);
        }
        else
            printf("File %d: Not Allocated\n", i + 1);
    }

    return 0;
}
