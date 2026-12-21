#include "camera.hpp"
#include "ray.hpp"
#include <math.h>

RT::Camera::Camera(){
    m_cameraPosition = qbVector<double> {std::vector<double>{0.0, -10.0, 0.0}};
    m_cameraLookAt   = qbVector<double> {std::vector<double>{0.0,0.0,0.0}};
    m_cameraUp       = qbVector<double> {std::vector<double>{0.0,0.0,1.0}};
    m_cameraLength = 1.0;
    m_cameraHorzSize = 1.0;
    m_cameraAspectRatio = 1.0;
}

//setters!!

void RT::Camera::SetPosition(const qbVector<double> &newPosition){
    m_cameraPosition = newPosition;
}

void RT::Camera::SetLookAt(const qbVector<double> &newLookAt){
    m_cameraLookAt = newLookAt;
}

void RT::Camera::SetUp(const qbVector<double> &upVector){
    m_cameraUp= upVector;
}

void RT::Camera::SetLength(const double newLenght){
    m_cameraLength = newLenght;
}

void RT::Camera::SetHorzSize(const double newHorzSize){
    m_cameraHorzSize = newHorzSize;
}

void RT::Camera::SetAspect(double newAspect){
    m_cameraAspectRatio = newAspect;
}

// function to compute camera geometry

void RT::Camera::UpdateCameraGeometry(){
    
    // compute the vector from the camera position to the LookAt posiiton -- principal axis

    m_alignmentVector = m_cameraLookAt - m_cameraPosition;
    m_alignmentVector.Normalize();

    // compute the U and V vectors

    m_projectionScreenU = qbVector<double>::cross(m_alignmentVector, m_cameraUp); 
    m_projectionScreenU.Normalize();
    
    m_projectionScreenV = qbVector<double>::cross(m_projectionScreenU, m_alignmentVector);
    m_projectionScreenV.Normalize();

    // compute the position of the centre point of the screen
    m_projectionScreenCentre = m_cameraPosition + (m_cameraLength * m_alignmentVector);

    //modifi U and V to match the size and aspect ratio

    m_projectionScreenU = m_projectionScreenU * m_cameraHorzSize;
    m_projectionScreenV = m_projectionScreenV * (m_cameraHorzSize / m_cameraAspectRatio);

}

bool RT::Camera::GenerateRay(float proScreenX, float proScreenY, RT::Ray &CameraRay){

    //compute the location of the screen point in world coordonates
    qbVector<double> screenWorldPart1 = m_projectionScreenCentre + (m_projectionScreenU * proScreenX);
    qbVector<double> screenWorldCoordonate = screenWorldPart1 + (m_projectionScreenV * proScreenY);

    // use this point along with the camera position to compute the ray
    CameraRay.m_point1 = m_cameraPosition;
    CameraRay.m_point2 = screenWorldCoordonate;
    CameraRay.m_lab    = screenWorldCoordonate - m_cameraPosition;
    return true;
}

