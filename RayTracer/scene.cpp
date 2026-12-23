#include "scene.hpp"

// constructor
RT::Scene::Scene(){

    //configure the camera
    m_camera.SetPosition( qbVector<double>{std::vector<double> {0.0, -10.0, -1.0}});
    m_camera.SetLookAt  ( qbVector<double>{std::vector<double> {0.0, 0.0, 0.0}});
    m_camera.SetUp      ( qbVector<double>{std::vector<double> {0.0, 0.0, 1.0}});
    m_camera.SetHorzSize(0.25);
    m_camera.SetAspect(16.0 / 9.0);
    m_camera.UpdateCameraGeometry();

    //construct a test sphere
    //m_objectList.push_back(std::make_shared<RT::ObjSphere> (RT::ObjSphere()));
    //m_objectList.push_back(std::make_shared<RT::ObjSphere> (RT::ObjSphere()));
    //m_objectList.push_back(std::make_shared<RT::ObjSphere> (RT::ObjSphere()));

    //construct a test plane
    m_objectList.push_back(std::make_shared<RT::ObjPlane>(RT::ObjPlane()));
    m_objectList.at(0) -> m_baseColor = qbVector<double>{std::vector<double>{128.0,128.0,128.0}};


    //modify the spheres
    RT::GTform testMatrix1, testMatrix2, testMatrix3;

    testMatrix1.setTrasnsform(qbVector<double>{std::vector<double>{-1.5,0.0,0.0}},
                                qbVector<double>{std::vector<double>{ 0.0,0.0,0.0}},
                                qbVector<double>{std::vector<double>{ 0.5,0.5,0.75}});

    testMatrix2.setTrasnsform(qbVector<double>{std::vector<double>{0.0,0.0,0.0}},
                                qbVector<double>{std::vector<double>{0.0,0.0,0.0}},
                                qbVector<double>{std::vector<double>{0.75,0.5,0.5}});

    testMatrix3.setTrasnsform(qbVector<double>{std::vector<double>{1.5,0.0,0.0}},
                                qbVector<double>{std::vector<double>{0.0,0.0,0.0}},
                                qbVector<double>{std::vector<double>{0.75,0.75,0.75}});

    //m_objectList.at(0) -> m_baseColor = qbVector<double>{std::vector<double>{ 0.0,128.0,200.0}};
    //m_objectList.at(1) -> m_baseColor = qbVector<double>{std::vector<double>{255.0,128.0,0.0}};
    //m_objectList.at(2) -> m_baseColor = qbVector<double>{std::vector<double>{255.0,200.0,0.0}};

    //m_objectList.at(0) -> SetTransform(testMatrix1);
    //m_objectList.at(1) -> SetTransform(testMatrix2);
    //m_objectList.at(2) -> SetTransform(testMatrix3);

    //constuct a test point light
    m_lightList.push_back(std::make_shared<RT::PointLight> (RT::PointLight()));
    m_lightList.at(0) -> m_location = qbVector<double>{std::vector<double> {-5.0,-10.0,-5.0}};
    m_lightList.at(0) -> m_color = qbVector<double>{std::vector<double> {255.0,255.0,255.0}};

     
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
            
            //test for intersections with all objects in the scene

            for( auto currentObject : m_objectList){

                bool validInter = currentObject->TestIntersection(cameraRay, interPoint, localNormal, localColor);
                //[test] if we have a valid intersection, change the pixel to red

                if(validInter){

                    // compute the intensity of illumination 
                    double intensity;
                    qbVector<double> color {3};
                    bool validIlum = false;

                    for(auto currentLight : m_lightList){
                        validIlum = currentLight ->ComputeIllumination(interPoint, localNormal, m_objectList, currentObject,color, intensity); // <- intersection point and normal are returned by testIntersection
                    }

                    // compute the distance to the camera and point of intersection
                    double dist = (interPoint - cameraRay.m_point1).norm();
                    if(dist > maxDist)
                        maxDist = dist;

                    if(dist <minDist)
                        minDist = dist;


                    if(validIlum){
                        //outputImage.SetPixel(x,y, 255.0 *intensity, 20.0 * intensity, 147.0 * intensity);
                        outputImage.SetPixel(x,y, localColor.GetElement(0) *intensity, localColor.GetElement(1) *intensity,localColor.GetElement(2) *intensity);
                    } else {
                        //leave the pixel unchanged
                        //outputImage.SetPixel(x,y, 0.0,0.0,0.0);
                    }
                } else {
                    //leave the pixel unchanged
                    //outputImage.SetPixel(x,y,0.0,0.0,0.0);
                }
            }
        }
    }

    std::cout<<"MINIMUM DISTANCE:" <<minDist <<std::endl;
    std::cout<<"MAXIMUM DISTANCE:" <<maxDist <<std::endl;

    return true;
}

void RT::Scene::Update(double t){
    const double radius = 10.0;
    const double speed  = 1.0;      // radiani pe secundă
    const double angle  = t * speed;

    m_lightList.at(0)->m_location = qbVector<double>{std::vector<double>{
        radius * std::cos(angle),   // x
        radius * std::sin(angle),   // y
        -5.0                        // z fix, înălțimea orbitei
    }};
}
