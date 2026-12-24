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

    //construct a test plane
    m_objectList.push_back(std::make_shared<RT::ObjPlane>(RT::ObjPlane()));
    m_objectList.at(0) -> m_baseColor = qbVector<double>{std::vector<double>{128.0,128.0,128.0}};

    //define a transform for the plane

    RT::GTform planeMatrix;
    planeMatrix.setTrasnsform(qbVector<double>{std::vector<double>{   0.0,0.0,0.75}},
                                qbVector<double>{std::vector<double>{ 0.0,0.0,0.0}},
                                qbVector<double>{std::vector<double>{ 4.0,4.0,1.0}});

    m_objectList.at(0) -> SetTransform(planeMatrix);


    //construct a test sphere
    m_objectList.push_back(std::make_shared<RT::ObjSphere> (RT::ObjSphere()));
    m_objectList.push_back(std::make_shared<RT::ObjSphere> (RT::ObjSphere()));
    m_objectList.push_back(std::make_shared<RT::ObjSphere> (RT::ObjSphere()));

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

    m_objectList.at(1) -> m_baseColor = qbVector<double>{std::vector<double>{ 0.0,128.0,200.0}};
    m_objectList.at(2) -> m_baseColor = qbVector<double>{std::vector<double>{255.0,128.0,0.0}};
    m_objectList.at(3) -> m_baseColor = qbVector<double>{std::vector<double>{255.0,200.0,0.0}};

    m_objectList.at(1) -> SetTransform(testMatrix1);
    m_objectList.at(2) -> SetTransform(testMatrix2);
    m_objectList.at(3) -> SetTransform(testMatrix3);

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

    //iterate over every pixel on the screen, and cast a ray from it, according to the directions given by the camera
    for(int x = 0; x < xSize; ++x){
        for(int y = 0; y < ySize; ++y){
            double normX = (static_cast<double>(x) * xFact) - 1.0;
            double normY = (static_cast<double>(y) * yFact) - 1.0;

            //generate the ray for this pixel

            m_camera.GenerateRay(normX, normY, cameraRay); // -- puts the new ray in cameraRay
            
            //test for intersections with all objects in the scene\
            //define all the needed variables
            std::shared_ptr<RT::ObjectBase> closestObject;
            qbVector<double> closestIntersectionPoint {3};
            qbVector<double> closestLocalNormal       {3};
            qbVector<double> closestLocalColor        {3};
            double minDist = 1e6;
            bool intersectionFound = false;

            for( auto currentObject : m_objectList){
                //as we iterate over all the objects in the scene, save which one is closest to the camera

                bool validInter = currentObject->TestIntersection(cameraRay, interPoint, localNormal, localColor);

                if(validInter){
                    // set the flag to indicate that we found an intersection
                    intersectionFound = true;
                    
                    //compute the distance between the camera and point of intersection
                    double dist = (interPoint - cameraRay.m_point1).norm();

                    if( dist < minDist ){ // [add] -- replace all these elements with a contact-manifold struct instead
                        minDist                  = dist;
                        closestObject            = currentObject;
                        closestIntersectionPoint = interPoint;
                        closestLocalNormal       = localNormal;
                        closestLocalColor        = localColor;
                    }
                }
            }

                // compute the illumination of the closest object
                if(intersectionFound){

                    //compute the intensity of illumination
                    double intensity;
                    qbVector<double> color {3};
                    double red   = 0.0;
                    double green = 0.0;
                    double blue  = 0.0;

                    bool validIlum = false;
                    bool illumFound = false;

                    for(auto current_light : m_lightList){

                        //iterate over all the lights in the scene

                        validIlum = current_light -> ComputeIllumination(closestIntersectionPoint, closestLocalNormal, m_objectList, closestObject, color, intensity);

                        if(validIlum){
                            //by superposition, the effect of every light illuminates the object by summation
                            illumFound = true;
                            red   += color.GetElement(0) * intensity;
                            green += color.GetElement(1) * intensity;
                            blue  += color.GetElement(2) * intensity;
                        }

                        if(illumFound){
                            red   *= closestLocalColor.GetElement(0);
                            green *= closestLocalColor.GetElement(1);
                            blue  *= closestLocalColor.GetElement(2);

                            outputImage.ColorAt(x,y) = RT::Color(red,green,blue);
                        }
                    }

                } else {

                }
            }
        }
    
    return true;
}


void RT::Scene::Update(double t){
;
}
