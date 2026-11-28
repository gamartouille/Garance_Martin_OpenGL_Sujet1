#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include <vector>

#include <filesystem>
#include "vertexbuffer.h"
#include "vertexarray.h"
#include "shader.h"
#include "renderer.h"
#include "camera.h"
#include "navigationcontrols.h"
#include "aquarium.h"


using namespace std;

int main()
{
    std::string path = "/home/garance/Documents/TSI/Garance_Martin_OpenGL_Sujet1/aquarium_avec_poissons/";
    /////////////////////////Initialisation de GLFW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if(!glfwInit()){
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }


    glfwWindowHint(GLFW_SAMPLES, 4); //antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //version 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //version core

    // Cull triangles which normal is not towards the camera
    glEnable(GL_CULL_FACE);

    /////////////////////////Ouverture de la fenêtre/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //définition de la taille de la fenêtre
    int width=600;
    int height=600;

    //On récupère les dimensions de l'écran pour créer la fenètre
    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(primary,nullptr,nullptr, &width, &height);

    //Enfin on crée la fenêtre
    GLFWwindow* window = glfwCreateWindow(width,height,"OpenGL_API",NULL,NULL);
    glfwSwapInterval(1);
    //On vérifie que l'initialisation a bien marché
    if (window==NULL){
        fprintf(stderr, "Erreur lors de la création de la fénêtre\n");
        glfwTerminate();
        return -1;
    }

    //Enfin on définit la fenêtre créée comme la fenêtre sur laquelle on va dessiner
    glfwMakeContextCurrent(window);

    /////////////////////////Initialisation de GLEW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //Initialisation de GLEW
    glewExperimental=true;
    if (glewInit() != GLEW_OK){
        fprintf(stderr, "Erreur lors de l'initialisation de GLEW\n");
        return -1;
    }

    /////////////////////////On crée un Renderer/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Renderer renderer;


    /////////////////////////On crée un Shader/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Shader shader(path+"/shaders/SimpleVertexShader.vertexshader", path+"/shaders/SimpleFragmentShader.fragmentshader");
    shader.Bind();

    /////////////////////////On crée un vertex array/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    VertexArray va;
    va.Bind();

    /////////////////////////On crée la camera et les contrôles/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Camera cam(width, height);
    cam.position = glm::vec3(0.0f, 0.0f, 20.0f);
    cam.computeMatrices(width, height);
    NavigationControls controls(window, &cam);

    /////////////////////////Création de l'aquarium à afficher/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Poisson::speed = 0.012f;
    Aquarium aquarium(10, glm::vec3(10.0f, 6.0f, 5.0f));
    glm::vec3 dimensions = aquarium.get_dimensions();

    glm::vec3 demiDimensions = dimensions * 0.5f;

    glm::vec3(-demiDimensions.x, -demiDimensions.y, -demiDimensions.z);
    glm::vec3(-demiDimensions.x, -demiDimensions.y, demiDimensions.z);
    glm::vec3(demiDimensions.x, demiDimensions.y, -demiDimensions.z);

    vector<glm::vec3> g_vertex_buffer_data = {
        glm::vec3(-demiDimensions.x, -demiDimensions.y, -demiDimensions.z),
        glm::vec3(-demiDimensions.x, -demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y, -demiDimensions.z),
        glm::vec3(-demiDimensions.x, -demiDimensions.y, -demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, -demiDimensions.z),
        glm::vec3(demiDimensions.x, -demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, -demiDimensions.y, -demiDimensions.z),
        glm::vec3(demiDimensions.x, -demiDimensions.y, -demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z), // triangle 1 : begin
        glm::vec3(-demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z), // triangle 1 : end
        glm::vec3(demiDimensions.x, demiDimensions.y,-demiDimensions.z), // triangle 2 : begin
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y,-demiDimensions.z), // triangle 2 : end
        glm::vec3(demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(demiDimensions.x,-demiDimensions.y, demiDimensions.z)
    };

    vector<glm::vec2> g_uv_buffer_data = {
        glm::vec2(0.000059f, 1.0f-0.000004f),
        glm::vec2(0.000103f, 1.0f-0.336048f),
        glm::vec2(0.335973f, 1.0f-0.335903f),
        glm::vec2(1.000023f, 1.0f-0.000013f),
        glm::vec2(0.667979f, 1.0f-0.335851f),
        glm::vec2(0.999958f, 1.0f-0.336064f),
        glm::vec2(0.667979f, 1.0f-0.335851f),
        glm::vec2(0.336024f, 1.0f-0.671877f),
        glm::vec2(0.667969f, 1.0f-0.671889f),
        glm::vec2(1.000023f, 1.0f-0.000013f),
        glm::vec2(0.668104f, 1.0f-0.000013f),
        glm::vec2(0.667979f, 1.0f-0.335851f),
        glm::vec2(0.000059f, 1.0f-0.000004f),
        glm::vec2(0.335973f, 1.0f-0.335903f),
        glm::vec2(0.336098f, 1.0f-0.000071f),
        glm::vec2(0.667979f, 1.0f-0.335851f),
        glm::vec2(0.335973f, 1.0f-0.335903f),
        glm::vec2(0.336024f, 1.0f-0.671877f),
        glm::vec2(1.000004f, 1.0f-0.671847f),
        glm::vec2(0.999958f, 1.0f-0.336064f),
        glm::vec2(0.667979f, 1.0f-0.335851f),
        glm::vec2(0.668104f, 1.0f-0.000013f),
        glm::vec2(0.335973f, 1.0f-0.335903f),
        glm::vec2(0.667979f, 1.0f-0.335851f),
        glm::vec2(0.335973f, 1.0f-0.335903f),
        glm::vec2(0.668104f, 1.0f-0.000013f),
        glm::vec2(0.336098f, 1.0f-0.000071f),
        glm::vec2(0.000103f, 1.0f-0.336048f),
        glm::vec2(0.000004f, 1.0f-0.671870f),
        glm::vec2(0.336024f, 1.0f-0.671877f),
        glm::vec2(0.000103f, 1.0f-0.336048f),
        glm::vec2(0.336024f, 1.0f-0.671877f),
        glm::vec2(0.335973f, 1.0f-0.335903f),
        glm::vec2(0.667969f, 1.0f-0.671889f),
        glm::vec2(1.000004f, 1.0f-0.671847f),
        glm::vec2(0.667979f, 1.0f-0.335851f)
    };

    Object o(g_vertex_buffer_data, g_uv_buffer_data, path+"/textures/eau.jpg");

    /////////////////////////Création des poissons/////////////////////////////////////////////////////////////////

    // construite uniquement à partir de triangles
    vector<glm::vec3> poisson_vertices = {
        // Corps - quatre faces devant
        glm::vec3( 0.8f, 0.0f, 0.0f), glm::vec3( 0.0f, 0.45f, 0.0f), glm::vec3( 0.0f, 0.0f, 0.45f),
        glm::vec3( 0.8f, 0.0f, 0.0f), glm::vec3( 0.0f, 0.0f, 0.45f), glm::vec3( 0.0f,-0.45f, 0.0f),
        glm::vec3( 0.8f, 0.0f, 0.0f), glm::vec3( 0.0f,-0.45f, 0.0f), glm::vec3( 0.0f, 0.0f,-0.45f),
        glm::vec3( 0.8f, 0.0f, 0.0f), glm::vec3( 0.0f, 0.0f,-0.45f), glm::vec3( 0.0f, 0.45f, 0.0f),

        // Corps - quatre faces derrière
        glm::vec3(-0.6f, 0.0f, 0.0f), glm::vec3( 0.0f, 0.0f, 0.45f), glm::vec3( 0.0f, 0.45f, 0.0f),
        glm::vec3(-0.6f, 0.0f, 0.0f), glm::vec3( 0.0f,-0.45f, 0.0f), glm::vec3( 0.0f, 0.0f, 0.45f),
        glm::vec3(-0.6f, 0.0f, 0.0f), glm::vec3( 0.0f, 0.0f,-demiDimensions.z), glm::vec3( 0.0f,-0.45f, 0.0f),
        glm::vec3(-0.6f, 0.0f, 0.0f), glm::vec3( 0.0f, 0.45f, 0.0f), glm::vec3( 0.0f, 0.0f,-demiDimensions.z),

        // Nageoire caudale
        glm::vec3(-0.55f, 0.0f, 0.0f), glm::vec3(-0.9f, 0.55f, 0.0f), glm::vec3(-0.9f,-0.55f, 0.0f),
        glm::vec3(-0.55f, 0.0f, 0.0f), glm::vec3(-0.9f,-0.55f, 0.0f), glm::vec3(-0.9f, 0.55f, 0.0f)
    };

    vector<glm::vec2> poisson_uvs;
    for (glm::vec3 sommet : poisson_vertices) {
        poisson_uvs.push_back(glm::vec2(
            0.5f + sommet.x * 0.25f,
            0.5f + sommet.y * 0.25f
        ));
    }

    vector<Object*> poissons_objets;
    vector<Poisson> poissons = aquarium.get_poissons();

    for (Poisson &poisson : poissons) {
        Object* poissonObjet = new Object(
            poisson_vertices,
            poisson_uvs,
            path + "/textures/t0010_0.png"
        );

        poissonObjet->position = poisson.get_position() - demiDimensions;
        poissons_objets.push_back(poissonObjet);
    }

    /////////////////////////Création de la matrice MVP/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    cam.computeMatrices(width, height);
    glm::mat4 m = o.getModelMatrix();
    glm::mat4 v = cam.getViewMatrix();
    glm::mat4 p = cam.getProjectionMatrix();

    glm::mat4 mvp = p*v*m;

    shader.setUniformMat4f("MVP", mvp);


    /////////////////////////Boucle de rendu/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    // Assure que l'on peut capturer les touche de clavier
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    //On indique la couleur de fond
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);

    //On autorise les tests de profondeur

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_TRUE);

    shader.setUniform4f("uTint", 1.0f, 1.0f, 1.0f, 0.35f);


    float lastTime = glfwGetTime();
    float currentTime, deltaTime;

    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){

        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;

        o.rotationAngles.y=currentTime;

        //o.position.x=-2;

        controls.update(deltaTime, &shader);
        cam.computeMatrices(width, height);
        m = o.getModelMatrix();
        v = cam.getViewMatrix();
        p = cam.getProjectionMatrix();

        mvp = p*v*m;
        shader.setUniformMat4f("MVP", mvp);

        ////////////////On commence par vider les buffers///////////////
        renderer.Clear();
        glDepthMask(GL_TRUE);
        shader.setUniform4f("uTint", 1.0f, 1.0f, 1.0f, 0.35f);
        renderer.Draw(va, o, shader);

        aquarium.update();
        poissons = aquarium.get_poissons();

        glDepthMask(GL_FALSE);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        for (int i = 0; i < poissons_objets.size(); i++) {
            poissons_objets[i]->position = poissons[i].get_position() - demiDimensions;

            glm::vec3 vitesse = poissons[i].get_vitesse();
            float longueurXZ = glm::length(glm::vec2(vitesse.x, vitesse.z));
            poissons_objets[i]->rotationAngles.y = -glm::atan(vitesse.z, vitesse.x);
            poissons_objets[i]->rotationAngles.x = glm::atan(-vitesse.y, longueurXZ);

            shader.setUniform4f("uTint", 1.0f, 0.45f, 0.05f, 0.75f);
            m = poissons_objets[i]->getModelMatrix();
            mvp = p*v*m;
            shader.setUniformMat4f("MVP", mvp);
            renderer.Draw(va, *poissons_objets[i], shader);
        }
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glDepthMask(GL_TRUE);

        ////////////////Partie rafraichissement de l'image et des évènements///////////////
        //Swap buffers : frame refresh
        glfwSwapBuffers(window);
        //get the events
        glfwPollEvents();
    }
    for (Object* poissonObjet : poissons_objets) {
        delete poissonObjet;
    }

    glfwTerminate();


    return 0;
}
