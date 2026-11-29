#include "poisson.h"
#include <cmath>
#include <cstdlib>
#include <algorithm>

Poisson::Poisson(glm::vec3 position, glm::vec3 vitesse) : position(position), vitesse(vitesse) {
    if (glm::length(vitesse) > 0.0f)
        this->vitesse = glm::normalize(vitesse) * Poisson::speed;
    phase = 6.2831853f * (rand() / float(RAND_MAX));
}

float Poisson::distance(Poisson poisson){
    return glm::length(this->position - poisson.position);
}

void Poisson::bouger(){
    this->position += this->vitesse * Poisson::dt;
}

bool Poisson::operator==(Poisson& poisson){ return this->distance(poisson) == 0; }
bool Poisson::operator!=(Poisson& poisson){ return !(poisson == *this); }

void Poisson::deplacement(const std::vector<Poisson>& poissons, glm::vec3 dim){
    glm::vec3 separation(0.0f), alignement(0.0f), cohesion(0.0f);
    int n = 0;

    for (const Poisson& p : poissons) {
        glm::vec3 diff = position - p.position;
        float d = glm::length(diff);
        if (d < 1e-6f) continue;                          // c'est moi
        if (d < close_range) separation += diff / (d * d); // plus fort si très proche
        if (d < far_range) {
            alignement += p.vitesse;
            cohesion   += p.position;
            n++;
        }
    }

    glm::vec3 acc(0.0f);
    acc += 2.5f * separation;
    if (n > 0) {
        alignement /= float(n);
        cohesion = cohesion / float(n) - position;
        acc += 1.0f * (alignement - vitesse);
        acc += 4.0f * separation;
        acc += 0.05f * cohesion;
    }

    // parois : force progressive, pas de rebond brutal
    const float m = boundary_margin, k = 8.0f;
    for (int a = 0; a < 3; a++) {
        if (position[a] < m)               acc[a] += k * (m - position[a]) / m;
        if (position[a] > dim[a] - m)      acc[a] -= k * (position[a] - (dim[a] - m)) / m;
    }

    // errance lente pour éviter les trajectoires trop régulières
    phase += dt;
    acc += 0.4f * glm::vec3(std::sin(phase * 0.7f), 0.3f * std::sin(phase * 0.5f + 1.0f), std::cos(phase * 0.9f));

    vitesse += acc * dt;
    vitesse.y *= 1.0f - 0.8f * dt; // les poissons restent surtout à l'horizontale

    // vitesse bornée : jamais à l'arrêt, jamais trop rapide
    float l = glm::length(vitesse);
    if (l < 1e-5f) vitesse = glm::vec3(speed * 0.5f, 0, 0);
    else vitesse = vitesse / l * std::clamp(l, 0.5f * speed, speed);

    bouger();

    // sécurité
    for (int a = 0; a < 3; a++)
        position[a] = std::clamp(position[a], 0.3f, dim[a] - 0.3f);
}

std::string Poisson::to_string(){
    std::string s = "Position : ";
    s += std::to_string(position.x) + ";" + std::to_string(position.y) + ";" + std::to_string(position.z) + "\nVitesse : ";
    s += std::to_string(vitesse.x) + ";" + std::to_string(vitesse.y) + ";" + std::to_string(vitesse.z);
    return s;
}

glm::vec3 Poisson::get_position() const { return position; }
glm::vec3 Poisson::get_vitesse() const { return vitesse; }

// ---- géométrie du poisson ----
void construirePoisson(std::vector<glm::vec3>& v, std::vector<glm::vec2>& uv)
{
    auto add = [&](glm::vec3 a, glm::vec3 b, glm::vec3 c) {
        for (glm::vec3 s : {a, b, c}) {
            v.push_back(s);
            uv.push_back(glm::vec2(0.5f + s.x * 0.4f, 0.5f + s.y * 0.4f));
        }
    };

    // profil du corps : {x, rayon vertical}
    const float profil[][2] = {
        { 0.80f, 0.00f}, { 0.65f, 0.18f}, { 0.40f, 0.34f}, { 0.10f, 0.40f},
        {-0.20f, 0.32f}, {-0.45f, 0.18f}, {-0.60f, 0.08f}
    };
    const int nAnneaux = 7, N = 8;
    const float aplatissement = 0.55f; // le poisson est plus étroit que haut

    auto pt = [&](int i, int k) {
        float a = 2.0f * 3.14159265f * k / N;
        float r = profil[i][1];
        return glm::vec3(profil[i][0], r * cos(a), r * aplatissement * sin(a));
    };

    for (int i = 0; i < nAnneaux - 1; i++)
        for (int k = 0; k < N; k++) {
            glm::vec3 a = pt(i, k),     b = pt(i, k + 1);
            glm::vec3 c = pt(i + 1, k), d = pt(i + 1, k + 1);
            add(a, c, b);
            add(b, c, d);
        }

    // nageoire caudale
    add(glm::vec3(-0.55f, 0, 0), glm::vec3(-1.0f,  0.5f, 0), glm::vec3(-1.0f, -0.5f, 0));
    // nageoire dorsale
    add(glm::vec3(0.25f, 0.38f, 0), glm::vec3(-0.2f, 0.34f, 0), glm::vec3(-0.05f, 0.75f, 0));
    // nageoires pectorales
    add(glm::vec3(0.3f, -0.1f,  0.15f), glm::vec3(0.0f, -0.1f,  0.15f), glm::vec3(0.1f, -0.4f,  0.5f));
    add(glm::vec3(0.3f, -0.1f, -0.15f), glm::vec3(0.0f, -0.1f, -0.15f), glm::vec3(0.1f, -0.4f, -0.5f));
}