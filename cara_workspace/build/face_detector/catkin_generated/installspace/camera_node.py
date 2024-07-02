import cv2
import rospy
from sensor_msgs.msg import Image
import numpy as np
from cv_bridge import CvBridge, CvBridgeError

def getImageMessage(frame):
    msg = Image()
    #convert frame to an array
    
    msg.height = frame.shape[0]
    msg.width = frame.shape[1]
    frame = cv2.imencode('.jpg', frame)[1].tostring()
    msg.data = frame

    return msg


if __name__ == '__main__':
    bridge = CvBridge()
    rospy.init_node('camera_node')
    cap = cv2.VideoCapture(0)
    pub = rospy.Publisher('/camera/rgb/image_raw', Image, queue_size=10)
    while not rospy.is_shutdown():
        ret, frame = cap.read()
        if ret:
            imagen = bridge.cv2_to_compressed_imgmsg(frame,encoding='passthrough')
            pub.publish(imagen)
        rospy.sleep(0.1)
    cap.release()
    cv2.destroyAllWindows()
    
