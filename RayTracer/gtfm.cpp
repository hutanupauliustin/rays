#include "gtfm.hpp"

//constructors & destructor

RT::GTform::GTform(){
    // set forward and backward matrices to I
    m_fwdtfm.SetToIdentity();
    m_bcktfm.SetToIdentity();
}

RT::GTform::~GTform(){

}

RT::GTform::GTform( const qbMatrix2<double> &fwd, const qbMatrix2<double> &bck){

    //verify that the inputs are 4x4
    if(( fwd.GetNumRows() != 4  ) || (fwd.GetNumCols() != 4) || (bck.GetNumRows() != 4) || (bck.GetNumCols() != 4))
        throw std::invalid_argument("cannot construct GTform, inputs are not all 4x4");

    m_fwdtfm = fwd;
    m_bcktfm = bck;

}

//function to set the transform

void RT::GTform::setTrasnsform(const qbVector<double> &translation,
                               const qbVector<double> &rotation,
                               const qbVector<double> &scale)
{   // sets the FORWARD transform
    //define a matrix for each component of the transform
    qbMatrix2<double> translationMatrix {4,4};
    qbMatrix2<double> rotationMatrixX    {4,4};
    qbMatrix2<double> rotationMatrixY    {4,4};
    qbMatrix2<double> rotationMatrixZ    {4,4};
    qbMatrix2<double> scaleMatrix       {4,4};

    //set these to I

    translationMatrix.SetToIdentity();
    rotationMatrixX.SetToIdentity();
    rotationMatrixY.SetToIdentity();
    rotationMatrixZ.SetToIdentity();
    scaleMatrix.SetToIdentity();

    //populate these with the correct values
    //translation matrix
    translationMatrix.SetElement(0,3, translation.GetElement(0));
    translationMatrix.SetElement(1,3, translation.GetElement(1));
    translationMatrix.SetElement(2,3, translation.GetElement(2));

    //rotation matrices
    rotationMatrixZ.SetElement(0,0,  cos(rotation.GetElement(2)));
    rotationMatrixZ.SetElement(0,1, -sin(rotation.GetElement(2)));
    rotationMatrixZ.SetElement(1,0,  sin(rotation.GetElement(2)));
    rotationMatrixZ.SetElement(1,1,  cos(rotation.GetElement(2)));

    rotationMatrixY.SetElement(0,0,  cos(rotation.GetElement(1)));
    rotationMatrixY.SetElement(0,2,  sin(rotation.GetElement(1)));
    rotationMatrixY.SetElement(2,0, -sin(rotation.GetElement(1)));
    rotationMatrixY.SetElement(2,2,  cos(rotation.GetElement(1)));

    rotationMatrixX.SetElement(1,1,  cos(rotation.GetElement(0)));
    rotationMatrixX.SetElement(1,2, -sin(rotation.GetElement(0)));
    rotationMatrixX.SetElement(2,1,  sin(rotation.GetElement(0)));
    rotationMatrixX.SetElement(2,2,  cos(rotation.GetElement(0)));

    //scale matrix
    scaleMatrix.SetElement(0,0, scale.GetElement(0));
    scaleMatrix.SetElement(1,1, scale.GetElement(1));
    scaleMatrix.SetElement(2,2, scale.GetElement(2));

    //combine to give a final forward transform matrix

    m_fwdtfm = translationMatrix * scaleMatrix * rotationMatrixX * rotationMatrixY * rotationMatrixZ;
    m_bcktfm = m_fwdtfm;
    m_bcktfm.Inverse();

}

//functions to return the transform matrices

/*qbMatrix2<double> RT::GTform::GetForward(){
    return m_fwdtfm;
}

qbMatrix2<double> RT::GTform::GetBackwards(){
    return m_bcktfm;
}*/

//functions to apply the transforms

RT::Ray RT::GTform::Apply(const RT::Ray &inputRay, bool dirFlag){
    //creat the output object
    RT::Ray outputRay;

    outputRay.m_point1 = this-> Apply(inputRay.m_point1, dirFlag);
    outputRay.m_point2 = this-> Apply(inputRay.m_point2,  dirFlag);
    outputRay.m_lab = outputRay.GetPoint2() - outputRay.GetPoint1();

    return outputRay;
}

qbVector<double> RT::GTform::Apply(const qbVector<double> &inputVector, bool dirFlag){
    //convert the vector to homogenouse coords ( 4-elements)
    
    std::vector<double> tempData { inputVector.GetElement(0), inputVector.GetElement(1), inputVector.GetElement(2), 1.0};
    qbVector<double> tempVector {tempData};

    qbVector<double> resultVector;

    if(dirFlag == RT::FWDTFORM){
        resultVector = m_fwdtfm * tempVector;
    } else {
        resultVector = m_bcktfm * tempVector;
    }

    //convert back to 3-element vector
    return qbVector<double> {std::vector<double>{resultVector.GetElement(0),resultVector.GetElement(1),resultVector.GetElement(2)}};
}

//overloading the opreators

namespace RT{
    RT::GTform operator*(const RT::GTform &left,const RT::GTform &right ){
        //calculate the product of the forward transform
        qbMatrix2<double> fwdResult = left.m_fwdtfm * right.m_fwdtfm;

        //compute the backward transform, instead of multiplying the inverses, for floating point error reasons
        qbMatrix2<double> bckResult = fwdResult;
        bckResult.Inverse();

        //form the final result
        RT::GTform finalResult(fwdResult, bckResult);

        return finalResult;
    }
}

namespace RT{

    RT::GTform& RT::GTform::operator=(const RT::GTform &right){
        if(this != &right){

            m_fwdtfm = right.m_fwdtfm;
            m_bcktfm = right.m_bcktfm;
        }
    
        return *this;
    }
}

//functions for debugging

void RT::GTform::printMatrix(bool dirFlag){
    if(dirFlag == RT::FWDTFORM){
        Print(m_fwdtfm);
    } else {
        Print(m_bcktfm);
    }
}

void RT::GTform::Print(const qbMatrix2<double> &matrix){
    int nRows = matrix.GetNumRows();
    int nCols = matrix.GetNumCols();
    for(int row = 0; row<nRows; ++row){
        for(int col = 0; col<nCols; ++col){
            std::cout<<std::fixed<<std::setprecision(3) << matrix.GetElement(row,col) << " ";
        }
        std::cout<<std::endl;
    }
}

void RT::GTform::printVector(const qbVector<double> &inputVector){
    int nRows = inputVector.GetNumDims();
    for (int row = 0; row < nRows; ++row){
        std::cout<<std::fixed<<std::setprecision(3) << inputVector.GetElement(row) << std::endl;
    }
}
