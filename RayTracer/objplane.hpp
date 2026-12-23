#ifndef OBJPLANE_H
#define OBJPLANE_H

#include "objectbase.hpp"
#include "gtfm.hpp"

namespace RT{

    class ObjPlane : public ObjectBase{

    public:
        //default constructor
        ObjPlane();

        //override the desctructor
        virtual ~ObjPlane() override;

        // override the function to test for intersections
        virtual bool TestIntersection( const RT::Ray &castRay, qbVector<double> &interPoint, qbVector<double> &localNormal, qbVector<double> &localColor) override;

    private:
    };
}

#endif