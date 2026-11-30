#include "draw.h"
#include "libft.h"

void	draw_static_map(int start_y, int start_x)
{
	for (int i = 0; i < DRAW_ROW; i++)
	{
		for (int j = 0; j < DRAW_COL; j++)
		{
			if (i % PITCH_Y == 0 || j % PITCH_X == 0 || (j - 1) % PITCH_X == 0)
				mvaddch(start_y + i, start_x + j, ' ' | COLOR_PAIR(PAIR_WALL));
			else
				mvaddch(start_y + i, start_x + j, ' ' | COLOR_PAIR(PAIR_EMPTY));
		}
	}
}

void	clear_cell_row(int start_y, int start_x, int draw_y, int draw_x)
{
	for (int i = 0; i < CELL_W; i++)
	{
		mvaddch(start_y + draw_y, start_x + draw_x + i, ' ' | COLOR_PAIR(PAIR_EMPTY));
	}
}

// str parse without call malloc
static void	int_to_str(char buffer[], int num)
{
	if (num == 0)
	{
		buffer[0] = '0';
		buffer[1] = '\0';
		return;
	}

	int	len;
	int	cpy;

	cpy = num;
	len = 0;
	while (cpy > 0)
	{
		cpy /= 10;
		len++;
	}
	buffer[len--] = '\0';

	while (num > 0)
	{
		buffer[len--] = (char)(num % 10 + '0');
		num /= 10;
	}
}

void	draw_score(t_data *d)
{
	char *str = "Score : ";
	char str_num[20];
	
	int_to_str(str_num, d->score);
	int len = ft_strlen(str_num) + ft_strlen(str);

	attron(COLOR_PAIR(PAIR_MENU));
	attron(A_BOLD);

	mvaddstr(0, (d->window_col - len) / 2, str);
	mvaddstr(0, (d->window_col - len) / 2 + ft_strlen(str), str_num);

	attroff(COLOR_PAIR(PAIR_MENU));
	attroff(A_BOLD);
}

void	draw_left_menu()
{
	attron(COLOR_PAIR(PAIR_MENU));
	attron(A_BOLD);
	
	mvaddstr(0, 0, "Menu: ESC");
	mvaddstr(1, 0, "Restart: R");

	attroff(COLOR_PAIR(PAIR_MENU));
	attroff(A_BOLD);
}

void    draw_board(int board[4][4], int start_y, int start_x)
{
	int		mid;
	int		pair;
	int		draw_y;
	int		draw_x;
	char	buffer[20];

	draw_y = 0;
	draw_x = 0;
	for (int i = 0; i < 4; i++)
	{
		draw_y = i * PITCH_Y + TEXT_ROW;
		for (int j = 0; j < 4; j++)
		{
			draw_x = j * PITCH_X + TEXT_COL;
			
			clear_cell_row(start_y, start_x, draw_y, draw_x);
			if (board[i][j] == 0)
				continue;

			pair = board[i][j] > 128 ? PAIR_128 : board[i][j];
			int_to_str(buffer, board[i][j]);
			mid = (CELL_W - ft_strlen(buffer)) / 2;

			attron(COLOR_PAIR(pair));
			attroff(A_BOLD);

			mvaddstr(start_y + draw_y, start_x + draw_x + mid, buffer);
			
			attroff(COLOR_PAIR(pair));
			attroff(A_BOLD);
		}
	}
	
}


void	draw_movable(int window_col, char	*str, int row)
{
	int len;
	int	speed;

	speed = 100;
	len = ft_strlen(str);

	for (int i = 0; i < len / 2; i++)
	{
		mvaddch(row, (window_col - len) / 2 + i, str[i] | COLOR_PAIR(PAIR_TITLE) | A_BOLD);
		mvaddch(row, (window_col - len) / 2 + len - i - 1, str[len - 1 - i] | COLOR_PAIR(PAIR_TITLE) | A_BOLD);
		refresh();
		napms(speed);
	}
	if (len % 2 == 1)
		mvaddch(row, (window_col - len) / 2 + len/2, str[len/2] | COLOR_PAIR(PAIR_TITLE) | A_BOLD);
	refresh();
}

void	draw_menu(t_data *d)
{
	int		i;
	char	*quit;
	char	*start;
	char	*start_name;

	i = 0;
	start = "SPACE: Start";
	quit = "ESC: Quit";
	start_name = "WELCOME 2048 MADE IT BY Mkulbak";

	bkgd(' ' | COLOR_PAIR(PAIR_EMPTY));
	erase();
	refresh();

	attron(COLOR_PAIR(PAIR_TITLE));
	attron(A_BOLD);

	mvaddstr(i++, (d->window_col - ft_strlen(start_name)) / 2, start_name);
	mvaddstr(i++, (d->window_col - ft_strlen(start)) / 2, start);
	mvaddstr(i++, (d->window_col - ft_strlen(quit)) / 2, quit);
	attroff(COLOR_PAIR(PAIR_TITLE));
	attroff(A_BOLD);
	refresh();
}

static void draw_status_message(t_data *d, char *message)
{
	attron(COLOR_PAIR(PAIR_16));
	attron(A_BOLD);
	mvaddstr(d->window_row / 2 - 1, (d->window_col - ft_strlen(message)) / 2, message);
	attroff(A_BOLD);
	attroff(COLOR_PAIR(PAIR_16));
	refresh();
}

void draw_won(t_data *d)
{
	static char *won = "You win; press the Space key to continue, or the Esc key to menu.";
	draw_status_message(d, won);
}
void draw_lose(t_data *d)
{
	static char *lose = "You lose; press the R key to restart, or the Esc key to menu.";
	draw_status_message(d, lose);
}

void draw_game_components(t_data *d)
{
	draw_board(d->board, d->start_y, d->start_x);
	draw_left_menu();
	draw_score(d);
	draw_2048_fire(d);
}
