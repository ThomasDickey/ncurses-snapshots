/****************************************************************************
 * Copyright 2026 Thomas E. Dickey                                          *
 *                                                                          *
 * Permission is hereby granted, free of charge, to any person obtaining a  *
 * copy of this software and associated documentation files (the            *
 * "Software"), to deal in the Software without restriction, including      *
 * without limitation the rights to use, copy, modify, merge, publish,      *
 * distribute, distribute with modifications, sublicense, and/or sell       *
 * copies of the Software, and to permit persons to whom the Software is    *
 * furnished to do so, subject to the following conditions:                 *
 *                                                                          *
 * The above copyright notice and this permission notice shall be included  *
 * in all copies or substantial portions of the Software.                   *
 *                                                                          *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS  *
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF               *
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.   *
 * IN NO EVENT SHALL THE ABOVE COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,   *
 * DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR    *
 * OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR    *
 * THE USE OR OTHER DEALINGS IN THE SOFTWARE.                               *
 *                                                                          *
 * Except as contained in this notice, the name(s) of the above copyright   *
 * holders shall not be used in advertising or otherwise to promote the     *
 * sale, use or other dealings in this Software without prior written       *
 * authorization.                                                           *
 ****************************************************************************/
/*
 * $Id: overwide.c,v 1.3 2026/12/20 00:16:26 tom Exp $
 */

#include <test.priv.h>

#if USE_WIDEC_SUPPORT

static bool use_color = FALSE;
static bool use_wider = FALSE;

static void
make_fullwidth_digit(cchar_t *target, int digit)
{
    wchar_t source[2];

    source[0] = (wchar_t) (digit + 0xff10);
    source[1] = 0;
    setcchar(target, source, A_NORMAL, 0, NULL);
}

static void
paint_widechars(void)
{
    int digit;
    cchar_t temp[10];

    move(0, 0);
    for (digit = 0; digit < 10; ++digit)
	make_fullwidth_digit(&temp[digit], digit);

    do {
	int y, x;
	getyx(stdscr, y, x);
	digit = (y + x / 2) % 10;
	addch('.');
    } while (add_wch(&temp[digit]) != ERR);
}

static void
paint_column(int col)
{
    int row;
    if (use_wider) {
	cchar_t wch;
	wchar_t wc = '|';
	setcchar(&wch, &wc, A_REVERSE, 2, NULL);
	move(0, col);
	vline_set(&wch, LINES / 2);
	for (row = LINES / 2; row < LINES; ++row) {
	    mvadd_wch(row, col, &wch);
	}
    } else {
	chtype ch = '|' + A_REVERSE;
	if (use_color)
	    ch |= COLOR_PAIR(2);
	move(0, col);
	vline(ch, LINES / 2);
	for (row = LINES / 2; row < LINES; ++row) {
	    mvaddch(row, col, ch);
	}
    }
    move(0, col);
}

static void
test_overwide(int col)
{
    int ch;

    while ((ch = getch()) != ERR && !isQUIT(ch)) {
	switch (ch) {
	case KEY_LEFT:
	    if (col > 0) {
		paint_widechars();
		paint_column(--col);
	    } else {
		beep();
	    }
	    break;
	case KEY_RIGHT:
	    if (col < COLS - 1) {
		paint_widechars();
		paint_column(++col);
	    } else {
		beep();
	    }
	    break;
	case CTRL('L'):
	    clear();
	    touchwin(stdscr);
	    paint_widechars();
	    paint_column(col);
	    break;
	}
    }
}

static void
usage(int ok)
{
    static const char *const tbl[] =
    {
	"Usage: overwide [options]"
	,""
	,USAGE_COMMON
	," -C      use colors"
	," -k COL  set initial marker on column COL"
	," -w      use wide-character curses api for drawing marker"
    };
    size_t n;
    for (n = 0; n < SIZEOF(tbl); n++)
	fprintf(stderr, "%s\n", tbl[n]);
    ExitProgram(ok ? EXIT_SUCCESS : EXIT_FAILURE);
}
/* *INDENT-OFF* */
VERSION_COMMON()
/* *INDENT-ON* */

int
main(int argc, char *argv[])
{
    int ch;
    int col = 0;

    setlocale(LC_ALL, "");

    while ((ch = getopt(argc, argv, OPTS_COMMON "Ck:w")) != -1) {
	switch (ch) {
	case 'C':
	    use_color = TRUE;
	    break;
	case 'k':
	    if ((col = atoi(optarg) - 1) < 0)
		col = 0;
	    break;
	case 'w':
	    use_wider = TRUE;
	    break;
	default:
	    CASE_COMMON;
	    /* NOTREACHED */
	}
    }

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    scrollok(stdscr, FALSE);

    if (use_color && has_colors()) {
	start_color();
	init_pair(1, COLOR_WHITE, COLOR_BLUE);
	init_pair(2, COLOR_CYAN, COLOR_BLUE);
	attrset(COLOR_PAIR(1));
    } else {
	use_color = FALSE;
	use_wider = FALSE;
    }

    paint_widechars();
    paint_column(col);

    test_overwide(col);
    endwin();

    ExitProgram(EXIT_SUCCESS);
}
#else
int
main(void)
{
    printf("This program requires the wide-ncurses library\n");
    ExitProgram(EXIT_FAILURE);
}
#endif
