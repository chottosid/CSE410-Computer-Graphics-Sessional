#include<iostream>
#include<GL/glut.h>
#include<math.h>
#include<ctime>
#include "Vector3D.h"
#include "CameraController.h"
#define PI (2*acos(0.0))
#define DIMENSION 10
#define LENGTH 10.0f
#define GRAVITYY 9.8f
#define RESTITUTION 0.8f
#define mu 0.2f


Camera camera(Vector3D(0, 10, 10), Vector3D(0, 0, 0), Vector3D(0, 0, 1));

Vector3D ball_position(0, 0, 20);
Vector3D ball_velocity(0, 0, 0);
Vector3D ball_angular_velocity(0, 0, 0);
Vector3D ball_rotation(0, 0, 0); 
double ball_mass = 10.0f;
double ball_radius = 5.0f;
double ball_damping = RESTITUTION;
double prevTime = 0;
double initial_speed = 30.0f;
bool simulation_running = true;
bool show_velocity_arrow = true;
double rolling_friction = 0.05f;
void drawCheckboard()
{
    float halfLen = LENGTH*DIMENSION / 2.0f;
    float step = DIMENSION;
    
    glBegin(GL_QUADS);
    for (int i = 0; i < DIMENSION; ++i) {
        for (int j = 0; j < DIMENSION; ++j) {
            if ((i + j) % 2 == 0) {
                glColor3f(1.0f, 1.0f, 1.0f);
            } else {
                glColor3f(0.0f, 0.0f, 0.0f);
            }
            glVertex3f(-halfLen + i * step, -halfLen + j * step, 0.0f);
            glVertex3f(-halfLen + (i + 1) * step, -halfLen + j * step, 0.0f);
            glVertex3f(-halfLen + (i + 1) * step, -halfLen + (j + 1) * step, 0.0f);
            glVertex3f(-halfLen + i * step, -halfLen + (j + 1) * step, 0.0f);
        }
    }
    glEnd();
}

void drawWalls(){
    double size = DIMENSION*LENGTH/2;
    glBegin(GL_QUADS);
    
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f(size, size, 0);
    glVertex3f(size, -size, 0);
    glVertex3f(size, -size, size);
    glVertex3f(size, size, size);

    glColor3f(0.5f, 0.5f, 0.0f);
    glVertex3f(size, size, 0);
    glVertex3f(-size, size, 0);
    glVertex3f(-size, size, size);
    glVertex3f(size, size, size);

    glColor3f(1.0f, 0.5f, 0.0f);
    glVertex3f(-size, size, 0);
    glVertex3f(-size, -size, 0);
    glVertex3f(-size, -size, size);
    glVertex3f(-size, size, size);

    glColor3f(0.5f, 0.25f, 0.0f);
    glVertex3f(-size, -size, 0);
    glVertex3f(size, -size, 0);
    glVertex3f(size, -size, size);
    glVertex3f(-size, -size, size);

    glColor3f(0.5f, 0.5f, 0.5f);
    glVertex3f(-size, -size, size);
    glVertex3f(size, -size, size);
    glVertex3f(size, size, size);
    glVertex3f(-size, size, size);
    glEnd();
}


void drawBeachBall(float radius)
{
    glPushMatrix();
      glTranslatef(ball_position.x, ball_position.y, ball_position.z);
      
      float rotation_angle = ball_rotation.length() * 180.0f / PI;
      if (rotation_angle > 0.001f) {
          Vector3D rotation_axis = ball_rotation.normalize();
          glRotatef(rotation_angle, rotation_axis.x, rotation_axis.y, rotation_axis.z);
      }

      const int slices = 20;
      const int stacks = 20;
      const int numColors = 6; 
      static const GLfloat colors[numColors][3] = {
          {1.0f, 0.0f, 0.0f},    // red
          {1.0f, 1.0f, 0.0f},    // yellow
          {0.0f, 1.0f, 0.0f},    // green
          {0.0f, 0.0f, 1.0f},    // blue
          {1.0f, 0.5f, 0.0f},    // orange
          {1.0f, 1.0f, 1.0f}     // white
      };

      for (int i = 0; i < stacks; ++i) {
          float phi1 = PI * ( (float)i / stacks - 0.5f );
          float phi2 = PI * ( (float)(i+1) / stacks - 0.5f );
          float z1   = radius * sinf(phi1), r1 = radius * cosf(phi1);
          float z2   = radius * sinf(phi2), r2 = radius * cosf(phi2);

          glBegin(GL_QUAD_STRIP);
            for (int j = 0; j <= slices; ++j) {
                float theta = 2 * PI * j / slices;
                int ci = (j * numColors / slices) % numColors;
                glColor3fv(colors[ci]);
                float x1 = r1 * cosf(theta);
                float y1 = r1 * sinf(theta);
                glNormal3f(x1/radius, y1/radius, z1/radius);
                glVertex3f(x1, y1, z1);

                float x2 = r2 * cosf(theta);
                float y2 = r2 * sinf(theta);
                glNormal3f(x2/radius, y2/radius, z2/radius);
                glVertex3f(x2, y2, z2);
            }
          glEnd();
      }
    glPopMatrix();
}

// Draw velocity direction arrow
void drawVelocityArrow() {
    if (!show_velocity_arrow)
        return;
        
    double velocity_mag = ball_velocity.length();
    if (velocity_mag < 0.001)
        return;
    
    Vector3D vel_dir = ball_velocity.normalize();
    
    Vector3D start = ball_position;
    Vector3D end = start + vel_dir * (ball_radius * 2);
    
    glPushMatrix();
    glLineWidth(3.0);
    glColor3f(1.0, 1.0, 0.0);
    
    glBegin(GL_LINES);
    glVertex3f(start.x, start.y, start.z);
    glVertex3f(end.x, end.y, end.z);
    glEnd();
    
    glTranslatef(end.x, end.y, end.z);
    
    Vector3D default_dir(0, 0, 1);
    Vector3D rotation_axis = default_dir.cross(vel_dir);
    double rotation_angle = acos(default_dir.dot(vel_dir)) * 180.0 / PI;
    
    if (rotation_axis.length() > 0.001) {
        glRotatef(rotation_angle, rotation_axis.x, rotation_axis.y, rotation_axis.z);
    }
    
    glutSolidCone(ball_radius * 0.3, ball_radius, 10, 10);
    
    glPopMatrix();
}

// Reset ball with random position and upward velocity
void resetBall() {
    double size   = DIMENSION * LENGTH / 2;
    double margin = ball_radius * 2;

    ball_position.x = (((double)rand()/RAND_MAX)*2 - 1) * (size - margin);
    ball_position.y = (((double)rand()/RAND_MAX)*2 - 1) * (size - margin);
    ball_position.z = ball_radius + (((double)rand()/RAND_MAX) * (size - margin - ball_radius));

    double azimuth   = ((double)rand()/RAND_MAX) * 2 * PI; 
    // keep elevation between 20° and 45°
    double minElev   = 20.0 * PI/180.0;
    double maxElev   = 45.0 * PI/180.0;
    double elevation = minElev + ((double)rand()/RAND_MAX) * (maxElev - minElev);

    double cosEl = cos(elevation);
    ball_velocity.x = initial_speed * cosEl * cos(azimuth);
    ball_velocity.y = initial_speed * cosEl * sin(azimuth);
    ball_velocity.z = initial_speed * sin(elevation);
    Vector3D dir = ball_velocity.normalize();

    double spinRate = (initial_speed / ball_radius) * 10;
    ball_angular_velocity = dir * spinRate;

    double startAngle = PI / 2;
    ball_rotation = dir * startAngle;
}


void idle()
{
    int currTime = glutGet(GLUT_ELAPSED_TIME);
    int deltaTime = currTime - prevTime;
    prevTime = currTime;
    double dt = deltaTime * 0.001; 

    if (!simulation_running) {
        glutPostRedisplay();
        return;
    }

    const Vector3D GRAVITY(0.0, 0.0, -9.81);
    ball_velocity += GRAVITY * dt;
    Vector3D newPos = ball_position + ball_velocity * dt;

    double halfSize = DIMENSION * LENGTH * 0.5;
    double floorZ   = 0.0;
    double ceilZ    = halfSize;
    double minX     = -halfSize, maxX = +halfSize;
    double minY     = -halfSize, maxY = +halfSize;

    bool collided = false;
    Vector3D N(0,0,0);

    if (newPos.z - ball_radius < floorZ) {
        newPos.z = floorZ + ball_radius;
        N = Vector3D(0,0,1);
        collided = true;
    }
    else if (newPos.z + ball_radius > ceilZ) {
        newPos.z = ceilZ  - ball_radius;
        N = Vector3D(0,0,-1);
        collided = true;
    }
    else if (newPos.x - ball_radius < minX) {
        newPos.x = minX   + ball_radius;
        N = Vector3D(1,0,0);
        collided = true;
    }
    else if (newPos.x + ball_radius > maxX) {
        newPos.x = maxX   - ball_radius;
        N = Vector3D(-1,0,0);
        collided = true;
    }
    else if (newPos.y - ball_radius < minY) {
        newPos.y = minY + ball_radius;
        N = Vector3D(0,1,0);
        collided = true;
    }
    else if (newPos.y + ball_radius > maxY) {
        newPos.y = maxY - ball_radius;
        N = Vector3D(0,-1,0);
        collided = true;
    }

    if (collided) {
        Vector3D r = N * (-ball_radius);
        Vector3D v_rel = ball_velocity + ball_angular_velocity.cross(r);

        double v_n = v_rel.dot(N);
        Vector3D v_t = v_rel - N * v_n;

        if (v_n < 0.0) {
            double I    = 2.0/5.0 * ball_mass * ball_radius * ball_radius;
            double invM = 1.0 / ball_mass;
            double invI = 1.0 / I;

            double jn = -(1.0 + ball_damping) * v_n
                      / (invM + invI * r.cross(N).dot(r.cross(N)));
            Vector3D Jn = N * jn;
            ball_velocity         += Jn * invM;
            ball_angular_velocity += r.cross(Jn) * invI;

            double vt2 = v_t.dot(v_t);
            if (vt2 > 1e-6) {
                Vector3D t    = v_t.normalize();
                double jt     = -v_rel.dot(t)
                               / (invM + invI * r.cross(t).dot(r.cross(t)));
                double jtMax  = mu * fabs(jn);
                jt            = std::max(-jtMax, std::min(jt, jtMax));
                Vector3D Jt   = t * jt;
                ball_velocity         += Jt * invM;
                ball_angular_velocity += r.cross(Jt) * invI;
            }
        }
    }

    ball_position = newPos;
    ball_rotation += ball_angular_velocity * dt;

    if (ball_position.z <= ball_radius + 1e-4) {
        ball_position.z = ball_radius;
        if (fabs(ball_velocity.z) < 0.01) 
            ball_velocity.z = 0.0;
        Vector3D slip(
            ball_velocity.x + ball_radius * ball_angular_velocity.y,
            ball_velocity.y - ball_radius * ball_angular_velocity.x,
            0.0
        );
        double slipSpeed = slip.length();
        double Nforce    = ball_mass * 9.81;

        if (slipSpeed > 1e-3) {
            Vector3D dir = slip / slipSpeed;
            Vector3D f_dyn = dir * (-mu * Nforce);
            ball_velocity += (f_dyn / ball_mass) * dt;
            Vector3D r(0,0,-ball_radius);
            Vector3D torque = r.cross(f_dyn);
            double invI = 5.0/(2.0*ball_mass*ball_radius*ball_radius);
            ball_angular_velocity += torque * (invI * dt);
        }
        else {
            Vector3D vh(ball_velocity.x, ball_velocity.y, 0.0);
            double speed = vh.length();
            if (speed > 1e-4) {
                Vector3D axis = vh.cross(Vector3D(0,0,1)).normalize();
                ball_angular_velocity = axis * (speed / ball_radius);
                ball_velocity.x = vh.x;
                ball_velocity.y = vh.y;
            }
        }

        double damp = std::max(0.0, 1.0 - rolling_friction * dt);
        ball_velocity.x       *= damp;
        ball_velocity.y       *= damp;
        ball_angular_velocity = ball_angular_velocity* damp;
    }
    glutPostRedisplay();
}


void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(camera.v_cam.x, camera.v_cam.y, camera.v_cam.z,
              camera.v_center.x, camera.v_center.y, camera.v_center.z,
              camera.v_up.x, camera.v_up.y, camera.v_up.z);
    
    drawCheckboard();
    drawWalls();
    drawBeachBall(ball_radius);
    drawVelocityArrow();
    glutSwapBuffers();
}
void keyboardListener(unsigned char key, int x, int y)
{
    if(key == '1'){
        camera.handleKey1();
    }
    else if(key == '2'){
        camera.handleKey2();
    }
    else if(key == '3'){
        camera.handleKey3();
    }
    else if(key == '4'){
        camera.handleKey4();
    }
    else if(key == '5'){
        camera.handleKey5();
    }
    else if(key == '6'){
        camera.handleKey6();
    }
    else if(key == 'w'){
        camera.handleKeyW();
    }
    else if(key == 's'){
        camera.handleKeyS();
    }
    else if(key == 'r'){
        resetBall();
    }
    else if(key == ' '){
        simulation_running = !simulation_running;
    }
    else if(key == 'v'){
        show_velocity_arrow = !show_velocity_arrow;
    }
    else if(key == '+' || key == '='){
        initial_speed += 5.0f;
    }
    else if(key == '-'){
        if(initial_speed - 5.0 > 5.0f){
            initial_speed -= 5.0f;
        }
    }
}

void specialkeyListener(int key, int x, int y)
{
    if(key == GLUT_KEY_UP){
        camera.handleArrowUp();
    }
    else if(key == GLUT_KEY_DOWN){
        camera.handleArrowDown();
    }
    else if(key == GLUT_KEY_LEFT){
        camera.handleArrowLeft();
    }
    else if(key == GLUT_KEY_RIGHT){
        camera.handleArrowRight();
    }
    else if(key == GLUT_KEY_PAGE_UP){
        camera.handlePageUp();
    }
    else if(key == GLUT_KEY_PAGE_DOWN){
        camera.handlePageDown();
    }
}
void init()
{
    glClearColor(0, 0, 0, 0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(100.0, 1.0, 2.0, 1000.0);
    
    resetBall();
    prevTime = glutGet(GLUT_ELAPSED_TIME);
    srand(time(NULL));
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("3D Square");

    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboardListener);
    glutSpecialFunc(specialkeyListener);
    init();
    glutMainLoop();

    return 0;
}
