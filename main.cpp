#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265f
#define DEG2RAD (PI / 180.0f)
#define NUM_STARS 500
#define NUM_PLANETS 8
#define SUN_RADIUS 3.0f

typedef struct {
    float radius;
    float orbitRadius;
    float orbitSpeed;
    float spinSpeed;
    float tilt;
    float color[3];
    float shininess;
    float orbitAngle;
    float spinAngle;
} Planet;

Planet planets[NUM_PLANETS] = {
    { 0.40f,  6.0f, 8.00f,  20.0f,   0.03f, {0.62f, 0.58f, 0.52f},  5.0f, 0.0f, 0.0f },
    { 0.70f,  8.5f, 6.00f,  -5.0f, 177.00f, {0.92f, 0.78f, 0.42f}, 20.0f, 0.0f, 0.0f },
    { 0.75f, 11.0f, 4.50f,  60.0f,  23.50f, {0.15f, 0.38f, 0.72f}, 40.0f, 0.0f, 0.0f },
    { 0.55f, 14.0f, 3.50f,  55.0f,  25.20f, {0.78f, 0.32f, 0.18f}, 10.0f, 0.0f, 0.0f },
    { 1.60f, 19.5f, 2.00f, 120.0f,   3.10f, {0.82f, 0.68f, 0.48f}, 30.0f, 0.0f, 0.0f },
    { 1.35f, 25.0f, 1.50f, 100.0f,  26.70f, {0.90f, 0.82f, 0.58f}, 25.0f, 0.0f, 0.0f },
    { 0.90f, 31.0f, 1.00f,  80.0f,  97.80f, {0.55f, 0.82f, 0.88f}, 35.0f, 0.0f, 0.0f },
    { 0.87f, 37.0f, 0.80f,  75.0f,  28.30f, {0.20f, 0.32f, 0.78f}, 35.0f, 0.0f, 0.0f }
};

float resetOrbitAngles[NUM_PLANETS] = { 0.0f, 45.0f, 90.0f, 135.0f, 180.0f, 225.0f, 270.0f, 315.0f };

float starX[NUM_STARS];
float starY[NUM_STARS];
float starZ[NUM_STARS];

int paused = 0;
float camAngleX = 20.0f;
float camAngleY = 0.0f;
float camDistance = 90.0f;
int dragging = 0;
int lastMouseX = 0;
int lastMouseY = 0;

void initStars(void) {
    int i;
    srand(1234);
    for (i = 0; i < NUM_STARS; i++) {
        float theta = (rand() / (float)RAND_MAX) * 2.0f * PI;
        float phi = acosf(2.0f * (rand() / (float)RAND_MAX) - 1.0f);
        float r = 150.0f + (rand() / (float)RAND_MAX) * 50.0f;
        starX[i] = r * sinf(phi) * cosf(theta);
        starY[i] = r * cosf(phi);
        starZ[i] = r * sinf(phi) * sinf(theta);
    }
}

void resetScene(void) {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        planets[i].orbitAngle = resetOrbitAngles[i];
        planets[i].spinAngle = 0.0f;
    }
    camAngleX = 20.0f;
    camAngleY = 0.0f;
    camDistance = 90.0f;
    paused = 0;
}

void init(void) {
    GLfloat ambientLight[]  = { 0.08f, 0.08f, 0.10f, 1.0f };
    GLfloat diffuseLight[]  = { 1.00f, 1.00f, 0.95f, 1.0f };
    GLfloat specularLight[] = { 1.00f, 1.00f, 1.00f, 1.0f };
    GLfloat globalAmbient[] = { 0.03f, 0.03f, 0.04f, 1.0f };

    glClearColor(0.0f, 0.0f, 0.02f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glShadeModel(GL_SMOOTH);

    glLightfv(GL_LIGHT0, GL_AMBIENT,  ambientLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  diffuseLight);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specularLight);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    initStars();
    resetScene();
}

void drawStars(void) {
    int i;
    glDisable(GL_LIGHTING);
    glPointSize(1.5f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POINTS);
    for (i = 0; i < NUM_STARS; i++) {
        glVertex3f(starX[i], starY[i], starZ[i]);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawSun(void) {
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 0.85f, 0.20f);
    glutSolidSphere(SUN_RADIUS, 40, 40);
    glEnable(GL_LIGHTING);
}

void drawPlanet(int i) {
    Planet* p = &planets[i];

    GLfloat matAmbient[]   = { p->color[0] * 0.20f, p->color[1] * 0.20f, p->color[2] * 0.20f, 1.0f };
    GLfloat matDiffuse[]   = { p->color[0], p->color[1], p->color[2], 1.0f };
    GLfloat matSpecular[]  = { 0.40f, 0.40f, 0.40f, 1.0f };
    GLfloat matShininess[] = { p->shininess };

    glMaterialfv(GL_FRONT, GL_AMBIENT,   matAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,   matDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR,  matSpecular);
    glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);

    glPushMatrix();
    glRotatef(p->orbitAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(p->orbitRadius, 0.0f, 0.0f);
    glRotatef(p->tilt, 0.0f, 0.0f, 1.0f);
    glRotatef(p->spinAngle, 0.0f, 1.0f, 0.0f);
    glutSolidSphere(p->radius, 32, 32);
    glPopMatrix();
}

void display(void) {
    float radX, radY, camX, camY, camZ;
    GLfloat lightPos[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    int i;

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    radX = camAngleX * DEG2RAD;
    radY = camAngleY * DEG2RAD;
    camX = camDistance * cosf(radX) * sinf(radY);
    camY = camDistance * sinf(radX);
    camZ = camDistance * cosf(radX) * cosf(radY);
    gluLookAt(camX, camY, camZ, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    drawStars();
    drawSun();

    for (i = 0; i < NUM_PLANETS; i++) {
        drawPlanet(i);
    }

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (float)w / (float)h, 0.5, 600.0);
    glMatrixMode(GL_MODELVIEW);
}

void timer(int value) {
    int i;
    (void)value;
    if (!paused) {
        for (i = 0; i < NUM_PLANETS; i++) {
            planets[i].orbitAngle += planets[i].orbitSpeed * 0.08f;
            planets[i].spinAngle  += planets[i].spinSpeed  * 0.08f;
            if (planets[i].orbitAngle > 360.0f) planets[i].orbitAngle -= 360.0f;
            if (planets[i].orbitAngle < 0.0f)   planets[i].orbitAngle += 360.0f;
            if (planets[i].spinAngle  > 360.0f) planets[i].spinAngle  -= 360.0f;
            if (planets[i].spinAngle  < 0.0f)   planets[i].spinAngle  += 360.0f;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;
    switch (key) {
    case ' ':
        paused = !paused;
        break;
    case 'r':
    case 'R':
        resetScene();
        break;
    case 27:
        exit(0);
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_MIDDLE_BUTTON) {
        if (state == GLUT_DOWN) {
            dragging = 1;
            lastMouseX = x;
            lastMouseY = y;
        } else {
            dragging = 0;
        }
    }
    if (state == GLUT_DOWN) {
        if (button == 3) {
            camDistance -= 4.0f;
            if (camDistance < 6.0f) camDistance = 6.0f;
            glutPostRedisplay();
        } else if (button == 4) {
            camDistance += 4.0f;
            if (camDistance > 250.0f) camDistance = 250.0f;
            glutPostRedisplay();
        }
    }
}

void motion(int x, int y) {
    int dx, dy;
    if (!dragging) return;
    dx = x - lastMouseX;
    dy = y - lastMouseY;
    camAngleY -= dx * 0.5f;
    camAngleX -= dy * 0.5f;
    if (camAngleX > 85.0f)  camAngleX = 85.0f;
    if (camAngleX < -85.0f) camAngleX = -85.0f;
    lastMouseX = x;
    lastMouseY = y;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Solar System");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();

    return 0;
}
