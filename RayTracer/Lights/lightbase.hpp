#ifndef LIGHTBASE_H
#define LIGHTBASE_H

#include <memory>
#include "../qbLinAlg/qbVector.h"
#include "../ray.hpp"
#include "../Primitives/objectbase.hpp"
#include "../color.hpp"

namespace RT{
    class LightBase{
    public:
        //constructor & destructor
        LightBase();
        virtual ~LightBase();

        //fucntion to compute the illumination contribution
        virtual bool ComputeIllumination( const qbVector<double> &interPoint, const qbVector<double> &localNormal,
                                          const std::vector<std::shared_ptr<RT::ObjectBase>> &objectList,
                                          const std::shared_ptr<RT::ObjectBase> &currentObject,
                                          RT::Color &color, double &intensity); // these are the outputs
        
    public:
        RT::Color        m_color;
        qbVector<double> m_location  {3};
        double           m_intensity;
    
    };
}


#endif