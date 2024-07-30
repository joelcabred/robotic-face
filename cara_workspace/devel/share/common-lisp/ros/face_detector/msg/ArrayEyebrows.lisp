; Auto-generated. Do not edit!


(cl:in-package face_detector-msg)


;//! \htmlinclude ArrayEyebrows.msg.html

(cl:defclass <ArrayEyebrows> (roslisp-msg-protocol:ros-message)
  ((eyebrows
    :reader eyebrows
    :initarg :eyebrows
    :type (cl:vector face_detector-msg:ArrayPair)
   :initform (cl:make-array 0 :element-type 'face_detector-msg:ArrayPair :initial-element (cl:make-instance 'face_detector-msg:ArrayPair))))
)

(cl:defclass ArrayEyebrows (<ArrayEyebrows>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <ArrayEyebrows>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'ArrayEyebrows)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name face_detector-msg:<ArrayEyebrows> is deprecated: use face_detector-msg:ArrayEyebrows instead.")))

(cl:ensure-generic-function 'eyebrows-val :lambda-list '(m))
(cl:defmethod eyebrows-val ((m <ArrayEyebrows>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader face_detector-msg:eyebrows-val is deprecated.  Use face_detector-msg:eyebrows instead.")
  (eyebrows m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <ArrayEyebrows>) ostream)
  "Serializes a message object of type '<ArrayEyebrows>"
  (cl:let ((__ros_arr_len (cl:length (cl:slot-value msg 'eyebrows))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_arr_len) ostream))
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'eyebrows))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <ArrayEyebrows>) istream)
  "Deserializes a message object of type '<ArrayEyebrows>"
  (cl:let ((__ros_arr_len 0))
    (cl:setf (cl:ldb (cl:byte 8 0) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) __ros_arr_len) (cl:read-byte istream))
  (cl:setf (cl:slot-value msg 'eyebrows) (cl:make-array __ros_arr_len))
  (cl:let ((vals (cl:slot-value msg 'eyebrows)))
    (cl:dotimes (i __ros_arr_len)
    (cl:setf (cl:aref vals i) (cl:make-instance 'face_detector-msg:ArrayPair))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<ArrayEyebrows>)))
  "Returns string type for a message object of type '<ArrayEyebrows>"
  "face_detector/ArrayEyebrows")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'ArrayEyebrows)))
  "Returns string type for a message object of type 'ArrayEyebrows"
  "face_detector/ArrayEyebrows")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<ArrayEyebrows>)))
  "Returns md5sum for a message object of type '<ArrayEyebrows>"
  "f7d5cb7d12323e8e071d1cf018f74864")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'ArrayEyebrows)))
  "Returns md5sum for a message object of type 'ArrayEyebrows"
  "f7d5cb7d12323e8e071d1cf018f74864")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<ArrayEyebrows>)))
  "Returns full string definition for message of type '<ArrayEyebrows>"
  (cl:format cl:nil "ArrayPair[] eyebrows~%================================================================================~%MSG: face_detector/ArrayPair~%ArrayInt[] pairs~%================================================================================~%MSG: face_detector/ArrayInt~%int32[] data~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'ArrayEyebrows)))
  "Returns full string definition for message of type 'ArrayEyebrows"
  (cl:format cl:nil "ArrayPair[] eyebrows~%================================================================================~%MSG: face_detector/ArrayPair~%ArrayInt[] pairs~%================================================================================~%MSG: face_detector/ArrayInt~%int32[] data~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <ArrayEyebrows>))
  (cl:+ 0
     4 (cl:reduce #'cl:+ (cl:slot-value msg 'eyebrows) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <ArrayEyebrows>))
  "Converts a ROS message object to a list"
  (cl:list 'ArrayEyebrows
    (cl:cons ':eyebrows (eyebrows msg))
))
