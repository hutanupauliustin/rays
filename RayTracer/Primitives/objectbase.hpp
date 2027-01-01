#ifndef OBJECTBASE_HPP
#define OBJECTBASE_HPP

#include "../qbLinAlg/qbVector.h"
#include "../ray.hpp"
#include "../gtfm.hpp"
#include "../color.hpp"

namespace RT{


    class ObjectBase{
    public:
        //constructor and destructor
        ObjectBase();
        virtual ~ObjectBase();

        // function to test for intersections
        virtual bool TestIntersection(const Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, RT::Color &localColor);

        //function to set the transform matrix
        void SetTransform( const RT::GTform &transformMatrix);
        void SetColor( const RT::Color &color);

        // function to test wheter two floating-point numbers are close to being equal
        bool CloseEnough(const double f1, const double f2) const;

        // public member variables
    protected: 
        //the color of the object
        RT::Color m_baseColor;

        //the geometric transform applied to the object
        RT::GTform m_tranformation;


    };

}

#endif