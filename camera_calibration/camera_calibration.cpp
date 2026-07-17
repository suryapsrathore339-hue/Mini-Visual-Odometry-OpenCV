#include<opencv2/opencv.hpp>
#include<iostream>
#include<vector>

using namespace cv;
using namespace std;

int main(){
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


    return 0;
}