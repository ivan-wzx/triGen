/* 
 * File:   main.cpp
 * Author: zwu14
 *
 * Created on July 3, 2014, 6:46 PM
 */

#include <GL/glew.h>
#include <GL/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <string.h>
#include <stdlib.h>  // atoi
#include <fstream>
#include <iostream>
#include <vector>

#include "camera.h"
#include "pipeline.h"

using namespace std;
//using namespace glm;

const char* pVSFileName = "shader.vs";
const char* pFSFileName = "shader.fs";

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 848

GLuint ShaderProgram;
GLuint VBO, IBO, vbo_colors;
GLuint gWVPLocation;
GLint attribute_coord2d, attribute_v_color;

// for rendering laser point
//GLuint LASER_VBO;
std::vector<glm::vec3> laser_points;
std::vector<float> point_distance;
int laserNo;

Camera ControlCamera;
float modelRotateX, modelRotateY, modelRotateZ;
int last_mx = 0, last_my = 0, cur_mx = 0, cur_my = 0;
int arcball_on = false;
glm::mat4 object2world;

int SceneType;
bool simpleTriangulation = false;
std::vector<glm::vec3> Vertices;
std::vector<glm::vec3> Colors;
std::vector<unsigned int> Indices;
std::vector<unsigned int> Indices_simple;

bool ReadFile(const char* pFileName, string& outFile) {
    ifstream f(pFileName);
    bool ret = false;
    if (f.is_open()) {
        string line;
        while (getline(f, line)) {
            outFile.append(line);
            outFile.append("\n");
        }
        f.close();
        ret = true;
    } else {
        // Leave blank currently
    }

    return ret;
}

/**
 * Get a normalized vector from the center of the virtual ball O to a
 * point P on the virtual ball surface, such that P is aligned on
 * screen's (X,Y) coordinates.  If (X,Y) is too far away from the
 * sphere, return the nearest point on the virtual ball surface.
 */
glm::vec3 get_arcball_vector(int x, int y) {
    glm::vec3 P = glm::vec3(1.0 * x / WINDOW_WIDTH * 2 - 1.0,
            1.0 * y / WINDOW_HEIGHT * 2 - 1.0,
            0);
    P.y = -P.y;
    float OP_squared = P.x * P.x + P.y * P.y;
    if (OP_squared <= 1 * 1)
        P.z = std::sqrt(1 * 1 - OP_squared); // Pythagore
    else
        P = glm::normalize(P); // nearest point
    return P;
}

void onMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        arcball_on = true;
        last_mx = cur_mx = x;
        last_my = cur_my = y;
    } else {
        arcball_on = false;
    }
}

void onMotion(int x, int y) {
    if (arcball_on) { // if left button is pressed
        cur_mx = x;
        cur_my = y;
    }
}

static void SpecialKeyboard(int Key, int x, int y) {
    ControlCamera.OnKeyboard(Key);
}

static void Keyboard(unsigned char Key, int x, int y) {
    switch (Key) {
        case 'z':
            modelRotateX += 2.0;
            break;
        case 'a':
            modelRotateX -= 2.0;
            break;
        case 'x':
            modelRotateY += 2.0;
            break;
        case 's':
            modelRotateY -= 2.0;
            break;
        case 'c':
            modelRotateZ += 2.0;
            break;
        case 'd':
            modelRotateZ -= 2.0;
            break;

        case 'p':
            SceneType = !SceneType;
            break;

            /*case 'o' :
            {
                if (!simpleTriangulation){
                    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
                    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices_simple.size()*sizeof(unsigned int), &Indices_simple[0], GL_DYNAMIC_DRAW);
                    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
                    simpleTriangulation = !simpleTriangulation;
                }
                else{
                    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
                    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices.size()*sizeof(unsigned int), &Indices[0], GL_DYNAMIC_DRAW);
                    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
                    simpleTriangulation = !simpleTriangulation;
                }
            }*/
    }
}

static void RenderScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Pipeline p;
    p.Rotate(modelRotateX, modelRotateY, modelRotateZ);
    p.Model(object2world);
    p.WorldPos(0.0f, 0.0f, 0.0f); //1.5f, 15.0f);
    p.SetCamera(ControlCamera.GetPos(), ControlCamera.GetTarget(), ControlCamera.GetUp());
    p.SetPerspectiveProj(45.0f, WINDOW_WIDTH, WINDOW_HEIGHT, 0.1f, 100.0f);
    glUniformMatrix4fv(gWVPLocation, 1, GL_FALSE, (const GLfloat*) p.GetTrans());

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(
            0, // attribute
            3, // number of elements per vertex, here (x,y)
            GL_FLOAT, // the type of each element
            GL_FALSE, // take our values as-is
            0, // no extra data between each position
            0 // offset of first element
            );

    glEnableVertexAttribArray(attribute_v_color);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_colors);
    glVertexAttribPointer(attribute_v_color, 3, GL_FLOAT, GL_FALSE, 0, 0);

    switch (SceneType) {
        case 0:
        {
            float point_size = 2.5;
            glPointSize(point_size);
            glDrawArrays(GL_POINTS, 0, Vertices.size());
        }
            break;
        case 1:
        {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
            int size;
            glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
            glDrawElements(GL_TRIANGLES, size / sizeof (unsigned int), GL_UNSIGNED_INT, 0);
        }
            break;
        default:
            break;
    }

    glDisableVertexAttribArray(attribute_v_color);
    glDisableVertexAttribArray(0);

    glutSwapBuffers();
}

static void onIdle() {

    Pipeline p;
    p.Rotate(modelRotateX, modelRotateY, modelRotateZ);
    p.Model(object2world);
    p.WorldPos(0.0f, 1.5f, 15.0f);
    p.SetCamera(ControlCamera.GetPos(), ControlCamera.GetTarget(), ControlCamera.GetUp());
    glm::mat4 MV = p.GetMVTrans();

    if (cur_mx != last_mx || cur_my != last_my) {
        glm::vec3 va = get_arcball_vector(last_mx, last_my);
        glm::vec3 vb = get_arcball_vector(cur_mx, cur_my);
        float angle = acos(std::min(1.0f, glm::dot(va, vb)));
        glm::vec3 axis_in_camera_coord = glm::cross(va, vb);
        glm::mat3 camera2object = glm::inverse(glm::mat3(MV) * glm::mat3(object2world));
        glm::vec3 axis_in_object_coord = camera2object * axis_in_camera_coord;
        object2world = glm::rotate(object2world, glm::degrees(angle), axis_in_object_coord);
        last_mx = cur_mx;
        last_my = cur_my;
    }
    RenderScene();

}

static void CreateVertexBuffer(const char *colorfilename, const char *laserfilename) {
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, Vertices.size() * sizeof (glm::vec3), &Vertices[0],
            GL_STATIC_DRAW); // GL_STATIC_DRAW - indicates will not write to this buffer often, GPU should keep a copy in memory. 
    // If data changes once per frame or more often, could use GL_DYNAMIC_DRAW or GL_STREAM_DRAW.

    // Created the vertices buffer for rendering laser point
    //glGenBuffers(1, &LASER_VBO);
    //glBindBuffer(GL_ARRAY_BUFFER, LASER_VBO);
    //glBufferData(GL_ARRAY_BUFFER, laser_points.size()*sizeof(glm::vec3), &laser_points[0], GL_STATIC_DRAW);

    // Create the color buffer and attach to the attribute
    Colors.clear();
    ifstream openfile(colorfilename);
    if (!openfile.is_open()) {
        std::cerr << "cannot open file " << colorfilename << std::endl;
        return;
    }
    float x, y, z;
    while (!openfile.eof()) {
        openfile >> x >> y >> z;
        //Colors.push_back(glm::vec3(0,0,0));
        Colors.push_back(glm::vec3(x / 255.0, y / 255.0, z / 255.0));
    }
    std::cout << "Colors #: " << Colors.size() << std::endl;
    openfile.close();

    // Add the color for laser points
    //openfile.open(laserfilename);
    //if (!openfile.is_open()) {
    //    std::cerr << "cannot open file " << laserfilename << std::endl;
    //    return;
    //}
    //while (!openfile.eof()) {
    //    openfile >> x >> y >> z;
    //    if (!(x==0 && y==0 && z==0))
    //        Colors.push_back(glm::vec3(x/255.0,y/255.0,z/255.0));
    //}
    openfile.close();
    for (int i = 0; i < laserNo; i++) {
        Colors.push_back(glm::vec3(1, 0, 0)); //point_distance[i]/1.0, 0, 1));
    }
    for (int i = 0; i < laserNo; i++) {
        Colors.push_back(glm::vec3(1, 1, 0));
    }

    glGenBuffers(1, &vbo_colors);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_colors);
    glBufferData(GL_ARRAY_BUFFER, Colors.size() * sizeof (glm::vec3), &Colors[0], GL_STATIC_DRAW);

    const char* attribute_name = "v_color";
    attribute_v_color = glGetAttribLocation(ShaderProgram, attribute_name);
    if (attribute_v_color == -1) {
        fprintf(stderr, "Could not bind attribute %s\n", attribute_name);
        return;
    }
}

static void CreateIndexBuffer(const char *indexfilename) {
    Indices.clear();
    ifstream openfile(indexfilename);
    if (!openfile.is_open()) {
        std::cerr << "cannot open file " << indexfilename << std::endl;
        return;
    }
    unsigned int in;
    while (!openfile.eof()) {
        openfile >> in;
        Indices.push_back(in);
    }
    std::cout << "Indices #: " << Indices.size() / 3 << std::endl;
    openfile.close();

    /*Indices_simple.clear();
    openfile.open(indexfilename2);
    if (!openfile.is_open()) {
        std::cerr << "cannot open file " << indexfilename2 << std::endl;
        return ;
    }
    while (!openfile.eof()) {
        openfile >> in;
        Indices_simple.push_back(in);
    }
    std::cout << "Indices 2#: " << Indices_simple.size()/3 << std::endl;
    openfile.close();*/

    glGenBuffers(1, &IBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Indices.size() * sizeof (unsigned int), &Indices[0], GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

}

static void AddShader(GLuint ShaderProgram, const char* pShaderText, GLenum ShaderType) {
    GLuint ShaderObj = glCreateShader(ShaderType);
    if (ShaderObj == 0) {
        fprintf(stderr, "Error creating shader type %d\n", ShaderType);
        exit(0);
    }

    const GLchar * p[1];
    p[0] = pShaderText;
    GLint Lengths[1];
    Lengths[0] = strlen(pShaderText);
    GLint success;

    glShaderSource(ShaderObj, 1, p, Lengths);
    glCompileShader(ShaderObj);
    glGetShaderiv(ShaderObj, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLchar InfoLog[1024];
        glGetShaderInfoLog(ShaderObj, 1024, NULL, InfoLog);
        fprintf(stderr, "Error compiling shader type %d: '%s'\n", ShaderType, InfoLog);
        exit(1);
    }

    glAttachShader(ShaderProgram, ShaderObj);
}

static void CompileShaders() {
    ShaderProgram = glCreateProgram();

    if (ShaderProgram == 0) {
        fprintf(stderr, "Error creating shader program\n");
        exit(1);
    }

    string vs, fs;

    if (!ReadFile(pVSFileName, vs)) {
        exit(1);
    };

    if (!ReadFile(pFSFileName, fs)) {
        exit(1);
    };

    AddShader(ShaderProgram, vs.c_str(), GL_VERTEX_SHADER);
    AddShader(ShaderProgram, fs.c_str(), GL_FRAGMENT_SHADER);

    GLint Success = 0;
    GLchar ErrorLog[1024] = {0};

    glLinkProgram(ShaderProgram);
    glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &Success);
    if (Success == 0) {
        glGetProgramInfoLog(ShaderProgram, sizeof (ErrorLog), NULL, ErrorLog);
        fprintf(stderr, "Error linking shader program: '%s'\n", ErrorLog);
        exit(1);
    }

    glValidateProgram(ShaderProgram);
    glGetProgramiv(ShaderProgram, GL_VALIDATE_STATUS, &Success);
    if (!Success) {
        glGetProgramInfoLog(ShaderProgram, sizeof (ErrorLog), NULL, ErrorLog);
        fprintf(stderr, "Invalid shader program: '%s'\n", ErrorLog);
        exit(1);
    }

    glUseProgram(ShaderProgram);

    gWVPLocation = glGetUniformLocation(ShaderProgram, "gWVP");
    assert(gWVPLocation != 0xFFFFFFFF);
}

static void free_resources() {
    glDeleteProgram(ShaderProgram);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &vbo_colors);
    glDeleteBuffers(1, &IBO);
}

int main(int argc, char** argv) {

    SceneType = 1; // Point Cloud - 0 ; Triangle mesh - 1
    const char* filename1 = "sample_data/000335_seg_disparity_pc.txt"; //left_seg_disparity_pc.txt";
    const char* filename2 = "sample_data/000335_seg_disparity_color.txt"; //"left_seg_disparity_color.txt";
    const char* filename3 = "sample_data/000335_seg_disparity_indices.txt"; //"left_seg_disparity_indices.txt";
    const char* filename4 = "";
    const char* lasercamfile = "/home-nfs/zwu14/Documents/auto-eval/rayTra/cproj/bin/lasercam_000219.txt";
    const char* raytracefile = "/home-nfs/zwu14/Documents/auto-eval/rayTra/cproj/bin/raytrace_000219.txt";
    modelRotateX = 0.0;
    modelRotateY = 0.0;
    modelRotateZ = 180.0;
    object2world = glm::rotate(glm::mat4(1.0f), (float) 0.0, vec3(0, 0, 1)) *
            glm::rotate(glm::mat4(1.0f), (float) 0.0, vec3(0, 1, 0)) *
            glm::rotate(glm::mat4(1.0f), (float) 0.0, vec3(1, 0, 0));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glEnable(GL_DEPTH_TEST);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Triangulated scene CAD");

    GLenum res = glewInit();
    if (res != GLEW_OK) {
        fprintf(stderr, "Error: '%s'\n", glewGetErrorString(res));
        return 1;
    }
    printf("GL version: %s\n", glGetString(GL_VERSION));

    glutDisplayFunc(RenderScene);
    glutSpecialFunc(SpecialKeyboard);
    glutKeyboardFunc(Keyboard);
    glutMouseFunc(onMouse);
    glutMotionFunc(onMotion);
    glutIdleFunc(onIdle);

    CompileShaders();

    // De-centroid the point cloud and normalize for better rendering
    Vertices.clear();
    ifstream openfile(filename1), openfile2;
    if (!openfile.is_open()) {
        std::cerr << "cannot open file " << filename1 << std::endl;
    }
    float x, y, z;
    float x2, y2, z2;
    float centerx = 0.0f, centery = 0.0f, centerz = 0.0f;
    float maxx = FLT_MIN, maxy = FLT_MIN, maxz = FLT_MIN;
    float minx = FLT_MAX, miny = FLT_MAX, minz = FLT_MAX;
    while (!openfile.eof()) {
        openfile >> x >> y >> z;
        Vertices.push_back(glm::vec3(x, y, z));
        if (x > maxx) maxx = x;
        if (y > maxy) maxy = y;
        if (z > maxz) maxz = z;
        if (x < minx) minx = x;
        if (y < miny) miny = y;
        if (z < minz) minz = z;
    }
    /*float ratioz=100.0/(maxz-minz);
    float ratiox=ratioz, ratioy=ratioz;
    for (int i=0; i<Vertices.size(); i++) {
        Vertices[i].x -= minx; Vertices[i].x *= ratiox;
        Vertices[i].y -= miny; Vertices[i].y *= ratioy;
        Vertices[i].z -= minz; Vertices[i].z *= ratioz;
        centerx += Vertices[i].x; centery += Vertices[i].y; centerz += Vertices[i].z;
    }
    centerx /= (float)Vertices.size(); centery /= (float)Vertices.size(); centerz /= (float)Vertices.size();
    for (int i=0; i<Vertices.size(); i++) {
        Vertices[i].x -= centerx;
        Vertices[i].y -= centery;
        Vertices[i].z -= centerz;
    }*/
    std::cout << "Vertices #: " << Vertices.size() << std::endl;
    openfile.close();

    /* Readin the laser point data */
    laser_points.clear();
    point_distance.clear();
    laserNo = 0;
    openfile.open(lasercamfile);
    openfile2.open(raytracefile);
    if (openfile.is_open()) {
        while (!openfile.eof()) {
            openfile >> x >> y >> z;
            //openfile2 >> x2 >> y2 >> z2;
            if (!(x == 0 && y == 0 && z == 0)) {
                Vertices.push_back(glm::vec3(x, y, z));
                //laser_points.push_back(glm::vec3(x2, y2, z2));
                //point_distance.push_back(std::sqrt((x2-x)*(x2-x)+(y2-y)*(y2-y)+(z2-z)*(z2-z)));
                laserNo++;
            }
        }
        std::cout << "laser points #: " << laserNo << std::endl;
        openfile.close();
    }
    if (openfile2.is_open()) {
        while (!openfile2.eof()) {
            openfile2 >> x >> y >> z;
            if (!(x == 0 && y == 0 && z == 0)) {
                Vertices.push_back(glm::vec3(x, y, z));
            }
        }
        openfile2.close();
    }

    switch (SceneType) {
            //case 0 : {
            //    CreateVertexBuffer(filename2);
            //}
            //    break;
        case 1:
        {
            CreateVertexBuffer(filename2, filename4);
            CreateIndexBuffer(filename3);
        }
            break;
        default:
            break;
    }

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

    glutMainLoop();

    free_resources();
    return 0;
}

