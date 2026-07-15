#include<opencv2/opencv.hpp>
#include<iostream>
#include<vector>

using namespace cv;
using namespace std;

int main(){
    Size patternSize(9,6);

    vector<Point3f>objectPoints;

    float squareSize = 25.0f;

    for(int i=0;i<6;i++){
        for(int j=0;j<9;j++){
            objectPoints.push_back(Point3f(j*squareSize,i*squareSize,0));
        }
    }

    cout<<"Object Points"<<endl;

    for(auto p:objectPoints){
        cout<<p<<endl;
    }

    return 0;
}