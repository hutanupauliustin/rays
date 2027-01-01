#include "pointlight.hpp"
#include <numbers>

constexpr double halfPi = std::numbers::pi / 2.0 ;

//constructor
RT::PointLight::PointLight(){

    m_color = RT::Color::fromBytes(255,255,255);
    m_intensity = 1.0;
}

//deconstructor
RT::PointLight::~PointLight(){

}

bool RT::PointLight::ComputeIllumination( const qbVector<double> &interPoint, const qbVector<double> &localNormal,
                                          const std::vector<std::shared_ptr<RT::ObjectBase>> &objectList,
                                          const std::shared_ptr<RT::ObjectBase> &currentObject,
                                          RT::Color &color, double &intensity) // these are the outputs
{

    //construct a vector pointing from the intersection point to the light
    qbVector<double> lightDirection = (m_location - interPoint).Normalized();

    //compute a starting point
    qbVector<double> start_point = interPoint;
    
    //construct a ray from the point of intersection to the light source
    RT::Ray lightRay (start_point, start_point + lightDirection);

    //check for intersection with all of the objects in the scene except for the current object

    // ------- these should probably be made into a more general intersectionManifold struct
    qbVector<double> poi {3};
    qbVector<double> poiNormal{3};
    RT::Color poiColor;
    bool validInt = false;
    // ----------

    for(auto sceneObject : objectList){
        if(sceneObject != currentObject){
            validInt = sceneObject ->TestIntersection(lightRay, poi, poiNormal, poiColor);
        }

        //if we have an intersection there is no point checking further in the loop because its already in the shadow
        if(validInt)
            break;
    }

    // only continue to compute the illumination if the light ray didnt intersect with any objects in the scene -- i.e. no objects are casting a shadow here

    if(!validInt){
        //compute the angle between the local_normal and the lightRay
        // assume that the local normal is a unit--vector

        double angle = acos(qbVector<double>::dot(localNormal,lightDirection));

        // if the normal is pointing away from the light we have no illumination
        if(angle > halfPi){
            //no illumination
            color = m_color;
            intensity = 0.0;
            return false;
        } else {
            // we do have illumination
            color = m_color;
            intensity = m_intensity * ( 1.0 - (angle / halfPi));
            return true;
        }
    } else {
        // there is a shadow here -- no illumination
        color = m_color;
        intensity = 0.0;
        return false;
    }
}