#include "input.h"
#include "draw.h"
#include "init.h"
#include "libft.h"

/*
** EN: Returns the input timeout: 0 for the menu, -1 for the game.
**     timeout(0) is non-blocking; timeout(-1) blocks until a key arrives.
** TR: Input timeout degerini dondurur: menu icin 0, oyun icin -1.
**     timeout(0) non-blocking; timeout(-1) tus gelene kadar bloklar.
*/
static int	input_mode(t_state s)
{
	return (s == STATE_MENU) ? 0 : -1;
}

/*
** EN: Applies the input timeout for the given screen state.
** TR: Verilen ekran durumu icin input timeout degerini uygular.
*/
void	set_input_mode(t_state s)
{
	timeout(input_mode(s));
}

/*
** EN: Draws a centered warning when the terminal is too small.
** TR: Terminal cok kucuk oldugunda ortalanmis bir uyari cizer.
*/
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

/*
** EN: Refreshes size data and redraws the active screen exactly once.
** TR: Boyut bilgisini yeniler ve aktif ekrani tam olarak bir kez yeniden cizer.
*/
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

/*
** EN: Reads a key and handles KEY_RESIZE bursts with a single redraw.
** TR: Bir tus okur ve KEY_RESIZE patlamalarini tek redraw ile yonetir.
*/
int	get_key(t_data *d, t_state s)
{
	int	key;

	/*
	** EN: timeout(0) does not sleep; getch returns ERR immediately without a key.
	**     timeout(-1) makes getch block until a key or KEY_RESIZE arrives.
	** TR: timeout(0) uyumaz; tus yoksa getch hemen ERR dondurur.
	**     timeout(-1), tus veya KEY_RESIZE gelene kadar getch'i bloklar.
	*/
	timeout(input_mode(s));
	key = getch();
	if (key != KEY_RESIZE)
		return (key);
	/*
	** EN: Wait up to 30 ms for the next resize event and coalesce the burst.
	** TR: Sonraki resize olayini en fazla 30 ms bekle ve patlamayi topla.
	*/
	while (key == KEY_RESIZE)
	{
		timeout(30);
		key = getch();
	}
	timeout(input_mode(s));
	redraw_screen(d, s);
	/*
	** EN: In game mode a burst may end with ERR; block until a real key.
	** TR: Oyun modunda patlama ERR ile bitebilir; gercek tus gelene kadar bekle.
	*/
	if (key == ERR && input_mode(s) == -1)
		key = getch();
	return (key);
}
