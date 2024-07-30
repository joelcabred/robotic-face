// Auto-generated. Do not edit!

// (in-package face_detector.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let ArrayPair = require('./ArrayPair.js');

//-----------------------------------------------------------

class ArrayEyebrows {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.eyebrows = null;
    }
    else {
      if (initObj.hasOwnProperty('eyebrows')) {
        this.eyebrows = initObj.eyebrows
      }
      else {
        this.eyebrows = [];
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type ArrayEyebrows
    // Serialize message field [eyebrows]
    // Serialize the length for message field [eyebrows]
    bufferOffset = _serializer.uint32(obj.eyebrows.length, buffer, bufferOffset);
    obj.eyebrows.forEach((val) => {
      bufferOffset = ArrayPair.serialize(val, buffer, bufferOffset);
    });
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type ArrayEyebrows
    let len;
    let data = new ArrayEyebrows(null);
    // Deserialize message field [eyebrows]
    // Deserialize array length for message field [eyebrows]
    len = _deserializer.uint32(buffer, bufferOffset);
    data.eyebrows = new Array(len);
    for (let i = 0; i < len; ++i) {
      data.eyebrows[i] = ArrayPair.deserialize(buffer, bufferOffset)
    }
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    object.eyebrows.forEach((val) => {
      length += ArrayPair.getMessageSize(val);
    });
    return length + 4;
  }

  static datatype() {
    // Returns string type for a message object
    return 'face_detector/ArrayEyebrows';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'f7d5cb7d12323e8e071d1cf018f74864';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    ArrayPair[] eyebrows
    ================================================================================
    MSG: face_detector/ArrayPair
    ArrayInt[] pairs
    ================================================================================
    MSG: face_detector/ArrayInt
    int32[] data
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new ArrayEyebrows(null);
    if (msg.eyebrows !== undefined) {
      resolved.eyebrows = new Array(msg.eyebrows.length);
      for (let i = 0; i < resolved.eyebrows.length; ++i) {
        resolved.eyebrows[i] = ArrayPair.Resolve(msg.eyebrows[i]);
      }
    }
    else {
      resolved.eyebrows = []
    }

    return resolved;
    }
};

module.exports = ArrayEyebrows;
