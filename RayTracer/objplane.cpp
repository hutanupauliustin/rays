#include "objplane.hpp"

//default constructor
RT::ObjPlane::ObjPlane(){

}

RT::ObjPlane::~ObjPlane(){

}

// function to test for itnersectinos

bool RT::ObjPlane::TestIntersection( const RT::Ray &castRay, qbVector<double> &interPoint, qbVector<double> &localNormal, qbVector<double> &localColor){

    //copy the ray and map it to local coords
    RT::Ray bckRay = m_tranformation.Apply(castRay, RT::BCKTFORM);

    //copy the m_lab vector from bckRay and normalize it
    qbVector<double> k = bckRay.m_lab;
    k.Normalize();

    //check if the intersection is not parallel to the plane (in the local plane) -- if the z component in zero
    if (!CloseEnough(k.GetElement(2), 0.0)){
        //there is an intersection 
        double t = bckRay.m_point1.GetElement(2) /  -k.GetElement(2);
        
        //if t is negative, then the intersection point is behind the camera and can be ignored
        if(t > 0.0){
            // any point p on the plane is a linear combination of (1;0;0) and (0;1;0) because we use the local set of coordinates e1,e2,e3 
            // which is then transformed back to global coordonates
            // u and v are the scalars in p = u*e1 + v*e2

            double u = bckRay.m_point1.GetElement(0) + (k.GetElement(0) * t);
            double v = bckRay.m_point1.GetElement(1) + (k.GetElement(1) * t);

            // if the magnitude of both u and v is <= 1, then we are in the plante

            if(std::abs(u) < 1.0 && std::abs(v) < 1.0){
                
                //compute the point of intersection
                qbVector<double> poi = bckRay.m_point1 + t*k;

                //map back to global coords
                interPoint = m_tranformation.Apply(poi, RT::FWDTFORM);

                //compute the local normal
                qbVector<double> localOrigin  {std::vector<double>{0.0,0.0,0.0}};
                qbVector<double> normalVector {std::vector<double>{0.0,0.0,-1.0}};
                qbVector<double> globalOrigin = m_tranformation.Apply(localOrigin, RT::FWDTFORM);
                localNormal = m_tranformation.Apply(normalVector, RT::FWDTFORM) - globalOrigin;
                localNormal.Normalize();

                //return the base color
                localColor = m_baseColor;

                return true;
            }
            else{
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}