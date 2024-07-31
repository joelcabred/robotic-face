import cv2

# used for accessing url to download files
import urllib.request as urlreq

# used to access local directory
import os

# used to plot our images
import matplotlib.pyplot as plt

# used to change image size
from pylab import rcParams

# save facial landmark detection model's url in LBFmodel_url variable
LBFmodel_url = "https://github.com/kurnianggoro/GSOC2017/raw/master/data/lbfmodel.yaml"

# save facial landmark detection model's name as LBFmodel
LBFmodel = "lbfmodel.yaml"

haarcascade_url = "https://raw.githubusercontent.com/opencv/opencv/master/data/haarcascades/haarcascade_frontalface_alt2.xml"

# save face detection algorithm's name as haarcascade
haarcascade = "haarcascade_frontalface_alt2.xml"

# create an instance of the Facial landmark Detector with the model
landmark_detector  = cv2.face.createFacemarkLBF()
landmark_detector.loadModel(LBFmodel)

while True:
    cap = cv2.VideoCapture(4)
    ret, image = cap.read()

    image_rgb = cv2.cvtColor(image, cv2.COLOR_BGR2RGB)


    # set dimension for cropping image
    x, y, width, depth = 50, 200, 950, 500
    image_cropped = image_rgb[y:(y+depth), x:(x+width)]

    # create a copy of the cropped image to be used later
    image_template = image_cropped.copy()

    # convert image to Grayscale
    image_gray = cv2.cvtColor(image_cropped, cv2.COLOR_BGR2GRAY)


    # create an instance of the Face Detection Cascade Classifier
    detector = cv2.CascadeClassifier(haarcascade)

    # Detect faces using the haarcascade classifier on the "grayscale image"
    faces = detector.detectMultiScale(image_gray)

    # Detect landmarks on "image_gray"
    _, landmarks = landmark_detector.fit(image_gray, faces)

    for landmark in landmarks:
        for x,y in landmark[0]:
            # display landmarks on "image_cropped"
            # with white colour in BGR and thickness 1
            cv2.circle(image_cropped, (int(x), int(y)), 1, (255, 255, 255), 1)

    # display the image with landmarks
    plt.imshow(image_cropped)
    plt.show()

