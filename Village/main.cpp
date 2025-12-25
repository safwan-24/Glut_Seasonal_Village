#include <iostream>
#include <GL/gl.h>
#include <GL/glut.h>
#include <windows.h>
#include <math.h>
#include <cstdlib>
#include <ctime>
#include <cstdio>
using namespace std;

float _angle1= 0.0f;
float _angle2= 0.0f;
float _move1 = 0.0f;  //wave 1
float _move2 = 0.0f;  //wave 2
float _move3 = 0.0f;  //wave 3
float _move4 = 0.0f;  //wave 4
float _move5 = 0.0f;  //wave 5
float _move6 = 0.0f;  //wave 6
float _move7 = 0.0f;  //wave 7
float _move8 = 0.0f;  //wave 8
float _move9 = 0.0f;  //boat3 moving
float _move10 = 0.0f; //boat1 and boat2 moving
float _move11 = 0.0f; //cloud1 moving
float _move12 = 0.0f; //cloud2 moving
float _move13 = 0.0f; //cloud3 moving
float _move14 = 0.0f; //smoke moving
float _move15 = 0.0f; //bird moving right
float _move16 = 0.0f; //bird moving up
float _move17 = 0.0f; //sun going down
float _move18 = 0.0f; //cloud4 moving
float _move19 = 0.0f; //cloud5 moving
float _move20 = 0.0f; //cloud6 moving
float _move21 = 0.0f; //moon moving

bool autoMode = true;          // auto day-night cycling ON/OFF
const float SUN_SPEED  = 0.014f;
const float MOON_SPEED = 0.014f;

// thresholds for switching (relative to your current drawing coords)
const float SUN_MIN_Y   = -16.0f;  // when sun goes low enough → night
const float MOON_MAX_Y  =  16.0f;  // when moon goes high enough → day


float boatSpeed = 0.15f;
bool sunStopped = false;
bool birdStopped = false;

void aDay();
void aNight();
bool isDay = true;


//smalltree
void asmalltree()
{
    glBegin(GL_POLYGON);
    glColor3ub(67, 160, 71);
    glVertex2f(0,47);
    glVertex2f(0,52);
    glVertex2f(70,52);
    glVertex2f(70,47);
    glEnd();
}

void acircle1(float radius, float xc, float yc, float r, float g, float b)
{
    glBegin(GL_POLYGON);
    glColor3ub(r,g,b);
    for(int i=0;i<200;i++)
    {
        float pi =3.1416;
        float A =(i*2*pi)/200;
        float rr = radius;
        float x = rr * cos(A);
        float y = rr * sin(A);
        glVertex2f(x+xc,y+yc);
    }
    glEnd();
}

void acircle2()
{
    glLineWidth(2.0);
    acircle1(2.5,2.3,53.0,67, 160, 71);
    acircle1(1.4,6.0,52.5,67, 160, 71);
    acircle1(2.2,9.7,52.5,67, 160, 71);
    acircle1(2.2,13.0,52.0,67, 160, 71);
    acircle1(2.0,17.8,52.0,67, 160, 71);
    acircle1(2.4,22.5,52.5,67, 160, 71);
    acircle1(1.6,26.5,52.0,67, 160, 71);
    acircle1(1.9,30.0,52.5,67, 160, 71);
    acircle1(1.5,33.5,51.8,67, 160, 71);
    acircle1(1.7,36.5,51.9,67, 160, 71);
    acircle1(1.9,40.0,52.5,67, 160, 71);
    acircle1(1.5,43.4,51.8,67, 160, 71);
    acircle1(1.3,46.0,51.3,67, 160, 71);
    acircle1(2.2,49.0,52.5,67, 160, 71);
    acircle1(2.5,53.5,52.5,67, 160, 71);
    acircle1(1.9,58.0,52.0,67, 160, 71);
    acircle1(1.7,61.5,52.0,67, 160, 71);
    acircle1(1.5,64.8,51.5,67, 160, 71);
    acircle1(2.5,68.8,52.5,67, 160, 71);

    acircle1(2.3,3.5,48.1,25, 111, 61);
    acircle1(2.3,6.2,47.9,25, 111, 61);
    acircle1(2.5,5.0,50.8,25, 111, 61);

    acircle1(2.3,12.5,48.1,25, 111, 61);
    acircle1(2.3,15.5,47.9,25, 111, 61);
    acircle1(2.5,14.0,50.8,25, 111, 61);

}
void acircle3()
{
    // windmill hub
    acircle1(1.0, 35.0, 64.0, 0, 0, 0);        // Black circle
    acircle1(0.8, 35.0, 64.0, 169, 169, 169);  // Grey circle
}

void acloud1()
{
    glPushMatrix();
    glTranslatef(_move11, 0.0f, 0.0f);
    acircle1(2.0,3.5,70.0,236,240,241);
    acircle1(1.5,1.1,70.0,236,240,241);
    acircle1(1.2,6.0,70.0,236,240,241);
    glPopMatrix();
}

void acloud2()
{
    glPushMatrix();
    glTranslatef(_move12, 0.0f, 0.0f);
    acircle1(2.0,36.0,73.0,236,240,241);
    acircle1(1.5,33.1,73.0,236,240,241);
    acircle1(1.6,38.7,73.0,236,240,241);
    glPopMatrix();
}

void acloud3()
{
    glPushMatrix();
    glTranslatef(_move13, 0.0f, 0.0f);
    acircle1(2.0,62.0,69.0,236,240,241);
    acircle1(1.4,59.3,69.0,236,240,241);
    acircle1(1.5,64.7,69.0,236,240,241);
    glPopMatrix();
}

void acloud4()
{
    glPushMatrix();
    glTranslatef(_move18, 0.0f, 0.0f);
    acircle1(2.0,26.0,69.0,236,240,241);
    acircle1(1.4,24.0,69.0,236,240,241);
    acircle1(1.5,28.7,69.0,236,240,241);
    glPopMatrix();
}

void acloud5()
{
    glPushMatrix();
    glTranslatef(_move19, 0.0f, 0.0f);
    acircle1(2.0,50.5,76.0,236,240,241);
    acircle1(1.5,48.1,76.0,236,240,241);
    acircle1(1.2,53.0,76.0,236,240,241);
    glPopMatrix();
}

void acloud6()
{
    glPushMatrix();
    glTranslatef(_move20, 0.0f, 0.0f);
    acircle1(2.0,15.5,78.0,236,240,241);
    acircle1(1.5,13.1,78.0,236,240,241);
    acircle1(1.2,18.0,78.0,236,240,241);
    glPopMatrix();
}

void asmoke()
{
    glPushMatrix();
    glTranslatef(_move9, _move14, 0.0f);
    acircle1(0.4,14.5,25.4,236,240,241);
    acircle1(0.5,14.5,27.0,236,240,241);
    glPopMatrix();
}


//biggrass
void abiggrass()
{
    glBegin(GL_POLYGON);
    glColor3ub(124, 179, 66);
    glVertex2f(0,35);
    glVertex2f(0,50);
    glVertex2f(70,50);
    glVertex2f(70,19.5);
    glEnd();
}



//river
void ariver()
{
    glBegin(GL_POLYGON);
    glColor3ub(2, 136, 209);
    glVertex2f(0,0);  // y + 15
    glVertex2f(0,26);  // y + 15
    glVertex2f(70,26); // y + 15
    glVertex2f(70,0); // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(0,26);  // y + 15
    glVertex2f(0,35);  // y + 15
    glVertex2f(28,33); // y + 15
    glVertex2f(25,31); // y + 15
    glVertex2f(25,26); // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(25,23);  // y + 15
    glVertex2f(25,30);  // y + 15
    glVertex2f(63,29);  // y + 15
    glVertex2f(60,27);  // y + 15
    glVertex2f(60,23);  // y + 15
    glEnd();
}


//waves
void awave()
{
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move1, 0.0f, 0.0f);
    glLineWidth(3);

    glBegin(GL_LINES);
    glColor3ub(25, 118, 210);
    glVertex2f(4,30); glVertex2f(5,31);  // y + 15
    glVertex2f(5,31); glVertex2f(6,30);  // y + 15
    glVertex2f(6,30); glVertex2f(7,31);  // y + 15
    glVertex2f(7,31); glVertex2f(8,30);  // y + 15
    glVertex2f(8,30); glVertex2f(9,31);  // y + 15
    glVertex2f(9,31); glVertex2f(10,30); // y + 15
    glVertex2f(10,30); glVertex2f(11,31); // y + 15
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move2, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(1,22); glVertex2f(2,23);  // y + 15
    glVertex2f(2,23); glVertex2f(3,22);  // y + 15
    glVertex2f(3,22); glVertex2f(4,23);  // y + 15
    glVertex2f(4,23); glVertex2f(5,22);  // y + 15
    glVertex2f(5,22); glVertex2f(6,23);  // y + 15
    glVertex2f(6,23); glVertex2f(7,22);
    glVertex2f(7,22); glVertex2f(8,23);
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move3, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(19,27); glVertex2f(20,28);  // y + 15
    glVertex2f(20,28); glVertex2f(21,27);  // y + 15
    glVertex2f(21,27); glVertex2f(22,28);  // y + 15
    glVertex2f(22,28); glVertex2f(23,27);  // y + 15
    glVertex2f(23,27); glVertex2f(24,28);  // y + 15
    glVertex2f(24,28); glVertex2f(25,27);  // y + 15
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move4, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(23,20); glVertex2f(24,21);  // y + 15
    glVertex2f(24,21); glVertex2f(25,20);  // y + 15
    glVertex2f(25,20); glVertex2f(26,21);  // y + 15
    glVertex2f(26,21); glVertex2f(27,20);  // y + 15
    glVertex2f(27,20); glVertex2f(28,21);  // y + 15
    glVertex2f(28,21); glVertex2f(29,20);  // y + 15
    glVertex2f(29,20); glVertex2f(30,21);  // y + 15
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move5, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(33,17); glVertex2f(34,18);  // y + 15
    glVertex2f(34,18); glVertex2f(35,17);  // y + 15
    glVertex2f(35,17); glVertex2f(36,18);  // y + 15
    glVertex2f(36,18); glVertex2f(37,17);  // y + 15
    glVertex2f(37,17); glVertex2f(38,18);  // y + 15
    glVertex2f(38,18); glVertex2f(39,17);  // y + 15
    glVertex2f(39,17); glVertex2f(40,18);  // y + 15
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move6, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(43,21); glVertex2f(44,22);
    glVertex2f(44,22); glVertex2f(45,21);
    glVertex2f(45,21); glVertex2f(46,22);
    glVertex2f(46,22); glVertex2f(47,21);
    glVertex2f(47,21); glVertex2f(48,22);
    glVertex2f(48,22); glVertex2f(49,21);
    glVertex2f(49,21); glVertex2f(50,22);
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move6, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(54,23); glVertex2f(55,24);
    glVertex2f(55,24); glVertex2f(56,23);
    glVertex2f(56,23); glVertex2f(57,24);
    glVertex2f(57,24); glVertex2f(58,23);
    glVertex2f(58,23); glVertex2f(59,24);
    glVertex2f(59,24); glVertex2f(60,23);
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move6, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(62,18); glVertex2f(63,19);
    glVertex2f(63,19); glVertex2f(64,18);
    glVertex2f(64,18); glVertex2f(65,19);
    glVertex2f(65,19); glVertex2f(66,18);
    glVertex2f(66,18); glVertex2f(67,19);
    glVertex2f(67,19); glVertex2f(68,18);
    glVertex2f(68,18); glVertex2f(69,19);
    glEnd();
    glPopMatrix();
}

//stick1
void astick1()
{
    glLineWidth(3);
    glBegin(GL_LINES);
    glColor3ub(135, 54, 0);
    glVertex2f(35,30);
    glVertex2f(35,35);
    glEnd();
}

//stick2
void astick2()
{
    glLineWidth(3);
    glBegin(GL_LINES);
    glColor3ub(135, 54, 0);
    glVertex2f(48,29);
    glVertex2f(48,34);
    glEnd();
}

//boat1
void aboat1()
{
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move10, 0.0f, 0.0f);

    glBegin(GL_POLYGON);
    glColor3ub(78, 52, 46);
    glVertex2f(35,28.5);  // y + 15
    glVertex2f(35,30);    // y + 15
    glVertex2f(43,30);    // y + 15
    glVertex2f(43,28.5);  // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(35,28.5);  // y + 15
    glVertex2f(33,31);    // y + 15
    glVertex2f(36,30);    // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(43,28.5);  // y + 15
    glVertex2f(45,31);    // y + 15
    glVertex2f(42,30);    // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(229, 152, 102);
    glVertex2f(36,30);    // y + 15
    glVertex2f(37,32.2);  // y + 15
    glVertex2f(38,30);    // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(38,30);    // y + 15
    glVertex2f(37,32.2);  // y + 15
    glVertex2f(41,32.2);  // y + 15
    glVertex2f(42,30);    // y + 15
    glEnd();
    glPopMatrix();
}


//boat2
void aboat2()
{
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move10, 0.0f, 0.0f);

    glBegin(GL_POLYGON);
    glColor3ub(78, 52, 46);
    glVertex2f(48,27.5);
    glVertex2f(48,29);
    glVertex2f(56,29);
    glVertex2f(56,27.5);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(48,27.5);
    glVertex2f(46,30);
    glVertex2f(49,29);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(56,27.5);
    glVertex2f(58,30);
    glVertex2f(55,29);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(230, 126, 34);
    glVertex2f(49,29);
    glVertex2f(50,31.2);
    glVertex2f(51,29);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(165, 42, 42);
    glVertex2f(51,29);
    glVertex2f(50,31.2);
    glVertex2f(54,31.2);
    glVertex2f(55,29);
    glEnd();
    glPopMatrix();
}


//boat3

void aboat3()
{
    asmoke();
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move9, 0.0f, 0.0f);

    // --- Lower blue base ---
    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(6,16);
    glVertex2f(18,16);
    glVertex2f(17,12);
    glVertex2f(7,12);
    glEnd();

    // --- White "TITANIC" text on lower blue part ---
    glColor3f(1.0, 1.0, 1.0); // White color
    glRasterPos2f(10.0f, 13.5f); // Adjust position (X ~ center, Y ~ inside blue part)
    const char *label = "TITANIC";
    for (int i = 0; i < strlen(label); i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, label[i]);
    }

    // --- Upper body polygon ---
    glBegin(GL_POLYGON);
    glColor3ub(245,255,250);
    glVertex2f(12,16);
    glVertex2f(18,16);
    glVertex2f(17.8,17);
    glVertex2f(17,18);
    glVertex2f(15.5,22);
    glVertex2f(10,22);
    glVertex2f(9,18);
    glVertex2f(5.8,17);
    glVertex2f(6,16);
    glEnd();

    // --- Upper blue strip ---
    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(9.9,22);
    glVertex2f(16,22);
    glVertex2f(15.7,23);
    glVertex2f(10.2,23);
    glEnd();

    // --- Two dark gray cabins ---
    glBegin(GL_QUADS);
    glColor3ub(47,79,79);
    glVertex2f(10.3,21);
    glVertex2f(12.5,21);
    glVertex2f(12.5,18);
    glVertex2f(9.7,18);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(47,79,79);
    glVertex2f(13,21);
    glVertex2f(13,18);
    glVertex2f(16.2,18);
    glVertex2f(15.2,21);
    glEnd();

    // --- Chimney ---
    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(14,25);
    glVertex2f(14,23);
    glVertex2f(15,23);
    glVertex2f(15,25);
    glEnd();

    glPopMatrix();


}

void aboat4()
{

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move10, 0.0f, 0.0f);

    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(6,35);
    glVertex2f(18,35);
    glVertex2f(17,31);
    glVertex2f(7,31);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(245,255,250);
    glVertex2f(12,35);
    glVertex2f(18,35);
    glVertex2f(17.8,36);
    glVertex2f(17,37);
    glVertex2f(15.5,41);
    glVertex2f(10,41);
    glVertex2f(9,37);
    glVertex2f(5.8,36);
    glVertex2f(6,35);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(9.9,41);
    glVertex2f(16,41);
    glVertex2f(15.7,42);
    glVertex2f(10.2,42);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(47,79,79);
    glVertex2f(10.3,40);
    glVertex2f(12.5,40);
    glVertex2f(12.5,37);
    glVertex2f(9.7,37);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(47,79,79);
    glVertex2f(13,40);
    glVertex2f(13,37);
    glVertex2f(16.2,37);
    glVertex2f(15.2,40);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(14,44);
    glVertex2f(14,42);
    glVertex2f(15,42);
    glVertex2f(15,44);
    glEnd();

    glPopMatrix();
}

//birds
    void abird()
    {
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move15,_move16, 0.0f);

   // Small bird 1
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(22.0,72.0);
    glVertex2f(21.8,72.5);
    glVertex2f(22.0,72.0);
    glVertex2f(22.2,72.5);
    glEnd();

    // Small bird 2
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(24.0,71.0);
    glVertex2f(23.8,71.5);
    glVertex2f(24.0,71.0);
    glVertex2f(24.2,71.5);
    glEnd();

    // Small bird 3
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(20.0,70.5);
    glVertex2f(19.8,71.0);
    glVertex2f(20.0,70.5);
    glVertex2f(20.2,71.0);
    glEnd();

    // Small bird 4
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(23.5,69.0);
    glVertex2f(23.3,69.5);
    glVertex2f(23.5,69.0);
    glVertex2f(23.7,69.5);
    glEnd();

    // Small bird 5
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(21.0,68.0);
    glVertex2f(20.8,68.5);
    glVertex2f(21.0,68.0);
    glVertex2f(21.2,68.5);
    glEnd();

    glPopMatrix();
}

void abladerotation()
{
    glPushMatrix();
    glTranslatef(35.0f, 64.0f, 0.0f);  // Shifted the y-coordinate by +15
    glRotatef(_angle2, 0.0f, 0.0f, 1.0f);
    glTranslatef(-35.0f, -64.0f, 0.0f);  // Adjusted the second translation to match the new center

    glBegin(GL_POLYGON);
    glColor3ub(169, 169, 169);
    glVertex2f(33,62);   // Shifted y-value by +15
    glVertex2f(33.5,61.5); // Shifted y-value by +15
    glVertex2f(37,66);   // Shifted y-value by +15
    glVertex2f(36.5,66.5); // Shifted y-value by +15
    glEnd();

    glLineWidth(2.5);
    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(33.5,61.5); glVertex2f(37,66);   // Shifted y-value by +15
    glVertex2f(36.5,66.5); glVertex2f(33,62);   // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(239, 228, 228);
    glVertex2f(34,61);   // Shifted y-value by +15
    glVertex2f(29.5,55.5); // Shifted y-value by +15
    glVertex2f(27.5,58.5); // Shifted y-value by +15
    glVertex2f(32,63);   // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(34,61);     glVertex2f(29.5,55.5);  // Shifted y-value by +15
    glVertex2f(29.5,55.5); glVertex2f(27.5,58.5);  // Shifted y-value by +15
    glVertex2f(27.5,58.5); glVertex2f(32,63);      // Shifted y-value by +15
    glVertex2f(32,63);     glVertex2f(34,61);      // Shifted y-value by +15

    glVertex2f(33.5,61.5); glVertex2f(29.1,56.3);  // Shifted y-value by +15
    glVertex2f(32.6,62.2); glVertex2f(28.2,57.6);  // Shifted y-value by +15
    glVertex2f(31,57.2);   glVertex2f(29,60);     // Shifted y-value by +15
    glVertex2f(32.5,59.2); glVertex2f(30.5,61.6);  // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(239, 228, 228);
    glVertex2f(37.5,65.5);  // Shifted y-value by +15
    glVertex2f(41.6,71);    // Shifted y-value by +15
    glVertex2f(39.7,74);    // Shifted y-value by +15
    glVertex2f(35.5,67.5);  // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(37.5,65.5); glVertex2f(41.6,71);   // Shifted y-value by +15
    glVertex2f(41.6,71);   glVertex2f(39.7,74);    // Shifted y-value by +15
    glVertex2f(39.7,74);   glVertex2f(35.5,67.5);  // Shifted y-value by +15
    glVertex2f(35.5,67.5); glVertex2f(37.5,65.5);  // Shifted y-value by +15

    glVertex2f(36.2,66.9); glVertex2f(40.4,73);    // Shifted y-value by +15
    glVertex2f(36.2,64.9); glVertex2f(41.2,71.8);  // Shifted y-value by +15
    glVertex2f(38.3,71.9); glVertex2f(40.2,68.9);  // Shifted y-value by +15
    glVertex2f(37.2,69.9); glVertex2f(39,67.3);    // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(169, 169, 169);
    glVertex2f(33,66);    // Shifted y-value by +15
    glVertex2f(33.5,66.5); // Shifted y-value by +15
    glVertex2f(37,62);    // Shifted y-value by +15
    glVertex2f(36.5,61.5); // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(33.5,66.5); glVertex2f(37,62);    // Shifted y-value by +15
    glVertex2f(36.5,61.5); glVertex2f(33,66);    // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(239, 228, 228);
    glVertex2f(32.5,65.5);  // Shifted y-value by +15
    glVertex2f(28,71);      // Shifted y-value by +15
    glVertex2f(30.2,74);    // Shifted y-value by +15
    glVertex2f(34.5,67.5);  // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(32.5,65.5); glVertex2f(28,71);     // Shifted y-value by +15
    glVertex2f(28,71);     glVertex2f(30.2,74);    // Shifted y-value by +15
    glVertex2f(30.2,74);   glVertex2f(34.5,67.5);  // Shifted y-value by +15
    glVertex2f(34.5,67.5); glVertex2f(32.5,65.5);  // Shifted y-value by +15

    glVertex2f(33,66);     glVertex2f(28.7,72);    // Shifted y-value by +15
    glVertex2f(33.9,66.7); glVertex2f(29.4,73.2);  // Shifted y-value by +15
    glVertex2f(29.8,68.7); glVertex2f(31.8,71.5);    // Shifted y-value by +15
    glVertex2f(31.5,66.7);   glVertex2f(33.6,69.2);  // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(239, 228, 228);
    glVertex2f(36,61);    // Shifted y-value by +15
    glVertex2f(40.5,55.5); // Shifted y-value by +15
    glVertex2f(42.5,57.5); // Shifted y-value by +15
    glVertex2f(38,64);    // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(36,61);     glVertex2f(40.5,55.5);  // Shifted y-value by +15
    glVertex2f(40.5,55.5); glVertex2f(42.5,57.5);  // Shifted y-value by +15
    glVertex2f(42.5,57.5); glVertex2f(38,64);      // Shifted y-value by +15
    glVertex2f(38,64);     glVertex2f(36,61);      // Shifted y-value by +15

    glVertex2f(37.3,63);   glVertex2f(41.8,56.8);  // Shifted y-value by +15
    glVertex2f(36.6,62);   glVertex2f(41.1,56);    // Shifted y-value by +15
    glVertex2f(39.1,62.3); glVertex2f(37.1,59.4);  // Shifted y-value by +15
    glVertex2f(41.1,59.7); glVertex2f(39.1,57.4);  // Shifted y-value by +15
    glEnd();

    glPopMatrix();
        acircle3();
}


void update1(int value)
{

    _move1 += 0.20f;
    _move2 += 0.20f;
    _move3 += 0.20f;
    _move4 += 0.20f;
    _move5 += 0.20f;
    _move6 += 0.20f;
    _move7 += 0.20f;
    _move8 += 0.20f;
    _move9 += boatSpeed;
    _move10 += 0.003;
    _move11 += 0.01f;
    _move12 -= 0.01f;
    _move13 -= 0.01f;
    _move14 += 0.09f; //smoke goes up
    _move18 -= 0.01f;
    _move19 += 0.01f;
    _move20 += 0.01f;
    _move21 += 0.014f;


    if (_move1 > 14.0f) _move1 = -15.5f;
    if (_move2 > 69.0f) _move2 = -10.5f;
    if (_move3 > 35.0f) _move3 = -20.5f;
    if (_move4 > 45.0f) _move4 = -30.5f;
    if (_move5 > 40.0f) _move5 = -40.5f;
    if (_move6 > 30.0f) _move6 = -50.5f;
    if (_move7 > 20.0f) _move7 = -60.5f;
    if (_move8 > 10.0f) _move8 = -65.5f;
    if (_move9 > 65.0f) _move9 = -75.5f;
    if (_move9 < -75.5f) _move9 = 65.0f;
    if (_move10 > 0.3f) _move10 = 0.0f;
    if (_move11 > 73.0f) _move11 = -10.0f;
    if (_move12 < -42.0f) _move12 = 42.0f;
    if (_move13 < -66.0f) _move13 = 23.0f;
    if (_move14 > 2.0f) _move14 = -2.0f;
    if (_move18 < -30.0f) _move18 = 60.0f;
    if (_move19 > 30.0f) _move19 = -70.0f;
    if (_move20 > 65.0f) _move20 = -15.0f;
    if (_move21 > 20.0f) _move21 = 20.0f;

    // ----- existing movement code above stays the same -----
    _move21 += 0.0f; // (neutralize the old always-up increment)

    // Birds (unchanged)
    if (!birdStopped) {
        _move15 += 0.05f;
        _move16 += 0.002f;
    }

    // ===== AUTO DAY↔NIGHT STATE MACHINE =====
    if (autoMode) {
        if (isDay) {
            // Sun moves down during day
            if (!sunStopped) _move17 -= SUN_SPEED;

            // when sun goes low enough, switch to night
            if (_move17 <= SUN_MIN_Y) {
                isDay = false;
                // start moon from below so it rises in night
                _move21 = -20.0f;
            }
        } else {
            // Moon rises during night
            _move21 += MOON_SPEED;

            // when moon high enough, switch to day
            if (_move21 >= MOON_MAX_Y) {
                isDay = true;
                // reset sun above so it will travel down again
                _move17 = 20.0f;
                // optional: let sun move again
                sunStopped = false;
            }
        }
    } else {
        // manual mode keeps your old behavior:
        // sun only moves if not stopped (your original control)
        if (!sunStopped) _move17 -= SUN_SPEED;
        // don't auto-move the moon here
    }

    glutPostRedisplay();
    glutTimerFunc(1, update1, 0);
}



void update2(int value) {
    _angle1 += 1.0f;
    if (_angle1 > 360) _angle1 -= 360;

    _angle2 += 2.0f;
    if (_angle2 > 360) _angle2 -= 360;

    glutPostRedisplay();
    glutTimerFunc(20, update2, 0);
}

void handleMouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if (button == GLUT_RIGHT_BUTTON) {
            if (boatSpeed < 0.0f) {
                boatSpeed = 0.05f;
            } else {
                boatSpeed += 0.05f;
            }
            sunStopped = true;
        } else if (button == GLUT_LEFT_BUTTON) {
            if (boatSpeed > 0.0f) {
                boatSpeed = -0.05f;
            } else {
                boatSpeed -= 0.05f;
            }
        }
    }
}

// House-1 -> Left Side
void ahouse1() {
    // ceiling left
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(41.0,42);
    glVertex2f(44.0,46);
    glVertex2f(44.5,45);
    glVertex2f(42.0,42);
    glEnd();

    // ceiling right
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(44.0,46);
    glVertex2f(52.0,46);
    glVertex2f(54.0,42);
    glVertex2f(46.0,42);
    glEnd();

    // middle left
    glBegin(GL_POLYGON);
    glColor3ub(248, 196, 113);
    glVertex2f(42.0,38.5);
    glVertex2f(42.0,42);
    glVertex2f(44.5,45);
    glVertex2f(46.0,42);
    glVertex2f(46.0,38.5);
    glEnd();

    // middle right
    glBegin(GL_POLYGON);
    glColor3ub(245, 176, 65);
    glVertex2f(46.0,38.5);
    glVertex2f(46.0,42);
    glVertex2f(53.0,42);
    glVertex2f(53.0,38.5);
    glEnd();

    // lower left
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(41.0,37.5);
    glVertex2f(42.0,38.5);
    glVertex2f(46.0,38.5);
    glVertex2f(47.0,37.5);
    glEnd();

    // lower right
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(47.0,37.5);
    glVertex2f(46.0,38.5);
    glVertex2f(53.0,38.5);
    glVertex2f(54.0,37.5);
    glEnd();

    // door
    glBegin(GL_POLYGON);
    glColor3ub(110, 44, 0);
    glVertex2f(48.5,38.5);
    glVertex2f(48.5,41);
    glVertex2f(50.5,41);
    glVertex2f(50.5,38.5);
    glEnd();
}

// House-2 -> right Side
void ahouse2() {
    // ceiling left
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(55.0,43);  // x + 3
    glVertex2f(58.0,47);  // x + 3
    glVertex2f(58.5,46);  // x + 3
    glVertex2f(56.0,43);  // x + 3
    glEnd();

    // ceiling right
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(58.0,47);  // x + 3
    glVertex2f(66.0,47);  // x + 3
    glVertex2f(68.0,43);  // x + 3
    glVertex2f(60.0,43);  // x + 3
    glEnd();

    // middle left
    glBegin(GL_POLYGON);
    glColor3ub(245, 222, 179);
    glVertex2f(56.0,39.5);  // x + 3
    glVertex2f(56.0,43);    // x + 3
    glVertex2f(58.5,46);    // x + 3
    glVertex2f(60.0,43);    // x + 3
    glVertex2f(60.0,39.5);  // x + 3
    glEnd();

    // middle right
    glBegin(GL_POLYGON);
    glColor3ub(248, 196, 113);
    glVertex2f(60.0,39.5);  // x + 3
    glVertex2f(60.0,43);    // x + 3
    glVertex2f(67.0,43);    // x + 3
    glVertex2f(67.0,39.5);  // x + 3
    glEnd();

    // lower left
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(55.0,38.5);  // x + 3
    glVertex2f(56.0,39.5);  // x + 3
    glVertex2f(60.0,39.5);  // x + 3
    glVertex2f(61.0,38.5);  // x + 3
    glEnd();

    // lower right
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(61.0,38.5);  // x + 3
    glVertex2f(60.0,39.5);  // x + 3
    glVertex2f(67.0,39.5);  // x + 3
    glVertex2f(68.0,38.5);  // x + 3
    glEnd();

    // door
    glBegin(GL_POLYGON);
    glColor3ub(139, 69, 19);
    glVertex2f(62.5,39.5);  // x + 3
    glVertex2f(62.5,42);    // x + 3
    glVertex2f(64.5,42);    // x + 3
    glVertex2f(64.5,39.5);  // x + 3
    glEnd();
}





void abigtree1()
{
    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(3,47);
    glVertex2f(3.5,48);
    glVertex2f(5,45);
    glVertex2f(4,44.3);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(7,47);
    glVertex2f(6,47.7);
    glVertex2f(5,45);
    glVertex2f(6,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(4,37);
    glVertex2f(4,45);
    glVertex2f(6,45);
    glVertex2f(6,37);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(2,36.5);
    glVertex2f(5,37.5);
    glVertex2f(4,36.5);
    glVertex2f(2,36.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(5,37.5);
    glVertex2f(5.5,36);
    glVertex2f(3.8,36.8);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(6,37.5);
    glVertex2f(7.5,36);
    glVertex2f(4.8,36.7);
    glEnd();
}

void abigtree2()
{
    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(12,47);
    glVertex2f(12.5,48);
    glVertex2f(14,45);
    glVertex2f(13,44.3);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(16,47);
    glVertex2f(15,47.7);
    glVertex2f(14,45);
    glVertex2f(15,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(13,37);
    glVertex2f(13,45);
    glVertex2f(15,45);
    glVertex2f(15,37);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(11,36.5);
    glVertex2f(14,37.5);
    glVertex2f(13,36.5);
    glVertex2f(11,36.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(14,37.5);
    glVertex2f(14.5,36);
    glVertex2f(12.8,36.8);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(15,37.5);
    glVertex2f(16.5,36);
    glVertex2f(13.8,36.7);
    glEnd();
}

void awindmil()
{
    glBegin(GL_POLYGON);
    glColor3ub(51, 16, 21);
    glVertex2f(31,41);  // shifted y-value +20
    glVertex2f(30.8,39.5);  // shifted y-value +20
    glVertex2f(33.8,39);  // shifted y-value +20
    glVertex2f(36.2,39);  // shifted y-value +20
    glVertex2f(39.2,39.5);  // shifted y-value +20
    glVertex2f(39,41);  // shifted y-value +20
    glEnd();

    glLineWidth(1.7);
    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(31,41);     glVertex2f(30.8,39.5);  // shifted y-value +20
    glVertex2f(30.8,39.5); glVertex2f(33.8,39);  // shifted y-value +20
    glVertex2f(33.8,39);   glVertex2f(36.2,39);  // shifted y-value +20
    glVertex2f(36.2,39);   glVertex2f(39.2,39.5);  // shifted y-value +20
    glVertex2f(39.2,39.5); glVertex2f(39,41);  // shifted y-value +20
    glVertex2f(33.8,40.5); glVertex2f(33.6,39);  // shifted y-value +20
    glVertex2f(36.2,40.5); glVertex2f(36.4,39);  // shifted y-value +20
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(139, 69, 19);
    glVertex2f(31,41);  // shifted y-value +20
    glVertex2f(34,40.5);  // shifted y-value +20
    glVertex2f(36,40.5);  // shifted y-value +20
    glVertex2f(39,41);  // shifted y-value +20
    glVertex2f(37.5,58);  // shifted y-value +20
    glVertex2f(32.5,58);  // shifted y-value +20
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(31,41);   glVertex2f(34,40.5);  // shifted y-value +20
    glVertex2f(34,40.5); glVertex2f(36,40.5);  // shifted y-value +20
    glVertex2f(36,40.5); glVertex2f(39,41);  // shifted y-value +20
    glVertex2f(39,41);   glVertex2f(37.5,58);  // shifted y-value +20
    glVertex2f(32.5,58); glVertex2f(31,41);  // shifted y-value +20
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(139, 69, 19);
    glVertex2f(32.5,58);  // shifted y-value +20
    glVertex2f(37.5,58);  // shifted y-value +20
    glVertex2f(37.8,60.5);  // shifted y-value +20
    glVertex2f(32.2,60.5);  // shifted y-value +20
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(248,248,255);
    glVertex2f(31,60.5);  // shifted y-value +20
    glVertex2f(39,60.5);  // shifted y-value +20
    glVertex2f(35,71);  // shifted y-value +20
    glEnd();

    //door
    glBegin(GL_POLYGON);
    glColor3ub(64, 3, 3);
    glVertex2f(34,40.5);  // shifted y-value +20
    glVertex2f(36,40.5);  // shifted y-value +20
    glVertex2f(36,48.5);  // shifted y-value +20
    glVertex2f(34,48.5);  // shifted y-value +20
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3ub(0,0,0);
    glVertex2f(34,40.5);  // shifted y-value +20
    glVertex2f(36,40.5);  // shifted y-value +20
    glVertex2f(36,48.5);  // shifted y-value +20
    glVertex2f(34,48.5);  // shifted y-value +20
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(0,0,0);
    glVertex2f(34.2,53.5);  // shifted y-value +20
    glVertex2f(35.8,53.5);  // shifted y-value +20
    glVertex2f(35.8,57.5);  // shifted y-value +20
    glVertex2f(34.2,57.5);  // shifted y-value +20
    glEnd();

    glLineWidth(1.7);
    glBegin(GL_LINES);
    glColor3ub(237, 245, 245);
    glVertex2f(34.2,53.5); glVertex2f(35.8,53.5);  // shifted y-value +20
    glVertex2f(35.8,53.5); glVertex2f(35.8,57.5);  // shifted y-value +20
    glVertex2f(35.8,57.5); glVertex2f(34.2,57.5);  // shifted y-value +20
    glVertex2f(34.2,57.5); glVertex2f(34.2,53.5);  // shifted y-value +20
    glEnd();
}



void CommonObjects()
{
    asmalltree();
    abiggrass();
    ariver();
    awave();
    astick1();
    astick2();
    aboat1();
    aboat2();
    ahouse1();
    ahouse2();
    abigtree1();
    abigtree2();
    acircle2();
    acloud4();
    acloud1();
    acloud2();
    acloud3();
    acloud5();
    acloud6();
    abird();
    awindmil();




}

void asun() {
    glPushMatrix();
    glTranslatef(0.0f, _move17, 0.0f);
    acircle1(2.0, 47.0, 68.0, 255, 209, 72);
    glPopMatrix();
}

void amoon() {
    glPushMatrix();
    glTranslatef(0.0f, _move21, 0.0f);
    acircle1(2.0, 47.0, 52.0, 254, 252, 215);
    glPopMatrix();
}

void astar()
{
    glBegin(GL_LINES);
    glColor3ub(255, 255, 255);
    glVertex2f(2.0, 71.5); glVertex2f(2.0, 72.5);
    glVertex2f(1.7, 72);   glVertex2f(2.3, 72);
    glVertex2f(7.0, 76.5); glVertex2f(7.0, 77.5);
    glVertex2f(6.7, 77);   glVertex2f(7.3, 77);
    glVertex2f(11.0,71.5); glVertex2f(11.0,72.5);
    glVertex2f(10.7,72);   glVertex2f(11.3,72);
    glVertex2f(17.0,73.5); glVertex2f(17.0,74.5);
    glVertex2f(16.7,74);   glVertex2f(17.3,74);
    glVertex2f(23.0,70.5); glVertex2f(23.0,71.5);
    glVertex2f(22.7,71);   glVertex2f(23.3,71);
    glVertex2f(29.0,76.5); glVertex2f(29.0,77.5);
    glVertex2f(28.7,77);   glVertex2f(29.3,77);
    glVertex2f(35.0,73.5); glVertex2f(35.0,74.5);
    glVertex2f(34.7,74);   glVertex2f(35.3,74);
    glVertex2f(41.0,70.5); glVertex2f(41.0,71.5);
    glVertex2f(40.7,71);   glVertex2f(41.3,71);
    glVertex2f(48.0,77.5); glVertex2f(48.0,78.5);
    glVertex2f(47.7,78);   glVertex2f(48.3,78);
    glVertex2f(54.0,73.5); glVertex2f(54.0,72.5);
    glVertex2f(53.7,73);   glVertex2f(54.3,73);
    glVertex2f(61.0,76.5); glVertex2f(61.0,77.5);
    glVertex2f(60.7,77);   glVertex2f(61.3,77);
    glVertex2f(67.0,71.5); glVertex2f(67.0,72.5);
    glVertex2f(66.7,72);   glVertex2f(67.3,72);
    glEnd();
}

void aDay() {
    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    asun();
    CommonObjects();
    aboat3();
    abladerotation();
    glBegin(GL_POLYGON);
    glColor3ub(135, 45, 0);
    glVertex2f(43.5,40);
    glVertex2f(43.5,42);
    glVertex2f(44.7,42);
    glVertex2f(44.7,40);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(139, 69, 19);
    glVertex2f(57.4,41);
    glVertex2f(57.4,43);
    glVertex2f(58.8,43);
    glVertex2f(58.8,41);
    glEnd();
    glutSwapBuffers();
}

void aNight() {
    glClearColor(0.05f, 0.05f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    amoon();
    astar();

    CommonObjects();
    aboat4();
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(34.2,53.5);  // shifted y-value +20
    glVertex2f(35.8,53.5);  // shifted y-value +20
    glVertex2f(35.8,57.5);  // shifted y-value +20
    glVertex2f(34.2,57.5);  // shifted y-value +20
    glEnd();
    abladerotation();

    glBegin(GL_POLYGON);
    glColor3ub(255, 215, 0);
    glVertex2f(43.5,40);
    glVertex2f(43.5,42);
    glVertex2f(44.7,42);
    glVertex2f(44.7,40);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3ub(128, 100, 0);
    glVertex2f(43.5,40);
    glVertex2f(43.5,42);
    glVertex2f(44.7,42);
    glVertex2f(44.7,40);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(255, 215, 0);
    glVertex2f(57.4,41);
    glVertex2f(57.4,43);
    glVertex2f(58.8,43);
    glVertex2f(58.8,41);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3ub(128, 100, 0);
    glVertex2f(57.4,41);
    glVertex2f(57.4,43);
    glVertex2f(58.8,43);
    glVertex2f(58.8,41);
    glEnd();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(70.0f, 0.0f);
    glVertex2f(70.0f, 80.0f);
    glVertex2f(0.0f, 80.0f);
    glEnd();
    glDisable(GL_BLEND);
    glutSwapBuffers();
}

void display() {
    if (isDay)
        aDay();
    else
        aNight();
}

void handleKeypress(unsigned char key, int x, int y) {
    switch (key) {
        case 'D':
        case 'd':
            isDay = true;
            _move17 = 0.0f;    // sun visible
            _move21 = -20.0f;  // moon below
            glutPostRedisplay();
            break;

        case 'N':
        case 'n':
            isDay = false;
            _move21 = 0.0f;    // moon visible
            _move17 = 20.0f;   // sun above
            glutPostRedisplay();
            break;

        case 'A':
        case 'a':
            autoMode = !autoMode;   // toggle auto cycle
            // optional: normalize starting positions when enabling auto
            if (autoMode) {
                if (isDay) { _move17 =  20.0f; _move21 = -20.0f; }
                else       { _move21 = -20.0f; _move17 =  20.0f; }
            }
            break;
    }
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1400, 800);
    glutCreateWindow("SUMMER");
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 70.0, 0.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
    srand((unsigned int)time(0));
    glutDisplayFunc(display);
    glutMouseFunc(handleMouse);
    glutKeyboardFunc(handleKeypress);
    glutTimerFunc(3, update1, 0);
    glutTimerFunc(40, update2, 0);
    glutMainLoop();
    return 0;
}
