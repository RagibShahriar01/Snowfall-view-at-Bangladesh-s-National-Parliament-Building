#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#define MAX_DROPSR 250   // from your snowfall code (kept same)



void drawCircle(float cx, float cy, float r, int num_segments) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < num_segments; i++) {
        float theta = 2.0f * 3.1415926f * (float)i / (float)num_segments;
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}




float leafOffset = 0.0f;
bool leavesMoving = true;

void DrawCircle(float cx, float cy, float r, int num_segments){
 glBegin(GL_POLYGON);
    for (int i = 0; i < num_segments; i++) {
        float theta = 2.0f * 3.1415926f * (float)i / (float)num_segments;
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx+leafOffset, y + cy);
    }
    glEnd();
}







float dropXR[MAX_DROPSR];
float dropYR[MAX_DROPSR];
int totalDropsR = 0;


bool snowing = false;        // whether snowfall is active (toggled by keys)
float snowSpeed = 0.56f;     // current snow fall speed (used in update)
int snowSpawnMod = 2;


bool isDayR = true; // Start with day scene
float timeOfDayR = 0.0f;

float _moveL = 0.0f;   // carL start from current position
float speedL  = 0.55f;
float angleL  = 0.0f;

float _moveR = 0.0f;    // carR start from current position
float speedR = 0.55f;
float angleR = 0.0f;



float movebus = 0.0f;    // bus start from current position
float speedbus = 0.44f;
float anglebus = 0.0f;



float movebusR = 0.0f;    // bus start from current position
float speedbusR = 0.44f;
float anglebusR = 0.0f;



float movePlaneR = 0.0f;    // bus start from current position
float speedPlaneR = 0.6f;


float movePlaneL = 0.0f;    // bus start from current position
float speedPlaneL = 0.6f;


// clouds start at their original vertex positions (so initial draw uses those vertex coords)
float _movecloudR1 = 0.0f;
float _speedcloudR1 = 0.21f;


float _movecloudR2 = 0.0f;
float _speedcloudR2 = 0.17f;


float _movecloudR3 = 0.0f;
float _speedcloudR3 = 0.13f;






void buildingh() {             //OBJ8

    // === Left Parliament Block ===
    glColor3f(0.70f, 0.65f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f(-15.0f, -10.0f); // Bottom-left
        glVertex2f(-15.0f,  20.0f); // Top-left
        glVertex2f(-2.0f,   20.0f); // Top-right
        glVertex2f(-2.0f,  -10.0f); // Bottom-right
    glEnd();

    // === Right Parliament Block ===
    glColor3f(0.70f, 0.65f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f(2.0f,  -10.0f); // Bottom-left
        glVertex2f(15.0f, -10.0f); // Bottom-right
        glVertex2f(15.0f,  20.0f); // Top-right
        glVertex2f(2.0f,   20.0f); // Top-left
    glEnd();

    // === Center Parliament Block (smaller in height) ===
    glColor3f(0.70f, 0.65f, 0.60f);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f,  -5.0f);  // Bottom-left
        glVertex2f( 2.0f,  -5.0f);  // Bottom-right
        glVertex2f( 2.0f, 15.0f);  // Top-right
        glVertex2f(-2.0f, 15.0f);  // Top-left
    glEnd();


//glColor3f(0.70f, 0.65f, 0.60f);
glColor3f(0.50f, 0.46f, 0.42f);
glBegin(GL_QUADS);
    glVertex2f(15.0f, 17.95f);  // Top-left
    glVertex2f(25.0f, 19.0f);   // Top-right
    glVertex2f(25.0f, -10.0f);  // Bottom-right
    glVertex2f(15.0f, -10.0f);  // Bottom-left
glEnd();


// Far-right Parliament block (brownish light gray)
glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(25.0f, 18.91f);  // Top-left
    glVertex2f(35.0f, 19.0f);   // Top-right
    glVertex2f(35.0f, -10.0f);  // Bottom-right
    glVertex2f(25.0f, -10.0f);  // Bottom-left
glEnd();


// Far-right Parliament block (slanted top)
glColor3f(0.50f, 0.46f, 0.42f);
//glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(35.0f, 19.0f);   // Top-left
    glVertex2f(38.0f, 18.5f);   // Top-right
    glVertex2f(38.0f, -10.0f);  // Bottom-right
    glVertex2f(35.0f, -10.0f);  // Bottom-left
glEnd();



// Right-side Parliament block (slanted top)
glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(38.0f, 18.5f);             // Top-left
    glVertex2f(45.15077f, 18.462976f);    // Top-right
    glVertex2f(45.0f, -10.0f);            // Bottom-right
    glVertex2f(38.0f, -10.0f);            // Bottom-left
glEnd();



// Right-side Parliament block (slanted top)
//glColor3f(0.70f, 0.65f, 0.60f);
glColor3f(0.50f, 0.46f, 0.42f);
glBegin(GL_QUADS);
    glVertex2f(45.0f, 18.5f);   // Top-left
    glVertex2f(50.0f, 18.0f);   // Top-right
    glVertex2f(50.0f, -10.0f);  // Bottom-right
    glVertex2f(45.0f, -10.0f);  // Bottom-left
glEnd();


glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(50.0f, 18.0f);            // Top-left
    glVertex2f(52.0f, 18.0f);            // Top-right
    glVertex2f(52.02229f, -9.987966f);   // Bottom-right
    glVertex2f(50.0f, -10.0f);           // Bottom-left
glEnd();


//left side
// Left-side Parliament block (slanted top)
glColor3f(0.50f, 0.46f, 0.42f);
//glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(-15.0f, 17.96f);  // Top-left
    glVertex2f(-25.0f, 19.0f);   // Top-right
    glVertex2f(-25.0f, -10.0f);  // Bottom-right
    glVertex2f(-15.0f, -10.0f);  // Bottom-left
glEnd();


// Left-side Parliament block
glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(-25.0f, 19.0f);  // Top-left
    glVertex2f(-35.0f, 19.0f);  // Top-right
    glVertex2f(-35.0f, -10.0f); // Bottom-right
    glVertex2f(-25.0f, -10.0f); // Bottom-left
glEnd();


// Left-side Parliament block (slanted top)
glColor3f(0.50f, 0.46f, 0.42f);
//glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(-35.0f, 19.0f);   // Top-left
    glVertex2f(-38.0f, 18.5f);   // Top-right
    glVertex2f(-38.0f, -10.0f);  // Bottom-right
    glVertex2f(-35.0f, -10.0f);  // Bottom-left
glEnd();


// Left-side Parliament block (rectangle)
glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(-38.0f, 18.5f);  // Top-left
    glVertex2f(-45.0f, 18.5f);  // Top-right
    glVertex2f(-45.0f, -10.0f); // Bottom-right
    glVertex2f(-38.0f, -10.0f); // Bottom-left
glEnd();


// Far-left Parliament block (slanted top)
glColor3f(0.50f, 0.46f, 0.42f);
//glColor3f(0.70f, 0.65f, 0.60f);
glBegin(GL_QUADS);
    glVertex2f(-45.0f, 18.5f);  // Top-left
    glVertex2f(-50.0f, 18.0f);  // Top-right
    glVertex2f(-50.0f, -10.0f); // Bottom-right
    glVertex2f(-45.0f, -10.0f); // Bottom-left
glEnd();


glColor3f(0.70f, 0.65f, 0.60f); // same color as before
glBegin(GL_QUADS);
    glVertex2f(-50.0f, 18.0f);  // Top-left
    glVertex2f(-52.0f, 18.0f);  // Top-right
    glVertex2f(-52.0f, -10.0f); // Bottom-right
    glVertex2f(-50.0f, -10.0f); // Bottom-left
glEnd();


//Top part/////
glColor3f(0.70f, 0.65f, 0.60f); // beige/light brown
glBegin(GL_QUADS);
    glVertex2f(-14.0f, 20.0f);           // Bottom-left
    glVertex2f(-14.0f, 32.0f);           // Top-left
    glVertex2f(-3.0540458456062f, 30.0205520863372f); // Top-right
    glVertex2f(-3.0f, 20.0f);            // Bottom-right
glEnd();


glColor3f(0.70f, 0.65f, 0.60f); // beige/light brown
glBegin(GL_QUADS);
    glVertex2f(3.00f, 20.04f);                     // Bottom-left
    glVertex2f(2.9790932480187f, 30.0140987094893f); // Top-left
    glVertex2f(14.0f, 32.0f);                      // Top-right
    glVertex2f(14.0f, 20.0f);                      // Bottom-right
glEnd();


//glColor3f(0.70f, 0.65f, 0.60f);
glColor3f(0.50f, 0.46f, 0.42f); // beige/light brown
glBegin(GL_QUADS);
    glVertex2f(-3.01f, 21.99f); // Bottom-left
    glVertex2f(2.99f, 21.99f);  // Bottom-right
    glVertex2f(2.98f, 27.99f);  // Top-right
    glVertex2f(-3.04f, 27.99f); // Top-left
glEnd();


glColor3f(0.50f, 0.46f, 0.42f);
//glColor3f(0.70f, 0.65f, 0.60f); // beige/light brown
glBegin(GL_POLYGON);
    glVertex2f(-14.0f, 29.96f);
    glVertex2f(-18.0f, 30.0f);
    glVertex2f(-18.03f, 18.27f);
    glVertex2f(-15.0f, 17.96f);
    glVertex2f(-15.0f, 20.0f);
    glVertex2f(-14.0f, 20.0f);
glEnd();


glColor3f(0.50f, 0.46f, 0.42f);
//glColor3f(0.70f, 0.65f, 0.60f); // beige/light brown
glBegin(GL_QUADS);
glColor3f(0.50f, 0.46f, 0.42f);
    glVertex2f(-18.0f, 30.0f);     // Top-left
    glVertex2f(-20.0f, 29.0f);     // Top-right
    glVertex2f(-19.99f, 18.48f);   // Bottom-right
    glVertex2f(-18.03f, 18.27f);   // Bottom-left
glEnd();


glColor3f(0.50f, 0.46f, 0.42f); // back (darker)
 // beige/light brown
glBegin(GL_POLYGON);
    glVertex2f(14.0f, 30.0f);
    glVertex2f(18.0f, 30.0f);
    glVertex2f(17.95f, 18.23f);
    glVertex2f(15.0f, 17.95f);
    glVertex2f(15.0f, 20.0f);
    glVertex2f(14.0f, 20.0f);
glEnd();


glColor3f(0.70f, 0.65f, 0.60f); // beige/light brown
glBegin(GL_QUADS);
    glVertex2f(-20.0f, 30.0f);  // Top-left
    glVertex2f(-18.0f, 30.0f);  // Top-right
    glVertex2f(-18.0f, 18.0f);  // Bottom-right
    glVertex2f(-20.0f, 18.0f);  // Bottom-left
glEnd();


glColor3f(0.70f, 0.65f, 0.60f); // beige/light brown
glBegin(GL_QUADS);
    glVertex2f(18.0f, 30.0f);     // Top-left
    glVertex2f(20.0f, 29.0f);     // Top-right
    glVertex2f(20.01f, 18.43f);   // Bottom-right
    glVertex2f(17.95f, 18.23f);   // Bottom-left
glEnd();




glColor3f(0.80f, 0.90f, 0.95f);

drawCircle(-20.0f, 0.0f, 4.19f, 100);

glColor3f(0.80f, 0.90f, 0.95f);

drawCircle(20.0f, 0.0f, 4.19f, 100);

////left side windows
glColor3f(0.80f, 0.90f, 0.95f); // beige/light brown (adjust as needed)
glBegin(GL_TRIANGLES);
    glVertex2f(-33.0f, 2.0f);  // Left vertex
    glVertex2f(-30.0f, 12.0f); // Top vertex
    glVertex2f(-27.0f, 2.0f);  // Right vertex
glEnd();

glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color
glBegin(GL_QUADS);
    glVertex2f(-33.0f, -9.0f);  // Bottom-left
    glVertex2f(-33.0f, 0.0f);   // Top-left
    glVertex2f(-27.0f, 0.0f);   // Top-right
    glVertex2f(-27.0f, -9.0f);  // Bottom-right
glEnd();


glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color

glBegin(GL_QUADS);
    glVertex2f(-44.0f, -9.0f);                 // Bottom-left
    glVertex2f(-44.0f, 0.0f);                  // Top-left
    glVertex2f(-39.0f, 0.0f);                  // Top-right
    glVertex2f(-39.0270681498887f, -8.9873538266064f); // Bottom-right (slightly slanted)
glEnd();



glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color

glBegin(GL_TRIANGLES);
    glVertex2f(-44.0f, 2.0f);                   // Left base
    glVertex2f(-41.7929414302267f, 11.9952944138899f); // Top apex
    glVertex2f(-39.0f, 2.0f);                   // Right base
glEnd();
glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color

glBegin(GL_QUADS);
    glVertex2f(27.0f, -8.0f); // Bottom-left
    glVertex2f(27.0f, 0.0f);  // Top-left
    glVertex2f(33.0f, 0.0f);  // Top-right
    glVertex2f(33.0f, -8.0f); // Bottom-right
glEnd();

glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color

glBegin(GL_TRIANGLES);
    glVertex2f(27.0f, 2.0f);                    // Left base
    glVertex2f(29.6966522835819f, 12.1000136401746f); // Top apex
    glVertex2f(33.0f, 2.0f);                    // Right base
glEnd();


glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color

glBegin(GL_QUADS);
    glVertex2f(39.0f, -9.0f);         // Bottom-left
    glVertex2f(39.0f, 0.0f);         // Top-left (slightly slanted)
    glVertex2f(44.0f, 0.0f);          // Top-right
    glVertex2f(44.0f, -9.0f);         // Bottom-right
glEnd();



glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color

glBegin(GL_TRIANGLES);
    glVertex2f(39.0f, 2.0f);  // Left base
    glVertex2f(41.0f, 12.0f); // Top apex
    glVertex2f(44.0f, 2.0f);  // Right base
glEnd();


glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color
drawCircle(-8.312953510809f, 21.0373648311487f, 3.67f, 100); // 100 segments for smooth circle
glColor3f(0.70f, 0.65f, 0.60f); // beige / light brown


glBegin(GL_QUADS);
    glVertex2f(-15.0f, 20.0f); // Top-left
    glVertex2f(-2.0f, 20.0f);  // Top-right
    glVertex2f(-2.0f, 16.0f);  // Bottom-right
    glVertex2f(-15.0f, 16.0f); // Bottom-left
glEnd();


glColor3f(0.80f, 0.90f, 0.95f); // light blue / glass color
drawCircle(8.6461868396297f, 21.035105113385f, 3.89f, 100); // smooth circle



glColor3f(0.70f, 0.65f, 0.60f); // beige / light brown
glBegin(GL_QUADS);
    glVertex2f(1.9970611024403f, 20.045295658815f); // Top-left
    glVertex2f(15.0f, 20.0f);                       // Top-right
    glVertex2f(15.0f, 16.0f);                       // Bottom-right
    glVertex2f(1.99f, 16.0f);                        // Bottom-left
glEnd();


glColor3f(0.50f, 0.46f, 0.42f); // darker brown
glBegin(GL_QUADS);
    glVertex2f(-3.0f, 20.0f);  // Top-left
    glVertex2f(-2.0f, 20.0f);  // Top-right
    glVertex2f(-2.0f, -10.0f); // Bottom-right
    glVertex2f(-3.0f, -10.0f); // Bottom-left
glEnd();


glColor3f(0.50f, 0.46f, 0.42f); // darker brown

glBegin(GL_QUADS);
    glVertex2f(1.9970611024403f, 20.045295658815f);
    glVertex2f(3.0f, 20.04f);
    glVertex2f(3.0f, -10.0f);
    glVertex2f(2.0f, -10.0f);
glEnd();


//stairs

glColor3f(0.439f, 0.502f, 0.565f);

glBegin(GL_QUADS);
    glVertex2f(-52.0f, -10.0f);
    glVertex2f(-52.0f, -11.5f);
    glVertex2f(52.0f, -11.5f);
    glVertex2f(52.0222941471944f, -9.9879657467262f);
glEnd();


glColor3f(0.878f, 0.478f, 0.373f);
glBegin(GL_QUADS);
    glVertex2f(-45.0f, -11.5f); // Top-left
    glVertex2f(-45.0f, -13.0f);
    glVertex2f(45.0f, -13.0f);
    glVertex2f(45.0f, -11.5f);
glEnd();


glColor3f(0.439f, 0.502f, 0.565f);
glBegin(GL_QUADS);
    glVertex2f(-38.0f, -13.0f); // Top-left
    glVertex2f(-38.0f, -14.5f);
    glVertex2f(38.0f, -14.5f);
    glVertex2f(38.0f, -13.0f);
glEnd();


glColor3f(0.878f, 0.478f, 0.373f);
glBegin(GL_QUADS);
    glVertex2f(-31.0f, -14.5f);
    glVertex2f(-31.0f, -16.0f);
    glVertex2f(31.0f, -16.0f);
    glVertex2f(31.0f, -14.5f);
glEnd();



//white color

glColor3f(0.000f, 0.412f, 0.580f);
glBegin(GL_QUADS);
    glVertex2f(-2, -4.9734565241067);// Top-left
    glVertex2f(-2.0f, -10.0f);
    glVertex2f(2.0f, -10.0f);                      // Top-right
    glVertex2f(1.9995109221815f, -5.00000000f);
glEnd();


}




void flagR(){                //OBJ9

glColor3f(0.835f, 0.271f, 0.106f);
glBegin(GL_QUADS);
    glVertex2f(-0.3f, -10.0f);// Top-left
    glVertex2f(0.3f, -10.0f);
    glVertex2f(0.3f, 16.0f);                      // Top-right
    glVertex2f(-0.3f, 16.0f);
glEnd();


glColor3f(0.0f, 0.502f, 0.0f);
glBegin(GL_QUADS);
    glVertex2f(0.3f, 15.0f);// Top-left
    glVertex2f(0.3f, 11.0f);
    glVertex2f(5.8f, 11.0f);                      // Top-right
    glVertex2f(5.8f, 15.0f);
glEnd();


glColor3f(1.0f, 0.0f, 0.0f);
drawCircle(3.05f, 13.0f, 1.2609520213f, 100);


}

void roadh(){

    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(-120.0f, -35.0f); // Bottom-left
        glVertex2f(-120.0f, -70.0f); // Top-left
        glVertex2f(120.0f, -70.0f); // Top-right
        glVertex2f(120.0f, -35.0f); // Bottom-right
    glEnd();



glColor3f(1.0f, 1.0f, 1.0f);   // white


// strip 1
glBegin(GL_QUADS);
    glVertex2f(-85.0f, -51.0f); // top-left
    glVertex2f(-65.0f, -51.0f); // top-right
    glVertex2f(-65.0f, -53.0f); // bottom-right
    glVertex2f(-85.0f, -53.0f); // bottom-left
glEnd();

// strip 2
glBegin(GL_QUADS);
    glVertex2f(-35.0f, -51.0f);
    glVertex2f(-15.0f, -51.0f);
    glVertex2f(-15.0f, -53.0f);
    glVertex2f(-35.0f, -53.0f);
glEnd();


// strip 3
glBegin(GL_QUADS);
    glVertex2f(15.0f, -51.0f);
    glVertex2f(35.0f, -51.0f);
    glVertex2f(35.0f, -53.0f);
    glVertex2f(15.0f, -53.0f);
glEnd();


// strip 4
glBegin(GL_QUADS);
    glVertex2f(65.0f, -51.0f);
    glVertex2f(85.0f, -51.0f);
    glVertex2f(85.0f, -53.0f);
    glVertex2f(65.0f, -53.0f);
glEnd();

}


void lakeh(){                         //OBJ7

    glColor3f(0.000f, 0.412f, 0.580f);   // bright pool cyan
   // Light aqua blue

glBegin(GL_POLYGON);
    glVertex2f(-52.0f, -6.0f); // Top-left
    glVertex2f(-62.0f, -18.0f);                        // Top-right
    glVertex2f(-48.0f, -26.0f);
    glVertex2f(48.0f, -26.0f);                       // Bottom-right
    glVertex2f(62.0f, -18.0f);
    glVertex2f(52.0193f, -5.9999f);                  // Bottom-left
glEnd();




}

void grassR(){                          //OBJ6

    glColor3f(0.0f, 0.6f, 0.0f);// ; // light sky blue
    glBegin(GL_QUADS);
        glVertex2f(-120.0f, 7.0f); // Bottom-left
        glVertex2f(-120.0f, -35.0f); // Top-left
        glVertex2f(120.0f, -35.0f); // Top-right
        glVertex2f(120.0f, 7.0f); // Bottom-right
    glEnd();


}


void skyRR(){                                          //OBJ1




    glBegin(GL_QUADS);
        glVertex2f(-120.0f, 70.0f); // Bottom-left
        glVertex2f(-120.0f, 7.0f); // Top-left
        glVertex2f(120.0f, 7.0f); // Top-right
        glVertex2f(120.0f, 70.0f); // Bottom-right
    glEnd();



}





void carR(){         //OBJ12


    glPushMatrix();
    glTranslatef(_moveR, 0.0f, 0.0f);


    glColor3f(1.0f, 0.0f, 0.0f); // light sky blue
    glBegin(GL_QUADS);
        glVertex2f(-85.5f, -59.0f); //lower body
        glVertex2f(-85.5f, -67.0f);
        glVertex2f(-42.0f, -67.0f);
        glVertex2f(-42.0f, -59.0f);
    glEnd();



    glColor3f(1.0f, 0.0f, 0.0f); // light sky blue
    glBegin(GL_QUADS);
        glVertex2f(-78.5f, -59.0f); //upper body
        glVertex2f(-48.0f, -59.0f);
        glVertex2f(-56.0f, -52.5f);
        glVertex2f(-70.5f, -52.5f);
    glEnd();



    glColor3f(0.847f, 0.894f, 0.914f); // light sky blue
    glBegin(GL_QUADS);
        glVertex2f(-70.5f, -53.3f); //front window
        glVertex2f(-75.5f, -58.2f);
        glVertex2f(-65.0f, -58.2f);
        glVertex2f(-65.0f, -53.3f);
    glEnd();



    glColor3f(0.847f, 0.894f, 0.914f); // light sky blue
    glBegin(GL_QUADS);
        glVertex2f(-64.2f, -53.3f); //back window
        glVertex2f(-64.2f, -58.2f);
        glVertex2f(-53.0f, -58.2f);
        glVertex2f(-56.5f, -53.3f);
    glEnd();



    /*glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(-53.5934693152002f, -66.1347127510148f, 3.15f, 100);//back wheel


    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(-75.0f,  -66.1171161605236f, 3.15f, 100); //front wheel*/



    // wheels: translate to wheel center, rotate, draw circle at origin
        glPushMatrix();
            glTranslatef(-53.5934693152002f, -66.1347127510148f, 0.0f);
            glRotatef(angleR, 0.0f, 0.0f, 1.0f);
            glColor3f(0.0f, 0.0f, 0.0f);
            drawCircle(0.0f, 0.0f, 3.15f, 100);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(-75.0f, -66.1171161605236f, 0.0f);
            glRotatef(angleR, 0.0f, 0.0f, 1.0f);
            glColor3f(0.0f, 0.0f, 0.0f);
            drawCircle(0.0f, 0.0f, 3.15f, 100);
        glPopMatrix();

    glPopMatrix();


}





void carL() {                   //OBJ13


        glPushMatrix();
        glTranslatef(_moveL, 0.0f, 0.0f);


    // body (mirrored version of your carR measurements, positioned near strip 3)
    glColor3f(0.000f, 0.467f, 0.745f); // pure blue
    glBegin(GL_QUADS);
        glVertex2f(46.75f, -38.0f);  // lower body - top-left
        glVertex2f(46.75f, -46.0f);  // lower body - bottom-left
        glVertex2f(3.25f,  -46.0f);  // lower body - bottom-right
        glVertex2f(3.25f,  -38.0f);  // lower body - top-right
    glEnd();

    glColor3f(0.000f, 0.467f, 0.745f); // pure blue
    glBegin(GL_QUADS);
        glVertex2f(39.75f, -38.0f);   // upper body - front/top
        glVertex2f(9.25f,  -38.0f);   // upper body - back/top
        glVertex2f(17.25f, -31.5f);   // upper body - back/peak
        glVertex2f(31.75f, -31.5f);   // upper body - front/peak
    glEnd();

    // front window (mirrored positions)
    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(31.75f, -32.3f);
        glVertex2f(36.75f, -37.2f);
        glVertex2f(26.25f, -37.2f);
        glVertex2f(26.25f, -32.3f);
    glEnd();

    // back window (mirrored positions)
    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(25.45f, -32.3f);
        glVertex2f(25.45f, -37.2f);
        glVertex2f(14.25f, -37.2f);
        glVertex2f(17.75f, -32.3f);
    glEnd();




    // wheels (same radii as carR) with rotation
        glPushMatrix();
            glTranslatef(14.8434693152002f, -45.1347127510148f, 0.0f);
            glRotatef(angleL, 0.0f, 0.0f, 1.0f);
            glColor3f(0.0f, 0.0f, 0.0f);
            drawCircle(0.0f, 0.0f, 3.15f, 100);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(36.25f, -45.1171161605236f, 0.0f);
            glRotatef(angleL, 0.0f, 0.0f, 1.0f);
            glColor3f(0.0f, 0.0f, 0.0f);
            drawCircle(0.0f, 0.0f, 3.15f, 100);
        glPopMatrix();

    glPopMatrix();


}




void treeR1(){                         //OBJ19

    glColor3f(0.835f, 0.271f, 0.106f); // trunk
    glBegin(GL_QUADS);
        glVertex2f(-110.5f, -10.0f);
        glVertex2f(-108.5f, -10.0f);
        glVertex2f(-109.0f,  2.0f);
        glVertex2f(-110.0f,  2.0f);
    glEnd();

    glColor3f(0.486f, 0.988f, 0.0f); // Lawn Green
    DrawCircle(-109.5498186306882f, 5.0541512644179f, 3.897415865f, 100);
    DrawCircle(-105.5844442336446f, 4.6888668121483f, 3.78836254f, 100);
    DrawCircle(-113.6479113174759f, 4.9028645726310f, 3.8911034165f, 100);
    DrawCircle(-109.5405095058073f, 9.1634362866119f, 4.0512846199f, 100);
}

void treeR2(){

    glColor3f(0.835f, 0.271f, 0.106f); // trunk
    glBegin(GL_QUADS);
        glVertex2f(-90.5f, -10.0f);
        glVertex2f(-88.5f, -10.0f);
        glVertex2f(-89.0f,  2.0f);
        glVertex2f(-90.0f,  2.0f);
    glEnd();

    glColor3f(0.486f, 0.988f, 0.0f); // Lawn Green
    DrawCircle(-89.5498186306882f, 5.0541512644179f, 3.897415865f, 100);
    DrawCircle(-85.5844442336446f, 4.6888668121483f, 3.78836254f, 100);
    DrawCircle(-93.6479113174759f, 4.9028645726310f, 3.8911034165f, 100);
    DrawCircle(-89.5405095058073f, 9.1634362866119f, 4.0512846199f, 100);
}

void treeR3(){
    glColor3f(0.835f, 0.271f, 0.106f); // trunk
    glBegin(GL_QUADS);
        glVertex2f(-70.5f, -10.0f);
        glVertex2f(-68.5f, -10.0f);
        glVertex2f(-69.0f,  2.0f);
        glVertex2f(-70.0f,  2.0f);
    glEnd();

    glColor3f(0.486f, 0.988f, 0.0f); // Lawn Green
    DrawCircle(-69.5498186306882f, 5.0541512644179f, 3.897415865f, 100);
    DrawCircle(-65.5844442336446f, 4.6888668121483f, 3.78836254f, 100);
    DrawCircle(-73.6479113174759f, 4.9028645726310f, 3.8911034165f, 100);
    DrawCircle(-69.5405095058073f, 9.1634362866119f, 4.0512846199f, 100);
}

void treeR4(){

    glColor3f(0.835f, 0.271f, 0.106f); // trunk
    glBegin(GL_QUADS);
        glVertex2f(68.5f,  -10.0f);
        glVertex2f(70.5f,  -10.0f);
        glVertex2f(70.0f,   2.0f);
        glVertex2f(69.0f,   2.0f);
    glEnd();

    glColor3f(0.486f, 0.988f, 0.0f); // Lawn Green
    DrawCircle(69.45018137f, 5.0541512644179f, 3.897415865f, 100);
    DrawCircle(73.41555577f, 4.6888668121483f, 3.78836254f, 100);
    DrawCircle(65.35208868f, 4.9028645726310f, 3.8911034165f, 100);
    DrawCircle(69.45949049f, 9.1634362866119f, 4.0512846199f, 100);
}

void treeR5(){

    glColor3f(0.835f, 0.271f, 0.106f); // trunk
    glBegin(GL_QUADS);
        glVertex2f(88.5f,  -10.0f);
        glVertex2f(90.5f,  -10.0f);
        glVertex2f(90.0f,   2.0f);
        glVertex2f(89.0f,   2.0f);
    glEnd();

    glColor3f(0.486f, 0.988f, 0.0f); // Lawn Green
    DrawCircle(89.45018137f, 5.0541512644179f, 3.897415865f, 100);
    DrawCircle(93.41555577f, 4.6888668121483f, 3.78836254f, 100);
    DrawCircle(85.35208868f, 4.9028645726310f, 3.8911034165f, 100);
    DrawCircle(89.45949049f, 9.1634362866119f, 4.0512846199f, 100);
}

void treeR6(){

    glColor3f(0.835f, 0.271f, 0.106f); // trunk
    glBegin(GL_QUADS);
        glVertex2f(108.5f, -10.0f);
        glVertex2f(110.5f, -10.0f);
        glVertex2f(110.0f,  2.0f);
        glVertex2f(109.0f,  2.0f);
    glEnd();

    glColor3f(0.486f, 0.988f, 0.0f); // Lawn Green
    DrawCircle(109.45018137f, 5.0541512644179f, 3.897415865f, 100);
    DrawCircle(113.41555577f, 4.6888668121483f, 3.78836254f, 100);
    DrawCircle(105.35208868f, 4.9028645726310f, 3.8911034165f, 100);
    DrawCircle(109.45949049f, 9.1634362866119f, 4.0512846199f, 100);
}




void cloudR1(){    //OBJ5

    glPushMatrix();
    glTranslatef(_movecloudR1, 0.0f, 0.0f);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(-101.6894401503163f, 51.8977519815438f, 5.438981f, 100);
    drawCircle(-95.0f,              50.0f,             5.397919f, 100);
    drawCircle(-87.2508990605334f,  51.755018379479f,  5.303061f, 100);
    drawCircle(-94.7787204802028f,  55.6319170027506f, 5.398239f, 100);

    glPopMatrix();

}





void cloudR2(){



glPushMatrix();
    glTranslatef(_movecloudR2, 0.0f, 0.0f);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(-46.6894401503163f, 51.8977519815438f, 5.438981f, 100);
    drawCircle(-40.0f,              50.0f,             5.397919f, 100);
    drawCircle(-32.2508990605334f,  51.755018379479f,  5.303061f, 100);
    drawCircle(-39.7787204802028f,  55.6319170027506f, 5.398239f, 100);

    glPopMatrix();


}




void cloudR3(){


glPushMatrix();
    glTranslatef(_movecloudR3, 0.0f, 0.0f);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(18.3105598496837f,  51.8977519815438f, 5.438981f, 100);
    drawCircle(25.0f,              50.0f,             5.397919f, 100);
    drawCircle(32.7491009394666f,  51.755018379479f,  5.303061f, 100);
    drawCircle(25.2212795197972f,  55.6319170027506f, 5.398239f, 100);

    glPopMatrix();

}





void lamppostR(){                 //OBJ11

//1
glColor3f(0.f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2f(-106.3f, -20.0f);
    glVertex2f(-106.3f, -35.0f);
    glVertex2f(-105.1f, -35.0f);
    glVertex2f(-105.1f, -20.0f);
glEnd();

glColor3f(1.0f, 0.870588f, 0.129412f);
drawCircle(-105.701993136545f, -17.4878046292997f, 2.5172f, 100);

//2
glColor3f(0.f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2f(-41.3f, -20.0f);
    glVertex2f(-41.3f, -35.0f);
    glVertex2f(-40.1f, -35.0f);
    glVertex2f(-40.1f, -20.0f);
glEnd();

glColor3f(1.0f, 0.870588f, 0.129412f);
drawCircle(-40.701993136545f, -17.4878046292997f, 2.5172f, 100);

//3
glColor3f(0.f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2f(23.7f, -20.0f);
    glVertex2f(23.7f, -35.0f);
    glVertex2f(24.9f, -35.0f);
    glVertex2f(24.9f, -20.0f);
glEnd();

glColor3f(1.0f, 0.870588f, 0.129412f);
drawCircle(24.298006863455f, -17.4878046292997f, 2.5172f, 100);

//4
glColor3f(0.f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2f(86.7f, -20.0f);
    glVertex2f(86.7f, -35.0f);
    glVertex2f(87.9f, -35.0f);
    glVertex2f(87.9f, -20.0f);
glEnd();

glColor3f(1.0f, 0.870588f, 0.129412f);
drawCircle(87.298006863455f, -17.4878046292997f, 2.5172f, 100);

}


void sunR(){                                //OBJ3


glColor3f(1.0f, 0.5f, 0.0f);
drawCircle(84.156797262483f, 54.1523915614782f, 9.1f, 100);



}



void moonR(){                                           //OBJ2


glColor3f(1.0f, 1.0f, 0.0f);
drawCircle(0.4f, 54.5f, 8.3f, 100);


}

void flower1(){                            //OBJ10
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-68.8568617531582f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(-66.9092763578835f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(-65.1465809853644f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(-67.1024791697367f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-67.00780485624352f, -29.628224539031415f, 1.0988645003f, 100);
}

void flower2(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-79.8568617531582f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(-77.9092763578835f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(-76.1465809853644f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(-78.1024791697367f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-78.00780485624352f, -29.628224539031415f, 1.0988645003f, 100);
}

void flower3(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-90.8568617531582f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(-88.9092763578835f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(-87.1465809853644f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(-89.1024791697367f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-89.00780485624352f, -29.628224539031415f, 1.0988645003f, 100);
}

void flower4(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-101.8568617531582f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(-99.9092763578835f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(-98.1465809853644f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(-100.1024791697367f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-100.00780485624352f, -29.628224539031415f, 1.0988645003f, 100);
}

void flower5() {
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-112.8568617531582f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(-110.9092763578835f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(-109.1465809853644f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(-111.1024791697367f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-111.00780485624352f, -29.628224539031415f, 1.0988645003f, 100);
}




void flower6(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-68.8568617531582f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(-66.9092763578835f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(-65.1465809853644f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(-67.1024791697367f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-67.00780485624352f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower7(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-79.8568617531582f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(-77.9092763578835f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(-76.1465809853644f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(-78.1024791697367f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-78.00780485624352f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower8(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-90.8568617531582f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(-88.9092763578835f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(-87.1465809853644f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(-89.1024791697367f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-89.00780485624352f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower9(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-101.8568617531582f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(-99.9092763578835f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(-98.1465809853644f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(-100.1024791697367f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-100.00780485624352f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower10() {
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(-112.8568617531582f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(-110.9092763578835f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(-109.1465809853644f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(-111.1024791697367f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(-111.00780485624352f, -21.628224539031415f, 1.0988645003f, 100);
}







void flower11(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(111.143138246842f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(113.090723642117f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(114.853419014636f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(112.897520830263f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(112.992195143756f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower12(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(100.143138246842f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(102.090723642117f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(103.853419014636f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(101.897520830263f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(101.992195143756f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower13(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(89.143138246842f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(91.090723642117f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(92.853419014636f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(90.897520830263f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(90.992195143756f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower14(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(78.143138246842f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(80.090723642117f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(81.853419014636f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(79.897520830263f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(79.992195143756f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower15() {
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(67.143138246842f, -21.6792565889901f, 1.3048416456f, 100);
    drawCircle(69.090723642117f, -23.4029519766894f, 1.3048416456f, 100);
    drawCircle(70.853419014636f, -21.4895862986890f, 1.3048416456f, 100);
    drawCircle(68.897520830263f, -19.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(68.992195143756f, -21.628224539031415f, 1.0988645003f, 100);
}

void flower16(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(111.143138246842f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(113.090723642117f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(114.853419014636f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(112.897520830263f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(112.992195143756f, -29.628224539031415f, 1.0988645003f, 100);
}

void flower17(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(100.143138246842f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(102.090723642117f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(103.853419014636f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(101.897520830263f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(101.992195143756f, -29.628224539031415f, 1.0988645003f, 100);
}

void flower18(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(89.143138246842f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(91.090723642117f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(92.853419014636f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(90.897520830263f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(90.992195143756f, -29.628224539031415f, 1.0988645003f, 100);
}

void flower19(){
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(78.143138246842f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(80.090723642117f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(81.853419014636f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(79.897520830263f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(79.992195143756f, -29.628224539031415f, 1.0988645003f, 100);
}

void flower20() {
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(67.143138246842f, -29.6792565889901f, 1.3048416456f, 100);
    drawCircle(69.090723642117f, -31.4029519766894f, 1.3048416456f, 100);
    drawCircle(70.853419014636f, -29.4895862986890f, 1.3048416456f, 100);
    drawCircle(68.897520830263f, -27.7619758395500f, 1.3048416456f, 100);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawCircle(68.992195143756f, -29.628224539031415f, 1.0988645003f, 100);
}






void busL() {                         //OBJ14
    glPushMatrix();
    glTranslatef(movebus, 0.0f, 0.0f);

    // body (mirrored version of your carR measurements, positioned near strip 3)
    glColor3f(0.004f, 0.310f, 0.525f); // pure blue
    glBegin(GL_POLYGON);
        glVertex2f(-27.0f+60.0f, -67.0f);  // lower body - top-left
        glVertex2f(7.5f+60.0f, -67.0f);  // lower body - bottom-left
        glVertex2f(7.5f+60.0f, -51.5f);  // lower body - bottom-right
        glVertex2f(-23.5f+60.0f, -51.5f);
        glVertex2f(-27.0f+60.0f, -58.5f);  // lower body - top-right
    glEnd();

   glColor3f(0.847f, 0.894f, 0.914f); // pure blue
    glBegin(GL_QUADS);
        glVertex2f(-23.3f+60.0f, -53.6f);   // upper body - front/top
        glVertex2f(-25.5f+60.0f, -58.5f);   // upper body - back/top
        glVertex2f(-20.3f+60.0f, -58.5f);   // upper body - back/peak
        glVertex2f(-20.3f+60.0f, -53.6f);   // upper body - front/peak
    glEnd();

    // front window (mirrored positions)
    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(-20.0f+60.0f, -53.6f);
        glVertex2f(-20.0f+60.0f, -58.5f);
        glVertex2f(-14.5f+60.0f, -58.5f);
        glVertex2f(-14.5f+60.0f, -53.6f);
    glEnd();

    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(-12.5f+60.0f, -53.6f);
        glVertex2f(-12.5f+60.0f, -58.5f);
        glVertex2f(-8.1f+60.0f, -58.5f);
        glVertex2f(-8.1f+60.0f, -53.6f);
    glEnd();

    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(-7.8f+60.0f, -53.6f);
        glVertex2f(-7.8f+60.0f, -58.5f);
        glVertex2f(-2.0f+60.0f, -58.5f);
        glVertex2f(-2.0f+60.0f, -53.6f);
    glEnd();

     glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(-1.7f+60.0f, -53.6f);
        glVertex2f(-1.7f+60.0f, -58.5f);
        glVertex2f(5.0f+60.0f, -58.5f);
        glVertex2f(5.0f+60.0f, -53.6f);
    glEnd();

   // wheels (same radii as carR)
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(-18.7728574535663f+60.0f, -65.6882591841761f, 3.15f, 100); // back wheel

    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(-1.0f+60.0f, -66.0f, 3.15f, 100); // front wheel

    glPopMatrix();
}




void busR() {                        //OBJ15



    glPushMatrix();
    glTranslatef(movebusR, 0.0f, 0.0f);

    // Body (mirrored + left shift)
    glColor3f(1.0f, 0.5f, 0.0f); // orange // yellow
    glBegin(GL_POLYGON);
        glVertex2f(-38.0f, -45.0f);    // -18 - 20 = -38
        glVertex2f(-72.5f, -45.0f);    // -52.5 - 20 = -72.5
        glVertex2f(-72.5f, -29.5f);
        glVertex2f(-41.5f, -29.5f);    // -21.5 - 20 = -41.5
        glVertex2f(-38.0f, -36.5f);
    glEnd();

    // Upper body
    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(-41.7f, -31.6f);    // -21.7 - 20 = -41.7
        glVertex2f(-39.5f, -36.5f);
        glVertex2f(-44.7f, -36.5f);
        glVertex2f(-44.7f, -31.6f);
    glEnd();

    // Windows
    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(-45.0f, -31.6f);    // -25 - 20 = -45
        glVertex2f(-45.0f, -36.5f);
        glVertex2f(-50.5f, -36.5f);
        glVertex2f(-50.5f, -31.6f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-52.5f, -31.6f);    // -32.5 - 20 = -52.5
        glVertex2f(-52.5f, -36.5f);
        glVertex2f(-56.9f, -36.5f);    // -36.9 - 20 = -56.9
        glVertex2f(-56.9f, -31.6f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-57.2f, -31.6f);    // -37.2 - 20 = -57.2
        glVertex2f(-57.2f, -36.5f);
        glVertex2f(-63.0f, -36.5f);    // -43 - 20 = -63
        glVertex2f(-63.0f, -31.6f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-63.3f, -31.6f);    // -43.3 - 20 = -63.3
        glVertex2f(-63.3f, -36.5f);
        glVertex2f(-70.0f, -36.5f);    // -50 - 20 = -70
        glVertex2f(-70.0f, -31.6f);
    glEnd();

    // Wheels
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(-46.2271425464337f, -43.6882591841761f, 3.15f, 100); // -26.227 - 20
    drawCircle(-64.0f, -44.0f, 3.15f, 100);


    glPopMatrix();
}




void PlaneR(){                       //OBJ18

    glPushMatrix();
    glTranslatef(movePlaneR, 0.0f, 0.0f);

     glColor3f(0.0f, 0.5f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(-67.0f, 53.0f);
        glVertex2f(-67.0f, 49.0f);
        glVertex2f(-51.0f, 49.0f);
        glVertex2f(-51.0f, 53.0f);
    glEnd();


    glBegin(GL_POLYGON);
        glVertex2f(-51.0f, 53.0f);
        glVertex2f(-51.0f, 49.0f);
        glVertex2f(-42.0f, 49.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-69.0f, 56.0f);
        glVertex2f(-67.0f, 53.0f);
        glVertex2f(-65.0f, 53.0f);
        glVertex2f(-67.0f, 56.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-62.0f, 56.0f);
        glVertex2f(-60.0f, 53.0f);
        glVertex2f(-58.0f, 53.0f);
        glVertex2f(-60.0f, 56.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-59.5f, 49.0f);
        glVertex2f(-62.0f, 46.0f);
        glVertex2f(-60.0f, 46.0f);
        glVertex2f(-57.5f, 49.0f);
    glEnd();

    // windows (y - 2.0)
    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(-66.0f, 52.0f);
        glVertex2f(-66.0f, 50.0f);
        glVertex2f(-64.3f, 50.0f);
        glVertex2f(-64.3f, 52.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-64.0f, 52.0f);
        glVertex2f(-64.0f, 50.0f);
        glVertex2f(-62.3f, 50.0f);
        glVertex2f(-62.3f, 52.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-62.0f, 52.0f);
        glVertex2f(-62.0f, 50.0f);
        glVertex2f(-60.3f, 50.0f);
        glVertex2f(-60.3f, 52.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-60.0f, 52.0f);
        glVertex2f(-60.0f, 50.0f);
        glVertex2f(-58.3f, 50.0f);
        glVertex2f(-58.3f, 52.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-58.0f, 52.0f);
        glVertex2f(-58.0f, 50.0f);
        glVertex2f(-56.3f, 50.0f);
        glVertex2f(-56.3f, 52.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-56.0f, 52.0f);
        glVertex2f(-56.0f, 50.0f);
        glVertex2f(-54.3f, 50.0f);
        glVertex2f(-54.3f, 52.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-54.0f, 52.0f);
        glVertex2f(-54.0f, 50.0f);
        glVertex2f(-52.3f, 50.0f);
        glVertex2f(-52.3f, 52.0f);
    glEnd();






    glPopMatrix();
}





void PlaneL() {                    //OBJ16
    glPushMatrix();
    glTranslatef(movePlaneL, 0.0f, 0.0f);

    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(67.0f, 60.0f);
        glVertex2f(67.0f, 56.0f);
        glVertex2f(51.0f, 56.0f);
        glVertex2f(51.0f, 60.0f);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(51.0f, 60.0f);
        glVertex2f(51.0f, 56.0f);
        glVertex2f(42.0f, 56.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(69.0f, 63.0f);
        glVertex2f(67.0f, 60.0f);
        glVertex2f(65.0f, 60.0f);
        glVertex2f(67.0f, 63.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(62.0f, 63.0f);
        glVertex2f(60.0f, 60.0f);
        glVertex2f(58.0f, 60.0f);
        glVertex2f(60.0f, 63.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(59.5f, 56.0f);
        glVertex2f(62.0f, 53.0f);
        glVertex2f(60.0f, 53.0f);
        glVertex2f(57.5f, 56.0f);
    glEnd();

    // windows (same layout), shifted up +1 from previous
    glColor3f(0.847f, 0.894f, 0.914f);
    glBegin(GL_QUADS);
        glVertex2f(66.0f, 59.0f);
        glVertex2f(66.0f, 57.0f);
        glVertex2f(64.3f, 57.0f);
        glVertex2f(64.3f, 59.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(64.0f, 59.0f);
        glVertex2f(64.0f, 57.0f);
        glVertex2f(62.3f, 57.0f);
        glVertex2f(62.3f, 59.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(62.0f, 59.0f);
        glVertex2f(62.0f, 57.0f);
        glVertex2f(60.3f, 57.0f);
        glVertex2f(60.3f, 59.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(60.0f, 59.0f);
        glVertex2f(60.0f, 57.0f);
        glVertex2f(58.3f, 57.0f);
        glVertex2f(58.3f, 59.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(58.0f, 59.0f);
        glVertex2f(58.0f, 57.0f);
        glVertex2f(56.3f, 57.0f);
        glVertex2f(56.3f, 59.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(56.0f, 59.0f);
        glVertex2f(56.0f, 57.0f);
        glVertex2f(54.3f, 57.0f);
        glVertex2f(54.3f, 59.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(54.0f, 59.0f);
        glVertex2f(54.0f, 57.0f);
        glVertex2f(52.3f, 57.0f);
        glVertex2f(52.3f, 59.0f);
    glEnd();

    glPopMatrix();
}








void starR() {                                //OBJ4

    glColor3f(1.0f, 1.0f, 1.0f);

    //main start
    glBegin(GL_POLYGON);
    glVertex2f(-73.7852880890546, 55.1709157687815);
    glVertex2f(-73.9510334228628, 54.8626294478984);
    glVertex2f(-74.3024135305362, 54.7897015010228);
    glVertex2f(-74.0703700632047, 54.5377685936344);
    glVertex2f(-74.1101489433187, 54.1764437659327);
    glVertex2f(-73.7852880890546, 54.3289294730362);
    glVertex2f(-73.4637421414666, 54.1797586726089);
    glVertex2f(-73.5035210215806, 54.5278238736059);
    glVertex2f(-73.2681626475729, 54.7996462210513);
    glVertex2f(-73.612912941894, 54.8493698211937);

    glEnd();





    // Star 1 (center -95,61)
    glBegin(GL_POLYGON);
        glVertex2f(-95.000000f, 61.000000f);
        glVertex2f(-95.165745f, 60.691714f);
        glVertex2f(-95.517125f, 60.618786f);
        glVertex2f(-95.285082f, 60.366853f);
        glVertex2f(-95.324861f, 60.005528f);
        glVertex2f(-95.000000f, 60.158014f);
        glVertex2f(-94.678454f, 60.008843f);
        glVertex2f(-94.718233f, 60.356908f);
        glVertex2f(-94.482875f, 60.628731f);
        glVertex2f(-94.827625f, 60.678454f);
    glEnd();

    // Star 2 (center -80,56)
    glBegin(GL_POLYGON);
        glVertex2f(-80.000000f, 56.000000f);
        glVertex2f(-80.165745f, 55.691714f);
        glVertex2f(-80.517125f, 55.618786f);
        glVertex2f(-80.285082f, 55.366853f);
        glVertex2f(-80.324861f, 55.005528f);
        glVertex2f(-80.000000f, 55.158014f);
        glVertex2f(-79.678454f, 55.008843f);
        glVertex2f(-79.718233f, 55.356908f);
        glVertex2f(-79.482875f, 55.628731f);
        glVertex2f(-79.827625f, 55.678454f);
    glEnd();

    // Star 3 (center -70,50)
    glBegin(GL_POLYGON);
        glVertex2f(-70.000000f, 50.000000f);
        glVertex2f(-70.165745f, 49.691714f);
        glVertex2f(-70.517125f, 49.618786f);
        glVertex2f(-70.285082f, 49.366853f);
        glVertex2f(-70.324861f, 49.005528f);
        glVertex2f(-70.000000f, 49.158014f);
        glVertex2f(-69.678454f, 49.008843f);
        glVertex2f(-69.718233f, 49.356908f);
        glVertex2f(-69.482875f, 49.628731f);
        glVertex2f(-69.827625f, 49.678454f);
    glEnd();

    // Star 4 (center -55,45)
    glBegin(GL_POLYGON);
        glVertex2f(-55.000000f, 45.000000f);
        glVertex2f(-55.165745f, 44.691714f);
        glVertex2f(-55.517125f, 44.618786f);
        glVertex2f(-55.285082f, 44.366853f);
        glVertex2f(-55.324861f, 44.005528f);
        glVertex2f(-55.000000f, 44.158014f);
        glVertex2f(-54.678454f, 44.008843f);
        glVertex2f(-54.718233f, 44.356908f);
        glVertex2f(-54.482875f, 44.628731f);
        glVertex2f(-54.827625f, 44.678454f);
    glEnd();

    // Star 5 (center -40,58)
    glBegin(GL_POLYGON);
        glVertex2f(-40.000000f, 58.000000f);
        glVertex2f(-40.165745f, 57.691714f);
        glVertex2f(-40.517125f, 57.618786f);
        glVertex2f(-40.285082f, 57.366853f);
        glVertex2f(-40.324861f, 57.005528f);
        glVertex2f(-40.000000f, 57.158014f);
        glVertex2f(-39.678454f, 57.008843f);
        glVertex2f(-39.718233f, 57.356908f);
        glVertex2f(-39.482875f, 57.628731f);
        glVertex2f(-39.827625f, 57.678454f);
    glEnd();

    // Star 6 (center -25,54)
    glBegin(GL_POLYGON);
        glVertex2f(-25.000000f, 54.000000f);
        glVertex2f(-25.165745f, 53.691714f);
        glVertex2f(-25.517125f, 53.618786f);
        glVertex2f(-25.285082f, 53.366853f);
        glVertex2f(-25.324861f, 53.005528f);
        glVertex2f(-25.000000f, 53.158014f);
        glVertex2f(-24.678454f, 53.008843f);
        glVertex2f(-24.718233f, 53.356908f);
        glVertex2f(-24.482875f, 53.628731f);
        glVertex2f(-24.827625f, 53.678454f);
    glEnd();

    // Star 7 (center -10,48)
    glBegin(GL_POLYGON);
        glVertex2f(-10.000000f, 48.000000f);
        glVertex2f(-10.165745f, 47.691714f);
        glVertex2f(-10.517125f, 47.618786f);
        glVertex2f(-10.285082f, 47.366853f);
        glVertex2f(-10.324861f, 47.005528f);
        glVertex2f(-10.000000f, 47.158014f);
        glVertex2f(-9.678454f, 47.008843f);
        glVertex2f(-9.718233f, 47.356908f);
        glVertex2f(-9.482875f, 47.628731f);
        glVertex2f(-9.827625f, 47.678454f);
    glEnd();

    // Star 8 (center 5,57)
    glBegin(GL_POLYGON);
        glVertex2f(5.000000f, 57.000000f);
        glVertex2f(4.834255f, 56.691714f);
        glVertex2f(4.482875f, 56.618786f);
        glVertex2f(4.714918f, 56.366853f);
        glVertex2f(4.675139f, 56.005528f);
        glVertex2f(5.000000f, 56.158014f);
        glVertex2f(5.321546f, 56.008843f);
        glVertex2f(5.281767f, 56.356908f);
        glVertex2f(5.517125f, 56.628731f);
        glVertex2f(5.172375f, 56.678454f);
    glEnd();

    // Star 9 (center 20,53)
    glBegin(GL_POLYGON);
        glVertex2f(20.000000f, 53.000000f);
        glVertex2f(19.834255f, 52.691714f);
        glVertex2f(19.482875f, 52.618786f);
        glVertex2f(19.714918f, 52.366853f);
        glVertex2f(19.675139f, 52.005528f);
        glVertex2f(20.000000f, 52.158014f);
        glVertex2f(20.321546f, 52.008843f);
        glVertex2f(20.281767f, 52.356908f);
        glVertex2f(20.517125f, 52.628731f);
        glVertex2f(20.172375f, 52.678454f);
    glEnd();

    // Star 10 (center 35,46)
    glBegin(GL_POLYGON);
        glVertex2f(35.000000f, 46.000000f);
        glVertex2f(34.834255f, 45.691714f);
        glVertex2f(34.482875f, 45.618786f);
        glVertex2f(34.714918f, 45.366853f);
        glVertex2f(34.675139f, 45.005528f);
        glVertex2f(35.000000f, 45.158014f);
        glVertex2f(35.321546f, 45.008843f);
        glVertex2f(35.281767f, 45.356908f);
        glVertex2f(35.517125f, 45.628731f);
        glVertex2f(35.172375f, 45.678454f);
    glEnd();

    // Star 11 (center 50,59)
    glBegin(GL_POLYGON);
        glVertex2f(50.000000f, 59.000000f);
        glVertex2f(49.834255f, 58.691714f);
        glVertex2f(49.482875f, 58.618786f);
        glVertex2f(49.714918f, 58.366853f);
        glVertex2f(49.675139f, 58.005528f);
        glVertex2f(50.000000f, 58.158014f);
        glVertex2f(50.321546f, 58.008843f);
        glVertex2f(50.281767f, 58.356908f);
        glVertex2f(50.517125f, 58.628731f);
        glVertex2f(50.172375f, 58.678454f);
    glEnd();

    // Star 12 (center 65,52)
    glBegin(GL_POLYGON);
        glVertex2f(65.000000f, 52.000000f);
        glVertex2f(64.834255f, 51.691714f);
        glVertex2f(64.482875f, 51.618786f);
        glVertex2f(64.714918f, 51.366853f);
        glVertex2f(64.675139f, 51.005528f);
        glVertex2f(65.000000f, 51.158014f);
        glVertex2f(65.321546f, 51.008843f);
        glVertex2f(65.281767f, 51.356908f);
        glVertex2f(65.517125f, 51.628731f);
        glVertex2f(65.172375f, 51.678454f);
    glEnd();

    // Star 13 (center 80,48)
    glBegin(GL_POLYGON);
        glVertex2f(80.000000f, 48.000000f);
        glVertex2f(79.834255f, 47.691714f);
        glVertex2f(79.482875f, 47.618786f);
        glVertex2f(79.714918f, 47.366853f);
        glVertex2f(79.675139f, 47.005528f);
        glVertex2f(80.000000f, 47.158014f);
        glVertex2f(80.321546f, 47.008843f);
        glVertex2f(80.281767f, 47.356908f);
        glVertex2f(80.517125f, 47.628731f);
        glVertex2f(80.172375f, 47.678454f);
    glEnd();

    // Star 14 (center 95,55)
    glBegin(GL_POLYGON);
        glVertex2f(95.000000f, 55.000000f);
        glVertex2f(94.834255f, 54.691714f);
        glVertex2f(94.482875f, 54.618786f);
        glVertex2f(94.714918f, 54.366853f);
        glVertex2f(94.675139f, 54.005528f);
        glVertex2f(95.000000f, 54.158014f);
        glVertex2f(95.321546f, 54.008843f);
        glVertex2f(95.281767f, 54.356908f);
        glVertex2f(95.517125f, 54.628731f);
        glVertex2f(95.172375f, 54.678454f);
    glEnd();

    // Star 15 (center 0,35)
    glBegin(GL_POLYGON);
        glVertex2f(0.000000f, 35.000000f);
        glVertex2f(-0.165745f, 34.691714f);
        glVertex2f(-0.517125f, 34.618786f);
        glVertex2f(-0.285082f, 34.366853f);
        glVertex2f(-0.324861f, 34.005528f);
        glVertex2f(0.000000f, 34.158014f);
        glVertex2f(0.321546f, 34.008843f);
        glVertex2f(0.281767f, 34.356908f);
        glVertex2f(0.517125f, 34.628731f);
        glVertex2f(0.172375f, 34.678454f);
    glEnd();

    // Star 16 (center -110,40)
    glBegin(GL_POLYGON);
        glVertex2f(-110.000000f, 40.000000f);
        glVertex2f(-110.165745f, 39.691714f);
        glVertex2f(-110.517125f, 39.618786f);
        glVertex2f(-110.285082f, 39.366853f);
        glVertex2f(-110.324861f, 39.005528f);
        glVertex2f(-110.000000f, 39.158014f);
        glVertex2f(-109.678454f, 39.008843f);
        glVertex2f(-109.718233f, 39.356908f);
        glVertex2f(-109.482875f, 39.628731f);
        glVertex2f(-109.827625f, 39.678454f);
    glEnd();

    // Star 17 (center 110,42)
    glBegin(GL_POLYGON);
        glVertex2f(110.000000f, 42.000000f);
        glVertex2f(109.834255f, 41.691714f);
        glVertex2f(109.482875f, 41.618786f);
        glVertex2f(109.714918f, 41.366853f);
        glVertex2f(109.675139f, 41.005528f);
        glVertex2f(110.000000f, 41.158014f);
        glVertex2f(110.321546f, 41.008843f);
        glVertex2f(110.281767f, 41.356908f);
        glVertex2f(110.517125f, 41.628731f);
        glVertex2f(110.172375f, 41.678454f);
    glEnd();

    // Star 18 (center -30,36)
    glBegin(GL_POLYGON);
        glVertex2f(-30.000000f, 36.000000f);
        glVertex2f(-30.165745f, 35.691714f);
        glVertex2f(-30.517125f, 35.618786f);
        glVertex2f(-30.285082f, 35.366853f);
        glVertex2f(-30.324861f, 35.005528f);
        glVertex2f(-30.000000f, 35.158014f);
        glVertex2f(-29.678454f, 35.008843f);
        glVertex2f(-29.718233f, 35.356908f);
        glVertex2f(-29.482875f, 35.628731f);
        glVertex2f(-29.827625f, 35.678454f);
    glEnd();

    // Star 19 (center 30,36)
    glBegin(GL_POLYGON);
        glVertex2f(30.000000f, 36.000000f);
        glVertex2f(29.834255f, 35.691714f);
        glVertex2f(29.482875f, 35.618786f);
        glVertex2f(29.714918f, 35.366853f);
        glVertex2f(29.675139f, 35.005528f);
        glVertex2f(30.000000f, 35.158014f);
        glVertex2f(30.321546f, 35.008843f);
        glVertex2f(30.281767f, 35.356908f);
        glVertex2f(30.517125f, 35.628731f);
        glVertex2f(30.172375f, 35.678454f);
    glEnd();

    // Star 20 (center 10,44)
    glBegin(GL_POLYGON);
        glVertex2f(10.000000f, 44.000000f);
        glVertex2f(9.834255f, 43.691714f);
        glVertex2f(9.482875f, 43.618786f);
        glVertex2f(9.714918f, 43.366853f);
        glVertex2f(9.675139f, 43.005528f);
        glVertex2f(10.000000f, 43.158014f);
        glVertex2f(10.321546f, 43.008843f);
        glVertex2f(10.281767f, 43.356908f);
        glVertex2f(10.517125f, 43.628731f);
        glVertex2f(10.172375f, 43.678454f);
    glEnd();

    // Star 21 (center -90,50)
    glBegin(GL_POLYGON);
        glVertex2f(-90.000000f, 50.000000f);
        glVertex2f(-90.165745f, 49.691714f);
        glVertex2f(-90.517125f, 49.618786f);
        glVertex2f(-90.285082f, 49.366853f);
        glVertex2f(-90.324861f, 49.005528f);
        glVertex2f(-90.000000f, 49.158014f);
        glVertex2f(-89.678454f, 49.008843f);
        glVertex2f(-89.718233f, 49.356908f);
        glVertex2f(-89.482875f, 49.628731f);
        glVertex2f(-89.827625f, 49.678454f);
    glEnd();

    // Star 22 (center 85,34)
    glBegin(GL_POLYGON);
        glVertex2f(85.000000f, 34.000000f);
        glVertex2f(84.834255f, 33.691714f);
        glVertex2f(84.482875f, 33.618786f);
        glVertex2f(84.714918f, 33.366853f);
        glVertex2f(84.675139f, 33.005528f);
        glVertex2f(85.000000f, 33.158014f);
        glVertex2f(85.321546f, 33.008843f);
        glVertex2f(85.281767f, 33.356908f);
        glVertex2f(85.517125f, 33.628731f);
        glVertex2f(85.172375f, 33.678454f);
    glEnd();

    // Star 23 (center 60,38)
    glBegin(GL_POLYGON);
        glVertex2f(60.000000f, 38.000000f);
        glVertex2f(59.834255f, 37.691714f);
        glVertex2f(59.482875f, 37.618786f);
        glVertex2f(59.714918f, 37.366853f);
        glVertex2f(59.675139f, 37.005528f);
        glVertex2f(60.000000f, 37.158014f);
        glVertex2f(60.321546f, 37.008843f);
        glVertex2f(60.281767f, 37.356908f);
        glVertex2f(60.517125f, 37.628731f);
        glVertex2f(60.172375f, 37.678454f);
    glEnd();

    // Star 24 (center -5,60)
    glBegin(GL_POLYGON);
        glVertex2f(-5.000000f, 60.000000f);
        glVertex2f(-5.165745f, 59.691714f);
        glVertex2f(-5.517125f, 59.618786f);
        glVertex2f(-5.285082f, 59.366853f);
        glVertex2f(-5.324861f, 59.005528f);
        glVertex2f(-5.000000f, 59.158014f);
        glVertex2f(-4.678454f, 59.008843f);
        glVertex2f(-4.718233f, 59.356908f);
        glVertex2f(-4.482875f, 59.628731f);
        glVertex2f(-4.827625f, 59.678454f);
    glEnd();

    // Star 25 (center 45,40)
    glBegin(GL_POLYGON);
        glVertex2f(45.000000f, 40.000000f);
        glVertex2f(44.834255f, 39.691714f);
        glVertex2f(44.482875f, 39.618786f);
        glVertex2f(44.714918f, 39.366853f);
        glVertex2f(44.675139f, 39.005528f);
        glVertex2f(45.000000f, 39.158014f);
        glVertex2f(45.321546f, 39.008843f);
        glVertex2f(45.281767f, 39.356908f);
        glVertex2f(45.517125f, 39.628731f);
        glVertex2f(45.172375f, 39.678454f);
    glEnd();

    // Star 26 (center -70,34)
    glBegin(GL_POLYGON);
        glVertex2f(-70.000000f, 34.000000f);
        glVertex2f(-70.165745f, 33.691714f);
        glVertex2f(-70.517125f, 33.618786f);
        glVertex2f(-70.285082f, 33.366853f);
        glVertex2f(-70.324861f, 33.005528f);
        glVertex2f(-70.000000f, 33.158014f);
        glVertex2f(-69.678454f, 33.008843f);
        glVertex2f(-69.718233f, 33.356908f);
        glVertex2f(-69.482875f, 33.628731f);
        glVertex2f(-69.827625f, 33.678454f);
    glEnd();

    // Star 27 (center 70,56)
    glBegin(GL_POLYGON);
        glVertex2f(70.000000f, 56.000000f);
        glVertex2f(69.834255f, 55.691714f);
        glVertex2f(69.482875f, 55.618786f);
        glVertex2f(69.714918f, 55.366853f);
        glVertex2f(69.675139f, 55.005528f);
        glVertex2f(70.000000f, 55.158014f);
        glVertex2f(70.321546f, 55.008843f);
        glVertex2f(70.281767f, 55.356908f);
        glVertex2f(70.517125f, 55.628731f);
        glVertex2f(70.172375f, 55.678454f);
    glEnd();

    // Star 28 (center 100,40)
    glBegin(GL_POLYGON);
        glVertex2f(100.000000f, 40.000000f);
        glVertex2f(99.834255f, 39.691714f);
        glVertex2f(99.482875f, 39.618786f);
        glVertex2f(99.714918f, 39.366853f);
        glVertex2f(99.675139f, 39.005528f);
        glVertex2f(100.000000f, 39.158014f);
        glVertex2f(100.321546f, 39.008843f);
        glVertex2f(100.281767f, 39.356908f);
        glVertex2f(100.517125f, 39.628731f);
        glVertex2f(100.172375f, 39.678454f);
    glEnd();

    // Star 29 (center -15,58)
    glBegin(GL_POLYGON);
        glVertex2f(-15.000000f, 58.000000f);
        glVertex2f(-15.165745f, 57.691714f);
        glVertex2f(-15.517125f, 57.618786f);
        glVertex2f(-15.285082f, 57.366853f);
        glVertex2f(-15.324861f, 57.005528f);
        glVertex2f(-15.000000f, 57.158014f);
        glVertex2f(-14.678454f, 57.008843f);
        glVertex2f(-14.718233f, 57.356908f);
        glVertex2f(-14.482875f, 57.628731f);
        glVertex2f(-14.827625f, 57.678454f);
    glEnd();

    // Star 30 (center 15,60)
    glBegin(GL_POLYGON);
        glVertex2f(15.000000f, 60.000000f);
        glVertex2f(14.834255f, 59.691714f);
        glVertex2f(14.482875f, 59.618786f);
        glVertex2f(14.714918f, 59.366853f);
        glVertex2f(14.675139f, 59.005528f);
        glVertex2f(15.000000f, 59.158014f);
        glVertex2f(15.321546f, 59.008843f);
        glVertex2f(15.281767f, 59.356908f);
        glVertex2f(15.517125f, 59.628731f);
        glVertex2f(15.172375f, 59.678454f);
    glEnd();
}








void renderNightSceneR() {            //ANM10
    // Set night clear color, then clear

    glClear(GL_COLOR_BUFFER_BIT);

    // draw sky quad with night color
    //glColor3f(0.02f, 0.02f, 0.15f); // night sky quad color (used by skyR())
    glColor3f(0.05f, 0.05f, 0.25f);
    skyRR();

    // stars and moon
    starR();
    moonR();
    // no glFlush here; display will swap buffers
}



// Function to render the day scene
void renderDaySceneR() {                   //ANM9

    glClear(GL_COLOR_BUFFER_BIT);

    // draw sky quad with day color
    glColor3f(0.53f, 0.81f, 0.98f); // day sky quad color (used by skyR())
    skyRR();

    // sun and clouds
    sunR();
    cloudR1();
    cloudR2();
    cloudR3();
}





/* ------------------ snowfall helper (from your snowfall code) ------------------ */
void addDropR() {                            //ANM8
    if (totalDropsR < MAX_DROPSR) {
        // x range mapped to project coords: -120 .. 120
        float rxR = -120.0f + ( (float)rand() / (float)RAND_MAX ) * 240.0f;
        dropXR[totalDropsR] = rxR;
        // start slightly above top (top is +70)
        dropYR[totalDropsR] = 75.0f;
        totalDropsR++;
    }
}



void drawSnowflakes() {                                       //OBJ18
    glColor3f(1.0f, 1.0f, 1.0f); // white snow
    for (int i = 0; i < totalDropsR; i++) {
        // radius scaled for your coordinate system (small visible dot)
        drawCircle(dropXR[i], dropYR[i], 0.5f, 8);
    }
}







void displayh() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // First, draw the background (sky, sun/moon) based on the time of day
    if (isDayR) {
            renderDaySceneR(); // This draws the day sky, sun, and clouds
    }

    else {
            renderNightSceneR(); // This draws the night sky, moon, and stars
         }


    grassR();
    lakeh();
    buildingh();
    roadh();
    flagR();
    treeR1();
    treeR2();
    treeR3();
    treeR4();
    treeR5();
    treeR6();

    flower1();
    flower2();
    flower3();
    flower4();
    flower5();
    flower6();
    flower7();
    flower8();
    flower9();
    flower10();
    flower11();
    flower12();
    flower13();
    flower14();
    flower15();
    flower16();
    flower17();
    flower18();
    flower19();
    flower20();
    lamppostR();

    // Animated objects
    carR();
    carL();
    busL();
    busR();
    PlaneR();
    PlaneL();

    // Draw snowflakes if snowing is enabled
    drawSnowflakes();

    glutSwapBuffers();
}




// Replace your current update(...) with this
  void updateR(int value) {
    // move carL left -> right
    _moveL += speedL;                        //ANM3
    if (_moveL > 180.0f) {
        _moveL = -180.0f;
    }

    // move carR right -> left
    _moveR -= speedR;                        //ANM2
    if (_moveR < -180.0f) {
        _moveR = 180.0f;
    }

    // busL : move left (subtract)
    movebus -= speedbus;                       //ANM4
    if (movebus < -200.0f) {     // went off left edge -> reset to right
        movebus = 200.0f;
    }

    // busR : move right (add)
    movebusR += speedbusR;                   //ANM5
    if (movebusR > 200.0f) {     // went off right edge -> reset to left
        movebusR = -200.0f;
    }


   movePlaneR += speedPlaneR;               //ANM7
    if (movePlaneR > 200.0f) {
        movePlaneR = -200.0f;
    }


    movePlaneL -= speedPlaneL;                //ANM6
    if (movePlaneL < -200.0f) {
        movePlaneL = 200.0f;
    }



// move clouds across whole sky — when they pass right edge, place them well off the left
   _movecloudR1 += _speedcloudR1;                              //ANM1
   if (_movecloudR1 > 200.0f) {
    _movecloudR1 = -160.0f;   // small stagger for cloud1

   }

   _movecloudR2 += _speedcloudR2;
    if (_movecloudR2 > 200.0f) {
    _movecloudR2 = -210.0f;   // come a bit later
    }

    _movecloudR3 += _speedcloudR3;
    if (_movecloudR3 > 200.0f) {
    _movecloudR3 = -260.0f;  // come last
    }




    if (snowing) {
        for (int i = 0; i < totalDropsR; i++) {
            // Snow falls using snowSpeed (scaled to your coordinate system)
            dropYR[i] -= snowSpeed;

            // If snowflake goes below the bottom of the screen, remove it
            if (dropYR[i] <= -70.0f) {
                // Remove the drop by shifting others down (same as your snow code)
                for (int j = i; j < totalDropsR - 1; j++) {
                    dropXR[j] = dropXR[j + 1];
                    dropYR[j] = dropYR[j + 1];
                }
                totalDropsR--;
                i--; // Stay on the same index to process the shifted element
            }
        }

        // spawn occasionally (keeps your existing probabilistic behavior)
        if (rand() % snowSpawnMod == 0) {
            addDropR();
        }
    }





    glutPostRedisplay();
    glutTimerFunc(20, updateR, 0);
}





// Replace your current update1(...) with this
void update1R(int value) {
    // rotate wheels
    angleL -= 5.0f;
    if (angleL < -360.0f) angleL += 360.0f;

    angleR -= 5.0f;
    if (angleR < -360.0f) angleR += 360.0f;

    // bus wheels (if you use anglebus / anglebusR to rotate bus wheels)
    anglebus -= 5.0f;
    if (anglebus < -360.0f) anglebus += 360.0f;

    anglebusR -= 5.0f;
    if (anglebusR < -360.0f) anglebusR += 360.0f;

    // clouds animation angle (if used)


    glutPostRedisplay();
    glutTimerFunc(20, update1R, 0);
}






void UpdateLeaves(int value) {                          //ANM11
    if (leavesMoving) {
        leafOffset = 1.0f * sinf(value * 0.05f);  // sway amplitude and speed
        glutPostRedisplay();                      // redraw scene
        glutTimerFunc(50, UpdateLeaves, value + 1);
    } else {
        // not moving -> ensure one redraw so scene shows stopped state
        glutPostRedisplay();
        // do not reschedule timer (movement paused)
    }
}





void handleMouseR(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON)
    {
        speedL += 0.1f;
        speedR += 0.1f;
        speedbus += 0.1f;
        speedbusR += 0.1f;
        speedPlaneR += 0.2f;
        speedPlaneL += 0.2f;


        snowSpeed += 0.05f;
        if (snowSpeed > 4.0f) snowSpeed = 4.0f; // clamp upper bound
    }


    if (button == GLUT_RIGHT_BUTTON)
    {
        speedL -= 0.1f;
        speedR -= 0.1f;
        speedbus -= 0.1f;
        speedbusR -= 0.1f;
        speedPlaneR -= 0.1f;
        speedPlaneL -= 0.1f;


        snowSpeed -= 0.05f;
        if (snowSpeed < 0.05f) snowSpeed = 0.05f; // clamp lower bound so flakes still fall

        // Ensure minimum speed is reasonable
        if (speedL < 0.1f) speedL = 0.1f;
        if (speedR < 0.1f) speedR = 0.1f;
        if (speedbus < 0.1f) speedbus = 0.1f;
        if (speedbusR < 0.1f) speedbusR = 0.1f;
        if (speedPlaneR < 0.5f) speedPlaneR = 0.5f; // corrected: clamp R
        if (speedPlaneL < 0.5f) speedPlaneL = 0.5f; // corrected: clamp L
    }
    glutPostRedisplay();
}





void handleKeypressR(unsigned char key, int x, int y) {
    switch (key)
    {
        case 'a':
            speedL = 0.0f;
            speedR = 0.0f;
            speedbus = 0.0f;
            speedbusR = 0.0f;
            break;

        case 'w':
            speedL = 0.55f;
            speedR = 0.55f;
            speedbus = 0.44f;
            speedbusR = 0.44f;
            break;

        case 'p':
            speedPlaneR = 0.0f;
            speedPlaneL = 0.0f;
            break;

        case 's':
            speedPlaneR = 0.5f;
            speedPlaneL = 0.5f;
            break;

        case 'n':
            isDayR = false;
            break;

        case 'd':
            isDayR = true;
            break;

        case 'y':
            snowing = true;
            // optionally add a few initial flakes immediately
            for (int i = 0; i < 5; i++) addDropR();
            break;

        case 'x':
            snowing = false;
            totalDropsR = 0; // clear all flakes so snow is gone
            break;

        case 'j': // start/resume leaf movement
            if (!leavesMoving) {
                leavesMoving = true;
                // (re)start the leaf timer
                glutTimerFunc(50, UpdateLeaves, 0);
            }
            break;

        case 'k': // stop leaf movement and return to initial position
            leavesMoving = false;
            leafOffset = 0.0f;   // move leaves back to initial position
            break;

    }

    glutPostRedisplay();
}






int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 500);
    glutCreateWindow("Winter"); // Changed window title for clarity
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-120.0, 120.0, -70.0, 70.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutDisplayFunc(displayh);


    glutTimerFunc(20, updateR, 0);
    glutTimerFunc(20, update1R, 0);
    glutTimerFunc(50, UpdateLeaves, 0);


    glutKeyboardFunc(handleKeypressR);
    glutMouseFunc(handleMouseR);


    glutMainLoop();
    return 0;
}
