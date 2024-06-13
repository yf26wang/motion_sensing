#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>


int main(int argc, char *argv[]) {
    cv::VideoCapture cap("./sample_videos/Joe_1080_1920_30fps_BackCam.MOV",0); 

    if(cap.isOpened() == false) {
        std::cout << "fail to open" << std::endl;
        return -1;
    }

    double fps = cap.get(cv::CAP_PROP_FPS);
    // set video position
    cap.set(cv::CAP_PROP_POS_MSEC, 6000);
    std::cout << "fps: " << fps << std::endl;

    std::string window = "video player";
    cv::namedWindow(window, cv::WINDOW_NORMAL);
    
    std:: cout << "starting" << std::endl;

    cv::HOGDescriptor hog;
    hog.setSVMDetector(hog.getDefaultPeopleDetector());
    while(true) {
        cv::Mat frame;
        cv::Mat gray_frame;

        if(!cap.read(frame)) {
            std:: cout << "end of video" << std::endl;
        }

        cv::cvtColor(frame,gray_frame,cv::COLOR_RGB2GRAY);

        std::vector<cv::Rect> locations;
        hog.detectMultiScale(gray_frame, locations);
        
        for(cv::Rect location : locations){
            cv::rectangle(frame,location,(255,0,0));
        }
        

        imshow(window, frame);

        if(cv::waitKey(10) == 27) { // 27 is esc? esc to exit
            std::cout << "exiting" << std::endl;
            break;
        }
    }
}