#ifndef OBJECTSPHERE_HPP
#define OBJECTSPHERE_HPP

#include "objectbase.hpp"
#include "gtfm.hpp"

namespace RT{

    class ObjSphere : public ObjectBase {
    public:

        // constructor and destructor --- defines a unit sphere at the origin
        ObjSphere();
        virtual ~ObjSphere() override;

        //override the methods
        virtual bool TestIntersection(const Ray &castRay, qbVector<double> &intPoint, qbVector<double> &localNormal, qbVector<double> &localColor) override;
    private:

    };
}
#endif