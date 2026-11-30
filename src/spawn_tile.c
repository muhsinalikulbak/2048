#include "spawn_tile.h"

/*
** EN: Counts how many empty cells remain on the board.
** TR: Tahtada kac bos hucre kaldigini sayar.
*/
static int count_empty_cells(int board[4][4])
{
    int count = 0;
    for (size_t i = 0; i < 4; i++)
        for (size_t j = 0; j < 4; j++)
            if (board[i][j] == 0)
                count++;
    return count;
}

/*
** EN: Places a new tile (2 or 4) in a random empty cell.
** TR: Rastgele bos bir hucreye yeni tas (2 veya 4) yerlestirir.
*/
void spawn_tile(t_data *d)
{
    int empty_count = count_empty_cells(d->board);
    if (empty_count == 0)
        return;
        
    int rnd_num = rand() % empty_count + 1;
    int count = 0;

    for (size_t i = 0; i < 4; i++)
    {
        for (size_t j = 0; j < 4; j++)
        {
            if (d->board[i][j] == 0)
            {
                count++;
                if (count == rnd_num)
                {
                    d->board[i][j] = rand() % 10 < 9 ? 2 : 4;
                    return;
                }
            }
        }
    }
}
