#include "pointlight.hpp"
#include <numbers>

constexpr double halfPi = std::numbers::pi / 2.0 ;

//constructor
RT::PointLight::PointLight(){

    m_color = qbVector<double> { std::vector<double> {1.0, 1.0, 1.0}};
    m_intensity = 1.0;
}

//deconstructor
RT::PointLight::~PointLight(){

}

bool RT::PointLight::ComputeIllumination( const qbVector<double> &interPoint, const qbVector<double> &localNormal,
                                          const std::vector<std::shared_ptr<RT::ObjectBase>> &objectList,
                                          const std::shared_ptr<RT::ObjectBase> &currentObject,
                                          qbVector<double> &color, double &intensity) // these are the outputs
{

    //construct a vector pointing from the intersection point to the light
    qbVector<double> lightDirection = (m_location - interPoint).Normalized();

    //compute a starting point
    qbVector<double> start_point = interPoint;
    
    //compute the angle between the local normal and the light ray   lightDir (dot) normal / ||lightDit|| ||normal||
    //note that the local normal is a unit vector

    double angle = acos(qbVector<double>::dot(localNormal, lightDirection));

    if(angle > halfPi){
        //no illumination
        color = m_color;
        intensity = 0.0;
        return false;
    } else {
        // we have illumination
        color = m_color;
        intensity = m_intensity * (1.0 - (angle / halfPi ));
        return true;
    }

}