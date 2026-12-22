#ifndef OBJECTBASE_HPP
#define OBJECTBASE_HPP

#include "./qbLinAlg/qbVector.h"
#include "ray.hpp"

namespace RT{


    class ObjectBase{
    public:
        //constructor and destructor
        ObjectBase();
        virtual ~ObjectBase();

        // function to test for intersections
        virtual bool TestIntersection(const Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor);

        // function to test wheter two floating-point numbers are close to being equal
        bool CloseEnough(const double f1, const double f2) const;

        // public member variables
    public: 
        qbVector<double> m_baseColor {3};


    };

}

#endif