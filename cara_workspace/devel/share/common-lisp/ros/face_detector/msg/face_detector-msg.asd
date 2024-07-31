
(cl:in-package :asdf)

(defsystem "face_detector-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "ArrayEyebrows" :depends-on ("_package_ArrayEyebrows"))
    (:file "_package_ArrayEyebrows" :depends-on ("_package"))
    (:file "ArrayInt" :depends-on ("_package_ArrayInt"))
    (:file "_package_ArrayInt" :depends-on ("_package"))
    (:file "ArrayPair" :depends-on ("_package_ArrayPair"))
    (:file "_package_ArrayPair" :depends-on ("_package"))
  ))