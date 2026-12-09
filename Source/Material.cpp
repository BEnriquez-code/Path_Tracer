#include "Material.h"
#include "Random.h"

bool Lambertian::Scatter(const Ray& indident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const {
    
    //glm::vec3 direction = hit.normal + Random::
    return false;
}

bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
    return false;
}
