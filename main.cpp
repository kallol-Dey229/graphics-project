#include<windows.h>
#include<GL/glut.h>
#include <GL/glu.h>
#include<math.h>
#include <stdlib.h>
#include<stdio.h>
#include<mmsystem.h>
#pragma comment(lib, "winmm.lib")
#define PI 3.1416

///==================================================///
///     Enhanced Stylish Sea Beach View Project      ///
///==================================================///

// Animation Variables
GLfloat cloud_x1=0, cloud_x2=0, cloud_x3=0, cloud_x4=0;
GLfloat boat_x = 0;
GLfloat wave_offset = 0;
GLfloat bird_x1 = 300, bird_y1 = 400;
GLfloat bird_x2 = 500, bird_y2 = 420;
GLfloat sun_x = 350, sun_y = 500;
GLfloat animation_speed = 1.0;
bool animate = false;
bool isDayMode = true;

// Rain Variables
bool isRaining = false;
bool rainSoundPlaying = false;
GLfloat rainOffset = 0;
GLfloat rainSpeed = 2.0;
GLfloat rainDensity = 0.5;

void init(void)
{
    glClearColor(0.529, 0.808, 0.922, 0.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0.0, 1000.0, 0.0, 600.0);
}

///============================================================================================================///
///                                          UTILITY FUNCTIONS
///============================================================================================================///

void circle(GLdouble rad)
{
    GLint points = 50;
    GLdouble delTheta = (2.0 * PI) / (GLdouble)points;
    GLdouble theta = 0.0;

    glBegin(GL_POLYGON);
    {
        for(int i = 0; i <=50; i++, theta += delTheta )
        {
            glVertex2f(rad * cos(theta),rad * sin(theta));
        }
    }
    glEnd();
}

///============================================================================================================///
///                                          INDIVIDUAL OBJECT FUNCTIONS
///============================================================================================================///

///*** Sky Background ***///
void drawSky(){
    glBegin(GL_POLYGON);
    if(isDayMode){
        glColor3f(0.35, 0.65, 0.95);
        glVertex2f(0, 600);
        glVertex2f(1000, 600);
        glColor3f(0.75, 0.88, 0.98);
        glVertex2f(1000, 300);
        glVertex2f(0, 300);
    } else {
        glColor3f(0.05, 0.05, 0.2);
        glVertex2f(0, 600);
        glVertex2f(1000, 600);
        glColor3f(0.1, 0.1, 0.3);
        glVertex2f(1000, 300);
        glVertex2f(0, 300);
    }
    glEnd();
}

///*** First Hill (Leftmost, Darker) ***///
void drawHill1(){
    glBegin(GL_POLYGON);
    glColor3f(0.25, 0.45, 0.35);
    glVertex2f(0, 340);
    glVertex2f(80, 380);
    glVertex2f(140, 400);
    glVertex2f(200, 390);
    glVertex2f(260, 370);
    glVertex2f(320, 340);
    glEnd();
}

///*** Second Hill (Middle-Left, Medium) ***///
void drawHill2(){
    glBegin(GL_POLYGON);
    glColor3f(0.30, 0.52, 0.40);
    glVertex2f(280, 340);
    glVertex2f(350, 350);
    glVertex2f(400, 390);
    glVertex2f(480, 410);
    glVertex2f(540, 400);
    glVertex2f(600, 365);
    glVertex2f(640, 340);
    glEnd();
}

///*** Third Hill (Center-Right, Tallest) ***///
void drawHill3(){
    glBegin(GL_POLYGON);
    glColor3f(0.28, 0.48, 0.38);
    glVertex2f(620, 340);
    glVertex2f(640, 350);
    glVertex2f(700, 390);
    glVertex2f(750, 410);
    glVertex2f(800, 400);
    glVertex2f(920, 340);
    glEnd();
}

///*** Fourth Hill (Rightmost, Lighter) ***///
void drawHill4(){
    glBegin(GL_POLYGON);
    glColor3f(0.35, 0.58, 0.45);
    glVertex2f(900, 340);
    glVertex2f(960, 400);
    glVertex2f(1000, 380);
    glVertex2f(1100, 350);
    glVertex2f(1300, 340);
    glEnd();
}

///*** Hill Highlight ***///
void drawHillHighlight(){
    glBegin(GL_POLYGON);
    glColor3f(0.32, 0.55, 0.45);
    glVertex2f(700, 360);
    glVertex2f(730, 380);
    glVertex2f(750, 390);
    glVertex2f(770, 385);
    glVertex2f(740, 365);
    glEnd();
}

///*** Soil Line Below Mountains ***///
void drawSoilLine(){
    glColor3f(0.72, 0.58, 0.36);
    glLineWidth(5);
    glBegin(GL_LINES);
    glVertex2f(0, 340);
    glVertex2f(1000, 340);
    glEnd();
}

///*** Ocean (Gradient) - Full coverage from hills to bottom ***///
void drawOcean(){
    glBegin(GL_POLYGON);
    if(isDayMode){
        glColor3f(0.2, 0.5, 0.7);
        glVertex2f(0, 340);
        glVertex2f(1000, 340);
        glColor3f(0.0, 0.35, 0.55);
        glVertex2f(1000, 0);
        glVertex2f(0, 0);
    } else {
        // Darker ocean at night
        glColor3f(0.12, 0.32, 0.48);
        glVertex2f(0, 340);
        glVertex2f(1000, 340);
        glColor3f(0.0, 0.08, 0.15);
        glVertex2f(1000, 0);
        glVertex2f(0, 0);
    }
    glEnd();
}

///*** Beach Sand - Semi-transparent overlay ***///
void drawBeach(){
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_POLYGON);
    if(isDayMode){
        glColor4f(0.95, 0.90, 0.65, 0.85);
        glVertex2f(0, 140);
        glVertex2f(1000, 140);
        glColor4f(0.88, 0.82, 0.55, 0.85);
        glVertex2f(1000, 0);
        glVertex2f(0, 0);
    } else {
        // Dark beach at night
        glColor4f(0.35, 0.32, 0.25, 0.85);
        glVertex2f(0, 140);
        glVertex2f(1000, 140);
        glColor4f(0.25, 0.22, 0.18, 0.85);
        glVertex2f(1000, 0);
        glVertex2f(0, 0);
    }
    glEnd();

    glDisable(GL_BLEND);
}

///*** Sun Outer Glow ***///
void drawSunGlow(){
    glColor4f(1.0, 0.9, 0.3, 0.3);
    glPushMatrix();
    circle(65);
    glPopMatrix();

    glColor4f(1.0, 0.85, 0.2, 0.5);
    glPushMatrix();
    circle(52);
    glPopMatrix();
}

///*** Sun Body ***///
void drawSunBody(){
    glColor3f(1.0, 0.95, 0.2);
    glPushMatrix();
    circle(40);
    glPopMatrix();
}

///*** Sun Rays ***///
void drawSunRays(){
    glColor3f(1.0, 0.85, 0.0);
    for(int r=0; r<16; r++){
        glPushMatrix();
        glRotatef(r*22.5, 0, 0, 1);
        glTranslatef(50, 0, 0);
        glBegin(GL_TRIANGLES);
        glVertex2f(-8, -3);
        glVertex2f(25, 0);
        glVertex2f(-8, 3);
        glEnd();
        glPopMatrix();
    }
}

///*** Complete Sun Model ***///
void drawSun(){
    drawSunGlow();
    drawSunBody();
    drawSunRays();
}

///*** Moon ***///
void drawMoon(){
    // Moon body (white/light gray)
    glColor3f(0.95, 0.95, 0.98);
    glPushMatrix();
    circle(40);
    glPopMatrix();

    // Moon craters (darker spots)
    glColor3f(0.75, 0.75, 0.78);
    glPushMatrix();
    glTranslatef(15, 10, 0);
    circle(8);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-10, 5, 0);
    circle(6);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-5, -15, 0);
    circle(7);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(8, -8, 0);
    circle(5);
    glPopMatrix();
}

///*** Cloud ***///
void drawCloud(){
    glColor3f(1.0, 1.0, 1.0);

    glPushMatrix();
    glTranslatef(-15,5,0);
    circle(18);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,0,0);
    circle(22);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(20,8,0);
    circle(25);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(40,5,0);
    circle(20);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(55,0,0);
    circle(18);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(20,-8,0);
    circle(20);
    glPopMatrix();
}

///*** Boat Hull ***///
void drawBoatHull(){
    glBegin(GL_POLYGON);
    glColor3f(0.08, 0.15, 0.25);
    glVertex2f(-80, 0);
    glVertex2f(80, 0);
    glVertex2f(60, -35);
    glVertex2f(-60, -35);
    glEnd();
}

///*** Boat White Stripe ***///
void drawBoatStripe(){
    glBegin(GL_POLYGON);
    glColor3f(0.95, 0.97, 1.0);
    glVertex2f(-75, -5);
    glVertex2f(75, -5);
    glVertex2f(55, -30);
    glVertex2f(-55, -30);
    glEnd();
}

///*** Boat Left Sail ***///
void drawBoatLeftSail(){
    glBegin(GL_TRIANGLES);
    glColor4f(0.98, 0.98, 1.0, 0.9);
    glVertex2f(0, 100);
    glVertex2f(-70, 10);
    glVertex2f(0, 10);
    glEnd();
}

///*** Boat Right Sail ***///
void drawBoatRightSail(){
    glBegin(GL_TRIANGLES);
    glColor4f(0.92, 0.96, 1.0, 0.85);
    glVertex2f(0, 100);
    glVertex2f(70, 10);
    glVertex2f(0, 10);
    glEnd();
}

///*** Boat Navigation Light ***///
void drawBoatLight(){
    glColor3f(0.9, 0.1, 0.1);
    glPushMatrix();
    glTranslatef(0, 100, 0);
    circle(4);
    glPopMatrix();
}

///*** Complete Boat Model ***///
void drawBoat(){
    drawBoatHull();
    drawBoatStripe();
    drawBoatLeftSail();
    drawBoatRightSail();
    drawBoatLight();
}

///*** Palm Tree Trunk ***///
void drawPalmTrunk(){
    for(int seg=0; seg<10; seg++){
        glBegin(GL_POLYGON);
        if(seg % 2 == 0)
            glColor3f(0.5, 0.3, 0.1);
        else
            glColor3f(0.45, 0.25, 0.08);

        float y1 = seg * 11;
        float y2 = (seg + 1) * 11;
        glVertex2f(-12 + seg*0.5, y1);
        glVertex2f(12 - seg*0.5, y1);
        glVertex2f(10 - (seg+1)*0.5, y2);
        glVertex2f(-10 + (seg+1)*0.5, y2);
        glEnd();
    }
}

///*** Palm Coconuts ***///
void drawPalmCoconuts(){
    glColor3f(0.35, 0.2, 0.05);
    for(int c=0; c<5; c++){
        glPushMatrix();
        glTranslatef(-8 + c*4, 105, 0);
        circle(5);
        glPopMatrix();
    }
}

///*** Palm Leaves ***///
void drawPalmLeaves(){
    for(int l=0; l<8; l++){
        glPushMatrix();
        glTranslatef(0, 110, 0);
        glRotatef(l*45, 0, 0, 1);

        glBegin(GL_POLYGON);
        glColor3f(0.1, 0.5, 0.1);
        glVertex2f(0, 0);
        glVertex2f(8, 15);
        glColor3f(0.2, 0.7, 0.2);
        glVertex2f(45, 60);
        glVertex2f(15, 25);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(0.15, 0.6, 0.15);
        glVertex2f(0, 0);
        glVertex2f(-6, 20);
        glColor3f(0.25, 0.75, 0.25);
        glVertex2f(-35, 50);
        glVertex2f(-10, 20);
        glEnd();

        glPopMatrix();
    }
}

///*** Complete Palm Tree ***///
void drawPalmTree(){
    drawPalmTrunk();
    drawPalmCoconuts();
    drawPalmLeaves();
}

///*** Bird (Seagull) ***///
void drawBird(){
    glColor3f(1.0, 1.0, 1.0);
    glLineWidth(2);

    glBegin(GL_LINE_STRIP);
    glVertex2f(-8, 2);
    glVertex2f(0, 0);
    glVertex2f(8, 2);
    glEnd();

    glPushMatrix();
    circle(1.5);
    glPopMatrix();
}

///*** Starfish Arms ***///
void drawStarfishArms(){
    for(int arm=0; arm<5; arm++){
        glPushMatrix();
        glRotatef(arm*72, 0, 0, 1);

        glBegin(GL_TRIANGLES);
        glVertex2f(-3, 0);
        glVertex2f(3, 0);
        glVertex2f(0, 15);
        glEnd();

        glPopMatrix();
    }
}

///*** Starfish Center ***///
void drawStarfishCenter(){
    glColor3f(0.9, 0.4, 0.2);
    circle(4);
}

///*** Complete Starfish ***///
void drawStarfish(){
    glColor3f(1.0, 0.5, 0.3);
    drawStarfishArms();
    drawStarfishCenter();
}

///*** Rain Effect ***///
void drawRain() {
    if (!isRaining) {
        // Stop rain sound when rain stops
        if (rainSoundPlaying) {
           sndPlaySound("waves.wav", SND_ASYNC | SND_LOOP);  // Play waves sound back
            rainSoundPlaying = false;
        }
        return;
    }
    // Start rain sound when rain begins
    if (!rainSoundPlaying) {
       // sndPlaySound("rain.wav", SND_ASYNC | SND_LOOP);
        rainSoundPlaying = true;
    }
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    // === 1. Natural rain opacity ===
    float baseAlpha = 0.12f + rainDensity * 0.28f;
    // === 2. High drop count for realistic density ===
    int rainCount = (int)(3500 * rainDensity);
    for (int i = 0; i < rainCount; i++) {
        // === 3. Consistent random distribution per drop ===
        unsigned int seed = i * 48271 + (int)(rainOffset * 50);
        float x = (float)((seed * 2654435761u) % 2000) - 100.0f;
        float startY = (float)((seed * 1103515245u) % 1400) - 200.0f;
        // === 4. Different fall speeds create depth illusion ===
        float depthSpeed = 0.7f + (float)((seed * 196314165u) % 100) / 125.0f;
        float animY = fmod(startY + rainOffset * rainSpeed * depthSpeed, 1500.0f) - 200.0f;
        // === 5. Varying drop lengths (realistic motion blur) ===
        float length = 35.0f + (float)((seed * 48271u) % 90);
        // === 6. STRAIGHT DOWN - purely vertical ===
        float x1 = x;
        float y1 = animY;
        float x2 = x;
        float y2 = y1 - length;
        // === 7. Depth-based rendering ===
        float depthFactor = 0.4f + (float)((seed * 1664525u) % 100) / 166.0f;
        float alpha = baseAlpha * depthFactor;
        float thickness = 0.6f + depthFactor * 1.6f;
        glLineWidth(thickness);
        // === 8. Realistic rain color ===
        glColor4f(0.82f + depthFactor * 0.16f,
                  0.88f + depthFactor * 0.10f,
                  0.96f + depthFactor * 0.04f,
                  alpha);
        glBegin(GL_LINES);
            glVertex2f(x1, y1);
            glVertex2f(x2, y2);
        glEnd();
    }
    glDisable(GL_BLEND);
}

///============================================================================================================///
///                                          SCENE COMPOSITION
///============================================================================================================///

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    /// Background Elements
    drawSky();
    drawHill1();
    drawHill2();
    drawHill3();
    drawHill4();
    drawHillHighlight();
    drawSoilLine();
    drawOcean();
    drawBeach();

    /// Sun or Moon (depending on day/night mode)
    glPushMatrix();
    glTranslatef(sun_x, sun_y, 0);
    if(isDayMode){
        drawSun();
    } else {
        drawMoon();
    }
    glPopMatrix();

    /// Birds
    glPushMatrix();
    glTranslatef(bird_x1, bird_y1, 0);
    glScalef(1.5, 1.5, 1);
    drawBird();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(bird_x2, bird_y2, 0);
    glScalef(1.2, 1.2, 1);
    drawBird();
    glPopMatrix();

    /// Clouds (only show in day mode)
    if(isDayMode){
        glPushMatrix();
        glTranslatef(cloud_x1 + 150, 500, 0);
        glScalef(1.2, 1.2, 1);
        drawCloud();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cloud_x2 + 450, 470, 0);
        glScalef(0.9, 0.9, 1);
        drawCloud();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cloud_x4 + 50, 480, 0);
        drawCloud();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cloud_x3 + 750, 520, 0);
        drawCloud();
        glPopMatrix();
    }

    /// Boat
    glPushMatrix();
    glTranslatef(boat_x + 600, 230, 0);
    glScalef(0.9, 0.9, 1);
    drawBoat();
    glPopMatrix();

    /// Palm Trees
    glPushMatrix();
    glTranslatef(120, 100, 0);
    glScalef(1.3, 1.3, 1);
    drawPalmTree();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(880, 90, 0);
    glScalef(1.3, 1.3, 1);
    drawPalmTree();
    glPopMatrix();

    /// Starfish
    glPushMatrix();
    glTranslatef(250, 40, 0);
    glScalef(1.2, 1.2, 1);
    glRotatef(25, 0, 0, 1);
    drawStarfish();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(650, 35, 0);
    glRotatef(-15, 0, 0, 1);
    drawStarfish();
    glPopMatrix();

    /// Rain Effect (draw on top of everything)
    drawRain();

    glFlush();
}

///========================///
///*** Animation ***///
///========================///

void timer(){
    if(animate){
        boat_x -= 0.05 * animation_speed;
        if(boat_x < -800) boat_x = 600;

        cloud_x1 += 0.05 * animation_speed;
        cloud_x2 += 0.01 * animation_speed;
        cloud_x3 += 0.06 * animation_speed;
        cloud_x4 += 0.01 * animation_speed;

        if(cloud_x1 > 1100) cloud_x1 = -250;
        if(cloud_x2 > 1100) cloud_x2 = -300;
        if(cloud_x3 > 1100) cloud_x3 = -350;
        if(cloud_x4 > 1100) cloud_x4 = -400;

        bird_x1 += 0.2 * animation_speed;
        bird_y1 += 0.05 * sin(bird_x1 * 0.05);
        if(bird_x1 > 1100) {
            bird_x1 = -50;
            bird_y1 = 400 + (rand() % 50);
        }

        bird_x2 += 0.15 * animation_speed;
        bird_y2 += 0.04 * sin(bird_x2 * 0.04);
        if(bird_x2 > 1100) {
            bird_x2 = -30;
            bird_y2 = 420 + (rand() % 40);
        }

        glutPostRedisplay();
    }

    // Rain animation (runs independently)
    if(isRaining){
        rainOffset += 1.0;
        glutPostRedisplay();
    }
}

///*** Keyboard Controls ***///
void keyboard(unsigned char key, int x, int y){
    switch(key){
        case 27: // ESC key
            exit(0);
            break;
        case ' ': // Space - Pause/Resume
            animate = !animate;
            break;
        case 'd':
        case 'D': // Day mode
            isDayMode = true;
            glutPostRedisplay();
            break;
        case 'n':
        case 'N': // Night mode
            isDayMode = false;
            glutPostRedisplay();
            break;
        case 'r':
        case 'R': // Toggle Rain
            isRaining = !isRaining;
            glutPostRedisplay();
            break;
        case '+':
        case '=': // Speed up
            animation_speed += 0.2;
            if(animation_speed > 3.0) animation_speed = 3.0;
            break;
        case '-':
        case '_': // Slow down
            animation_speed -= 0.2;
            if(animation_speed < 0.2) animation_speed = 0.2;
            break;
        case 's':
        case 'S': // Reset
            boat_x = 0;
            cloud_x1 = 0;
            cloud_x2 = 0;
            cloud_x3 = 0;
            cloud_x4 = 0;
            sun_x = 350;
            sun_y = 500;
            animation_speed = 1.0;
            isRaining = false;
            rainOffset = 0;
            glutPostRedisplay();
            break;
    }
}

///*** Special Keys (Arrow Keys) ***///
void specialKeys(int key, int x, int y){
    switch(key){
        case GLUT_KEY_LEFT:
            sun_x -= 10;
            glutPostRedisplay();
            break;
        case GLUT_KEY_RIGHT:
            sun_x += 10;
            glutPostRedisplay();
            break;
        case GLUT_KEY_UP:
            sun_y += 10;
            glutPostRedisplay();
            break;
        case GLUT_KEY_DOWN:
            sun_y -= 10;
            glutPostRedisplay();
            break;
    }
}

void mouse(int key, int state, int x, int y){
    switch (key)
    {
    case GLUT_LEFT_BUTTON:
        if (state == GLUT_DOWN)
        {
            animate = true;
            glutIdleFunc(timer);
        }
        break;
    case GLUT_RIGHT_BUTTON:
        if (state == GLUT_DOWN)
        {
            animate = false;
            glutIdleFunc(NULL);
        }
        break;
    default:
        break;
    }
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(1000, 600);
    glutCreateWindow("Beach Scene - Arrows=Sun, Space=Pause, D/N=Day/Night, R=Rain, +/-=Speed, S=Reset");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    sndPlaySound("waves.wav",SND_ASYNC|SND_LOOP);
    glutMainLoop();
    return 0;
}
