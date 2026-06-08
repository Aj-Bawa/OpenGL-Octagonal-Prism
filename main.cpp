#include <GL/glut.h>
#include <cmath>

float angle = 0.0f;
const int SIDES = 8;
const float PI = 3.14159265f;
const float HEIGHT = 1.5f;
const float RADIUS = 1.0f;

// 8 distinct colors for the side faces
float colors[8][3] = {
    {0.05f, 0.05f, 0.05f},  // near black
    {0.2f,  0.2f,  0.2f},   // dark grey
    {0.35f, 0.35f, 0.35f},  // medium dark grey
    {0.5f,  0.5f,  0.5f},   // medium grey
    {0.65f, 0.65f, 0.65f},  // medium light grey
    {0.75f, 0.75f, 0.75f},  // light grey
    {0.88f, 0.88f, 0.88f},  // near white
    {1.0f,  1.0f,  1.0f},   // white
};

void drawOctagonalPrism() {
    // Draw side faces
    for (int i = 0; i < SIDES; i++) {
        float a1 = (2 * PI * i) / SIDES;
        float a2 = (2 * PI * (i + 1)) / SIDES;

        float x1 = RADIUS * cos(a1);
        float z1 = RADIUS * sin(a1);
        float x2 = RADIUS * cos(a2);
        float z2 = RADIUS * sin(a2);

        // Colored face
        glColor3fv(colors[i]);
        glBegin(GL_QUADS);
        glVertex3f(x1, -HEIGHT / 2, z1);
        glVertex3f(x2, -HEIGHT / 2, z2);
        glVertex3f(x2, HEIGHT / 2, z2);
        glVertex3f(x1, HEIGHT / 2, z1);
        glEnd();

        // Dark outline
        glColor3f(0.1f, 0.1f, 0.1f);
        glBegin(GL_LINE_LOOP);
        glVertex3f(x1, -HEIGHT / 2, z1);
        glVertex3f(x2, -HEIGHT / 2, z2);
        glVertex3f(x2, HEIGHT / 2, z2);
        glVertex3f(x1, HEIGHT / 2, z1);
        glEnd();
    }

    // Draw top cap
    glColor3f(0.9f, 0.9f, 0.9f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < SIDES; i++) {
        float a = (2 * PI * i) / SIDES;
        glVertex3f(RADIUS * cos(a), HEIGHT / 2, RADIUS * sin(a));
    }
    glEnd();

    // Draw bottom cap
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_POLYGON);
    for (int i = SIDES - 1; i >= 0; i--) {
        float a = (2 * PI * i) / SIDES;
        glVertex3f(RADIUS * cos(a), -HEIGHT / 2, RADIUS * sin(a));
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera position
    gluLookAt(3.0, 2.0, 4.0,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0);

    // Rotate on Y axis
    glRotatef(angle, 0.0f, 1.0f, 0.0f);

    drawOctagonalPrism();

    glutSwapBuffers();
}

void timer(int value) {
    angle += 1.0f;
    if (angle > 360.0f) angle -= 360.0f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60fps
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'q' || key == 'Q' || key == 27) // ESC
        exit(0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Rotating Octagonal Prism");

    glEnable(GL_DEPTH_TEST);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // white background

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}