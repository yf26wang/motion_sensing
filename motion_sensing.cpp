#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>

#define ANALYZE_INTERVAL 5


int main(int argc, char *argv[]) {
    std::string videos[] = {"Joe_1080_1920_30fps_BackCam.MOV",
    "Joe_1080_1920_30fps_FrontCam.MOV",
    "Joe_1080_1920_60fps_BackCam_NoFace.MOV",
    "Joe_1080_1920_60fps_BackCam.MOV",
    "Justin_1080_1920_30fps_BackCam.MOV"};
    
    int video_index = (argc > 1) ? (argv[1][0] - '0') : 0;

    cv::VideoCapture cap("./sample_videos/"+videos[video_index],0);

    if(cap.isOpened() == false) {
        std::cout << "fail to open" << std::endl;
        return -1;
    }

    double fps = cap.get(cv::CAP_PROP_FPS);
    // set video position
    cap.set(cv::CAP_PROP_POS_MSEC, 6000);
    std::cout << "fps: " << fps << std::endl;
    int width = cap.get(cv::CAP_PROP_FRAME_WIDTH), height = cap.get(cv::CAP_PROP_FRAME_HEIGHT);
    std::cout << "width: " << width << ", " << "height: " << height << std::endl; 

    // open window
    std::string window = "video player";
    
    cv::namedWindow(window, cv::WINDOW_NORMAL);
    cv::resizeWindow(window, 600, 800);
    std:: cout << "starting" << std::endl;

    // set up default person detection algorithm
    cv::HOGDescriptor hog;
    // hog.winSize = cv::Size(48, 96);
    hog.setSVMDetector(hog.getDefaultPeopleDetector());
    cv::Ptr<cv::BackgroundSubtractor> motion_detector = cv::createBackgroundSubtractorMOG2(200, 60);
    int i = 0;

    cv::Mat frame;
    cv::Mat gray_frame;
    cv::Mat mask;
    cv::Mat sub_frame;
    cv::Rect motion_rect;
    bool motion_detected = false;
    while(true) {
        

        // read
        if(!cap.read(frame)) {
            std:: cout << "end of video" << std::endl;
            break;
        }
        
        motion_detector->apply(frame, mask); // still subtract every frame?

        if(i == ANALYZE_INTERVAL) {
            cv::threshold(mask, mask, 254, 255, cv::THRESH_BINARY);
            std::vector<std::vector<cv::Point>> contours;
            std::vector<cv::Rect> locations;
            cv::findContours(mask, contours,cv::RETR_TREE, cv::CHAIN_APPROX_SIMPLE);
            
            for(int i=0;i<contours.size(); i++){
                double area = cv::contourArea(contours[i]);
                if(area > 200){
                    // cv::drawContours(frame, contours, i, CV_RGB(0,255,0), 2);
                    locations.push_back(cv::boundingRect(contours[i]));
                }
            }
            // // switch to grayscale for better detection?
            cv::cvtColor(frame,gray_frame,cv::COLOR_RGB2GRAY);

            int x1 = INT_MAX, y1 = INT_MAX, x2 = 0, y2 = 0;
            // combine rectangles
            for(cv::Rect location : locations){
                // cv::rectangle(frame,location,CV_RGB(255,0,0));
                if(location.x < x1) {
                    x1 = location.x;
                }
                if(location.y < y1) {
                    y1 = location.y;
                }
                if(location.x + location.width > x2) {
                    x2 = location.x + location.width;
                }
                if(location.y + location.height > y2) {
                    y2 = location.y + location.height;
                }
            }

            // generate combined rectangle
            if(locations.size() > 0) {
                int padding = 50;
                x1 = std::max(x1-padding,0);
                x2 = std::min(x2 + padding, width);
                y1 = std::max(y1-padding,0);
                y2 = std::min(y2 + padding, height);

                motion_detected = true;
                motion_rect = cv::Rect(x1,y1,x2-x1,y2-y1);
                // std::cout << x1 << " " << y1 << " " << x2 << " " << y2 << std::endl;
                // // detect person
                // sub_frame = cv::Mat(gray_frame,motion_rect);
                // std::vector<cv::Rect> person_locations;
                // // pad during detection, function seg faults when sub_frame too small (smaller than winSize?) with no padding
                // hog.detectMultiScale(sub_frame, person_locations,0,cv::Size(),cv::Size(64,128));
                // for(cv::Rect person_location : person_locations){
                //     person_location.x = x1 + person_location.x;
                //     person_location.y = y1 + person_location.y;
                //     cv::rectangle(frame,person_location,CV_RGB(255,0,0));
                // }
            }
            else {
                motion_detected = false;
            }
            i = 0;
        }
        
        // show most recent rectangle if motion detected
        if(motion_detected) {
            cv::rectangle(frame,motion_rect,CV_RGB(255,255,0));
        }
        
        
        // show frame on window
        imshow(window, frame);

        // wait for 10ms for esc key, otherwise process next frame
        if(cv::waitKey(1) == 27) { // 27 is esc? esc to exit
            std::cout << "exiting" << std::endl;
            break;
        }

        ++i;
    }
}