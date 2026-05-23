#include<iostream>
#include<GL/glut.h>
#include<math.h>
#include<ctime>
#define PI (2*acos(0.0))

float radius = 50.0f;
float hour = 0.0f;
float minute = 0.0f;
float second = 0.0f;
void drawClockFace(float radius)
{
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++)
    {
        float angle = i * PI / 180.0f;
        glVertex3f(radius * cos(angle), radius * sin(angle), 0.0f);
    }
    glEnd();
    // glBegin(GL_LINE_LOOP);
    // for (int i = 0; i < 360; i++)
    // {
    //     float angle = i * PI / 180.0f; // 30 degrees for each hour
    //     glVertex3f((radius - 5) * cos(angle), (radius - 5) * sin(angle), 0.0f);
    // }
    // glEnd();
    glBegin(GL_LINES);
    for (int i=0;i<60;i++)
    {
        float angle = i * PI / 30.0f; // 30 degrees for each hour
        glVertex3f(radius * cos(angle), radius * sin(angle), 0.0f);
        glVertex3f((radius - 5) * cos(angle), (radius - 5) * sin(angle), 0.0f);
    }
    glEnd();
    glBegin(GL_LINES);
    for (int i = 0; i < 12; i++)
    {
        float angle = i * PI / 6.0f; // 30 degrees for each hour
        glVertex3f(radius * cos(angle), radius * sin(angle), 0.0f);
        glVertex3f((radius - 10) * cos(angle), (radius - 10) * sin(angle), 0.0f);
    }
    glEnd();
}
void drawClockHands(int hour, int minute, int second)
{
    // Compute angles (in radians)
    float hourAngle = -( (hour % 12 + minute / 60.0f) * 30.0f - 90.0f ) * PI / 180.0f;
    float minuteAngle = -( (minute + second / 60.0f) * 6.0f - 90.0f ) * PI / 180.0f;
    float secondAngle = -( second * 6.0f - 90.0f ) * PI / 180.0f;

    // Draw hour hand
    glColor3f(1, 0, 0); // Red color
    glBegin(GL_LINES);
    glVertex3f(0, 0, 0);
    glVertex3f(radius * 0.5f * cos(hourAngle),
               radius * 0.5f * sin(hourAngle), 0.0f);
    glEnd();

    // Draw minute hand
    glColor3f(0, 1, 0); // Green color
    glBegin(GL_LINES);
    glVertex3f(0, 0, 0);
    glVertex3f(radius * 0.75f * cos(minuteAngle),
               radius * 0.75f * sin(minuteAngle), 0.0f);
    glEnd();

    // Draw second hand
    glColor3f(0, 0, 1); // Blue color
    glBegin(GL_LINES);
    glVertex3f(0, 0, 0);
    glVertex3f(radius * 0.9f * cos(secondAngle),
               radius * 0.9f * sin(secondAngle), 0.0f);
    glEnd();
}

void idle()
{
    glutPostRedisplay(); // Redraw the scene
}
void display()
{
    // Clear screen and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Set up MODELVIEW matrix
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Camera position (eyeX, eyeY, eyeZ), lookAt (centerX, centerY, centerZ), up vector
    gluLookAt(0, 0, 50,    // eye position
              0, 0, 0,     // center to look at
              0, 1, 0);    // up vector
    drawClockFace(radius);
    //glRotatef(-90, 0, 0, 1); // Rotate to make the clock face horizontal
    // Get the current time
    time_t t = time(0); // Get current time
    struct tm* now = localtime(&t);
    hour = now->tm_hour;
    minute = now->tm_min;
    second = now->tm_sec;
    // Draw the clock hands
    drawClockHands(hour,minute,second);
    // Swap buffers for double buffering
    glutSwapBuffers();
}
void init()
{
    glClearColor(0, 0, 0, 0);

    // Set up the projection matrix
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Perspective projection (FOV, aspect ratio, near, far)
    gluPerspective(100.0, 1.0, 2.0, 1000.0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("3D Square");

    glEnable(GL_DEPTH_TEST);  // Enable depth buffer

    glutDisplayFunc(display);
    glutIdleFunc(idle);
    init();
    glutMainLoop();

    return 0;
}
