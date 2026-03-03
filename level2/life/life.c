#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
typedef struct s_life
{
    int rows;
    int cols;
    int iter;
    char **grid;
} t_life;

void free_board(t_life *l, char **grid)
{
    int i;
    for (i = 0; i < l->rows; i++)
            free(grid[i]);
    free(grid);
}

void print_board(t_life *l)
{
    int i;
    for (i = 0; i < l->rows; i++)
    {
        for (int j = 0; j < l->cols; j++)
            putchar(l->grid[i][j]);
        putchar('\n');
    }
}

char **create_board(t_life *l)
{
    int i, j;
    char **grid;
    grid = malloc(sizeof(char *) * l->rows);
    if (!grid)
        return 0;
    for (i = 0; i < l->rows; i++)
    {
        grid[i] = malloc(sizeof(char) * l->cols);
        if (!grid[i])
        {
            free_board(l, grid);
            return 0;
        }
        for (j = 0; j < l->cols; j++)
            grid[i][j] = ' ';
    }
    return grid;
}

int draw_board(t_life *l)
{
    char c;
    int i;
    int j;
    int pen;

    i = 0;
    j = 0;
    pen =0;
    while (read(0, &c, 1) > 0)
    {
        if (c == 'w' && i > 0)
            i--;
        else if (c  == 's' && i < l->rows - 1)
            i++;
        else if (c == 'a' && j > 0)
            j--;
        else if (c == 'd' && j < l->cols - 1)
            j++;
        else if (c == 'x')
            pen = !pen;
        else 
           continue;
        if (pen)
            l->grid[i][j] = '0';
    }
    return 1;
}

int count_neighbors(t_life *l, int i, int j)
{
    int count = 0;
    if (i > 0 && l->grid[i - 1][j] == '0')
        count++;
    if (i < l->rows - 1 && l->grid[i + 1][j] == '0')
        count++;
    if (j > 0 && l->grid[i][j - 1] == '0')
        count++;
    if (j < l->cols - 1 && l->grid[i][j + 1] == '0')
        count++;
    if (i > 0 && j > 0 && l->grid[i - 1][j - 1] == '0')
        count++;
    if (i > 0 && j < l->cols - 1 && l->grid[i - 1][j + 1] == '0')
        count++;
    if (i < l->rows - 1 && j > 0 && l->grid[i + 1][j - 1] == '0')
        count++;
    if (i < l->rows - 1 && j < l->cols - 1 && l->grid[i + 1][j + 1] == '0')
        count++;
    return count;
}

void life(t_life *l)
{
    int n;
    char **new_grid;
    new_grid = create_board(l);
    if (!new_grid)
        return;
    for (int i =0; i < l->rows;i++)
    {
        for (int j =0; j < l->cols;j++)
        {
            n = count_neighbors(l, i, j);
            if (l->grid[i][j] == '0' && (n < 2 || n > 3))
                new_grid[i][j] = ' ';
            else if (l->grid[i][j] == ' ' && n == 3)
                new_grid[i][j] = '0';
            else
                new_grid[i][j] = l->grid[i][j];
        }
    }
    for (int i =0; i < l->rows;i++)
        for (int j =0; j < l->cols;j++)
            l->grid[i][j] = new_grid[i][j];
    free_board(l, new_grid);
}

int main(int argc, char **argv)
{
    t_life l;

    if (argc != 4)
        return (1);
    l.rows = atoi(argv[2]);
    l.cols = atoi(argv[1]);
    l.iter = atoi(argv[3]);
    l.grid = create_board(&l);
    if (!l.grid)
        return (1);
    if (!draw_board(&l))
        return (1);
    for (int i =0; i < l.iter;i++)
        life(&l);
    print_board(&l);
    free_board(&l, l.grid);
    return (0);
}
