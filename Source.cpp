

#include <stdlib.h>
#include <GL/glut.h>


float angleY = 90.0f;
float angleX = 0.0f;


void drawBlock(float x, float y, float z, float sx, float sy, float sz) {
    glPushMatrix();
    glTranslatef(x, y, z);   
    glScalef(sx, sy, sz);    
    glutSolidCube(1.0);      
    glPopMatrix();
}

void drawDinosaur() {
    
    glColor3f(0.5f, 0.8f, 0.2f);

    
    // body block 
    drawBlock(0.0f, 0.0f, 0.0f, 1.4f, 1.6f, 2.4f);

    //neck
    drawBlock(0.0f, 1.1f, 1.3f, 1.0f, 1.0f, 0.8f);

    // head skull
    drawBlock(0.0f, 1.8f, 1.6f, 1.1f, 1.0f, 1.6f);

    // nose
    drawBlock(0.0f, 1.6f, 2.4f, 1.1f, 0.5f, 0.8f);

    // eyes
    glColor3f(0.0f, 0.0f, 0.0f);
    drawBlock(0.56f, 2.0f, 1.8f, 0.1f, 0.2f, 0.2f); 
    drawBlock(-0.56f, 2.0f, 1.8f, 0.1f, 0.2f, 0.2f); 

    //set color green
    glColor3f(0.5f, 0.8f, 0.2f);

    //tail
    drawBlock(0.0f, 0.2f, -1.6f, 1.0f, 1.0f, 1.2f);
    

    //legs
    drawBlock(-0.8f, -0.6f, -0.2f, 0.5f, 1.2f, 1.0f);
    
    drawBlock(0.8f, -0.6f, -0.2f, 0.5f, 1.2f, 1.0f);
    

    //arms
    drawBlock(-0.75f, 0.2f, 1.3f, 0.2f, 0.3f, 0.5f);
    drawBlock(0.75f, 0.2f, 1.3f, 0.2f, 0.3f, 0.5f);

    //pixel behind body
    glColor3f(0.3f, 0.6f, 0.1f); 
    drawBlock(0.0f, 0.9f, -0.5f, 0.2f, 0.4f, 0.4f);
    drawBlock(0.0f, 0.9f, -1.3f, 0.2f, 0.4f, 0.4f);
    drawBlock(0.0f, 0.8f, -2.1f, 0.2f, 0.4f, 0.4f);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    //camera setup
    gluLookAt(0.0, 1.0, 9.0,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0);

    //rotation
    glRotatef(angleX, 1.0, 0.0, 0.0);
    glRotatef(angleY, 0.0, 1.0, 0.0);

    drawDinosaur();

    glutSwapBuffers();
}

void init() {
    glEnable(GL_DEPTH_TEST); 
    glEnable(GL_LIGHTING);   
    glEnable(GL_LIGHT0);     
    glEnable(GL_COLOR_MATERIAL); 
    
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = (float)w / h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, ratio, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

void movekeys(int key, int x, int y) {
    if (key == GLUT_KEY_RIGHT)
        angleY += 5.0f;
    else if (key == GLUT_KEY_LEFT)
        angleY -= 5.0f;
    else if (key == GLUT_KEY_UP)
        angleX += 5.0f;
    else if (key == GLUT_KEY_DOWN)
        angleX -= 5.0f;

    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Lab Test 1");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(movekeys);

    glutMainLoop();
    return 0;
}