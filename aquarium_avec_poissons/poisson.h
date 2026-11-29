#ifndef POISSON_H
#define POISSON_H

#include "glm/glm.hpp"
#include <vector>
#include <string>

class Poisson
{
public:
    static inline float speed = 1.2f;            // vitesse max (unités/seconde)
    static inline float boundary_margin = 1.5f;  // zone où les parois repoussent
    static inline float dt = 0.016f;             // mis à jour par le main à chaque frame

    Poisson(glm::vec3 position, glm::vec3 vitesse);
    float distance(Poisson poisson);
    void bouger();
    bool operator==(Poisson& poisson);
    bool operator!=(Poisson& poisson);
    void deplacement(const std::vector<Poisson>& poissons, glm::vec3 dimensions_aquarium);
    std::string to_string();
    glm::vec3 get_position() const;
    glm::vec3 get_vitesse() const;

protected:
    glm::vec3 position;
    glm::vec3 vitesse;
    float phase;
    static inline float close_range = 1.6f;
    static inline float far_range = 4.0f;
};

void construirePoisson(std::vector<glm::vec3>& v, std::vector<glm::vec2>& uv);

#endif // POISSON_H