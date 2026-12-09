#include "Sphere.h"
#include "Ray.h"
#include "Intersection.h"


bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const {
    float t;

    // Check for a valid ray-sphere intersection.
    if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t))
        return false;

    // Store the intersection parameter.
    hit.t = t;

    // TODO: Set the hit point using ray.At(t).
    hit.point = ray.At(t);

    // TODO: Calculate and set the surface normal.
    hit.normal = (hit.point - m_position) / m_radius;

    // TODO: Set the hit color from the object color.
    hit.material = m_material;

    return true;
}
