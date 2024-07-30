import rospy 
from sensor_msgs.msg import Image
import cv2
import numpy as np
import face_recognition
import PIL.Image
from face_detector.msg import ArrayInt,ArrayEyebrows,ArrayPair
from cv_bridge import CvBridge, CvBridgeError

pub = rospy.Publisher('/face_detector/rectangle',ArrayInt, queue_size=10)
pub_eyebrows = rospy.Publisher('face_detector/eyebrows',ArrayEyebrows,queue_size=10)

def callback(data):
    frame = bridge.imgmsg_to_cv2(data,desired_encoding='passthrough')
    rgb_frame = frame[:, :, ::-1]

    small_frame = cv2.resize(frame, (0, 0), fx=0.25, fy=0.25)
    #print(small_frame.shape[0],small_frame.shape[1])

    face_locations = face_recognition.face_locations(small_frame)

    face_landmarks_list = face_recognition.face_landmarks(small_frame)

    right_eyebrow = face_landmarks_list[0]['right_eyebrow']
    left_eyebrow = face_landmarks_list[0]['left_eyebrow']

    #print("I found {} face(s) in this photograph.".format(len(face_locations)))

    for face_location in face_locations:
        # Print the location of each face in this image, truncating the coordinates to two decimal points
        top, right, bottom, left = face_location
        center_of_face = (int((right+left)/2),int((top+bottom)/2))
        x,y = center_of_face
        x = int(round(x/small_frame.shape[1],2)*100)
        y = int(round(y/small_frame.shape[0],2)*100)

        #print('center: ',x,y)
        msg = ArrayInt()
        msg.data = [x,y]
        pub.publish(msg)

    array_eyebrow_left = ArrayPair()
    array_eyebrow_right = ArrayPair()

    for (x,y) in right_eyebrow:
        pair_eyebrow = ArrayInt()
        pair_eyebrow.data = [x,y]
        array_eyebrow_right.pairs.append(pair_eyebrow)

    for (x,y) in left_eyebrow:
        pair_eyebrow = ArrayInt()
        pair_eyebrow.data = [x,y]
        array_eyebrow_left.pairs.append(pair_eyebrow)

    msg_eyebrows = ArrayEyebrows()
    msg_eyebrows.eyebrows = [array_eyebrow_left,array_eyebrow_right]


    pub_eyebrows.publish(msg_eyebrows)


        




if __name__ == '__main__':
    bridge = CvBridge()
    rospy.init_node('face_detector_node')
    rospy.Subscriber("/camera/rgb/image_raw", Image, callback)


    rospy.spin()