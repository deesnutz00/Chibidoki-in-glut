
// waifu.cpp
// Simple "anime waifu" animation using GLUT + legacy OpenGL
// Compile (Linux):
//   g++ waifu.cpp -o waifu -lGL -lGLU -lglut -lm
// Windows (MinGW):
//   g++ waifu.cpp -o waifu.exe -lglu32 -lopengl32 -lfreeglut
//
// Controls:
//   Space  - pause/resume animation
//   +/-    - speed up / slow down
//   r      - reset animation
//   Esc    - exit

#include <GL/glut.h>
#include <cmath>
#include <ctime>

// Animation state
float timeSec = 0.0f;
float speed = 1.0f;
bool paused = false;
int lastT = 0;

// Utility
const float PI = 3.14159265358979f;
void circle(float cx, float cy, float r, int segments = 40) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i=0;i<=segments;i++){
        float a = (float)i / segments * 2.0f * PI;
        glVertex2f(cx + cosf(a)*r, cy + sinf(a)*r);
    }
    glEnd();
}

// Draw filled ellipse centered at (cx,cy)
void ellipse(float cx, float cy, float rx, float ry, int segments = 60){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i=0;i<=segments;i++){
        float a = (float)i / segments * 2.0f * PI;
        glVertex2f(cx + cosf(a)*rx, cy + sinf(a)*ry);
    }
    glEnd();
}
void drawHair(float sway){
    // left bangs
    glPushMatrix();
      glTranslatef(-0.18f + sway*0.02f, 0.08f, 0);
      glRotatef(-8.0f + sway*6.0f, 0,0,1);
      glColor3f(0.12f, 0.06f, 0.30f); // dark violet
      ellipse(0,0,0.22f,0.37f);
    glPopMatrix();

    // right bangs
    glPushMatrix();
      glTranslatef(0.18f + sway*0.02f, 0.08f, 0);
      glRotatef(8.0f + sway*6.0f, 0,0,1);
      glColor3f(0.12f, 0.06f, 0.30f);
      ellipse(0,0,0.22f,0.37f);
    glPopMatrix();

    // NEW � middle bangs/fringe
glPushMatrix();
      glTranslatef(0.0f, 0.09f, 0);
      glRotatef(sway*4.0f, 0, 0, 1);
      glColor3f(0.12f, 0.06f, 0.30f);
      ellipse(0, 0, 0.15f, 0.34f);
    glPopMatrix();

    // top hair
    glColor3f(0.15f, 0.08f, 0.35f);
    ellipse(0.0f, 0.18f, 0.38f, 0.28f);

    // side locks
    glPushMatrix();
      glTranslatef(-0.46f, -0.05f, 0);
      glRotatef(-12.0f + sway*10.0f, 0,0,1);
      ellipse(0,0,0.14f,0.35f);
    glPopMatrix();
    glPushMatrix();
      glTranslatef(0.46f, -0.05f, 0);
      glRotatef(12.0f - sway*10.0f, 0,0,1);
      ellipse(0,0,0.14f,0.35f);
    glPopMatrix();
}
void drawEye(float cx, float cy, float scale, float blink){
    // eyeball
    glColor3f(1.0f, 1.0f, 1.0f);
    ellipse(cx, cy, 0.06f*scale, 0.09f*scale);

    // iris
    glColor3f(0.08f, 0.4f, 0.7f);
    ellipse(cx, cy - 0.01f*scale, 0.035f*scale, 0.052f*scale);

    // pupil
    glColor3f(0.02f, 0.02f, 0.02f);
    ellipse(cx, cy - 0.012f*scale, 0.015f*scale, 0.02f*scale);

    // highlight
    glColor3f(0.0f, 1.0f, 1.0f);
    circle(cx - 0.01f*scale, cy + 0.01f*scale, 0.006f*scale);

    // **Permanent half-cover eyelid**
    glColor3f(0.95f, 0.8f, 0.9f); // skin-ish lid
    float hPermanent = 0.05f * scale; // covers about half the eye
    glBegin(GL_QUADS);
      glVertex2f(cx - 0.07f*scale, cy + 0.09f*scale);
      glVertex2f(cx + 0.07f*scale, cy + 0.09f*scale);
      glVertex2f(cx + 0.07f*scale, cy + 0.09f*scale - hPermanent);
      glVertex2f(cx - 0.07f*scale, cy + 0.09f*scale - hPermanent);
    glEnd();

    // **Blink lid**
    if (blink > 0.001f) {
        float hBlink = 0.09f*scale * blink;
        glBegin(GL_QUADS);
          glVertex2f(cx - 0.07f*scale, cy + 0.09f*scale);
          glVertex2f(cx + 0.07f*scale, cy + 0.09f*scale);
          glVertex2f(cx + 0.07f*scale, cy + 0.09f*scale - hBlink);
          glVertex2f(cx - 0.07f*scale, cy + 0.09f*scale - hBlink);
        glEnd();
    }}

    //heearts
    void drawHeart(float x, float y, float size){
    glColor3f(1.0f, 0.4f, 0.7f); // pink
    glPushMatrix();
        glTranslatef(x, y, 0);
        glScalef(size, size, 1);

        // left circle
        glBegin(GL_TRIANGLE_FAN);
            for(int i = 0; i <= 360; i++){
                float theta = i * 3.14159f / 180.0f;
                glVertex2f(cos(theta)*0.6f - 0.5f, sin(theta)*0.6f + 0.5f);
            }
        glEnd();

        // right circle
        glBegin(GL_TRIANGLE_FAN);
            for(int i = 0; i <= 360; i++){
                float theta = i * 3.14159f / 180.0f;
                glVertex2f(cos(theta)*0.6f + 0.5f, sin(theta)*0.6f + 0.5f);
            }
        glEnd();

        // bottom triangle
        glBegin(GL_TRIANGLES);
            glVertex2f(-1.13f, 0.5f);
            glVertex2f(1.13f, 0.5f);
            glVertex2f(0.0f, -1.0f);
        glEnd();

    glPopMatrix();
}





void drawFace(float blink){
    // head shape
    glColor3f(0.98f, 0.86f, 0.92f); // pale skin
    ellipse(0.0f, 0.02f, 0.32f, 0.40f);

    // blush
    glColor3f(1.0f, 0.55f, 0.68f);
    ellipse(-0.24f, -0.03f, 0.05f, 0.03f);
    ellipse(0.24f, -0.03f, 0.05f, 0.03f);

    // eyes with blink factor
    drawEye(-0.12f, 0.05f, 1.0f, blink);
    drawEye(0.12f, 0.05f, 1.0f, blink);

    // eyebrows (small diagonal ellipses matching hair color)
    glColor3f(0.12f, 0.06f, 0.30f); // same as hair
    glPushMatrix();
        glTranslatef(-0.12f, 0.14f, 0); // left eyebrow position
        glRotatef(-20.0f, 0, 0, 1);     // diagonal tilt
        ellipse(0, 0, 0.06f, 0.02f);
    glPopMatrix();
    glPushMatrix();
        glTranslatef(0.12f, 0.14f, 0);  // right eyebrow position
        glRotatef(20.0f, 0, 0, 1);      // opposite tilt
        ellipse(0, 0, 0.06f, 0.02f);
    glPopMatrix();

    // simple nose (soft)
    glColor3f(0.9f, 0.7f, 0.8f);
    glBegin(GL_TRIANGLES);
      glVertex2f(0.0f, 0.02f);
      glVertex2f(-0.01f, -0.02f);
      glVertex2f(0.01f, -0.02f);
    glEnd();

    // mouth (smile changes slightly)
    glColor3f(0.4f, 0.05f, 0.1f);
    glLineWidth(4.0f);
    glBegin(GL_LINE_STRIP);
      float stretch = 0.01f * sinf(timeSec * 2.0f); // horizontal breathing/stretch
      float dip = 0.005f * sinf(timeSec * 3.0f);    // vertical contraction
      glVertex2f(-0.06f - stretch, -0.08f + dip);
      glVertex2f(-0.03f, -0.09f - dip);
      glVertex2f(0.0f,  -0.08f + dip);
      glVertex2f(0.03f, -0.09f - dip);
      glVertex2f(0.06f + stretch, -0.08f + dip);
    glEnd();
}
void drawBody(){
    // neck
    glColor3f(0.98f, 0.86f, 0.92f);
    glBegin(GL_QUADS);
      glVertex2f(-0.06f, -0.16f);
      glVertex2f(0.06f, -0.16f);
      glVertex2f(0.06f, -0.25f);
      glVertex2f(-0.06f, -0.25f);
    glEnd();

    // shirt/top
    glColor3f(0.9f, 0.45f, 0.7f);
    glBegin(GL_TRIANGLES);
      glVertex2f(-0.45f, -0.28f);
      glVertex2f(0.45f, -0.28f);
      glVertex2f(0.0f, -0.6f);
    glEnd();

    // collar highlight
    glColor3f(1.0f, 0.85f, 0.95f);
    ellipse(0.0f, -0.28f, 0.18f, 0.06f);
}
void drawHorn(float x, float y, float height, float baseRadius) {
    glPushMatrix();
      glTranslatef(x, y, 0);
      glColor3f(0.8f, 0.2f, 0.4f); // light pinkish horn base
      glBegin(GL_TRIANGLES);
        glVertex2f(0.0f, height);       // tip
        glVertex2f(-baseRadius, 0.0f);  // left base
        glVertex2f(baseRadius, 0.0f);   // right base
      glEnd();
    glPopMatrix();}
void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // ---- Background gradient ----
    glBegin(GL_QUADS);
        glColor3f(0.5f, 0.3f, 0.7f); glVertex2f(-1, 1); // top
        glColor3f(0.5f, 0.3f, 0.7f); glVertex2f(1, 1);
        glColor3f(0.9f, 0.8f, 0.9f); glVertex2f(1,-1);  // bottom
        glColor3f(0.9f, 0.8f, 0.9f); glVertex2f(-1,-1);
    glEnd();

    // ---- Star background on top half ----
    srand(42); // fixed seed for consistent star positions
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for(int i = 0; i < 120; i++) {
        float x = -1.0f + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/2.0f)) * 2.0f;
        float y = 0.0f + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/1.0f)); // top half only
        float brightness = 0.7f + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/3.0f));
        glColor3f(brightness, brightness, brightness);
        glVertex2f(x, y);
    }
    glEnd();

    // ---- UFO ----
    glPushMatrix();
    glTranslatef(-0.7f, 0.7f, 0);
    glRotatef(-20.0f, 0, 0, 1);
    glColor3f(0.7f,0.7f,0.75f); ellipse(0.0f,0.0f,0.15f,0.05f); // body
    glColor3f(0.3f,0.8f,0.9f); circle(0.0f,0.05f,0.04f);          // dome

    // small floating lights
    glColor3f(1.0f,1.0f,0.4f);
    for(float x=-0.12f;x<=0.12f;x+=0.06f) circle(x,-0.02f,0.01f);
    glPopMatrix();

    // ---- Saturn ----
    glPushMatrix();
    glTranslatef(0.7f, 0.7f, 0);
    glRotatef(-15.0f,0,0,1);
    glColor3f(0.9f,0.7f,0.3f); ellipse(0.0f,0.0f,0.12f,0.05f);  // ring
    glColor3f(0.8f,0.5f,0.2f); circle(0.0f,0.0f,0.06f);         // planet
    glPopMatrix();

    // ---- Waifu + animation ----
    float t = timeSec;
    float bob = sinf(t*1.6f)*0.02f;
    float sway = sinf(t*1.2f)*0.8f;
    float blinkBase = fabsf(sinf(t*2.0f));
    float blink = (blinkBase>0.88f)?(1.0f-powf((blinkBase-0.88f)/0.12f,0.5f)):0.0f;
    blink = (blink>0.01f)?(0.6f+0.4f*blink):0.0f;

    float sparkleX = 0.4f + 0.02f * sinf(t*3.0f);
float sparkleY = 0.35f + 0.02f * cosf(t*4.0f);
glColor3f(1.0f, 1.0f, 0.0f); // bright yellow
circle(sparkleX, sparkleY, 0.02f);


    glPushMatrix();
      glTranslatef(0.0f,bob-0.08f,0.0f);
      drawHair(sway);
      drawFace(blink);
      drawBody();
      drawHorn(0.0f,0.38f,0.18f,0.05f);
      float heartScale = 0.1f*(1.0f+0.25f*sinf(t*6.0f));
      drawHeart(0.0f,0.7f,heartScale);
    glPopMatrix();

    glutSwapBuffers();



}

void idle(){
    int now = glutGet(GLUT_ELAPSED_TIME);
    if (!paused) {
        int delta = now - lastT; // ms
        if (delta > 0) {
            timeSec += (delta / 1000.0f) * speed;
        }
    }
    lastT = now;
    glutPostRedisplay();
}

void reshape(int w, int h){
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = (float)w / (float)h;
    if (aspect >= 1.0f) {
        // wide window
        glOrtho(-aspect, aspect, -1.0f, 1.0f, -1.0f, 1.0f);
    } else {
        // tall window
        glOrtho(-1.0f, 1.0f, -1.0f/aspect, 1.0f/aspect, -1.0f, 1.0f);
    }
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y){
    switch(key){
        case 27: // ESC
            exit(0);
            break;
        case ' ':
            paused = !paused;
            break;
        case '+':
        case '=':
            speed *= 1.15f;
            break;
        case '-':
        case '_':
            speed /= 1.15f;
            break;
        case 'r':
        case 'R':
            timeSec = 0.0f;
            speed = 1.0f;
            paused = false;
            break;
    }
}

int main(int argc, char** argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 900);
    glutCreateWindow("glut project- Anime Waifu");

    glClearColor(0.95f, 0.92f, 0.98f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    lastT = glutGet(GLUT_ELAPSED_TIME);

    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}


