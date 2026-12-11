#include "Material.h"
#include "Ray.h"
#include "Random.h"
#include <glm/glm.hpp>

bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
    // set direction from normal + random unit sphere
    glm::vec3 direction = hit.normal + Random::OnUnitSphere();

    // prevent a zero-length scattering direction.
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = hit.normal;
    }

    // set scattered ray (bounce ray)
    scattered.m_origin = hit.point;
    scattered.m_direction = glm::normalize(direction);

    attenuation = m_albedo;

    return true;
}

bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
    // calculate the perfect reflection vector
    glm::vec3 reflected = glm::reflect(glm::normalize(incident.m_direction), hit.normal);

    // set scattered ray from reflected ray + random point on sphere * fuzz (fuzz = 0 no randomness, fuzz = 1 random reflected)
    // a mirror has a fuzz value of 0 and a diffused metal surface a higher value
    glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

    // prevent a zero-length scattering direction
    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = reflected;
    }

    scattered.m_origin = hit.point;
    scattered.m_direction = glm::normalize(direction);

    attenuation = m_albedo;

    // check that reflected ray is going away from surface normal (dot product > 0)
    return glm::dot(scattered.m_direction, hit.normal) > 0;
}
