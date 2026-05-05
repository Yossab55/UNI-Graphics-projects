#include <GL/freeglut.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI 3.14159265f

int grid[3][3] = {0};
int turn   = 1;   /* 1 = X, 2 = O */
int winner = 0;
int moves  = 0;

int checkWin() {
    for (int i = 0; i < 3; i++) {
        if (grid[i][0] && grid[i][0]==grid[i][1] && grid[i][1]==grid[i][2]) return grid[i][0];
        if (grid[0][i] && grid[0][i]==grid[1][i] && grid[1][i]==grid[2][i]) return grid[0][i];
    }
    if (grid[0][0] && grid[0][0]==grid[1][1] && grid[1][1]==grid[2][2]) return grid[0][0];
    if (grid[0][2] && grid[0][2]==grid[1][1] && grid[1][1]==grid[2][0]) return grid[0][2];
    return 0;
}

void drawRoundedRect(float cx, float cy, float hw, float hh, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    int segs = 16;
    float corners[4][2] = {
        { cx+hw-r, cy+hh-r },
        { cx-hw+r, cy+hh-r },
        { cx-hw+r, cy-hh+r },
        { cx+hw-r, cy-hh+r }
    };
    float startAngle[4] = { 0, PI/2.0f, PI, 3*PI/2.0f };
    for (int c = 0; c < 4; c++) {
        for (int s = 0; s <= segs; s++) {
            float a = startAngle[c] + s * (PI/2.0f) / segs;
            glVertex2f(corners[c][0] + cosf(a)*r, corners[c][1] + sinf(a)*r);
        }
    }

    glVertex2f(corners[0][0] + cosf(startAngle[0])*r, corners[0][1] + sinf(startAngle[0])*r);
    glEnd();
}

void glowRoundedRect(float cx, float cy, float hw, float hh, float r,
                     float gr, float gg, float gb) {
    /* outer glow layers */
    for (int g = 4; g >= 1; g--) {
        float spread = g * 0.8f;
        glColor4f(gr, gg, gb, 0.04f * (5-g));
        drawRoundedRect(cx, cy, hw+spread, hh+spread, r+spread*0.5f);
    }
    /* solid cell */
    glColor4f(gr*0.25f, gg*0.25f, gb*0.25f, 1.0f);
    drawRoundedRect(cx, cy, hw, hh, r);
}

/* ------------------------------------------------------------------ draw X */
void drawX(float cx, float cy) {
    float arm = 7.5f;
    float lw  = 2.8f;

    float passes[5][4] = {
        /* R      G      B     alpha   */
        { 0.4f, 0.6f, 1.0f,  0.10f },
        { 0.5f, 0.7f, 1.0f,  0.20f },
        { 0.7f, 0.85f,1.0f,  0.35f },
        { 0.9f, 0.95f,1.0f,  0.60f },
        { 1.0f, 1.0f, 1.0f,  1.00f },
    };
    float widths[5] = { 6.5f, 5.0f, 3.8f, 2.8f, 1.5f };

    for (int p = 0; p < 5; p++) {
        glColor4f(passes[p][0], passes[p][1], passes[p][2], passes[p][3]);
        glLineWidth(widths[p]);
        glBegin(GL_LINES);
        glVertex2f(cx - arm, cy - arm);  glVertex2f(cx + arm, cy + arm);
        glVertex2f(cx - arm, cy + arm);  glVertex2f(cx + arm, cy - arm);
        glEnd();
    }
    (void)lw;
}

/* ------------------------------------------------------------------ draw O */
void drawO(float cx, float cy) {
    float R    = 7.5f;
    int   segs = 80;

    /* Pink-red neon O */
    float passes[5][4] = {
        { 1.0f, 0.2f, 0.4f,  0.08f },
        { 1.0f, 0.3f, 0.5f,  0.18f },
        { 1.0f, 0.4f, 0.6f,  0.35f },
        { 1.0f, 0.6f, 0.7f,  0.65f },
        { 1.0f, 0.9f, 0.95f, 1.00f },
    };
    float widths[5] = { 8.0f, 6.0f, 4.5f, 3.0f, 1.5f };

    for (int p = 0; p < 5; p++) {
        glColor4f(passes[p][0], passes[p][1], passes[p][2], passes[p][3]);
        glLineWidth(widths[p]);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < segs; i++) {
            float a = i * 2.0f * PI / segs;
            glVertex2f(cx + cosf(a)*R, cy + sinf(a)*R);
        }
        glEnd();
    }
}


void drawText(float x, float y, const char* str) {
    glRasterPos2f(x, y);
    while (*str) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *str++);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float cx = (c - 1) * 22.0f;
            float cy = (1 - r) * 22.0f;

            float gr, gg, gb;
            if (grid[r][c] == 1) {
                gr = 0.3f; gg = 0.5f; gb = 1.0f;   /* blue for X */
            } else if (grid[r][c] == 2) {
                gr = 1.0f; gg = 0.2f; gb = 0.5f;   /* pink for O */
            } else {
                gr = 0.45f; gg = 0.1f; gb = 0.7f;  /* purple empty */
            }

            glowRoundedRect(cx, cy, 9.5f, 9.5f, 1.8f, gr, gg, gb);
        }
    }

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float cx = (c - 1) * 22.0f;
            float cy = (1 - r) * 22.0f;
            if (grid[r][c] == 1) drawX(cx, cy);
            if (grid[r][c] == 2) drawO(cx, cy);
        }
    }


    if (winner == 1) {
        glColor3f(0.7f, 0.9f, 1.0f);
        drawText(-12, -38, "X  WINS !     Click to restart");
    } else if (winner == 2) {
        glColor3f(1.0f, 0.6f, 0.8f);
        drawText(-12, -38, "O  WINS !     Click to restart");
    } else if (moves == 9) {
        glColor3f(0.9f, 0.9f, 0.9f);
        drawText(-10, -38, "DRAW !        Click to restart");
    } else {
        if (turn == 1) { glColor3f(0.7f, 0.9f, 1.0f);  drawText(-8, -38, "X's  turn"); }
        else           { glColor3f(1.0f, 0.6f, 0.8f);  drawText(-8, -38, "O's  turn"); }
    }

    glutSwapBuffers();
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;

    if (winner || moves == 9) {
        memset(grid, 0, sizeof(grid));
        winner = 0; moves = 0; turn = 1;
        glutPostRedisplay();
        return;
    }

    int winW = glutGet(GLUT_WINDOW_WIDTH);
    int winH = glutGet(GLUT_WINDOW_HEIGHT);

    float ox = -33.0f + (float)x / winW * 66.0f;
    float oy =  33.0f - (float)y / winH * 75.0f;

    int col = -1, row = -1;
    float cellCentres[3] = { -22.0f, 0.0f, 22.0f };
    float half = 9.5f;

    for (int i = 0; i < 3; i++) {
        if (ox >= cellCentres[i] - half && ox <= cellCentres[i] + half) col = i;
    }

    float rowCentresY[3] = { 22.0f, 0.0f, -22.0f };
    for (int i = 0; i < 3; i++) {
        if (oy >= rowCentresY[i] - half && oy <= rowCentresY[i] + half) row = i;
    }

    if (col < 0 || row < 0) return;
    if (grid[row][col] != 0) return;

    grid[row][col] = turn;
    moves++;
    winner = checkWin();
    if (!winner) turn = (turn == 1) ? 2 : 1;
    glutPostRedisplay();
}

void init() {
    glClearColor(0.10f, 0.04f, 0.18f, 1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-33, 33, -42, 33, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

/* ------------------------------------------------------------------ main */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(540, 580);
    glutCreateWindow("Neon XO");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
