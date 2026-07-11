#include<opencv2/opencv.hpp>
#include<opencv2/features2d.hpp>
#include<iostream>

using namespace cv;
using namespace std;

int main(){
    Mat image=imread("../image.png");
    if(image.empty()){
        cout<<"Image not found!"<<endl;
        return -1;
    }

    Mat gray;
    cvtColor(image,gray,COLOR_BGR2GRAY);

    Ptr<ORB>orb=ORB::create(1500);

    vector<KeyPoint> keypoints;
    Mat descriptors;

    orb->detectAndCompute(gray,Mat(),keypoints,descriptors);

    Mat output;
    drawKeypoints(image,keypoints,output,Scalar(0,0,255),

    DrawMatchesFlags::DRAW_RICH_KEYPOINTS);

    Mat outputSmall;
    resize(output,outputSmall,Size(800,450));

    imshow("ORB Features",outputSmall);

    cout<<"Number of Keypoints detected: "<<keypoints.size()<<endl;
    
    waitKey(0);

    return 0;

}