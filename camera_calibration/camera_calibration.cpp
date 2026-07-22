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
    error=calibrateCamera(objectPoints,imagePoints,image.size(),cameraMatrix,distCoeffs,rvecs,tvecs);
    cout<<"Reprojection Error: "<<error<<endl;
    cout<<"Camera Matrix:\n"<<cameraMatrix<<endl;
    cout<<"Distortion Coefficients:\n"<<distCoeffs<<endl;
    Mat undistortedImage;
    undistort(image,undistortedImage,cameraMatrix,distCoeffs);
    imwrite("../images/undistorted.png",undistortedImage);

    cout<<"Undistorted Image Saved"<<endl;


    return 0;
}