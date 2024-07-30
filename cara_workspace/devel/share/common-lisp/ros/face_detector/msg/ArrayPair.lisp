; Auto-generated. Do not edit!


(cl:in-package face_detector-msg)


;//! \htmlinclude ArrayPair.msg.html

(cl:defclass <ArrayPair> (roslisp-msg-protocol:ros-message)
  ((pairs
    :reader pairs
    :initarg :pairs
    :type (cl:vector face_detector-msg:ArrayInt)
   :initform (cl:make-array 0 :element-type 'face_detector-msg:ArrayInt :initial-element (cl:make-instance 'face_detector-msg:ArrayInt))))
)

(cl:defclass ArrayPair (<ArrayPair>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <ArrayPair>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'ArrayPair)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name face_detector-msg:<ArrayPair> is deprecated: use face_detector-msg:ArrayPair instead.")))

(cl:ensure-generic-function 'pairs-val :lambda-list '(m))
(cl:defmethod pairs-val ((m <ArrayPair>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader face_detector-msg:pairs-val is deprecated.  Use face_detector-msg:pairs instead.")
  (pairs m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <ArrayPair>) ostream)
  "Serializes a message object of type '<ArrayPair>"
  (cl:let ((__ros_arr_len (cl:length (cl:slot-value msg 'pairs))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_arr_len) ostream))
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'pairs))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <ArrayPair>) istream)
  "Deserializes a message object of type '<ArrayPair>"
  (cl:let ((__ros_arr_len 0))
    (cl:setf (cl:ldb (cl:byte 8 0) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) __ros_arr_len) (cl:read-byte istream))
  (cl:setf (cl:slot-value msg 'pairs) (cl:make-array __ros_arr_len))
  (cl:let ((vals (cl:slot-value msg 'pairs)))
    (cl:dotimes (i __ros_arr_len)
    (cl:setf (cl:aref vals i) (cl:make-instance 'face_detector-msg:ArrayInt))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<ArrayPair>)))
  "Returns string type for a message object of type '<ArrayPair>"
  "face_detector/ArrayPair")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'ArrayPair)))
  "Returns string type for a message object of type 'ArrayPair"
  "face_detector/ArrayPair")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<ArrayPair>)))
  "Returns md5sum for a message object of type '<ArrayPair>"
  "6db1102b75a01ce4a9a871734e8d82e2")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'ArrayPair)))
  "Returns md5sum for a message object of type 'ArrayPair"
  "6db1102b75a01ce4a9a871734e8d82e2")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<ArrayPair>)))
  "Returns full string definition for message of type '<ArrayPair>"
  (cl:format cl:nil "ArrayInt[] pairs~%================================================================================~%MSG: face_detector/ArrayInt~%int32[] data~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'ArrayPair)))
  "Returns full string definition for message of type 'ArrayPair"
  (cl:format cl:nil "ArrayInt[] pairs~%================================================================================~%MSG: face_detector/ArrayInt~%int32[] data~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <ArrayPair>))
  (cl:+ 0
     4 (cl:reduce #'cl:+ (cl:slot-value msg 'pairs) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <ArrayPair>))
  "Converts a ROS message object to a list"
  (cl:list 'ArrayPair
    (cl:cons ':pairs (pairs msg))
))
