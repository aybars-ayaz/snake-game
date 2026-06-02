#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <unistd.h>

int main()
{
    srand(time(NULL));
    initscr();              // ncurses ekranını başlat
    noecho();               // basılan tuş ekranda yazılmasın
    nodelay(stdscr, TRUE);  // getch beklemesin, tuş yoksa hemen ERR dönsün
    int x = 10;
    int y = 10;
    int dir_x = 0;
    int dir_y = 0;
    int game_over = 0;
    int tus = 0;
    int food_x = rand() % 18 + 1;
    int food_y = rand() % 18 + 1;
    int score = 0;
    int tail_x[400];
    int tail_y[400];
    int tail_length = 0;

    while (!game_over)
    {
        clear();
        for (int row = 0; row < 20; row++)
        {
            for (int column = 0; column < 20; column++)
            {
                if (row == 0 || column == 0 || row == 19 || column == 19)
                {
                    printw("#");
                }
                else if (row == y && column == x)
                {
                    printw("O");
                }
                else if (row == food_y && column == food_x)
                {
                    printw("F");
                }
                else
                {
                    int is_flag = 0;
                    for (int i = 0; i < tail_length; i++)
                    {
                        if (tail_x[i] == column && tail_y[i] == row)
                        {
                            printw("o");
                            is_flag = 1;
                            break;
                        }
                    }
                    if (is_flag == 0)
                    {
                        printw(" ");
                    }
                }
            }
            printw("\n");
        }
        printw("Score: %d\n", score);

            tus = getch();

        switch (tus)
        {
        case 'w':
            dir_x = 0;
            dir_y = -1;
            break;
        case 'a':
            dir_x = -1;
            dir_y = 0;
            break;
        case 's':
            dir_x = 0;
            dir_y = 1;
            break;
        case 'd':
            dir_x = 1;
            dir_y = 0;
            break;
        }
        for (int i = tail_length - 1; i > 0; i--)
        {
            tail_x[i] = tail_x[i - 1];
            tail_y[i] = tail_y[i - 1];
        }
        if (tail_length > 0)
        {
            tail_x[0] = x;
            tail_y[0] = y;
        }
        x += dir_x;
        y += dir_y;
        if (x == food_x && y == food_y)
        {
            score += 10;
            tail_length++;
            food_x = rand() % 18 + 1;
            food_y = rand() % 18 + 1;
        }
        if (x == 0 || x == 19 || y == 0 || y == 19)
        {
            game_over = 1;
        }
        else
        {
            for (int i = 0; i < tail_length; i++)
            {
                if (tail_x[i] == x && tail_y[i] == y)
                {
                    game_over = 1;
                }
            }
        }
        napms(200);
    }
    endwin();   // ncurses ekranını kapat, normal terminale dön
    clear();
    return 0;
}