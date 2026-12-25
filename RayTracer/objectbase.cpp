#include "objectbase.hpp"
#include <math.h>

#define EPSILON 1e-21f;

//default constructor

RT::ObjectBase::ObjectBase(){

}

//destructor

RT::ObjectBase::~ObjectBase(){

}

//function to test for intersections

bool RT::ObjectBase::TestIntersection(const Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, RT::Color &localColor){
    return false;
}

//function to test wether two floating point numbers are close to being equal

bool RT::ObjectBase::CloseEnough(const double f1, const double f2) const{
    return fabs(f1-f2) < EPSILON;
}

//set the transformation of the object

void RT::ObjectBase::SetTransform( const RT::GTform &transformation){
    m_tranformation = transformation;
}

void RT::ObjectBase::SetColor( const RT::Color &color){
    m_baseColor = color;
    
}