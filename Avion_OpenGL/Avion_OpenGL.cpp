#include <GL/freeglut.h>
#include <cmath>

// Ventana
int ww = 800, wh = 600;

// Movimiento
float tx = 400, ty = 300;
float angle = 0.0f;
float speed = 2.0f;

// Teclas
bool keys[256] = { false };

// ================= TRANSFORM =================
void transformar(float& x, float& y) {
    float xr = x * cos(angle) - y * sin(angle);
    float yr = x * sin(angle) + y * cos(angle);

    x = xr + tx;
    y = yr + ty;
}

// ================= VERTEX =================
void vertex(float x, float y) {
    transformar(x, y);
    glVertex2f(x, y);
}

// ================= AVIÓN =================
void draw_plane() {

    // ===== CUERPO =====
    glColor3f(0.85f, 0.85f, 0.9f);
    glBegin(GL_POLYGON);
    vertex(-60, -10);
    vertex(60, -10);
    vertex(80, 0);
    vertex(60, 10);
    vertex(-60, 10);
    glEnd();

    // ===== ALAS =====
    glColor3f(0.7f, 0.7f, 0.75f);

    glBegin(GL_POLYGON);
    vertex(-20, 0);
    vertex(10, 40);
    vertex(50, 0);
    glEnd();

    glBegin(GL_POLYGON);
    vertex(-20, 0);
    vertex(10, -40);
    vertex(50, 0);
    glEnd();

    // ===== COLA =====
    glBegin(GL_POLYGON);
    vertex(-60, 0);
    vertex(-90, 20);
    vertex(-70, 0);
    glEnd();

    glBegin(GL_POLYGON);
    vertex(-60, 0);
    vertex(-90, -20);
    vertex(-70, 0);
    glEnd();

    // ===== CABINA =====
    glColor3f(0.2f, 0.4f, 0.8f);

    glBegin(GL_POLYGON);
    vertex(10, 0);
    vertex(0, 15);
    vertex(-10, 0);
    glEnd();

    // ===== CONTORNO =====
    glColor3f(0.1f, 0.1f, 0.1f);

    glLineWidth(2);

    glBegin(GL_LINE_LOOP);
    vertex(-60, -10);
    vertex(60, -10);
    vertex(80, 0);
    vertex(60, 10);
    vertex(-60, 10);
    glEnd();
}

// ================= UPDATE =================
void update(int v) {

    // Movimiento hacia adelante
    tx += cos(angle) * speed;
    ty += sin(angle) * speed;

    // Rotación
    if (keys['a']) angle -= 0.05f;
    if (keys['d']) angle += 0.05f;

    // Velocidad
    if (keys['w']) speed += 0.1f;
    if (keys['s']) speed -= 0.1f;

    if (speed < 0)
        speed = 0;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// ================= DISPLAY =================
void display() {

    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    draw_plane();

    glutSwapBuffers();
}

// ================= INPUT =================
void keyDown(unsigned char key, int x, int y) {
    keys[key] = true;
}

void keyUp(unsigned char key, int x, int y) {
    keys[key] = false;
}

// ================= INIT =================
void init() {

    glViewport(0, 0, ww, wh);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, ww, 0, wh);

    glMatrixMode(GL_MODELVIEW);
}

// ================= MAIN =================
int main(int argc, char** argv) {

    glutInit(&argc, argv);

    // DOBLE BUFFER
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(ww, wh);
    glutCreateWindow("Avion 2D");

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);

    glutTimerFunc(0, update, 0);

    glutMainLoop();

    return 0;
}