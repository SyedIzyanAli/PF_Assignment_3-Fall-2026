#include <stdio.h>
#include <stdlib.h>

/*

Every cell looks at its eight neighbours and follows these rules:

1. Living: Fewer than two living neighbours ===>>> Die.
2. Living: Two or three living neighbours ===>>> Alive.
3. Living: More than three living neighbours ===>>> Die.
4. Dead: Exactly three living neighbours ===>>> Alive.

Neighbours are always counted in curr_grid (old generation) and the result goes in next_grid (new generation),
because if i change curr_grid directly then the next cell will count a neighbour that is already changed.

*/

int main(int argc, char **argv)
{

    // argc should be 2, the program name and the file name.
    if (argc != 2)
    {
        printf("File Name Not Provided, Terminating...\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL)
    {
        printf("File Not Found, Terminating...\n");
        return 1;
    }

    int n;
    int g;

    // First two numbers of the file are the size and the generations.
    fscanf(fp, "%d", &n);
    fscanf(fp, "%d", &g);

    // Making the 2D arrays, first the row addresses and then the memory for each row.
    int **curr_grid = malloc(n * sizeof(int *));
    int **next_grid = malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++)
    {
        curr_grid[i] = malloc(n * sizeof(int));
        next_grid[i] = malloc(n * sizeof(int));
    }

    // Loading the file data in curr_grid.
    // " %1d" skips spaces and reads only one digit, so it works with "0 1 0" and also with "010".
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            fscanf(fp, " %1d", &curr_grid[i][j]);
        }
    }

    fclose(fp);

    printf("\nGeneration 0:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", curr_grid[i][j]);
        }
        printf("\n");
    }

    for (int gen = 1; gen <= g; gen++)
    {

        // i and j choose the cell that i am checking right now.
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {

                int alive = 0;

                // r and c are the window of 3x3 around the cell, it goes from the top left to the bottom right.
                for (int r = i - 1; r <= i + 1; r++)
                {
                    for (int c = j - 1; c <= j + 1; c++)
                    {

                        // The middle of the window is the cell itself.
                        if (r == i && c == j)
                        {
                            continue;
                        }

                        // Outside of the grid, nothing to count.
                        if (r < 0 || r >= n || c < 0 || c >= n)
                        {
                            continue;
                        }

                        // Living is 1 and dead is 0 so adding them gives the number of living neighbours.
                        alive = alive + curr_grid[r][c];
                    }
                }

                // Now the rules, using the cell itself and the alive count.
                if (curr_grid[i][j] == 1)
                {
                    if (alive == 2 || alive == 3)
                    {
                        next_grid[i][j] = 1;
                    }
                    else
                    {
                        next_grid[i][j] = 0;
                    }
                }
                else
                {
                    if (alive == 3)
                    {
                        next_grid[i][j] = 1;
                    }
                    else
                    {
                        next_grid[i][j] = 0;
                    }
                }
            }
        }

        // next_grid is complete, now copy it in curr_grid for the next generation.
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                curr_grid[i][j] = next_grid[i][j];
            }
        }

        printf("\nGeneration %d:\n", gen);
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                printf("%d ", curr_grid[i][j]);
            }
            printf("\n");
        }
    }

    // Free every row first and then the row addresses, for both grids.
    for (int i = 0; i < n; i++)
    {
        free(curr_grid[i]);
        free(next_grid[i]);
    }
    free(curr_grid);
    free(next_grid);

    return 0;
}
