#ifndef GTFM_HPP
#define GTFM_HPP

#include "qbLinAlg/qbVector.h"
#include "qbLinAlg/qbMatrix.h"
#include "ray.hpp"

namespace RT{

    //define direction flag values -- for the maps between local <-> world 
    constexpr bool FWDTFORM = true;
    constexpr bool BCKTFORM = false;

    class GTform{
        //note, specialized homogenous matrix classed would be better, or other representations of SE(3) + scaling
    public:
        //constructor & desctructor
        GTform();
        ~GTform();
        GTform(const RT::GTform&) = default;
        GTform& operator=(const GTform&);

        //construct from a pair of matrices
        GTform(const qbMatrix2<double> &fwd, const qbMatrix2<double> &bck);

        //function to set translation, rotation and scale components
        void setTrasnsform( const qbVector<double> &translation,
                            const qbVector<double> &rotation,
                            const qbVector<double> &scale);

        //functions to return the transofrm matrices
        //qbMatrix2<double> GetForward();
        //qbMatrix2<double> GetBackwards();

        //functions to apply the transform
        RT::Ray Apply(const RT::Ray &inputRay, bool dirFlag);
        qbVector<double> Apply(const qbVector<double> &inputVector, bool dirFlag);

        // Overloading operatos
        friend GTform operator* (const RT::GTform &left, const RT::GTform &right);

        //GTform operator=(const GTform &right); <-- returns a refference instead 
        
        void printMatrix(bool dirFlag);
        static void printVector( const qbVector<double> &vector);
    private:
            void Print(const qbMatrix2<double> &matrix);
    private:
        qbMatrix2<double> m_fwdtfm{4,4};
        qbMatrix2<double> m_bcktfm{4,4};
    };

}

#endif