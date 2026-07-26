#include<opencv2/opencv.hpp>
#include<iostream>
#include<vector>

using namespace cv;
using namespace std;

int main(){
    Mat cameraMatrix;
    Mat distCoeffs;

    vector<Mat> rvecs;
    vector<Mat> tvecs;

    double error;
    
    Size patternSize(9,6);

    vector<Point3f>obj;

    float squareSize = 25.0f;

    for(int i=0;i<6;i++){
        for(int j=0;j<9;j++){
            obj.push_back(Point3f(j*squareSize,i*squareSize,0));
        }
    }

    cout<<"Object Points"<<endl;
    
    vector<vector<Point3f>> objectPoints;
    vector<vector<Point2f>> imagePoints;

    objectPoints.push_back(obj);

    Mat image=imread("../images/images.png");

    if(image.empty()){
        cout<<"Image not found!"<<endl;
        return -1;
    }

    vector<Point2f>corners;

    bool found=findChessboardCorners(image,patternSize,corners);

    if(found){
        cout<<"Chessboard detected!"<<endl;
        cvtColor(image,image,COLOR_BGR2GRAY);

        cornerSubPix(image,corners,Size(11,11),Size(-1,-1),TermCriteria(TermCriteria::EPS+TermCriteria::COUNT,30,0.001));
        imagePoints.push_back(corners);
    }
    else{
        cout<<"Chessboard NOT detected!"<<endl;
    }

    // Step 1: Camera Calibration

    error=calibrateCamera(objectPoints,imagePoints,image.size(),cameraMatrix,distCoeffs,rvecs,tvecs);
    cout<<"Reprojection Error: "<<error<<endl;
    cout<<"Camera Matrix:\n"<<cameraMatrix<<endl;
    cout<<"Distortion Coefficients:\n"<<distCoeffs<<endl;

    // Step 2: Undistort Image

    Mat undistortedImage;
    undistort(image,undistortedImage,cameraMatrix,distCoeffs);
    imwrite("../images/undistorted.png",undistortedImage);

    cout<<"Undistorted Image Saved"<<endl;

    // Step 3: Generate Projection Matrices

    Mat P1,P2;

    Mat I=Mat::eye(3,3,CV_64F);
    Mat zero=Mat::zeros(3,1,CV_64F);

    hconcat(I,zero,P1);

    Mat R=Mat::eye(3,3,CV_64F);
    Mat t=(Mat_<double>(3,1)<<1,0,0);

    hconcat(I,zero,P2);

    P1=cameraMatrix*P1;
    P2=cameraMatrix*P2;

    vector<Point2f> points1;
    vector<Point2f> points2;

    points1.push_back(corners[0]);
    points2.push_back(Point2f(corners[0].x+10,corners[0].y));

    // Step 4: Triangulation

    Mat points4D;

    triangulatePoints(P1,P2,points1,points2,points4D);

    cout<<"Triangulated 4D Point:\n"<<points4D<<endl;

    vector<Point3f> mapPoints;

    float w = points4D.at<float>(3,0);

    if(fabs(w)>1e-6){
        float X=points4D.at<float>(0,0)/w;
        float Y=points4D.at<float>(1,0)/w;
        float Z=points4D.at<float>(2,0)/w;

        mapPoints.push_back(Point3f(X,Y,Z));
        
    }
    cout<<"\nMap contains "<<mapPoints.size()<<" points(s)."<<endl;

    // Step 5: Convert 4D to 3D Points

    for(size_t i=0;i<mapPoints.size();i++){
        cout<<"Point "<<i<<" : "<<mapPoints[i].x<<" "<<mapPoints[i].y<<" "<<mapPoints[i].z<<endl;
    }

    Mat map=Mat::zeros(600,600,CV_8UC3);

    for(size_t i=0;i<mapPoints.size();i++){
        int px=300+mapPoints[i].x*50;
        int py=300-mapPoints[i].z*50;

        circle(map,Point(px,py),4,Scalar(0,255,0),-1);

        cout<<"Point "<<i<<" : "<<mapPoints[i].x<<" "<<mapPoints[i].y<<" "<<mapPoints[i].z<<endl;
    }

    // Step 6: Visualize Simple Map

    imshow("Simple 3D Map",map);
    waitKey(0);

    return 0;
}