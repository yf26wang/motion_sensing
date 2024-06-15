#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>


int main(int argc, char *argv[]) {
    cv::VideoCapture cap("./sample_videos/Justin_1080_1920_30fps_BackCam.MOV",0); 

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
    cv::resizeWindow(window, 600, 800);
    std:: cout << "starting" << std::endl;

    // set up default person detection algorithm
    cv::HOGDescriptor hog;
    hog.setSVMDetector(hog.getDefaultPeopleDetector());
    cv::Ptr<cv::BackgroundSubtractor> motion_detector = cv::createBackgroundSubtractorMOG2(200, 60);
    while(true) {
        cv::Mat frame;
        cv::Mat gray_frame;
        cv::Mat mask;

        // read
        if(!cap.read(frame)) {
            std:: cout << "end of video" << std::endl;
            break;
        }
        
        motion_detector->apply(frame, mask);
        cv::threshold(mask, mask, 254, 255, cv::THRESH_BINARY);
        std::vector<std::vector<cv::Point>> contours;
        std::vector<cv::Rect> locations;
        cv::findContours(mask, contours,cv::RETR_TREE, cv::CHAIN_APPROX_SIMPLE);
        for(int i=0;i<contours.size(); i++){
            double area = cv::contourArea(contours[i]);
            if(area > 200){
                //cv::drawContours(frame, contours, i, CV_RGB(0,255,0), 2);
                locations.push_back(cv::boundingRect(contours[i]));
            }
        }
        // // switch to grayscale for better detection?
        // cv::cvtColor(frame,gray_frame,cv::COLOR_RGB2GRAY);

        // // detect
        // std::vector<cv::Rect> locations;
        // hog.detectMultiScale(gray_frame, locations);

        // // overlay rectangles on frame
        for(cv::Rect location : locations){
            cv::rectangle(frame,location,CV_RGB(255,0,0));
        }
        
        // show frame on window
        imshow(window, frame);

        // wait for 10ms for esc key, otherwise process next frame
        if(cv::waitKey(10) == 27) { // 27 is esc? esc to exit
            std::cout << "exiting" << std::endl;
            break;
        }
    }
}