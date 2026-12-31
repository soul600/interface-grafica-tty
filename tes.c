#include <ncurses.h>
#include <time.h>
#include <string.h>

#define COR_DESKTOP 1
#define COR_BARRA   2
#define COR_JANELA  3
#define COR_SOMBRA  4

void desenhar_desktop(int menu_aberto) {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    // 1. Preenche o fundo do desktop
    attron(COLOR_PAIR(COR_DESKTOP));
    for (int y = 0; y < max_y - 1; y++) {
        mvhline(y, 0, ' ', max_x);
    }
    attroff(COLOR_PAIR(COR_DESKTOP));

    // 2. Desenha a barra inferior (LINES - 1)
    attron(COLOR_PAIR(COR_BARRA));
    mvhline(max_y - 1, 0, ' ', max_x);
    mvprintw(max_y - 1, 1, "+"); // Botao menu no canto esquerdo

    // 3. Pega a hora atual do sistema e centraliza
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);
    char relogio[16];
    strftime(relogio, sizeof(relogio), "%H:%M", t);
    mvprintw(max_y - 1, (max_x - strlen(relogio)) / 2, "%s", relogio);
    attroff(COLOR_PAIR(COR_BARRA));

    // 4. Desenha menu suspenso acima do '+' se estiver aberto
    if (menu_aberto) {
        int m_alt = 6, m_larg = 20;
        int m_y = max_y - 1 - m_alt;
        int m_x = 1;

        // Sombra do menu
        attron(COLOR_PAIR(COR_SOMBRA));
        for (int y = 1; y <= m_alt; y++) {
            mvhline(m_y + y, m_x + 2, ' ', m_larg);
        }
        attroff(COLOR_PAIR(COR_SOMBRA));

        // Corpo e bordas do menu
        attron(COLOR_PAIR(COR_JANELA));
        for (int y = 0; y < m_alt; y++) {
            mvhline(m_y + y, m_x, ' ', m_larg);
        }
        mvaddch(m_y, m_x, ACS_ULCORNER);
        mvhline(m_y, m_x + 1, ACS_HLINE, m_larg - 2);
        mvaddch(m_y, m_x + m_larg - 1, ACS_URCORNER);

        for (int y = 1; y < m_alt - 1; y++) {
            mvaddch(m_y + y, m_x, ACS_VLINE);
            mvaddch(m_y + y, m_x + m_larg - 1, ACS_VLINE);
        }

        mvaddch(m_y + m_alt - 1, m_x, ACS_LLCORNER);
        mvhline(m_y + m_alt - 1, m_x + 1, ACS_HLINE, m_larg - 2);
        mvaddch(m_y + m_alt - 1, m_x + m_larg - 1, ACS_LRCORNER);

        mvprintw(m_y + 1, m_x + 2, "1. Terminal");
        mvprintw(m_y + 2, m_x + 2, "2. Carbonyl Web");
        mvprintw(m_y + 3, m_x + 2, "3. Arquivos");
        mvprintw(m_y + 4, m_x + 2, "4. Sair (q)");
        attroff(COLOR_PAIR(COR_JANELA));
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);              // Esconde cursor piscando
    keypad(stdscr, TRUE);     // Habilita setas e mouse
    timeout(500);             // Atualiza a tela a cada 500ms sem travar o loop

    // Habilita cliques de mouse no ncurses (funciona no foot, xterm e TTY com gpm)
    mousemask(ALL_MOUSE_EVENTS, NULL);

    start_color();
    // Paleta aproximada da sua captura de tela
    init_pair(COR_DESKTOP, COLOR_WHITE, COLOR_CYAN);
    init_pair(COR_BARRA,   COLOR_BLACK, COLOR_WHITE);
    init_pair(COR_JANELA,  COLOR_BLACK, COLOR_WHITE);
    init_pair(COR_SOMBRA,  COLOR_BLACK, COLOR_BLACK);

    int menu_aberto = 0;
    int ch;
    MEVENT evento;

    while (1) {
        desenhar_desktop(menu_aberto);
        refresh();

        ch = getch();
        if (ch == 'q' || ch == 'Q') {
            break;
        } else if (ch == '+' || ch == ' ') {
            menu_aberto = !menu_aberto; // Abre/fecha menu pelo teclado
        } else if (ch == KEY_MOUSE) {
            if (getmouse(&evento) == OK) {
                int max_y, max_x;
                getmaxyx(stdscr, max_y, max_x);
                // Verifica clique no '+' no canto inferior esquerdo
                if (evento.y == max_y - 1 && evento.x <= 2) {
                    menu_aberto = !menu_aberto;
                }
            }
        }
    }

    endwin();
    return 0;
}

