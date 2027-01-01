// Rhodium: a car made of symbols drives up a wasteland, in a plain black console window.
//
// NOT the original code. The original was written in 2017, in the first year at university,
// just after learning C++. This is a reenactment, rebuilt from memory.

#include <windows.h>
#include <conio.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

const int FIELD = 64;                    // the inner grid is 64 x 64
const int WIDTH = FIELD + 2;             // with the double frame
const int PANEL = 9;                     // the small frame under it: speed and gears
const int HEIGHT = FIELD + 2 + PANEL;

const int ROCKS = 40;
const int STRIPS = 14;

// code page 437 symbols
const char LIGHT = '\xB0';               // light shade
const char ROCK1 = '\xB1';
const char ROCK2 = '\xB2';

const char* CAR[] = {
    "/^\\",
    "|#|",
    "|H|",
    "|_|",
};
const int CAR_W = 3;
const int CAR_H = 4;
const int CAR_Y = FIELD - CAR_H - 3;

struct Rock  { bool on; int x, y, w, h; };
struct Strip { int x, y; };

char screen[HEIGHT][WIDTH];
char ground[FIELD][FIELD];               // noise of dots
Rock rocks[ROCKS];
Strip strips[STRIPS];

int carX;
int gear;                                // 0 is neutral
int stickX, stickY;                      // where the gear stick is in its gate
float speed;                             // rows per second
float scroll;                            // parts of a row not moved yet
int distance;
int nextRock;
bool crashed;

char dot()
{
    int r = rand() % 100;
    if (r < 5) return '.';
    if (r < 7) return '\xFA';            // middle dot
    if (r < 8) return ',';
    return ' ';
}

void restart()
{
    for (int y = 0; y < FIELD; y++)
        for (int x = 0; x < FIELD; x++)
            ground[y][x] = dot();
    for (int i = 0; i < ROCKS; i++) rocks[i].on = false;
    for (int i = 0; i < STRIPS; i++) {
        strips[i].x = rand() % FIELD;
        strips[i].y = rand() % FIELD;
    }
    carX = FIELD / 2 - CAR_W / 2;
    gear = 0;
    stickX = stickY = 1;
    speed = 0;
    scroll = 0;
    distance = 0;
    nextRock = 12;
    crashed = false;
}

void newRock()
{
    for (int i = 0; i < ROCKS; i++) {
        if (rocks[i].on) continue;
        rocks[i].on = true;
        rocks[i].w = 2 + rand() % 4;
        rocks[i].h = 1 + rand() % 3;
        rocks[i].x = rand() % (FIELD - rocks[i].w);
        rocks[i].y = -rocks[i].h;
        return;
    }
}

bool hit()
{
    for (int i = 0; i < ROCKS; i++) {
        Rock& r = rocks[i];
        if (!r.on) continue;
        if (r.x < carX + CAR_W && carX < r.x + r.w && r.y < CAR_Y + CAR_H && CAR_Y < r.y + r.h)
            return true;
    }
    return false;
}

// everything on the ground slides one row down
void step()
{
    memmove(ground[1], ground[0], (FIELD - 1) * FIELD);
    for (int x = 0; x < FIELD; x++) ground[0][x] = dot();

    for (int i = 0; i < STRIPS; i++)
        if (++strips[i].y >= FIELD) {
            strips[i].y = -6;
            strips[i].x = rand() % FIELD;
        }

    for (int i = 0; i < ROCKS; i++)
        if (rocks[i].on && ++rocks[i].y >= FIELD)
            rocks[i].on = false;

    if (--nextRock <= 0) {
        newRock();
        nextRock = 3 + rand() % 7;
    }

    distance++;
    if (hit()) crashed = true;
}

void update(float seconds)
{
    if (crashed) return;

    const float TOP[6] = { 0, 7, 13, 21, 30, 42 };   // rows per second in each gear
    float target = TOP[gear];
    float change = (target > speed ? 9.0f : 14.0f) * seconds;
    if (speed < target) speed = (speed + change > target) ? target : speed + change;
    else                speed = (speed - change < target) ? target : speed - change;

    scroll += speed * seconds;
    while (scroll >= 1 && !crashed) {
        scroll -= 1;
        step();
    }
}

// The gear stick goes one step at a time along the lines of its gate:
// sideways on the neutral line, up or down into a gear.
void moveStick(int dx, int dy)
{
    const int GATE[3][3] = {
        { 1, 3,  5 },
        { 0, 0,  0 },                    // the neutral line
        { 2, 4, -1 },                    // nothing under 5
    };
    int x = stickX + dx, y = stickY + dy;
    if (dx && stickY != 1) return;
    if (x < 0 || x > 2 || y < 0 || y > 2 || GATE[y][x] < 0) return;
    stickX = x;
    stickY = y;
    gear = GATE[y][x];
}

void steer(int dx)
{
    if (crashed) return;
    carX += dx;
    if (carX < 0) carX = 0;
    if (carX > FIELD - CAR_W) carX = FIELD - CAR_W;
    if (hit()) crashed = true;
}

bool input()
{
    while (_kbhit()) {
        int c = _getch();
        if (c == 0 || c == 0xE0) {
            int k = _getch();
            if (c == 0xE0) {             // arrow keys: steer
                if (k == 75) steer(-2);
                if (k == 77) steer(2);
            } else {                     // numpad with NumLock off: gear stick
                if (k == 75) moveStick(-1, 0);
                if (k == 77) moveStick(1, 0);
                if (k == 72) moveStick(0, -1);
                if (k == 80) moveStick(0, 1);
            }
            continue;
        }
        if (c == 27) return false;       // Esc
        if (c == '4') moveStick(-1, 0);
        if (c == '6') moveStick(1, 0);
        if (c == '8') moveStick(0, -1);
        if (c == '2') moveStick(0, 1);
        if (c == 'a' || c == 'A') steer(-2);
        if (c == 'd' || c == 'D') steer(2);
        if (c == ' ' && crashed) restart();
    }
    return true;
}

void put(int x, int y, char c)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) screen[y][x] = c;
}

void text(int x, int y, const char* s)
{
    while (*s) put(x++, y, *s++);
}

// a frame of double lines
void frame(int x, int y, int w, int h)
{
    for (int i = 1; i < w - 1; i++) {
        put(x + i, y, '\xCD');
        put(x + i, y + h - 1, '\xCD');
    }
    for (int i = 1; i < h - 1; i++) {
        put(x, y + i, '\xBA');
        put(x + w - 1, y + i, '\xBA');
    }
    put(x, y, '\xC9');
    put(x + w - 1, y, '\xBB');
    put(x, y + h - 1, '\xC8');
    put(x + w - 1, y + h - 1, '\xBC');
}

// a thing on the field, which starts inside the frame
void field(int x, int y, char c)
{
    if (x >= 0 && x < FIELD && y >= 0 && y < FIELD) put(x + 1, y + 1, c);
}

void knob(int x, int y, int g)
{
    char s[4] = { ' ', g ? (char)('0' + g) : 'N', ' ', 0 };
    bool here = g ? g == gear : stickX == 1 && stickY == 1;
    if (here) { s[0] = '['; s[2] = ']'; }
    text(x - 1, y, s);
}

void draw()
{
    memset(screen, ' ', sizeof(screen));
    frame(0, 0, WIDTH, FIELD + 2);

    for (int y = 0; y < FIELD; y++)
        for (int x = 0; x < FIELD; x++)
            field(x, y, ground[y][x]);

    for (int i = 0; i < STRIPS; i++)
        for (int j = 0; j < 6; j++)
            field(strips[i].x, strips[i].y + j, LIGHT);

    for (int i = 0; i < ROCKS; i++) {
        Rock& r = rocks[i];
        if (!r.on) continue;
        for (int y = 0; y < r.h; y++)
            for (int x = 0; x < r.w; x++) {
                bool corner = r.h > 1 && (x == 0 || x == r.w - 1) && (y == 0 || y == r.h - 1);
                field(r.x + x, r.y + y, corner ? ROCK1 : ROCK2);
            }
    }

    for (int y = 0; y < CAR_H; y++)
        for (int x = 0; x < CAR_W; x++)
            if (CAR[y][x] != ' ') field(carX + x, CAR_Y + y, CAR[y][x]);

    if (crashed) {
        frame(19, 28, 28, 5);
        text(20, 29, "                          ");
        text(20, 30, "   CRASH!  SPACE: again   ");
        text(20, 31, "                          ");
    }

    // the small frame under the field
    int top = FIELD + 2;
    frame(0, top, WIDTH, PANEL);

    char line[32];
    sprintf(line, "SPEED  %3d km/h", (int)(speed * 5));
    text(4, top + 2, line);
    sprintf(line, "DISTANCE %d m", distance);
    text(4, top + 4, line);

    // the gear pattern
    knob(34, top + 1, 1); knob(39, top + 1, 3); knob(44, top + 1, 5);
    put(34, top + 2, '\xB3'); put(39, top + 2, '\xB3'); put(44, top + 2, '\xB3');
    for (int x = 34; x <= 44; x++) put(x, top + 3, '\xC4');
    put(34, top + 3, '\xC3'); put(44, top + 3, '\xD9');
    knob(39, top + 3, 0);
    put(34, top + 4, '\xB3'); put(39, top + 4, '\xB3');
    knob(34, top + 5, 2); knob(39, top + 5, 4);
    if (stickY == 1 && stickX != 1) text(33 + stickX * 5, top + 3, "[\xFE]");
}

void show()
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    for (int y = 0; y < HEIGHT; y++) {
        COORD at = { 0, (SHORT)y };
        DWORD n;
        WriteConsoleOutputCharacterA(out, screen[y], WIDTH, at, &n);
    }
}

void openWindow()
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleOutputCP(437);
    SetConsoleTitleA("Rhodium");

    // the old 8x8 font, so that the cells are square and the whole field fits
    CONSOLE_FONT_INFOEX font = { sizeof(font) };
    font.dwFontSize.X = 8;
    font.dwFontSize.Y = 8;
    wcscpy(font.FaceName, L"Terminal");
    SetCurrentConsoleFontEx(out, FALSE, &font);

    SMALL_RECT tiny = { 0, 0, 0, 0 };
    SetConsoleWindowInfo(out, TRUE, &tiny);
    COORD size = { WIDTH, HEIGHT };
    SetConsoleScreenBufferSize(out, size);
    SMALL_RECT whole = { 0, 0, WIDTH - 1, HEIGHT - 1 };
    SetConsoleWindowInfo(out, TRUE, &whole);

    CONSOLE_CURSOR_INFO cursor = { 1, FALSE };
    SetConsoleCursorInfo(out, &cursor);
}

int main()
{
    srand((unsigned)time(0));
    openWindow();
    restart();

    ULONGLONG before = GetTickCount64();
    while (input()) {
        ULONGLONG now = GetTickCount64();
        update((now - before) / 1000.0f);
        before = now;
        draw();
        show();
        Sleep(30);
    }
    return 0;
}
