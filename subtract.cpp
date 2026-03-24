#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/tracking.hpp>
#include <iostream>
#include <cmath>

#include "test.hpp"

#define ANALYZE_INTERVAL 1

#define OBJECT_TRACKING_PERSISTANCE 60
#define OBJECT_APPROACH_THRESHOLD 2

double calculate_distance(cv::Rect &motion_rect);
bool overlap(cv::Rect r1, cv::Rect r2);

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

    cv::Mat img1 = cv::imread("./captured_frames/frame_6000.jpg");
    cv::Mat img2 = cv::imread("./captured_frames/frame_12000.jpg");
    cv::Mat dst;
    std::cout << TESTSA1 << std::endl;
    cv::subtract(img1,img2, dst);
    std::string sub = "./captured_frames/diff_6000_12000.jpg";
    cv::imwrite(sub,dst);
    return 0;

    double fps = cap.get(cv::CAP_PROP_FPS);
    // set video position
    int initial_position = 12000;
    cap.set(cv::CAP_PROP_POS_MSEC, initial_position);
    std::cout << "fps: " << fps << std::endl;
    int width = cap.get(cv::CAP_PROP_FRAME_WIDTH), height = cap.get(cv::CAP_PROP_FRAME_HEIGHT);
    std::cout << "width: " << width << ", " << "height: " << height << std::endl; 

    // open window
    std::string window = "video player";
    
    cv::namedWindow(window, cv::WINDOW_NORMAL);
    cv::resizeWindow(window, 600, 800);
    std:: cout << "starting" << std::endl;

    // set up default person detection algorithm
    // cv::HOGDescriptor hog;
    // hog.winSize = cv::Size(48, 96);
    // hog.setSVMDetector(hog.getDefaultPeopleDetector());
    cv::Ptr<cv::BackgroundSubtractor> motion_detector = cv::createBackgroundSubtractorMOG2(100, 100);
    cv::Ptr<cv::Tracker> tracker = cv::TrackerKCF::create();

    typedef struct {
        cv::Rect bounds;
        unsigned int persistance = OBJECT_TRACKING_PERSISTANCE;
        double recent_distance;
        double initial_distance;
        int time_active = 0;
        bool approaching = false;
    } Track_Obj;

    std::unordered_map<int,Track_Obj> tracked_motions;
    int i = 0;
    int id = 0;

    cv::Mat frame;
    cv::Mat gray_frame;
    cv::Mat mask;
    // cv::Mat sub_frame;
    cv::Rect motion_rect;
    bool motion_detected = false;
    while(true) {
        
        // read
        if(!cap.read(frame)) {
            std:: cout << "end of video" << std::endl;
            break;
        }
        std::string file_name = std::string("./captured_frames/frame_") + std::to_string(initial_position)+ ".jpg";
        cv::imwrite(file_name, frame);
        return 0;
        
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

            // combine rectangles
            // TODO ignore rectangles to far from the mean
            int x1 = INT_MAX, y1 = INT_MAX, x2 = 0, y2 = 0;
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

            for(auto it = tracked_motions.begin(); it != tracked_motions.end();){
                it->second.persistance--;
                // erase element if its not detected for too long
                if(it->second.persistance == 0) {
                    it = tracked_motions.erase(it);
                }
                else {
                    ++it;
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
                bool tracked = false;

                // go through tracked motions to see which is overlapping
                for(auto it = tracked_motions.begin(); it != tracked_motions.end();++it) {
                    if(overlap(it->second.bounds,motion_rect)) {
                        it->second.bounds = motion_rect;
                        it->second.persistance = OBJECT_TRACKING_PERSISTANCE;
                        it->second.recent_distance = calculate_distance(motion_rect);
                        // determine its approaching if its a lot less than initial distance detected, or if distance is too close
                        // TODO use mean approach to reduce noise
                        if(it->second.initial_distance - it->second.recent_distance > OBJECT_APPROACH_THRESHOLD || it->second.recent_distance < 0.5) {
                            // std::cout << "current " << it->second.recent_distance << std::endl;
                            // std::cout << "initial: " << it->second.initial_distance << std::endl;
                            // std::cout << "difference: " << it->second.initial_distance - it->second.recent_distance << std::endl;
                            it->second.approaching = true;
                        }
                        tracked = true;
                    }
                }

                // if none is found, give it new id
                if(tracked == false) {
                    Track_Obj obj;
                    obj.bounds = motion_rect;
                    double distance = calculate_distance(motion_rect);
                    obj.recent_distance = distance;
                    obj.initial_distance = distance;
                    tracked_motions[id] = obj;
                    ++id;
                }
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
        for(auto &tracked_motion : tracked_motions) {
            cv::Rect &r = tracked_motion.second.bounds;
            cv::rectangle(frame,r,CV_RGB(255,255,0));
            double distance = tracked_motion.second.recent_distance;
            cv::putText(frame,"id:" + std::to_string(tracked_motion.first) + "  dist: " + std::to_string(distance),cv::Point(r.x,r.y),cv::FONT_HERSHEY_DUPLEX,1,(255,0,0),2);
            cv::putText(frame,"approach:" + std::to_string(tracked_motion.second.approaching),cv::Point(r.x,r.y+r.height),cv::FONT_HERSHEY_DUPLEX,1,(0,0,255),2);
        }
        
        // show frame on window
        imshow(window, frame);

        // wait for 10ms for esc key, otherwise process next frame
        if(cv::waitKey(10) == 27) { // 27 is esc? esc to exit
            std::cout << "exiting" << std::endl;
            break;
        }

        ++i;

        frame.release();
    }
}

double calculate_distance(cv::Rect &motion_rect) {
    // computed depth and across for door at bottom right pixel
    double door_d = 1.59087;
    double door_c = 1.18961;

    double beta = (90 - 15)*(M_PI/180);
    double h = 2; //meters
    double hfov = 41*(M_PI/180);
    double vfov = 73*(M_PI/180);

    int res_h = 1920;
    int res_w = 1080;

    // double x = 1080;
    // int b_y = 0;
    double x = motion_rect.x + (motion_rect.width)/2;
    int b_y = res_h - motion_rect.y - motion_rect.height;
    
    // depth
    double angle = beta - vfov/2 + ((double)b_y/res_h*vfov);
    // std::cout << "angle to calc: " << angle << std::endl;
    double d = h*tan(angle);

    // across
    double theta = x/res_w*hfov;
    double phi = hfov/2 - theta;

    double v = d*tan(hfov/2);
    double z = d*tan(phi);
    double c = v - z;
    
    // euclidean distance
    double distance = sqrt((c-door_c)*(c-door_c) + (d-door_d)*(d-door_d));
    return distance;
}

bool overlap(cv::Rect r1, cv::Rect r2) {
    int threshold = 0.3; // how much overlap needed to be considered the same object
    int x_overlap = std::min(r1.x + r1.width,r2.x + r2.width) - std::max(r1.x,r2.x);
    int y_overlap = std::min(r1.y + r1.height,r2.y + r2.height) - std::max(r1.y,r2.y);
    // std::cout << "overlaps " << x_overlap << " " << y_overlap << std::endl;
    if(x_overlap > 0 && y_overlap > 0) {
        return ((double)(x_overlap*y_overlap)/r1.area()) > threshold;
    }
    return false;
}