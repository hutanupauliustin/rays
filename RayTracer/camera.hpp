#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "./qbLinAlg/qbVector.h"
#include "ray.hpp"

namespace RT{
    
    class Camera{
    public:
        //default constructor
        Camera();

        //set camera positions
        void SetPosition    (const qbVector<double> &newPosition);
        void SetLookAt      (const qbVector<double> &newLookAt);
        void SetUp          (const qbVector<double> &upVecoor);
        void SetLength      (const double newLength);
        void SetHorzSize    (const double newSize); 
        void SetAspect      (double newAspect);

        //functions to return camera parameters

        qbVector<double> GetPosition()      {return m_cameraPosition;}
        qbVector<double> GetLookAt()        {return m_cameraLookAt;}
        qbVector<double> GetUp()            {return m_cameraUp;}
        qbVector<double> GetU()             {return m_projectionScreenU;}        // U and V vector that parametrize the image
        qbVector<double> GetV()             {return m_projectionScreenV;}
        qbVector<double> GetScreenCentre()  {return m_projectionScreenCentre;}

        double GetLength()         {return m_cameraLength;}
        double GetHorzSize()       {return m_cameraHorzSize;}
        double GetAspect()         {return m_cameraAspectRatio;}

        //function to generate a ray
        bool GenerateRay(float proScreenX, float proScreenY, RT::Ray &cameraRay);

        //function to update the camera geometry
        void UpdateCameraGeometry();

    private:
        qbVector<double> m_cameraPosition {3};
        qbVector<double> m_cameraLookAt   {3};
        qbVector<double> m_cameraUp       {3};
        double m_cameraLength;
        double m_cameraHorzSize;
        double m_cameraAspectRatio;

        qbVector<double> m_alignmentVector        {3}; //the camera principal axis
        qbVector<double> m_projectionScreenU      {3};
        qbVector<double> m_projectionScreenV      {3};
        qbVector<double> m_projectionScreenCentre {3};
    };
}

#endif