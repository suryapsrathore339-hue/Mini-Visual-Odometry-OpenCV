#include<opencv2/opencv.hpp>
#include<opencv2/features2d.hpp>
#include<algorithm>
#include<iostream>

using namespace cv;
using namespace std;

Mat trajectory = Mat::zeros(600,600,CV_8UC3);
Point2f camera_position(300,300);
Point 2f previous_position = camera_position;

float scale = 50.0;

void estimatePose(string imagePath1, string imagePath2){

    Mat img1=imread(imagePath1);
    Mat img2=imread(imagePath2);

    if(img1.empty() || img2.empty()){
        cout<<"Images not found!"<<endl;
        return;
    }

    Ptr<ORB>orb=ORB::create(1000);

    vector<KeyPoint> keypoints1, keypoints2;
    Mat descriptors1, descriptors2;

    orb->detectAndCompute(img1, Mat(), keypoints1, descriptors1);
    orb->detectAndCompute(img2, Mat(), keypoints2, descriptors2);

    cout<<"Image 1 keypoints: "<<keypoints1.size()<<endl;
    cout<<"Image 2 keypoints: "<<keypoints2.size()<<endl;

    cout<<"Descriptor size: "<<descriptors1.rows<<"x"<<descriptors1.cols<<endl;

    BFMatcher matcher(NORM_HAMMING);

    vector<DMatch> matches;

    matcher.match(descriptors1,descriptors2, matches);

    cout<<"Total matches: "<<matches.size()<<endl;

    sort(matches.begin(),matches.end(),
    [](DMatch a, DMatch b)
    {
        return a.distance < b.distance ;
    });

    vector<DMatch> good_matches;

    for(int i=0;i<50 && i<matches.size();i++){
        good_matches.push_back(matches[i]);
    }

    cout<<"Good Matches: "<<good_matches.size()<<endl;

    for(int i=0; i<10; i++){
        cout<<"Match "<<i<<" distance: "<<matches[i].distance<<endl;
    }

    vector<Point2f> points1, points2;

    for(const auto& match: good_matches){
        points1.push_back(keypoints1[match.queryIdx].pt);
        points2.push_back(keypoints2[match.trainIdx].pt);
    }

    // Camera intrinsic matrix (aprroximate)

    Mat K = (Mat_<double>(3,3)<<800,0,img1.cols/2,0,800,img1.rows/2,0,0,1);

    // Find Essential Matrix
    Mat E = findEssentialMat(points1,point2,K,RANSAC,0.999,1.0);

    Mat R, t;

    recoverPose(E,points1,points2,K,R,t);

    camera_position.x+=t.at<double>(0)*scale;
    camera_position.y+=t.at<double>(2)*scale;

    line(trajectory,previous_position,camera_position,Scalar(255,0,0),2);
    previous_position=camera_position;

    cout<<"\nRotation Matrix (R):\n"<<R<<endl;
    cout<<"\nTranslation Vector (t):\n"<<t<<endl;

    circle(trajectory,camera_position,2,Scalar(0,255,0),-1);
    imshow("Trajectory",trajectory);

    Mat matchedImage;

    drawMatches(img1,keypoints1,img2,keypoints2,good_matches,matchedImage);

    resize(matchedImage, matchedImage,Size(1200,600));

    static int frameNumber = 1;

    string outputFile = "matched_frame_" + to_string(frameNumber) + ".png";

    imwrite(outputFile, matchedImage);

    cout<<"Saved: "<<outputFile<<endl;

    frameNumber++;

    imshow("ORB Features Matches", matchedImage);
    waitKey(0);

    return;


}

int main(){
    vector<string> images = {
        "../images/image1.jpg",
        "../images/image2.jpg",
        "../images/image3.jpg"

    };

    for(int i=0;i<images.size()-1;i++){
        cout<<"\n==================================\n";
        cout<<"Processing Frame Pair "<<i+1<<endl;
        cout<<images[i]<<" ---> "<<images[i+1]<<endl;
        cout<<"=====================================\n";

        estimatePose(images[i],images[i+1]);
    }

    return 0;

}

