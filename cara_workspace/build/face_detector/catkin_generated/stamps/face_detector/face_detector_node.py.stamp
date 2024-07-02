import rospy 
from sensor_msgs.msg import Image
import cv2
import numpy as np
import face_recognition
import PIL.Image
from face_detector.msg import ArrayInt
from cv_bridge import CvBridge, CvBridgeError

pub = rospy.Publisher('/face_detector/rectangle',ArrayInt, queue_size=10)


def callback(data):
    frame = bridge.imgmsg_to_cv2(data, desired_encoding="passthrough")
    rgb_frame = frame[:, :, ::-1]

    small_frame = cv2.resize(frame, (0, 0), fx=0.25, fy=0.25)
    print(frame.shape[0],frame.shape[1])

    face_locations = face_recognition.face_locations(small_frame)

    print("I found {} face(s) in this photograph.".format(len(face_locations)))

    for face_location in face_locations:

        # Print the location of each face in this image
        top, right, bottom, left = face_location
        print("A face is located at pixel location Top: {}, Left: {}, Bottom: {}, Right: {}".format(top, left, bottom, right))

        msg = ArrayInt()
        msg.data = [left,top,right,bottom]
        pub.publish(msg)



        




if __name__ == '__main__':
    bridge = CvBridge()
    rospy.init_node('face_detector_node')
    rospy.Subscriber("/camera/rgb/image_raw", Image, callback)


    rospy.spin()