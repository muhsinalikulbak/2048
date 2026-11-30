#include "input.h"
#include "draw.h"
#include "init.h"
#include "libft.h"

static int	input_mode(t_state s)
{
	return (s == STATE_MENU) ? 0 : -1;
}

void	set_input_mode(t_state s)
{
	timeout(input_mode(s));
}

static void	draw_unsupported_size(t_data *d)
{
	char	*message;
	int		x;

	message = "Terminal scale is unsupported";
	x = (d->window_col - ft_strlen(message)) / 2;
	if (x < 0)
		x = 0;
	erase();
	mvaddstr(d->window_row / 2, x, message);
	refresh();
}

static void	redraw_screen(t_data *d, t_state s)
{
	update_size(d);
	if (d->start_x < 0 || d->start_y < 0)
	{
		draw_unsupported_size(d);
		return ;
	}
	if (s == STATE_MENU)
		draw_menu(d);
	else if (s == STATE_GAME)
	{
		erase();
		draw_static_map(d->start_y, d->start_x);
		draw_game_components(d);		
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
