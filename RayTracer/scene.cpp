#include "scene.hpp"

// constructor
RT::Scene::Scene(){

    //configure the camera

    m_camera.SetPosition( qbVector<double>{std::vector<double> {0.0, -10.0, 0.0}});
    m_camera.SetLookAt  ( qbVector<double>{std::vector<double> {0.0, 0.0, 0.0}});
    m_camera.SetUp      ( qbVector<double>{std::vector<double> {0.0, 0.0, 1.0}});
    m_camera.SetHorzSize(0.25);
    m_camera.SetAspect(16.0 / 9.0);
    m_camera.UpdateCameraGeometry();
     
}

//function to perform the rendering

bool RT::Scene::Render( image &outputImage){
    // get the dimensions of the output image
    int xSize = outputImage.GetXSize();
    int ySize = outputImage.GetYSize();

    // loop over each pixel in our image

    RT::Ray cameraRay;
    qbVector<double> interPoint {3};
    qbVector<double> localNormal{3};
    qbVector<double> localColor {3};

    //precalculate multiplication factors, used for scaling the integers 0 - 1280 to the UV real space [-1,1]
    double xFact = 1.0 / (static_cast<double> (xSize)/ 2.0);
    double yFact = 1.0 / (static_cast<double> (ySize)/ 2.0);

    double minDist = 1e6;
    double maxDist = 0.0;


    for(int x = 0; x < xSize; ++x){
        for(int y = 0; y < ySize; ++y){
            double normX = (static_cast<double>(x) * xFact) - 1.0;
            double normY = (static_cast<double>(y) * yFact) - 1.0;

            //generate the ray for this pixel

            m_camera.GenerateRay(normX, normY, cameraRay); // -- puts the new ray in cameraRay
            
            //test if we have a valid intersections
            bool validInter = m_testsphere.TestIntersection(cameraRay, interPoint, localNormal, localColor);

            //[test] if we have a valid intersection, change the pixel to red

            if(validInter){
                // compute the distance to the camera and point of intersection
                double dist = (interPoint - cameraRay.m_point1).norm();
                if(dist > maxDist)
                    maxDist = dist;

                if(dist <minDist)
                    minDist = dist;


                outputImage.SetPixel(x,y,255.0 - ((dist -9.0) / 0.94605) * 255,0.0,0.0);
            } else {
                outputImage.SetPixel(x,y,0.0,0.0,0.0);
            }

        }
    }

    std::cout<<"MINIMUM DISTANCE:" <<minDist <<std::endl;
    std::cout<<"MAXIMUM DISTANCE:" <<maxDist <<std::endl;

    

    return true;
}
