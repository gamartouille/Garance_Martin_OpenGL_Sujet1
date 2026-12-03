#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>

#include <filesystem>
#include "vertexbuffer.h"
#include "vertexarray.h"
#include "shader.h"
#include "renderer.h"
#include "camera.h"
#include "navigationcontrols.h"
#include "aquarium.h"
#include "poisson.h"

using namespace std;

// =====================================================================
//  REGLAGES (c'est ici qu'on change la transparence, la taille, etc.)
// =====================================================================
const float ALPHA_AQUARIUM = 0.35f;   // transparence de la vitre : 0 = invisible, 1 = opaque
                                      // plus c'est haut, plus les poissons paraissent troubles
const float TAILLE_POISSON = 0.3f;    // échelle des poissons
const float AMPLITUDE_QUEUE = 0.12f;  // ondulation de la queue

const glm::vec3 COULEUR_POISSON(1.0f, 0.45f, 0.05f);        // poisson proche de la caméra
const glm::vec3 COULEUR_POISSON_LOIN(0.2f, 0.3f, 0.7f);     // teinte bleutée du poisson lointain
const float FORCE_BRUME = 0.7f;                             // 0 = pas de teinte selon la profondeur

const int NBR_POISSONS=100;

int main()
{
    std::string path = "/home/garance/Documents/TSI/Garance_Martin_OpenGL_Sujet1/aquarium_avec_poissons/";

    ///////////////////////// Initialisation de GLFW /////////////////////////
    if(!glfwInit()){
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4); //antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //version 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //version core

    ///////////////////////// Ouverture de la fenêtre /////////////////////////
    int width = 600;
    int height = 600;

    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(primary, nullptr, nullptr, &width, &height);

    GLFWwindow* window = glfwCreateWindow(width, height, "OpenGL_API", NULL, NULL);
    if (window == NULL){
        fprintf(stderr, "Erreur lors de la création de la fenêtre\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);   // après MakeContextCurrent, sinon sans effet

    ///////////////////////// Initialisation de GLEW /////////////////////////
    glewExperimental = true;
    if (glewInit() != GLEW_OK){
        fprintf(stderr, "Erreur lors de l'initialisation de GLEW\n");
        return -1;
    }

    ///////////////////////// Renderer, shader, VAO /////////////////////////
    Renderer renderer;

    Shader shader(path + "/shaders/SimpleVertexShader.vertexshader",
                  path + "/shaders/SimpleFragmentShader.fragmentshader");
    shader.Bind();

    VertexArray va;
    va.Bind();

    ///////////////////////// Caméra et contrôles /////////////////////////
    Camera cam(width, height);
    cam.position = glm::vec3(13.0f, 9.0f, 18.0f);
    glm::vec3 directionInitiale = glm::normalize(glm::vec3(0.0f) - cam.position);
    cam.horizontalAngle = std::atan2(directionInitiale.x, directionInitiale.z);
    cam.verticalAngle = std::asin(directionInitiale.y);
    cam.computeMatrices(width, height);
    NavigationControls controls(window, &cam);

    ///////////////////////// Aquarium /////////////////////////
    Poisson::speed = 1.2f;
    Aquarium aquarium(NBR_POISSONS, glm::vec3(10.0f, 6.0f, 5.0f));
    glm::vec3 dimensions = aquarium.get_dimensions();
    glm::vec3 demiDimensions = dimensions * 0.5f;

    // 36 sommets (12 triangles), correspondant aux 36 UV ci-dessous
    vector<glm::vec3> g_vertex_buffer_data = {
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y,-demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3(-demiDimensions.x, demiDimensions.y, demiDimensions.z),
        glm::vec3( demiDimensions.x,-demiDimensions.y, demiDimensions.z)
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

    Object o(g_vertex_buffer_data, g_uv_buffer_data, path + "/textures/eau.jpg");

    ///////////////////////// Poissons /////////////////////////
    vector<glm::vec3> poisson_vertices;
    vector<glm::vec2> poisson_uvs;
    construirePoisson(poisson_vertices, poisson_uvs);

    vector<Object*> poissons_objets;
    {
        const auto& poissonsInit = aquarium.get_poissons();
        for (size_t i = 0; i < poissonsInit.size(); i++) {
            poissons_objets.push_back(new Object(
                poisson_vertices,
                poisson_uvs,
                path + "/textures/t0010_0.png"
            ));
        }
    }

    // direction lissée de chaque poisson (évite les virages brusques)
    vector<glm::vec3> directions(poissons_objets.size(), glm::vec3(1, 0, 0));

    ///////////////////////// Etat OpenGL /////////////////////////
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);   // après la création du contexte
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float lastTime = glfwGetTime();
    float currentTime, deltaTime;

    bool suiviPoisson = false;
    bool ctrlPrecedent = false;
    size_t poissonSuivi = 0;
    std::mt19937 generateurAleatoire(std::random_device{}());

    ///////////////////////// Boucle de rendu /////////////////////////
    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){

        currentTime = glfwGetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        // l'aquarium tourne ; les poissons suivent sa rotation (voir plus bas)
        o.rotationAngles.y = 0.0f;
        glm::mat4 modeleAquarium = o.getModelMatrix();

        // ---- mise à jour de la simulation ----
        Poisson::dt = std::min(deltaTime, 0.05f);
        aquarium.update();
        const auto& poissons = aquarium.get_poissons();

        // Ctrl gauche ou droit : bascule entre les commandes normales et le suivi.
        bool ctrlActuel = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS
                       || glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS;
        if (ctrlActuel && !ctrlPrecedent) {
            suiviPoisson = !suiviPoisson;
            if (suiviPoisson && !poissons.empty()) {
                std::uniform_int_distribution<size_t> choixPoisson(0, poissons.size() - 1);
                poissonSuivi = choixPoisson(generateurAleatoire);
            }
        }
        ctrlPrecedent = ctrlActuel;

        if (suiviPoisson && poissonSuivi < poissons.size()) {
            glm::vec3 posLocale = poissons[poissonSuivi].get_position() - demiDimensions;
            glm::vec3 posPoisson = glm::vec3(modeleAquarium * glm::vec4(posLocale, 1.0f));

            glm::vec3 directionPoisson = poissons[poissonSuivi].get_vitesse();
            if (glm::length(directionPoisson) > 1e-5f) {
                directionPoisson = glm::normalize(glm::mat3(modeleAquarium) * directionPoisson);
            } else {
                directionPoisson = glm::normalize(glm::mat3(modeleAquarium) * glm::vec3(1, 0, 0));
            }

            glm::vec3 hautPoisson = glm::normalize(glm::mat3(modeleAquarium) * glm::vec3(0, 1, 0));
            cam.position = posPoisson - directionPoisson * 1.2f + hautPoisson * 0.35f;
            cam.computeMatrices(width, height);
            cam.lookAt(posPoisson + directionPoisson * 2.0f, hautPoisson);
        } else {
            controls.update(deltaTime, &shader);
            cam.computeMatrices(width, height);
        }

        glm::mat4 v = cam.getViewMatrix();
        glm::mat4 p = cam.getProjectionMatrix();

        renderer.Clear();

        // ---- 1) poissons : opaques, avec test de profondeur ----
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);
        glDisable(GL_CULL_FACE);   // les nageoires n'ont qu'une face

        glm::vec3 centreMonde = glm::vec3(modeleAquarium[3]);
        float rayon = glm::length(demiDimensions);

        for (size_t i = 0; i < poissons_objets.size(); i++) {
            // direction lissée
            glm::vec3 vit = poissons[i].get_vitesse();
            if (glm::length(vit) > 1e-5f) {
                float t = 1.0f - std::exp(-4.0f * deltaTime);
                directions[i] = glm::normalize(glm::mix(directions[i], glm::normalize(vit), t));
            }
            glm::vec3 d = directions[i];
            float yaw   = -std::atan2(d.z, d.x);
            float pitch =  std::atan2(d.y, glm::length(glm::vec2(d.x, d.z)));

            glm::vec3 posLocale = poissons[i].get_position() - demiDimensions;

            glm::mat4 mp = glm::translate(glm::mat4(1.0f), posLocale)
                         * glm::rotate(glm::mat4(1.0f), yaw,   glm::vec3(0, 1, 0))
                         * glm::rotate(glm::mat4(1.0f), pitch, glm::vec3(0, 0, 1))
                         * glm::scale(glm::mat4(1.0f), glm::vec3(TAILLE_POISSON));

            // teinte selon la profondeur : 0 = côté caméra, 1 = côté opposé
            glm::vec3 posMonde = glm::vec3(modeleAquarium * glm::vec4(posLocale, 1.0f));
            float f = glm::clamp(0.5f + (glm::length(posMonde - cam.position)
                                       - glm::length(centreMonde - cam.position)) / (2.0f * rayon),
                                 0.0f, 1.0f);
            glm::vec3 couleur = glm::mix(COULEUR_POISSON, COULEUR_POISSON_LOIN, FORCE_BRUME * f);

            shader.setUniform4f("uTint", couleur.r, couleur.g, couleur.b, 1.0f);
            shader.setUniform4f("uAnim", currentTime, AMPLITUDE_QUEUE, i * 1.7f, 0.0f);
            shader.setUniformMat4f("MVP", p * v * modeleAquarium * mp);
            renderer.Draw(va, *poissons_objets[i], shader);
        }

        // ---- 2) aquarium transparent, dessiné en dernier ----
        glDepthMask(GL_FALSE);          // la vitre ne doit pas masquer ce qui est derrière
        glEnable(GL_CULL_FACE);

        shader.setUniform4f("uTint", 1.0f, 1.0f, 1.0f, ALPHA_AQUARIUM);
        shader.setUniform4f("uAnim", 0.0f, 0.0f, 0.0f, 1.0f);   // rendu spécial verre bouteille
        shader.setUniformMat4f("MVP", p * v * modeleAquarium);

        glCullFace(GL_FRONT);           // d'abord les faces du fond
        renderer.Draw(va, o, shader);
        glCullFace(GL_BACK);            // puis les faces avant, par-dessus les poissons
        renderer.Draw(va, o, shader);

        glDepthMask(GL_TRUE);

        ///////////////////////// Rafraîchissement /////////////////////////
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    for (Object* poissonObjet : poissons_objets) {
        delete poissonObjet;
    }

    glfwTerminate();

    return 0;
}