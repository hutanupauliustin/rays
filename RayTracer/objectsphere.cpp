#include "objectsphere.hpp"
#include <cmath>


//default constructor
RT::ObjSphere::ObjSphere(){

}

//destructor
RT::ObjSphere::~ObjSphere(){

}

//function to test for intersections

bool RT::ObjSphere::TestIntersection(const Ray &castRay, qbVector<double> &interPoint, qbVector<double> &localNormal, qbVector<double> &localColor){

    //compute the values of a,b,c for the quadratic equation -- ||v||^2 -- p1 dot v -- ||p1||^2
    qbVector<double> vhat = castRay.m_lab; 
    vhat.Normalize();

    // a = 1.0; -- is the squared norm of a unit vector
    double b = 2.0 * qbVector<double>::dot(castRay.m_point1, vhat);
    double c = qbVector<double>::dot(castRay.m_point1,castRay.m_point1) - 1.0;

    //test whether we have an intersections
    double interTest = (b*b) - 4.0 * c;

    if(interTest > 0.0){
        
        double numSQRT = sqrtf(interTest);
        double t1 = (-b + numSQRT) / 2.0;
        double t2 = (-b - numSQRT) / 2.0;

        // if either one is negative, then at least one part of the object is behind the camera and we can ignore it
        // t1 and t2 are the scalars of the vector from the camera to the object

            if((t1 < 0.0) || (t2 < 0.0)){
                return false;
            } else {
                // determine the closer to the camera
                if(t1 < t2){
                    interPoint = castRay.m_point1 + (vhat * t1);
                } else {
                    interPoint = castRay.m_point1 + (vhat * t2);
                }

            }

            // compute the local normal 

            localNormal =  interPoint;
            localNormal.Normalize();

        return true;

    }
    else{
        return false;
    }

}

