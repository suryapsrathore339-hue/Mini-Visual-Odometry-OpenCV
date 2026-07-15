#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main(){
    Mat image=imread("../images/images.png");

    if(image.empty()){
        cout<<"Image not found!"<<endl;
        return -1;
    }
    Size patternSize(9,6);

    vector<Point2f> corners;

    bool found=findChessboardCorners(image,patternSize,corners);

    if(found){
        drawChessboardCorners(image,patternSize,corners,found);
        cout<<"Chessboard detected!"<<endl;
    }else{
        cout<<"CHessboard NOT detected!"<<endl;
    }
    imshow("Chessboard",image);
    waitKey(0);

    return 0;
}