;; Auto-generated. Do not edit!


(when (boundp 'face_detector::ArrayInt)
  (if (not (find-package "FACE_DETECTOR"))
    (make-package "FACE_DETECTOR"))
  (shadow 'ArrayInt (find-package "FACE_DETECTOR")))
(unless (find-package "FACE_DETECTOR::ARRAYINT")
  (make-package "FACE_DETECTOR::ARRAYINT"))

(in-package "ROS")
;;//! \htmlinclude ArrayInt.msg.html


(defclass face_detector::ArrayInt
  :super ros::object
  :slots (_data ))

(defmethod face_detector::ArrayInt
  (:init
   (&key
    ((:data __data) (make-array 0 :initial-element 0 :element-type :integer))
    )
   (send-super :init)
   (setq _data __data)
   self)
  (:data
   (&optional __data)
   (if __data (setq _data __data)) _data)
  (:serialization-length
   ()
   (+
    ;; int32[] _data
    (* 4    (length _data)) 4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; int32[] _data
     (write-long (length _data) s)
     (dotimes (i (length _data))
       (write-long (elt _data i) s)
       )
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; int32[] _data
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _data (instantiate integer-vector n))
     (dotimes (i n)
     (setf (elt _data i) (sys::peek buf ptr- :integer)) (incf ptr- 4)
     ))
   ;;
   self)
  )

(setf (get face_detector::ArrayInt :md5sum-) "563b27884d008b0d2adff54dc1f9e4f5")
(setf (get face_detector::ArrayInt :datatype-) "face_detector/ArrayInt")
(setf (get face_detector::ArrayInt :definition-)
      "int32[] data
")



(provide :face_detector/ArrayInt "563b27884d008b0d2adff54dc1f9e4f5")


