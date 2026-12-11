#include "Sphere.h"
#include "Intersection.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float t;
    // Test for a ray-sphere intersection.
    //if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t)) return false;

    if (Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t))
    {
        // Populate the hit record.
        hit.t = t;
        hit.point = ray.at(t);
        hit.normal = (hit.point - m_position) / m_radius;
        hit.material = m_material;
        return true;
    }

    return false;
}