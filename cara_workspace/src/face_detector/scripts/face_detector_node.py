import rospy 
from sensor_msgs.msg import Image
import cv2
import numpy as np
import face_recognition
import PIL.Image
from face_detector.msg import ArrayInt,ArrayEyebrows,ArrayPair
from cv_bridge import CvBridge, CvBridgeError

pub = rospy.Publisher('/face_detector/rectangle',ArrayInt, queue_size=10)
pub_eyebrows = rospy.Publisher('face_detector/eyebrows',ArrayInt,queue_size=10)
pub_img_eyebrows = rospy.Publisher('face_detector/eyebrows_img',Image,queue_size=10)

def callback(data):
    frame = bridge.imgmsg_to_cv2(data,desired_encoding='passthrough')
    rgb_frame = frame[:, :, ::-1]

    small_frame = cv2.resize(frame, (0, 0), fx=0.25, fy=0.25)
    #print(small_frame.shape[0],small_frame.shape[1])

    face_locations = face_recognition.face_locations(small_frame)

    #face_landmarks_list = face_recognition.face_landmarks(small_frame)

    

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

    # if len(face_landmarks_list)>0:
    #     right_eyebrow = face_landmarks_list[0]['right_eyebrow']
    #     left_eyebrow = face_landmarks_list[0]['left_eyebrow']

    #     cv2.circle(small_frame, (right_eyebrow[0][0],right_eyebrow[0][1]), 2, (0, 255, 0), -1)
    #     cv2.circle(small_frame, (right_eyebrow[4][0],right_eyebrow[4][1]), 2, (0, 255, 0), -1)

    #     cv2.circle(small_frame, (left_eyebrow[0][0],left_eyebrow[0][1]), 2, (0, 255, 0), -1)
    #     cv2.circle(small_frame, (left_eyebrow[4][0],left_eyebrow[4][1]), 2, (0, 255, 0), -1)

        
        
        # left_avg = int(np.mean(np.array(left_eyebrow)[:,1]))
        # right_avg = int(np.mean(np.array(right_eyebrow)[:,1]))

        # right_eye = face_landmarks_list[0]['right_eye']
        # left_eye = face_landmarks_list[0]['left_eye']
        # array_eyebrow_left = ArrayPair()
        # array_eyebrow_right = ArrayPair()

        # left = left_eyebrow[0][1] - left_eye[0][1]
        # right = right_eyebrow[4][1] - right_eye[3][1]

        # left = (left_eyebrow[0][1] - left_eyebrow[4][1]) / (left_eyebrow[0][0] - left_eyebrow[4][0])
        # right = (right_eyebrow[4][1] - right_eyebrow[0][1]) / (right_eyebrow[4][0] - right_eyebrow[0][0])
        # left*=100
        # right*=100
        # print(int(left),int(right))

        # left = left_eyebrow[0][1] - left_avg
        # right = right_eyebrow[4][1] - right_avg

        # msg_eyebrows = ArrayInt()
        # msg_eyebrows.data = [int(left),int(right)]


        #pub_eyebrows.publish(msg_eyebrows)

    #pub_img_eyebrows.publish(bridge.cv2_to_imgmsg(small_frame,encoding='passthrough'))


        




if __name__ == '__main__':
    bridge = CvBridge()
    rospy.init_node('face_detector_node')
    rospy.Subscriber("/camera/rgb/image_raw", Image, callback)


    rospy.spin()