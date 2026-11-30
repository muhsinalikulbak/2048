#include "draw.h"

void	draw_2048_fire(t_data *d)
{
	static const char	*lines[] = {
		"    )    )      )  (      ",
		" ( /( ( /(   ( /(  )\\ (   ",
		" )(_)))\\())  )\\())((_))\\  ",
		"((_) ((_)\\  ((_)\\   _((_) ",
		"|_  )/  (_)| | (_) ( _ )  ",
		" / /| () | |_  _|  / _ \\  ",
		"/___|\\__/    |_|   \\___/ "
	};

	int	start_y = d->start_y - 10;
	int start_x = (d->window_col - 25) / 2;
	
	
	attron(COLOR_PAIR(PAIR_TITLE));
	attron(A_BOLD);
	for (int i = 0; i < 7; i++)
	{
		mvaddstr(start_y + i, start_x, lines[i]);
	}
	attroff(A_BOLD);
	attroff(COLOR_PAIR(PAIR_TITLE));
	refresh();
}

int	draw_2048_diagonal(int window_row, int window_col)
{
	int key = 0;

	static const char	*lines[] = {
		"                                          ,---.-,",
		"                                   ,--,  '   ,'  '.",
		"      ,----,     ,----..         ,--.'| /   /      \\",
		"    .'   .' \\   /   /   \\     ,--,  | :.   ;  ,/.  :",
		"  ,----,'    | /   .     : ,---.'|  : ''   |  | :  ;",
		"  |    :  .  ;.   /   ;.  \\;   : |  | ;'   |  ./   :",
		"  ;    |.'  /.   ;   /  ` ;|   | : _' ||   :       ,",
		"  `----'/  ; ;   |  ; \\ ; |:   : |.'  | \\   \\     /",
		"    /  ;  /  |   :  | ; | '|   ' '  ; :  ;   ,   '\\",
		"   ;  /  /-, .   |  ' ' ' :\\   \\  .'. | /   /      \\",
		"  /  /  /.`| '   ;  \\; /  | `---`:  | '.   ;  ,/.  :",
		"./__;      :  \\   \\  ',  /       '  ; |'   |  | :  ;",
		"|   :    .'    ;   :    /        |  : ;'   |  ./   :",
		";   | .'        \\   \\ .'         '  ,/ |   :      /",
		"`---'            `---`           '--'   \\   \\   .'",
		"                                         `---`-'"
	};

	int	start_y = (window_row - 16) / 2;
	int	start_x = (window_col - 52) / 2;

	attron(COLOR_PAIR(PAIR_4));
	attron(A_BOLD);
	for (int i = 0; i < 16; i++)
	{
		key = getch();
		if (key == KEY_RESIZE)
		{
			ungetch(KEY_RESIZE);
			attroff(A_BOLD);
			attroff(COLOR_PAIR(PAIR_4));
			return KEY_RESIZE;
		}
		if (key == ' ' || key == ESC)
		{
			attroff(A_BOLD);
			attroff(COLOR_PAIR(PAIR_4));
			return key;
		}
		mvaddstr(start_y + i, start_x, lines[i]);
		refresh();
	}
	attroff(A_BOLD);
	attroff(COLOR_PAIR(PAIR_4));

	for (int i = 0; i < 16; i++)
	{
		key = getch();
		if (key == KEY_RESIZE)
		{
			ungetch(KEY_RESIZE);
			attroff(A_BOLD);
			attroff(COLOR_PAIR(PAIR_4));
			return KEY_RESIZE;
		}
		if (key == ' ' || key == ESC)
		{
			attroff(A_BOLD);
			attroff(COLOR_PAIR(PAIR_4));
			return key;
		}
			
		attron(COLOR_PAIR(PAIR_TITLE));
		attron(A_BOLD);
		mvaddstr(start_y + i, start_x, lines[i]);
		attroff(A_BOLD);
		attroff(COLOR_PAIR(PAIR_TITLE));
		refresh();
		napms(60);

		attron(COLOR_PAIR(PAIR_4));
		attron(A_BOLD);
		mvaddstr(start_y + i, start_x, lines[i]);
		attroff(A_BOLD);
		attroff(COLOR_PAIR(PAIR_4));
		refresh();

	}
	refresh();
	return key;
}
