#include "draw.h"

/*
** EN: Draws the decorative 2048 fire logo.
** TR: Dekoratif 2048 ates logosunu cizer.
*/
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

/*
** EN: Animates the diagonal 2048 title. Keys are pushed back for get_key.
** TR: Capraz 2048 basligini canlandirir. Tuslar get_key icin geri konur.
*/
void	draw_2048_diagonal(int window_row, int window_col)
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
			/*
			** EN: Put resize back so get_key can redraw after the burst.
			** TR: Resize'i geri koy; get_key patlama bitince redraw yapsin.
			*/
			ungetch(KEY_RESIZE);
			attroff(A_BOLD);
			attroff(COLOR_PAIR(PAIR_4));
			return ;
		}
		if (key == ' ' || key == ESC)
		{
			/*
			** EN: Put the menu key back so get_key can handle it.
			** TR: Menu tusunu geri koy; get_key islesin.
			*/
			ungetch(key);
			attroff(A_BOLD);
			attroff(COLOR_PAIR(PAIR_4));
			return ;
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
			/*
			** EN: Put resize back so get_key can redraw after the burst.
			** TR: Resize'i geri koy; get_key patlama bitince redraw yapsin.
			*/
			ungetch(KEY_RESIZE);
			attroff(A_BOLD);
			attroff(COLOR_PAIR(PAIR_4));
			return ;
		}
		if (key == ' ' || key == ESC)
		{
			/*
			** EN: Put the menu key back so get_key can handle it.
			** TR: Menu tusunu geri koy; get_key islesin.
			*/
			ungetch(key);
			attroff(A_BOLD);
			attroff(COLOR_PAIR(PAIR_4));
			return ;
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
}
