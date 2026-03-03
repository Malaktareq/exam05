#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
typedef struct s_bsq
{
    int rows;
    int cols;
    char empty;
    char obstacle;
    char full;
    char **grid;
    FILE *fp;
} t_bsq;

void print_grid(t_bsq *b)
{
    int i;
    for (i = 0; i < b->rows; i++)
    {
        fputs(b->grid[i], stdout);
        fputs("\n", stdout);
    }
}

void free_grid(t_bsq *b)
{
    int i;
    for (i = 0; i < b->rows; i++)
    {
        if (b->grid[i])
            free(b->grid[i]);
    }
    free(b->grid);
}
int min3(int a, int b, int c)
{
    int min = a;
    if (b < min)
        min = b;
    if (c < min)
        min = c;
    return (min);
}

int read_map(t_bsq *b)
{
    char *line = NULL;
    size_t len = 0;
    int i, j;
    ssize_t nread;

    if (fscanf(b->fp, "%d %c %c %c\n",&b->rows, &b->empty, &b->obstacle, &b->full) != 4)
        return (0);
    if (b->rows <= 0 || b->empty == b->obstacle || b->empty == b->full || b->obstacle == b->full)
        return (0);
    b->grid = malloc(sizeof(char *) * (b->rows));
    if (!b->grid)
        return (0);
    for (i = 0; i < b->rows; i++)
        b->grid[i] = NULL;
    for (i = 0; i < b->rows; i++)
    {
        if ((nread = getline(&line, &len, b->fp)) == -1)
        {
            free(line);
            free_grid(b); 
            return (0);
        }
        b->grid[i] = malloc(nread);
        if (!b->grid[i])
        {
            free(line);
            return (0);
        }
        if (i == 0)
            b->cols = nread - 1;
        else if (nread - 1 != b->cols)
            return (0);
        for (j = 0; j < b->cols; j++)
        {
            if (line[j] != b->empty && line[j] != b->obstacle)
            {
                free(line);
                free_grid(b);
                return (0);
            }
            b->grid[i][j] = line[j];
        }
        b->grid[i][j] = '\0';
    }
    free(line);
    return (1);
}

void solve_bsq(t_bsq *b)
{
    int i, j;
    int max_size = 0;
    int max_row = 0;
    int max_col = 0;
    int *prev;
    int *curr;
    prev = calloc(b->cols, sizeof(int));
    curr = calloc(b->cols, sizeof(int));
    if (!prev || !curr)
        return;
    for (i = 0; i < b->rows; i++)
    {
        for (j = 0; j < b->cols; j++)
        {
            if (b->grid[i][j] == b->obstacle)
                curr[j] = 0;
            else if (i == 0 || j == 0)
                curr[j] = 1;
            else
                curr[j] = 1 + min3(curr[j - 1], prev[j], prev[j - 1]);
            if (curr[j] > max_size)
            {
                max_size = curr[j];
                max_row = i;
                max_col = j;
            }
        }
        for (j = 0; j < b->cols; j++)
            prev[j] = curr[j];
    }
    for (i = max_row - max_size + 1; i <= max_row; i++)
        for (j = max_col - max_size + 1; j <= max_col; j++)
            b->grid[i][j] = b->full;
    free(prev);
    free(curr);
}

int process_file(FILE *fp)
{
    t_bsq b;
    b.fp = fp;
    if (!read_map(&b))
    {
        fprintf(stderr, "map error\n");
        return (1);
    }
    solve_bsq(&b);
    print_grid(&b);
    free_grid(&b);
    return (0);
}

int main(int argc, char **argv)
{
    FILE *fp;
    if (argc == 1)
        process_file(stdin);
    else if (argc == 2)
    {
        fp = fopen(argv[1],"r");
        if (!fp)
        {
            fprintf(stderr, "map error\n");
            return (1);
        }
        process_file(fp);
        fclose(fp);
    }
    return (0);
}