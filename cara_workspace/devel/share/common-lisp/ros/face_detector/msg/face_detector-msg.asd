
(cl:in-package :asdf)

(defsystem "face_detector-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "ArrayInt" :depends-on ("_package_ArrayInt"))
    (:file "_package_ArrayInt" :depends-on ("_package"))
  ))