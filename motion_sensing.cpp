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

    // open window
    std::string window = "video player";
    cv::namedWindow(window, cv::WINDOW_NORMAL);
    
    std:: cout << "starting" << std::endl;

    // set up default person detection algorithm
    cv::HOGDescriptor hog;
    hog.setSVMDetector(hog.getDefaultPeopleDetector());
    while(true) {
        cv::Mat frame;
        cv::Mat gray_frame;

        // read
        if(!cap.read(frame)) {
            std:: cout << "end of video" << std::endl;
        }
        
        // switch to grayscale for better detection?
        cv::cvtColor(frame,gray_frame,cv::COLOR_RGB2GRAY);

        // detect
        std::vector<cv::Rect> locations;
        hog.detectMultiScale(gray_frame, locations);
        
        // overlay rectangles on frame
        for(cv::Rect location : locations){
            cv::rectangle(frame,location,(255,0,0));
        }
        
        // show fram on window
        imshow(window, frame);

        // wait for 10ms for esc key, otherwise process next frame
        if(cv::waitKey(10) == 27) { // 27 is esc? esc to exit
            std::cout << "exiting" << std::endl;
            break;
        }
    }
}