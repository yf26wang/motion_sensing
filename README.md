# FYDP - Motion Detection Algorithm

## Overview
This is a motion detection alogrithm based on pixel based background subtraction. It is to be later accelerated using an FPGA when running in the embedded environment of the camera. The algorithm captures foreground objects by using the BackgroundSubtractorMog2 which uses the GMM algorithm. It then detects and tracks if the foreground objects are moving towards to camera or not by approximating the distance from the object to the stationary camera using trignometric calculations.

## Dependencies
- OpenCV 4.5

## Building
```bash
g++ -o motion_sense motion_sensing.cpp
 -I/usr/include/opencv4 -lopencv_stitching -lopencv_alphamat -lopencv_aruco -lopencv_barcode
 -lopencv_bgsegm -lopencv_bioinspired -lopencv_ccalib -lopencv_dnn_objdetect -lopencv_dnn_su
perres -lopencv_dpm -lopencv_face -lopencv_freetype -lopencv_fuzzy -lopencv_hdf -lopencv_hfs
 -lopencv_img_hash -lopencv_intensity_transform -lopencv_line_descriptor -lopencv_mcc -lopen
cv_quality -lopencv_rapid -lopencv_reg -lopencv_rgbd -lopencv_saliency -lopencv_shape -lopen
cv_stereo -lopencv_structured_light -lopencv_phase_unwrapping -lopencv_superres -lopencv_opt
flow -lopencv_surface_matching -lopencv_tracking -lopencv_highgui -lopencv_datasets -lopencv
_text -lopencv_plot -lopencv_ml -lopencv_videostab -lopencv_videoio -lopencv_viz -lopencv_we
chat_qrcode -lopencv_ximgproc -lopencv_video -lopencv_xobjdetect -lopencv_objdetect -lopencv
_calib3d -lopencv_imgcodecs -lopencv_features2d -lopencv_dnn -lopencv_flann -lopencv_xphoto 
-lopencv_photo -lopencv_imgproc -lopencv_core
```

## Running
./motion_sense