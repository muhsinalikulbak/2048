#include "input.h"
#include "draw.h"
#include "init.h"

static int	input_mode(t_state s)
{
	return (s == STATE_MENU) ? 0 : -1;
}

void	set_input_mode(t_state s)
{
	timeout(input_mode(s));
}

static void	redraw_screen(t_data *d, t_state s)
{
	update_size(d);
	if (s == STATE_MENU)
		draw_menu(d);
	else if (s == STATE_GAME)
	{
		erase();
		draw_static_map(d->start_y, d->start_x);
		draw_board(d->board, d->start_y, d->start_x);
		draw_left_menu();
		draw_score(d);
		draw_2048_fire(d);
	}
}

int	get_key(t_data *d, t_state s)
{
	int	key;

	timeout(input_mode(s));
	key = getch();
	if (key != KEY_RESIZE)
		return (key);
	while (key == KEY_RESIZE)
	{
		timeout(30);
		key = getch();
	}
	timeout(input_mode(s));
	redraw_screen(d, s);
	if (key == ERR && input_mode(s) == -1)
		key = getch();
	return (key);
}
