#include "input.h"
#include "draw.h"
#include "init.h"

int     get_key(t_data *d, t_state draw_state)
{
	int key = getch();

	if (key == KEY_RESIZE)
	{
		timeout(20);
		key = getch();
		update_size(d);
		if (draw_state == STATE_MENU)
			draw_menu(d);
		else if (draw_state == STATE_GAME)
		{
			erase();
			draw_static_map(d->start_y, d->start_x);
			draw_board(d->board, d->start_y, d->start_x);
			draw_left_menu();
			draw_score(d);
			draw_2048_fire(d);
		}
	}
	return key;
}
