#include "lightbase.hpp"

//constructor
RT::LightBase::LightBase(){

}

//destructor
RT::LightBase::~LightBase(){

}

//function to compute illumination

bool RT::LightBase::ComputeIllumination( const qbVector<double> &interPoint, const qbVector<double> &localNormal,
                                    const std::vector<std::shared_ptr<RT::ObjectBase>> &objectList,
                                    const std::shared_ptr<RT::ObjectBase> &currentObject,
                                    qbVector<double> &color, double &intensity) // these are the outputs
{
    return false;
}