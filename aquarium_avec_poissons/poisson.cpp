#include "poisson.h"
#include "glm/ext/vector_common.hpp"
#include "iostream"

Poisson::Poisson(glm::vec3 position, glm::vec3 vitesse):position(position), vitesse(vitesse) {
    if (glm::length(vitesse) > 0.0f) {
        this->vitesse = glm::normalize(vitesse) * Poisson::speed;
    }
}

float Poisson::distance(Poisson poisson){
    return glm::length(this->position-poisson.position);
}

void Poisson::bouger(){
    this->position+=this->vitesse;
}

bool Poisson::operator==(Poisson& poisson){
    return (this->distance(poisson)==0);
}

bool Poisson::operator!=(Poisson& poisson){
    return !(poisson==*this);
}

bool Poisson::eviter_mur(glm::vec3 dimensions_aquarium){
    float marge = Poisson::boundary_margin;
    bool mur_detecte = false;

    if (this->position.x <= marge && this->vitesse.x < 0.0f) {
        this->position.x = marge;
        this->vitesse.x *= -1.0f;
        mur_detecte = true;
    }
    if (this->position.x >= dimensions_aquarium.x - marge && this->vitesse.x > 0.0f) {
        this->position.x = dimensions_aquarium.x - marge;
        this->vitesse.x *= -1.0f;
        mur_detecte = true;
    }

    if (this->position.y <= marge && this->vitesse.y < 0.0f) {
        this->position.y = marge;
        this->vitesse.y *= -1.0f;
        mur_detecte = true;
    }
    if (this->position.y >= dimensions_aquarium.y - marge && this->vitesse.y > 0.0f) {
        this->position.y = dimensions_aquarium.y - marge;
        this->vitesse.y *= -1.0f;
        mur_detecte = true;
    }

    if (this->position.z <= marge && this->vitesse.z < 0.0f) {
        this->position.z = marge;
        this->vitesse.z *= -1.0f;
        mur_detecte = true;
    }
    if (this->position.z >= dimensions_aquarium.z - marge && this->vitesse.z > 0.0f) {
        this->position.z = dimensions_aquarium.z - marge;
        this->vitesse.z *= -1.0f;
        mur_detecte = true;
    }

    if (glm::length(this->vitesse) > 0.0f)
        this->vitesse = glm::normalize(this->vitesse) * Poisson::speed;

    return mur_detecte;
}

bool Poisson::eviter_poisson(std::vector<Poisson> poissons, glm::vec3 dimensions_aquarium){
    float dist_min = 2*glm::length(dimensions_aquarium);
    Poisson poisson_le_plus_proche = poissons[0];
    for(Poisson poisson : poissons){
        if(*this!=poisson){
            float d = this->distance(poisson);
            if(d<dist_min){
                dist_min = d;
                poisson_le_plus_proche = poisson;
            }
        }
    }
    bool evitement=dist_min<Poisson::close_range;
    if(evitement){
        glm::vec3 d_pos = this->position-poisson_le_plus_proche.position;
        d_pos = glm::normalize(d_pos);
        d_pos/=4.0f;
        this->vitesse += d_pos;
        if (glm::length(this->vitesse) > 0.0f)
            this->vitesse = glm::normalize(this->vitesse) * Poisson::speed;
    }
    return evitement;
}

void Poisson::aligner(std::vector<Poisson> poissons){
    glm::vec3 dv = this->vitesse;
    int n = 1;
    for (Poisson poisson : poissons){
        if(poisson!=*this){
            float d = this->distance(poisson);
            if(d>Poisson::close_range && d<Poisson::far_range){
                dv+=poisson.vitesse;
                n+=1;
            }
        }
    }
    dv/=n;
    if (glm::length(dv) > 0.0f)
        this->vitesse = glm::normalize(dv) * Poisson::speed;
}

void Poisson::deplacement(std::vector<Poisson> poissons, glm::vec3 dimensions_aquarium){
    if(!this->eviter_mur(dimensions_aquarium)){
        if(!this->eviter_poisson(poissons, dimensions_aquarium)){
            this->aligner(poissons);
        }
    }
    this->bouger();
}

std::string Poisson::to_string(){
    std::string s="Position : ";
    s+=std::to_string(position.x)+";"+std::to_string(position.y)+";"+std::to_string(position.z)+"\nVitesse : ";
    s+=std::to_string(vitesse.x)+";"+std::to_string(vitesse.y)+";"+std::to_string(vitesse.z);
    return s;
}

glm::vec3 Poisson::get_position(){
    return this->position;
}

glm::vec3 Poisson::get_vitesse(){
    return this->vitesse;
}
