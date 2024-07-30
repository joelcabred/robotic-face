;; Auto-generated. Do not edit!


(when (boundp 'face_detector::ArrayEyebrows)
  (if (not (find-package "FACE_DETECTOR"))
    (make-package "FACE_DETECTOR"))
  (shadow 'ArrayEyebrows (find-package "FACE_DETECTOR")))
(unless (find-package "FACE_DETECTOR::ARRAYEYEBROWS")
  (make-package "FACE_DETECTOR::ARRAYEYEBROWS"))

(in-package "ROS")
;;//! \htmlinclude ArrayEyebrows.msg.html


(defclass face_detector::ArrayEyebrows
  :super ros::object
  :slots (_eyebrows ))

(defmethod face_detector::ArrayEyebrows
  (:init
   (&key
    ((:eyebrows __eyebrows) ())
    )
   (send-super :init)
   (setq _eyebrows __eyebrows)
   self)
  (:eyebrows
   (&rest __eyebrows)
   (if (keywordp (car __eyebrows))
       (send* _eyebrows __eyebrows)
     (progn
       (if __eyebrows (setq _eyebrows (car __eyebrows)))
       _eyebrows)))
  (:serialization-length
   ()
   (+
    ;; face_detector/ArrayPair[] _eyebrows
    (apply #'+ (send-all _eyebrows :serialization-length)) 4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; face_detector/ArrayPair[] _eyebrows
     (write-long (length _eyebrows) s)
     (dolist (elem _eyebrows)
       (send elem :serialize s)
       )
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; face_detector/ArrayPair[] _eyebrows
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _eyebrows (let (r) (dotimes (i n) (push (instance face_detector::ArrayPair :init) r)) r))
     (dolist (elem- _eyebrows)
     (send elem- :deserialize buf ptr-) (incf ptr- (send elem- :serialization-length))
     ))
   ;;
   self)
  )

(setf (get face_detector::ArrayEyebrows :md5sum-) "f7d5cb7d12323e8e071d1cf018f74864")
(setf (get face_detector::ArrayEyebrows :datatype-) "face_detector/ArrayEyebrows")
(setf (get face_detector::ArrayEyebrows :definition-)
      "ArrayPair[] eyebrows
================================================================================
MSG: face_detector/ArrayPair
ArrayInt[] pairs
================================================================================
MSG: face_detector/ArrayInt
int32[] data
")



(provide :face_detector/ArrayEyebrows "f7d5cb7d12323e8e071d1cf018f74864")


