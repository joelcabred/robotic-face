;; Auto-generated. Do not edit!


(when (boundp 'face_detector::ArrayPair)
  (if (not (find-package "FACE_DETECTOR"))
    (make-package "FACE_DETECTOR"))
  (shadow 'ArrayPair (find-package "FACE_DETECTOR")))
(unless (find-package "FACE_DETECTOR::ARRAYPAIR")
  (make-package "FACE_DETECTOR::ARRAYPAIR"))

(in-package "ROS")
;;//! \htmlinclude ArrayPair.msg.html


(defclass face_detector::ArrayPair
  :super ros::object
  :slots (_pairs ))

(defmethod face_detector::ArrayPair
  (:init
   (&key
    ((:pairs __pairs) ())
    )
   (send-super :init)
   (setq _pairs __pairs)
   self)
  (:pairs
   (&rest __pairs)
   (if (keywordp (car __pairs))
       (send* _pairs __pairs)
     (progn
       (if __pairs (setq _pairs (car __pairs)))
       _pairs)))
  (:serialization-length
   ()
   (+
    ;; face_detector/ArrayInt[] _pairs
    (apply #'+ (send-all _pairs :serialization-length)) 4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; face_detector/ArrayInt[] _pairs
     (write-long (length _pairs) s)
     (dolist (elem _pairs)
       (send elem :serialize s)
       )
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; face_detector/ArrayInt[] _pairs
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _pairs (let (r) (dotimes (i n) (push (instance face_detector::ArrayInt :init) r)) r))
     (dolist (elem- _pairs)
     (send elem- :deserialize buf ptr-) (incf ptr- (send elem- :serialization-length))
     ))
   ;;
   self)
  )

(setf (get face_detector::ArrayPair :md5sum-) "6db1102b75a01ce4a9a871734e8d82e2")
(setf (get face_detector::ArrayPair :datatype-) "face_detector/ArrayPair")
(setf (get face_detector::ArrayPair :definition-)
      "ArrayInt[] pairs
================================================================================
MSG: face_detector/ArrayInt
int32[] data
")



(provide :face_detector/ArrayPair "6db1102b75a01ce4a9a871734e8d82e2")


